#!/usr/bin/env -S uv run --script
# /// script
# requires-python = ">=3.11"
# dependencies = ["zstandard"]
# ///
"""
build_dict_zstd.py - Use zstd's COVER algorithm to select an optimal compression
dictionary for dunnet's packed-text format.

COVER jointly optimises which substrings best reduce the whole corpus, which is
strictly better than the greedy per-phrase scoring in suggest_mode.  We train a
zstd dictionary purely to get COVER's phrase selection; the runtime format stays
our custom \\r + 1-byte-index scheme, so no zstd decompressor is needed on target.

Usage:
    ./tools/build_dict_zstd.py [--limit N] [--dict-size N] [--dry-run]

After running, call:
    python3 tools/repack_printed_text.py repack
"""

import argparse
import pathlib
import sys

import zstandard as zstd

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(pathlib.Path(__file__).parent))

from repack_printed_text import (
    DICT_PATH,
    decode_packed_text,
    extract_corpus_texts,
    load_dict_entries,
    rewrite_dict_plain,
)


def get_plain_texts() -> list[str]:
    dict_entries = load_dict_entries()
    plain_dict = [decode_packed_text(e, dict_entries) for e in dict_entries]
    return extract_corpus_texts(plain_dict)


def find_content_start(raw: bytes) -> int:
    """
    Return the byte offset where the ASCII content section begins.

    zstd dict layout: magic(4) + dictID(4) + entropy_tables(var) + content(to EOF).
    The entropy tables are small binary headers; content is our game text (printable
    ASCII).  Scan forward past the 8-byte header until we find 64 consecutive bytes
    that are all printable ASCII or \\n/\\t.
    """
    HEADER = 8
    for i in range(HEADER, len(raw) - 64):
        chunk = raw[i:i + 64]
        if all(0x20 <= b <= 0x7e or b in (0x09, 0x0a) for b in chunk):
            return i
    return HEADER  # fallback


def extract_phrases(content: bytes, texts: list[str], limit: int) -> list[str]:
    """
    Scan the COVER-selected content for candidate phrases, score each by the
    gain formula for 2-byte dict refs, and return the top `limit` entries sorted
    by length ascending (so shorter entries come first for recursive references).
    """
    content_str = content.decode("latin-1")
    corpus = "\x00".join(texts)  # NUL-joined so phrases can't span sample boundaries

    counts: dict[str, int] = {}
    n = len(content_str)
    for i in range(n):
        c = content_str[i]
        if not (0x20 <= ord(c) <= 0x7e or c in "\t\n"):
            continue  # non-printable byte in content: skip
        for length in range(3, min(41, n - i + 1)):
            sub = content_str[i:i + length]
            tail = content_str[i + length] if i + length < n else ""

            if not (0x20 <= ord(content_str[i + length - 1]) <= 0x7e or
                    content_str[i + length - 1] in "\t\n"):
                break  # hit a non-printable byte: no longer substrings valid

            if sub.strip() == "":
                continue
            if "\n\n\n" in sub or sub.count("\n") > 1:
                continue
            # Word-boundary check: skip if sub is a mid-word slice
            if sub[0].isalnum() and i > 0 and content_str[i - 1].isalnum():
                continue
            if sub[-1].isalnum() and tail and tail.isalnum():
                continue

            occ = corpus.count(sub)
            if occ >= 2:
                counts[sub] = occ

    # Score: each ref is 2 bytes; dict entry costs len+1 (string+NUL) + 2 (pointer)
    scored = []
    for sub, occ in counts.items():
        gain = occ * (len(sub) - 2) - (len(sub) + 3)
        if gain > 4:
            scored.append((gain, occ, len(sub), sub))
    scored.sort(reverse=True)

    # Filter: drop a phrase if it is a substring of an already-kept phrase with
    # equal-or-better occurrence count and gain (it will be covered by the longer one).
    filtered: list[tuple[int, int, int, str]] = []
    for entry in scored:
        gain, occ, length, sub = entry
        if any(sub in ks and kocc >= occ and kgain >= gain
               for kgain, kocc, _, ks in filtered):
            continue
        filtered.append(entry)
        if len(filtered) >= limit:
            break

    # Sort by length ascending so shorter entries are placed first in the dict,
    # enabling longer entries to reference them via recursive dict refs.
    filtered.sort(key=lambda x: x[2])
    return [sub for _, _, _, sub in filtered]


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--limit", type=int, default=200,
                        help="Max dict entries; 1-byte index supports up to 255 (default 200)")
    parser.add_argument("--dict-size", type=int, default=16384,
                        help="zstd training dict size in bytes (default 16384)")
    parser.add_argument("--dry-run", action="store_true",
                        help="Print selected phrases without writing dun_pack_dict.c")
    args = parser.parse_args()

    print("Extracting corpus texts...")
    texts = get_plain_texts()
    print(f"  {len(texts)} strings, {sum(len(t) for t in texts)} total chars")

    print(f"Training zstd dictionary (content target {args.dict_size} bytes)...")
    samples = [t.encode("latin-1") for t in texts if t.strip()]
    trained = zstd.train_dictionary(args.dict_size, samples)
    raw = trained.as_bytes()
    content_start = find_content_start(raw)
    content = raw[content_start:]
    print(f"  Raw dict: {len(raw)} bytes, entropy tables: {content_start} bytes, "
          f"content: {len(content)} bytes")

    print(f"Scoring candidate phrases (limit={args.limit})...")
    phrases = extract_phrases(content, texts, args.limit)
    print(f"  Selected {len(phrases)} phrases")

    if args.dry_run:
        for p in sorted(phrases, key=len):
            print(f"  {len(p):3d}  {p!r}")
        return

    rewrite_dict_plain(phrases)
    print(f"Written to {DICT_PATH}")
    print("Next: python3 tools/repack_printed_text.py repack")


if __name__ == "__main__":
    main()
