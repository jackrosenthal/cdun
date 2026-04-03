#!/usr/bin/env python3

import ast
import pathlib
import re
import subprocess


ROOT = pathlib.Path(__file__).resolve().parents[1]


DICT_PLAIN = [
    "You are ",
    "There is ",
    "at the ",
    "in the ",
    " to the ",
    ".  There is ",
    "There are ",
    "end of ",
    "north end of ",
    "south end of ",
    "the intersection of ",
    "root     staff          ",
    "root     staff           ",
    "Jan 1 1970 ",
    "toukmond restricted        ",
    "-rwxr-xr-x  ",
    "drwxr-xr-x  3 ",
    "You are at the ",
    "You are in ",
    "There is a ",
    "Doors lead out to the ",
    "You are at the intersection of ",
    "You are at the north end of ",
    "You are at the south end of ",
    "drwxr-xr-x  3 root     staff          2048 Jan 1 1970 ",
    "drwxr-xr-x  3 root     staff           512 Jan 1 1970 ",
    "-rwxr-xr-x  1 toukmond restricted        0 Jan 1 1970 ",
    "north/south hallway.",
    "I don't see that here.",
]


POBJ_ROOM = {
    1: "There is a large boulder here.",
    3: "There is a ferocious bear here!",
    6: "There is a worthless pile of protoplasm here.",
    15: "There is a box with a slit in it, bolted to the wall here.",
    18: "There is a bus here.",
}


POBJ_EXAM = {
    1: "It is just a boulder.  It cannot be moved.",
    2: "They are palm trees with a bountiful supply of coconuts in them.",
    3: "It looks like a grizzly to me.",
    4: (
        "All of the bins are empty.  Looking closely you can see that there\n"
        "are names written at the bottom of each bin, but most of them are\n"
        "faded away so that you cannot read them.  You can only make out three\n"
        "names:\n"
        "                   Jeffrey Collier\n"
        "                   Robert Toukmond\n"
        "                   Thomas Stock\n"
    ),
    6: "It is just a garbled mess.",
    7: "The dial points to a temperature scale which has long since faded away.",
    10: (
        "It is a velvet painting of Elvis Presley.  It seems to be nailed to the\n"
        "wall, and you cannot move it."
    ),
    11: "It is a queen sized bed, with a very firm mattress.",
    12: (
        "The urinal is very clean compared with everything else in the cave.  There\n"
        "isn't even any rust.  Upon close examination you realize that the drain at the\n"
        "bottom is missing, and there is just a large hole leading down the\n"
        "pipes into nowhere.  The hole is too small for a person to fit in.  The\n"
        "flush handle is so clean that you can see your reflection in it."
    ),
    15: (
        "The box has a slit in the top of it, and on it, in sloppy handwriting, is\n"
        "written: 'For key upgrade, put key in here.'"
    ),
    17: "It says 'express mail' on it.",
    18: "It is a 35 passenger bus with the company name 'mobytours' on it.",
    19: "It is a large metal gate that is too big to climb over.",
    20: "It is a HIGH cliff.",
    21: (
        "Unfortunately you do not know enough about dinosaurs to tell very much about\n"
        "it.  It is very big, though."
    ),
    22: "The fish look like they were once quite beautiful.",
    27: "It is a normal ladder that is permanently attached to the hole.",
    28: "It is a passenger train that is ready to go.",
    29: "It is a personal computer that has only one floppy disk drive.",
}


SAUNA = [
    "It is normal room temperature in here.",
    "It is luke warm in here.",
    "It is comfortably hot in here.",
    "It is refreshingly hot in here.",
    "You are dead now.",
]


def emacs_strings(expr: str):
    el = (
        "(let ((print-escape-newlines t)) "
        f"(dolist (x {expr}) "
        "(princ (prin1-to-string x)) "
        "(princ \"\\n\")))"
    )
    out = subprocess.check_output(
        ["emacs", "-Q", "-batch", "-l", str(ROOT / "dunnet.el"), "--eval", el],
        cwd=ROOT,
        text=True,
    )
    vals = []
    for line in out.splitlines():
        if not line:
            continue
        vals.append(None if line == "nil" else ast.literal_eval(line))
    return vals


def pack_text(s: str) -> str:
    out = []
    i = 0
    while i < len(s):
        run = 0
        while i + run < len(s) and s[i + run] == " " and run < 12:
            run += 1
        if run >= 3:
            out.append("\\a" + str(run - 3))
            i += run
            continue

        best = None
        for idx, entry in enumerate(DICT_PLAIN):
            if s.startswith(entry, i):
                if best is None or len(entry) > len(best[1]):
                    best = (idx, entry)
        if best is not None and len(best[1]) >= 4:
            out.append(f"\\r{best[0]:02d}")
            i += len(best[1])
            continue

        ch = s[i]
        if ch == "\\":
            out.append("\\\\")
        elif ch == "\"":
            out.append("\\\"")
        elif ch == "\n":
            out.append("\\n")
        else:
            out.append(ch)
        i += 1

    return "\"" + "".join(out) + "\""


def pack_dict_entry(idx: int) -> str:
    s = DICT_PLAIN[idx]
    out = []
    i = 0
    while i < len(s):
        run = 0
        while i + run < len(s) and s[i + run] == " " and run < 12:
            run += 1
        if run >= 3:
            out.append("\\a" + str(run - 3))
            i += run
            continue

        best = None
        for j in range(idx):
            entry = DICT_PLAIN[j]
            if s.startswith(entry, i):
                if best is None or len(entry) > len(best[1]):
                    best = (j, entry)
        if best is not None and len(best[1]) >= 4:
            out.append(f"\\r{best[0]:02d}")
            i += len(best[1])
            continue

        ch = s[i]
        if ch == "\\":
            out.append("\\\\")
        elif ch == "\"":
            out.append("\\\"")
        elif ch == "\n":
            out.append("\\n")
        else:
            out.append(ch)
        i += 1

    return "\"" + "".join(out) + "\""


def replace_rooms(src: str, rooms):
    start = src.index("const struct room_def rooms[NUM_ROOMS] = {")
    end = src.index("\n#undef N\n#undef S\n#undef E\n#undef SP\n\n/*\n * room_short_name", start)
    sec = src[start:end]
    pat = re.compile(
        r'(/\*\s*\d+:.*?\*/\s*\{\s*\n\t"(?:[^"\\]|\\.)*",\s*\n\t)("(?:[^"\\]|\\.)*")',
        re.S,
    )

    def repl(m):
        i = repl.i
        repl.i += 1
        return m.group(1) + pack_text(rooms[i])

    repl.i = 0
    sec, _ = pat.subn(repl, sec, count=len(rooms))
    if repl.i != len(rooms):
        raise RuntimeError("room rewrite count mismatch")
    return src[:start] + sec + src[end:]


def replace_objs(src: str, obj_room, obj_phys):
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

    def repl(m):
        i = repl.i
        repl.i += 1
        room_msg = "NULL" if obj_room[i] is None else pack_text(obj_room[i])
        phys_desc = "NULL" if obj_phys[i] is None else pack_text(obj_phys[i])
        return m.group(1) + room_msg + m.group(3) + phys_desc + m.group(5)

    repl.i = 0
    sec, _ = pat.subn(repl, sec, count=len(obj_room))
    if repl.i != len(obj_room):
        raise RuntimeError("obj rewrite count mismatch")
    return src[:start] + sec + src[end:]


def replace_pobjs(src: str):
    start = src.index("const struct pobj_def pobjs[NUM_POBJS] = {")
    end = src.index("\n};\n\n/*\n * obj_name_table", start)
    sec = src[start:end]
    field = r'(?:NULL|(?:\s*"(?:[^"\\]|\\.)*"\s*)+)'
    pat = re.compile(
        r'(/\*\s*(\d+): .*?\*/\s*\{\s*\n\t)('
        + field
        + r')(,\s*\n\t)('
        + field
        + r')(,\s*\n\},?)',
        re.S,
    )

    def repl(m):
        idx = int(m.group(2))
        room_msg = "NULL" if idx not in POBJ_ROOM else pack_text(POBJ_ROOM[idx])
        exam_desc = "NULL" if idx not in POBJ_EXAM else pack_text(POBJ_EXAM[idx])
        return m.group(1) + room_msg + m.group(4) + exam_desc + m.group(6)

    sec = pat.sub(repl, sec)
    return src[:start] + sec + src[end:]


def replace_questions(src: str, questions):
    start = src.index("const struct eg_question endgame_questions[NUM_EG_QUESTIONS] = {")
    end = src.index("};\n\nconst char *sauna_desc", start)
    sec = src[start:end]
    field = r'(?:NULL|(?:\s*"(?:[^"\\]|\\.)*"\s*)+)'
    pat = re.compile(
        r'(\{\s*\n\t)(' + field + r')([\s\S]*?\{[\s\S]*?\}\s*\n\t\},?)',
        re.S,
    )

    def repl(m):
        i = repl.i
        repl.i += 1
        return m.group(1) + pack_text(questions[i]) + m.group(3)

    repl.i = 0
    sec, _ = pat.subn(repl, sec, count=len(questions))
    if repl.i != len(questions):
        raise RuntimeError("question rewrite count mismatch")
    return src[:start] + sec + src[end:]


def replace_sauna(src: str):
    pat = re.compile(r"const char \*sauna_desc\[5\] = \{\n([\s\S]*?)\};", re.S)
    m = pat.search(src)
    if not m:
        raise RuntimeError("sauna table not found")
    body = "".join(f"\t{pack_text(s)},\n" for s in SAUNA).rstrip("\n,") + "\n"
    return src[:m.start()] + "const char *sauna_desc[5] = {\n" + body + "};" + src[m.end():]


def write_dict():
    body = "".join(f"    {pack_dict_entry(i)},\n" for i in range(len(DICT_PLAIN)))
    (ROOT / "dun_pack_dict.c").write_text(
        '#include "dun_pack.h"\n\nconst char *dun_pack_dict[] = {\n' + body + "};\n"
    )


def main():
    rooms = emacs_strings("(mapcar (lambda (x) (car x)) dun-rooms)")
    obj_room = emacs_strings("(mapcar (lambda (x) (car x)) dun-objects)")
    obj_phys = emacs_strings("dun-physobj-desc")
    questions = emacs_strings("(mapcar (lambda (x) (car x)) dun-endgame-questions)")
    while len(obj_phys) < len(obj_room):
        obj_phys.append(None)

    write_dict()

    src = (ROOT / "dun_data.c").read_text()
    src = replace_rooms(src, rooms)
    src = replace_objs(src, obj_room, obj_phys)
    src = replace_pobjs(src)
    src = replace_questions(src, questions)
    src = replace_sauna(src)
    (ROOT / "dun_data.c").write_text(src)


if __name__ == "__main__":
    main()
