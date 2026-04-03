#!/usr/bin/env python3

import argparse
import pathlib
import re


ROOT = pathlib.Path(__file__).resolve().parents[1]

DATA_PATH = ROOT / "dun_data.c"
DICT_PATH = ROOT / "dun_pack_dict.c"
CODE_PATHS = [
    ROOT / "dun_move.c",
    ROOT / "dun_parse.c",
    ROOT / "dun_unix.c",
    ROOT / "dun_dos.c",
    ROOT / "dun_verbs.c",
]


STRING_RE = re.compile(r'"(?:[^"\\]|\\.)*"')


def decode_c_string(token: str) -> str:
    i = 1
    out = []
    while i < len(token) - 1:
        c = token[i]
        if c != "\\":
            out.append(c)
            i += 1
            continue
        i += 1
        esc = token[i]
        if esc == "n":
            out.append("\n")
        elif esc == "t":
            out.append("\t")
        elif esc == "r":
            out.append("\r")
        elif esc == "a":
            out.append("\a")
        elif esc == "\\":
            out.append("\\")
        elif esc == '"':
            out.append('"')
        elif esc in "01234567":
            oct_str = esc
            while len(oct_str) < 3 and i + 1 < len(token) - 1 and token[i + 1] in "01234567":
                i += 1
                oct_str += token[i]
            out.append(chr(int(oct_str, 8)))
        else:
            out.append(esc)
        i += 1
    return "".join(out)


def decode_c_concat(field: str) -> str:
    return "".join(decode_c_string(tok) for tok in STRING_RE.findall(field))


def encode_c_string(s: str) -> str:
    out = []
    for c in s:
        code = ord(c)
        if c == '\\':
            out.append('\\\\')
        elif c == '"':
            out.append('\\"')
        elif c == '\n':
            out.append('\\n')
        elif c == '\t':
            out.append('\\t')
        elif c == '\a':
            out.append('\\a')
        elif c == '\r':
            out.append('\\r')
        elif 0x20 <= code <= 0x7e:
            out.append(c)
        else:
            out.append(f'\\{code:03o}')
    return '"' + ''.join(out) + '"'


def load_dict_entries() -> list[str]:
    src = DICT_PATH.read_text()
    m = re.search(r"const char \*dun_pack_dict\[\] = \{\n([\s\S]*?)\n\};", src)
    if not m:
        raise RuntimeError("could not locate dun_pack_dict[]")
    body = m.group(1)
    return [decode_c_string(tok) for tok in STRING_RE.findall(body)]


def current_plain_dict() -> list[str]:
    packed = load_dict_entries()
    return [decode_packed_text(entry, packed) for entry in packed]


def decode_packed_text(s: str, dict_entries: list[str]) -> str:
    out = []
    i = 0
    while i < len(s):
        c = s[i]
        if c == "\a":
            out.append(" " * (ord(s[i + 1]) - ord("0") + 3))
            i += 2
        elif c == "\r":
            idx = ord(s[i + 1]) - 1
            out.append(decode_packed_text(dict_entries[idx], dict_entries))
            i += 2
        else:
            out.append(c)
            i += 1
    return "".join(out)


def pack_plain_text(s: str, dict_entries: list[str]) -> str:
    out = []
    i = 0
    while i < len(s):
        run = 0
        while i + run < len(s) and s[i + run] == " " and run < 12:
            run += 1
        if run >= 3:
            out.append("\a" + chr(ord("0") + run - 3))
            i += run
            continue

        best = None
        for idx, entry in enumerate(dict_entries):
            if s.startswith(entry, i):
                if best is None or len(entry) > len(best[1]):
                    best = (idx, entry)
        if best is not None and len(best[1]) >= 3:
            out.append("\r" + chr(best[0] + 1))
            i += len(best[1])
            continue

        out.append(s[i])
        i += 1
    return "".join(out)


def rewrite_dict_plain(dict_entries: list[str]):
    body = "".join(f"    {encode_c_string(entry)},\n" for entry in dict_entries)
    DICT_PATH.write_text('#include "dun_pack.h"\n\nconst char *dun_pack_dict[] = {\n' + body + "};\n")


def rewrite_dict_packed(dict_entries: list[str]):
    packed = []
    for i, entry in enumerate(dict_entries):
        packed.append(pack_plain_text(entry, dict_entries[:i]))
    body = "".join(f"    {encode_c_string(entry)},\n" for entry in packed)
    DICT_PATH.write_text('#include "dun_pack.h"\n\nconst char *dun_pack_dict[] = {\n' + body + "};\n")


def transform_field(field: str, fn) -> str:
    if field.strip() == "NULL":
        return field
    return encode_c_string(fn(decode_c_concat(field)))


def transform_rooms(src: str, fn) -> str:
    start = src.index("const struct room_def rooms[NUM_ROOMS] = {")
    end = src.index("\n#undef N\n#undef S\n#undef E\n#undef SP\n\n/*\n * room_short_name", start)
    sec = src[start:end]
    field = r'(?:\s*"(?:[^"\\]|\\.)*"\s*)+'
    pat = re.compile(
        r'(/\*\s*\d+:.*?\*/\s*\{\s*\n\t"(?:[^"\\]|\\.)*",\s*\n\t)(' + field + r')',
        re.S,
    )
    sec = pat.sub(lambda m: m.group(1) + transform_field(m.group(2), fn), sec)
    return src[:start] + sec + src[end:]


def transform_objs(src: str, fn) -> str:
    start = src.index("const struct obj_def objs[NUM_OBJS] = {")
    end = src.index("\n};\n\n/*\n * obj_file_name", start)
    sec = src[start:end]
    field = r'(?:NULL|(?:\s*"(?:[^"\\]|\\.)*"\s*)+)'
    pat = re.compile(
        r'(/\* OBJ_[A-Z0-9_]+ \*/\s*\{\s*\n\t"(?:[^"\\]|\\.)*",\s*\n\t"(?:[^"\\]|\\.)*",\s*\n\t)('
        + field
        + r')(,\s*\n\t)('
        + field
        + r')(,\s*\n\t\d+,\s*\n\t\d+\s*\n\},?)',
        re.S,
    )
    sec = pat.sub(
        lambda m: m.group(1)
        + transform_field(m.group(2), fn)
        + m.group(3)
        + transform_field(m.group(4), fn)
        + m.group(5),
        sec,
    )
    return src[:start] + sec + src[end:]


def transform_pobjs(src: str, fn) -> str:
    start = src.index("const struct pobj_def pobjs[NUM_POBJS] = {")
    end = src.index("\n};\n\n/*\n * obj_name_table", start)
    sec = src[start:end]
    field = r'(?:NULL|(?:\s*"(?:[^"\\]|\\.)*"\s*)+)'
    pat = re.compile(
        r'(/\*\s*\d+: .*?\*/\s*\{\s*\n\t)('
        + field
        + r')(,\s*\n\t)('
        + field
        + r')(\s*\},?)',
        re.S,
    )
    sec = pat.sub(
        lambda m: m.group(1)
        + transform_field(m.group(2), fn)
        + m.group(3)
        + transform_field(m.group(4), fn)
        + m.group(5),
        sec,
    )
    return src[:start] + sec + src[end:]


def transform_questions(src: str, fn) -> str:
    start = src.index("const struct eg_question endgame_questions[NUM_EG_QUESTIONS] = {")
    end = src.index("};\n\nconst char *sauna_desc", start)
    sec = src[start:end]
    field = r'(?:NULL|(?:\s*"(?:[^"\\]|\\.)*"\s*)+)'
    pat = re.compile(r'(\{\s*\n\t)(' + field + r')([\s\S]*?\{[\s\S]*?\}\s*\n\t\},?)', re.S)
    sec = pat.sub(lambda m: m.group(1) + transform_field(m.group(2), fn) + m.group(3), sec)
    return src[:start] + sec + src[end:]


def transform_sauna(src: str, fn) -> str:
    pat = re.compile(r"(const char \*sauna_desc\[5\] = \{\n)([\s\S]*?)(\n\};)", re.S)

    def repl(m):
        lines = [line for line in m.group(2).splitlines() if line.strip()]
        out = []
        for idx, line in enumerate(lines):
            stripped = line.strip()
            has_comma = stripped.endswith(",")
            if has_comma:
                stripped = stripped[:-1]
            elif idx != len(lines) - 1:
                raise RuntimeError(f"bad sauna entry: {line}")
            rewritten = "\t" + transform_field(stripped, fn)
            if idx != len(lines) - 1:
                rewritten += ","
            out.append(rewritten)
        return m.group(1) + "\n".join(out) + m.group(3)

    return pat.sub(repl, src, count=1)


def transform_data_file(fn):
    src = DATA_PATH.read_text()
    src = transform_rooms(src, fn)
    src = transform_objs(src, fn)
    src = transform_pobjs(src, fn)
    src = transform_questions(src, fn)
    src = transform_sauna(src, fn)
    DATA_PATH.write_text(src)


def transform_code_file(path: pathlib.Path, fn):
    src = path.read_text()
    pat = re.compile(r'(dun_print(?:ln)?\(\s*)((?:\s*"(?:[^"\\]|\\.)*"\s*)+)(\s*\);)', re.S)
    src = pat.sub(lambda m: m.group(1) + transform_field(m.group(2), fn) + m.group(3), src)
    path.write_text(src)


def extract_corpus_texts(dict_entries: list[str]) -> list[str]:
    def decode_field(field: str) -> str:
        return decode_packed_text(decode_c_concat(field), dict_entries)

    texts = []
    src = DATA_PATH.read_text()

    start = src.index("const struct room_def rooms[NUM_ROOMS] = {")
    end = src.index("\n#undef N\n#undef S\n#undef E\n#undef SP\n\n/*\n * room_short_name", start)
    sec = src[start:end]
    field = r'(?:\s*"(?:[^"\\]|\\.)*"\s*)+'
    pat = re.compile(r'/\*\s*\d+:.*?\*/\s*\{\s*\n\t"(?:[^"\\]|\\.)*",\s*\n\t(' + field + r')', re.S)
    texts.extend(decode_field(m.group(1)) for m in pat.finditer(sec))

    slices = [
        (
            "const struct obj_def objs[NUM_OBJS] = {",
            "\n};\n\n/*\n * obj_file_name",
            re.compile(
                r'/\* OBJ_[A-Z0-9_]+ \*/\s*\{\s*\n\t"(?:[^"\\]|\\.)*",\s*\n\t"(?:[^"\\]|\\.)*",\s*\n\t((?:NULL|(?:\s*"(?:[^"\\]|\\.)*"\s*)+))(,\s*\n\t)((?:NULL|(?:\s*"(?:[^"\\]|\\.)*"\s*)+))',
                re.S,
            ),
        ),
        (
            "const struct pobj_def pobjs[NUM_POBJS] = {",
            "\n};\n\n/*\n * obj_name_table",
            re.compile(
                r'/\*\s*\d+: .*?\*/\s*\{\s*\n\t((?:NULL|(?:\s*"(?:[^"\\]|\\.)*"\s*)+))(,\s*\n\t)((?:NULL|(?:\s*"(?:[^"\\]|\\.)*"\s*)+))',
                re.S,
            ),
        ),
        (
            "const struct eg_question endgame_questions[NUM_EG_QUESTIONS] = {",
            "};\n\nconst char *sauna_desc",
            re.compile(r'\{\s*\n\t((?:NULL|(?:\s*"(?:[^"\\]|\\.)*"\s*)+))', re.S),
        ),
    ]
    for start_key, end_key, pat in slices:
        start = src.index(start_key)
        end = src.index(end_key, start)
        sec = src[start:end]
        for m in pat.finditer(sec):
            groups = [1, 3] if m.lastindex and m.lastindex >= 3 else [1]
            for idx in groups:
                field_text = m.group(idx)
                if field_text.strip() != "NULL":
                    texts.append(decode_field(field_text))

    m = re.search(r"const char \*sauna_desc\[5\] = \{\n([\s\S]*?)\n\};", src)
    if not m:
        raise RuntimeError("could not locate sauna_desc")
    for token in STRING_RE.findall(m.group(1)):
        texts.append(decode_packed_text(decode_c_string(token), dict_entries))

    code_pat = re.compile(r'(?:^|\s)dun_print(?:ln)?\(\s*((?:\s*"(?:[^"\\]|\\.)*"\s*)+)\s*\);', re.S)
    for path in CODE_PATHS:
        sec = path.read_text()
        texts.extend(decode_field(m.group(1)) for m in code_pat.finditer(sec))

    return texts


def suggest_mode(limit: int):
    dict_entries = current_plain_dict()
    existing = set(dict_entries)
    texts = extract_corpus_texts(dict_entries)
    counts = {}

    for text in texts:
        n = len(text)
        for i in range(n):
            for length in range(3, min(41, n - i + 1)):
                sub = text[i:i + length]
                if sub in existing:
                    continue
                if sub.strip() == "":
                    continue
                if "\n\n\n" in sub or sub.count("\n") > 1:
                    continue
                if len(set(sub)) == 1 and sub[0] == " ":
                    continue
                if sub[0].isalnum() and i > 0 and text[i - 1].isalnum():
                    continue
                if sub[-1].isalnum() and i + length < n and text[i + length].isalnum():
                    continue
                counts[sub] = counts.get(sub, 0) + 1

    scored = []
    for sub, occ in counts.items():
        if occ < 2:
            continue
        # Each ref costs 2 bytes (\\r + 1-byte index); dict entry costs len+1 bytes + 2-byte ptr
        gain = occ * (len(sub) - 2) - (len(sub) + 3)
        if gain <= 4:
            continue
        scored.append((gain, occ, len(sub), sub))

    scored.sort(reverse=True)
    filtered = []
    for gain, occ, length, sub in scored:
        redundant = False
        for kept_gain, kept_occ, kept_len, kept_sub in filtered:
            if sub in kept_sub and kept_occ >= occ and kept_gain >= gain:
                redundant = True
                break
        if redundant:
            continue
        filtered.append((gain, occ, length, sub))
        if len(filtered) >= limit:
            break

    for gain, occ, length, sub in filtered:
        print(f"{gain:4d} occ={occ:3d} len={length:2d} {sub!r}")


def unpack_mode():
    packed_dict = load_dict_entries()
    plain_dict = [decode_packed_text(entry, packed_dict) for entry in packed_dict]
    rewrite_dict_plain(plain_dict)
    transform_data_file(lambda s: decode_packed_text(s, plain_dict))
    for path in CODE_PATHS:
        transform_code_file(path, lambda s: decode_packed_text(s, plain_dict))


def repack_mode():
    plain_dict = load_dict_entries()
    transform_data_file(lambda s: pack_plain_text(s, plain_dict))
    for path in CODE_PATHS:
        transform_code_file(path, lambda s: pack_plain_text(s, plain_dict))
    rewrite_dict_packed(plain_dict)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("mode", choices=["unpack", "repack", "suggest"])
    parser.add_argument("--limit", type=int, default=40)
    args = parser.parse_args()
    if args.mode == "unpack":
        unpack_mode()
    elif args.mode == "suggest":
        suggest_mode(args.limit)
    else:
        repack_mode()


if __name__ == "__main__":
    main()
