#!/usr/bin/env python3
"""Replay config/file_names.tsv. Use --reverse to recover the original paths."""
import argparse
import os
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TABLE = Path("config/file_names.tsv")
ALIASES = Path("config/unit_aliases.tsv")
REFERENCE = re.compile(r"(?:(?<![\w/])|(?<=\.\./))src/(?:[\w.-]+/)+[\w.-]+\.c\b")
COMMENTS = re.compile(r""""(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*'|/\*.*?\*/|//[^\n]*""", re.S)
G8 = "# Explicit defaults for renamed -g8 units.\n"


def owner(path):
    if not re.fullmatch(r"src/(?:(?:pal|us2|jp|kr)/)?(?:core|game|levels/(?:shared|\d\d_\w+))/(?:\w+/)*[\w-]+\.c", path):
        raise ValueError(f"invalid source path {path}")
    return re.match(r"src/(?:(?:pal|us2|jp|kr)/)?(?:core|game|levels/[^/]+)/", path)[0]


def mapping(text):
    result, targets = {}, set()
    for row in text.splitlines():
        if not row or row.startswith("#"):
            continue
        old, new = row.split("\t")
        if owner(old) != owner(new) or not re.fullmatch(r"[a-z0-9_]+\.c", Path(new).name):
            raise ValueError(f"keep the same owner and use snake_case: {row}")
        if old in result or new.casefold() in targets:
            raise ValueError(f"duplicate path: {row}")
        result[old] = new
        targets.add(new.casefold())
    if (set(result) & set(result.values())) - {a for a, b in result.items() if a == b}:
        raise ValueError("overlapping paths: choose a fresh destination")
    return result


def unit(path):
    return path[4:-2]


def references():
    for directory in ("docs", "tests", "tools", "nonmatching", "ports"):
        for p in Path(directory).rglob("*"):
            if p.suffix in {".md", ".py", ".tsv", ".c", ".h", ".sh", ".txt"}:
                yield p
    yield from Path(".").glob("*.md")
    yield Path("config/cflags.txt")
    yield Path("config/fakematch.tsv")


def rewrite(p, text, paths, reverse):
    # Carry tests create new markers in an isolated release tree.
    if p == Path("tests/test_carry.py"):
        return text

    def replace(line):
        return REFERENCE.sub(lambda m: paths.get(m[0], m[0]), line)

    if p.suffix == ".c":
        if "src/" not in text:
            return text
        return COMMENTS.sub(lambda m: replace(m[0]) if m[0].startswith("/") else m[0], text)
    result = replace(text)
    if p.name == "fakematch.tsv":
        lines = result.splitlines(True)
        return "".join([line for line in lines if line.startswith("#")] +
                       sorted(line for line in lines if not line.startswith("#")))
    if p.name == "cflags.txt":
        if reverse:
            before, _, added = result.partition(G8)
            return before + "".join(line for line in added.splitlines(True)
                                    if not line.endswith("\t-O2 -G8 -ffunction-sections\n"))
        explicit = {line.split("\t")[0] for line in result.splitlines()}
        rows = [f"{b}\t-O2 -G8 -ffunction-sections\n" for a, b in paths.items()
                if a.endswith("-g8.c") and b not in explicit]
        if rows:
            result += ("" if G8 in result else G8) + "".join(sorted(rows))
    return result


def plan(paths, reverse):
    aliases = "# Current unit\toriginal report unit\n" + "".join(sorted(
        f"{unit(b)}\t{unit(a)}\n" for a, b in paths.items() if "/levels/" not in a))
    if reverse:
        paths = {v: k for k, v in paths.items()}
    moves, edits = [], {}
    for a, b in paths.items():
        if a == b and Path(a).is_file():
            continue
        if Path(a).is_file() == Path(b).is_file():
            raise ValueError(f"expected exactly one file: {a}, {b}")
        if Path(a).is_file():
            moves.append((Path(a), Path(b)))
        # Read before moving and apply the updated comments at the destination.
        source = Path(a) if Path(a).is_file() else Path(b)
        text = source.read_bytes().decode("utf-8", "surrogateescape")
        out = rewrite(source, text, paths, reverse)
        if text != out:
            edits[Path(b)] = out
    for p in references():
        text = p.read_bytes().decode("utf-8", "surrogateescape")
        out = rewrite(p, text, paths, reverse)
        if text != out:
            edits[p] = out
    if not reverse and (not ALIASES.exists() or ALIASES.read_text() != aliases):
        edits[ALIASES] = aliases
    return moves, edits


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--reverse", action="store_true")
    parser.add_argument("--check", action="store_true", help="fail if anything would change")
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args()
    os.chdir(ROOT)
    moves, edits = plan(mapping(TABLE.read_text()), args.reverse)
    print(f"{len(moves)} moves, {len(edits)} reference files")
    if args.check:
        return int(bool(moves or edits))
    if args.dry_run:
        for a, b in moves:
            print(a, b)
        return
    for a, b in moves:
        b.parent.mkdir(parents=True, exist_ok=True)
        a.rename(b)
    for p, text in edits.items():
        p.write_bytes(text.encode("utf-8", "surrogateescape"))


if __name__ == "__main__":
    raise SystemExit(main())
