#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""
The game's data in C, with none of its values in the repository (LEGAL.md).

  python3 tools/data_in_c.py check      # src/data/ holds names, types and extents, and no value

A file in src/data/ gives data its name, its type and its extent. Its values come from an
include file the build writes in build/ from your own dump, as in rac1-decomp's tools/data_in_c.py:

    f32 D_L02_001619B0[4] DATA_SECTION(D_L02_001619B0) = {
    #include "data_inc/D_L02_001619B0.inc"
    };

An open extent, `[]`, is for a table whose length differs from level to level: it takes the whole
elements up to the next object the program's code names.

Data that is zero in every program is written out, `= {0}`: a zero is no value of the game's.

There is one definition for every program and release, like a function's. Nothing here states an
address: tools/build.py reads where a program keeps D_L02_001619B0 from the code that uses it,
writes the include from the bytes there, and links the compiled definition in their place. A
definition is placed only if the object the compiler makes of it equals those bytes, so a wrong
type, extent or alignment leaves the program's data as it was and is reported.

Data that no code names is placed by its neighbour. The row `D_L02_001619B0_next`, `_next2`, ...
starts where the object D_L02_001619B0 ends; the row `D_L02_001619B0_prev`, `_prev2`, ... ends
where it starts. The neighbour can also be the constants of a function's file
(`func_00291DC0_rodata_next`) or the start of a section (`section_legal_data_next`). Each object of
a row is a number, or an open array that takes what is left. A program with nothing free there does
not have them. Zeros that only bring the next object to its alignment are no object: the linker
script says `. = ALIGN(n)` there (padding()).
"""
import bisect
import hashlib
import json
import math
import os
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import elf  # noqa: E402
import levels  # noqa: E402

SOURCES = ROOT / "src/data"
DEFINITION = re.compile(
    r"^(?P<type>[A-Za-z_]\w*(?: \w+)*(?: \*+)?) ?(?P<name>[A-Za-z_]\w*)(?P<extent>(?:\[\])?(?:\[\w+\])*) "
    r"DATA_SECTION\((?P<label>\w+)\) = (?P<value>0|\{0\}|\{\n#include \"data_inc/(?P<include>\w+)\.inc\"\n\});$",
    re.MULTILINE)
COMMENT = re.compile(r"/\*.*?\*/", re.DOTALL)
FLAGS = "-O2 -G0"


def definitions(text: str) -> list[re.Match]:
    return list(DEFINITION.finditer(COMMENT.sub("", text)))


def problems(text: str) -> list[str]:
    """What TEXT, a file of src/data/, holds besides definitions, includes and comments."""
    found, labels = [], set()
    for m in definitions(text):
        if m["include"] not in (None, m["label"]):
            found.append(f"{m['label']} includes the values of {m['include']}")
        if m["label"] in labels:
            found.append(f"{m['label']} is defined twice")
        labels.add(m["label"])
    rest = DEFINITION.sub("", COMMENT.sub("", text))
    for line in rest.splitlines():
        if line.strip() and not re.fullmatch(r'#include "(?!data_inc/)[\w./]+\.h"', line):
            found.append(f"not a definition without values: {line.strip()[:60]}")
    return found


MACRO = '#define DATA_SECTION(label) __attribute__((section(".data." #label)))'


def header_problems(text: str) -> list[str]:
    """What TEXT, a header of src/data/, holds besides types and the DATA_SECTION macro."""
    return [f"a header defines only types: {line.strip()[:60]}" for line in COMMENT.sub("", text).splitlines()
            if line.strip() != MACRO and not re.fullmatch(r'\s*#include "[\w./]+\.h"\s*', line)
            and re.search(r'["=\']|#\s*define\s+\S+\s+\S', line)]


# --- values -----------------------------------------------------------------------------

def float_literal(raw: bytes) -> str:
    """A literal the compiler reads back as RAW, or ValueError: not every word is a float."""
    code = "<f" if len(raw) == 4 else "<d"
    value = struct.unpack(code, raw)[0]
    if value == 0:
        return "-0.0f" if any(raw) else "0"     # one of the two zeros has a sign bit
    if not math.isfinite(value) or abs(value) < 1.2e-38:
        raise ValueError("not a float the compiler can read")
    return f"{value:.9e}f" if len(raw) == 4 else f"{value:.17e}"


def render(layout: list[list], raw: bytes, target) -> str:
    """RAW as a flat initialiser, one value per field of LAYOUT ([offset, kind, size]).
    TARGET(word) names the place of the program a word points at, or gives None."""
    out = []
    if not layout:
        raise ValueError("has no room for one element")
    for offset, kind, size in layout:
        field = raw[offset:offset + size]
        if len(field) != size:
            raise ValueError("runs past the program's data")
        if kind == "float":
            out.append(float_literal(field))
            continue
        value = int.from_bytes(field, "little")
        name = target(value) if size == 4 and value else None
        out.append(f"(int){name}" if name else f"{value:#x}" + ("LL" if size == 8 else ""))
    return "".join(", ".join(out[i:i + 8]) + ",\n" for i in range(0, len(out), 8))


def fields(lines: list[str], total: int) -> list[list]:
    """The fields [offset, kind, size] of an object of TOTAL bytes whose k-th field was given
    the value k, from the assembly the compiler wrote for it. This compiler writes the elements
    an array has no room for after it: they are not the object's."""
    found, at = [], 0
    for line in lines:
        if at >= total:
            break
        m = re.match(r"\s*\.(word|half|byte|dword|space)\s+(\S+)(.*)$", line)
        if not m:
            raise ValueError(f"unknown directive {line.strip()!r}")
        if m[1] == "space":
            at += int(m[2], 0)
            continue
        size = {"word": 4, "half": 2, "byte": 1, "dword": 8}[m[1]]
        count, value = len(found) + 1, int(m[2], 0)
        kind = "float" if re.search(r"\((float|double)\)", m[3]) else "int"
        raw = (value & ((1 << 8 * size) - 1)).to_bytes(size, "little")
        same = (struct.unpack("<f" if size == 4 else "<d", raw)[0] == count if kind == "float"
                else int.from_bytes(raw, "little") == count & ((1 << 8 * size) - 1))
        if not same:
            raise ValueError("its fields do not take one value each, in order")
        found.append([at, kind, size])
        at += size
    if at != total and not (found and at < total):
        raise ValueError("its last field ends outside it")
    return found


# --- compiling --------------------------------------------------------------------------

def compile_unit(source: Path, include: Path, compiler: Path, out: Path | None = None) -> str:
    """Compile SOURCE with the values of INCLUDE/data_inc/; returns the assembly."""
    script = (f"set -e; t=$(mktemp -d); trap 'rm -rf $t' EXIT; cd $t; cp '{source}' x.c; "
              f"'{compiler}/cpp' -I'{include}' -I'{compiler}/include' -I'{ROOT}/include' -I'{SOURCES}' x.c > x.i; "
              f"'{compiler}/cc1' -quiet {FLAGS} x.i -o x.s 2> x.log || {{ cat x.log >&2; exit 1; }}; "
              + (f"'{compiler}/as' -o x.o x.s; cp x.o '{out}'; " if out else "") + "cat x.s")
    done = subprocess.run(["bash", "-c", script], capture_output=True, text=True)
    if done.returncode:
        sys.exit(f"{source.relative_to(ROOT)} does not compile:\n{done.stderr[-2000:]}")
    return done.stdout


def objects_in(assembly: str) -> dict[str, tuple[int, list[str]]]:
    """label -> (size, its data directives) of every object ASSEMBLY defines."""
    sizes = {m[1]: int(m[2]) for m in re.finditer(r"^\s*\.size\s+(\w+),(\d+)$", assembly, re.MULTILINE)}
    return {m[1]: (sizes[m[1]], m[2].splitlines()) for m in re.finditer(
        r"^(\w+):\n((?:\s*\.(?:word|half|byte|dword|space)\s.*\n)*)", assembly, re.MULTILINE) if m[1] in sizes}


def digest(*parts) -> str:
    h = hashlib.sha256()
    for part in parts:
        h.update(part if isinstance(part, bytes) else str(part).encode())
        h.update(b"\0")
    return h.hexdigest()


class Unit:
    """A file of src/data/, and the layout of what it defines."""

    def __init__(self, source: Path, compiler: Path, cache: Path):
        self.source, self.compiler = source, compiler
        self.name = source.relative_to(SOURCES).with_suffix("").as_posix()
        text = source.read_text()
        wrong = problems(text)
        if wrong:
            sys.exit(f"{source.relative_to(ROOT)}: {wrong[0]}")
        self.labels = {m["label"]: bool(m["include"]) for m in definitions(text)}   # label -> has values
        self.open = {m["label"] for m in definitions(text) if m["extent"].startswith("[]")}
        headers = sorted([*(ROOT / "include").rglob("*.h"), *SOURCES.rglob("*.h")])
        self.key = digest(Path(__file__).read_bytes(), text, *(h.read_bytes() for h in headers),
                          *((compiler / tool).read_bytes() for tool in ("cpp", "cc1", "as")))
        record = cache / f"{self.name}.json"
        if record.is_file():
            known = json.loads(record.read_text())
            if known["key"] == self.key:
                self.sizes, self.layouts = known["sizes"], known["layouts"]
                return
        with tempfile.TemporaryDirectory() as directory:      # programs are built side by side
            self.probe(Path(directory))
        record.parent.mkdir(parents=True, exist_ok=True)
        fresh = record.with_suffix(f".{os.getpid()}.tmp")
        fresh.write_text(json.dumps({"key": self.key, "sizes": self.sizes, "layouts": self.layouts}))
        os.replace(fresh, record)

    def write(self, include: Path, values: dict[str, str], symbols: str = "") -> None:
        directory = include / "data_inc"
        directory.mkdir(parents=True, exist_ok=True)
        (directory / "symbols.h").write_text(symbols)
        for label, valued in self.labels.items():
            if valued:
                (directory / f"{label}.inc").write_text(values.get(label, "0\n"))

    def probe(self, include: Path) -> None:
        """Ask the compiler: give every field its number, and read where each one went."""
        self.write(include, {})
        self.sizes = {k: n for k, (n, _) in objects_in(compile_unit(self.source, include, self.compiler)).items()}
        missing = self.labels.keys() - self.sizes.keys()
        if missing:
            sys.exit(f"{self.source.relative_to(ROOT)}: the compiler defines no {sorted(missing)[0]}")
        self.write(include, {k: ", ".join(map(str, range(1, n + 1))) + "\n" for k, n in self.sizes.items()})
        self.layouts = {}
        for label, (_, lines) in objects_in(compile_unit(self.source, include, self.compiler)).items():
            if self.labels[label]:
                try:
                    self.layouts[label] = fields(lines, self.sizes[label])
                except ValueError as error:
                    sys.exit(f"{self.source.relative_to(ROOT)}: {label}: {error}")


def units(compiler: Path, cache: Path) -> list[Unit]:
    return [Unit(s, compiler, cache) for s in sorted(SOURCES.rglob("*.c"))]


# --- a program's data -------------------------------------------------------------------

BESIDE = re.compile(r"(\w+?)_(next|prev)(\d*)")


def padding(start: int, end: int, raw: bytes) -> int | None:
    """The alignment (2, 4, 8 or 16) that alone gives the zeros from START to END, or None."""
    if any(raw):
        return None
    return next((k for k in (2, 4, 8, 16) if start % k and start + -start % k == end), None)


def free(data: list[tuple[int, int]], taken: list[tuple[int, int]]) -> list[tuple[int, int]]:
    """What is left of the sections DATA without the stretches TAKEN."""
    left, held = [], sorted(taken)
    for lo, hi in data:
        at = lo
        for a, b in held[bisect.bisect_left(held, (lo, lo)):]:
            if a >= hi:
                break
            if a > at:
                left.append((at, a))
            at = max(at, b)
        if at < hi:
            left.append((at, hi))
    return left


def beside(sources: list, extents: dict[str, tuple[int, int]], starts: list[int], data: list, taken: list,
           retail) -> dict[str, tuple[int, int]]:
    """Where the program has the data of SOURCES that no code names: {label: (start, end)}. EXTENTS are
    the objects with a name, STARTS the places the code names; padding and those places are left out."""
    named, found = set(starts), {}
    pieces = []
    for lo, hi in free(data, taken + list(extents.values())):
        edges = [lo, *starts[bisect.bisect_right(starts, lo):bisect.bisect_left(starts, hi)], hi]
        pieces += [(a, b) for a, b in zip(edges, edges[1:])
                   if a not in named and padding(a, b, retail(a, b - a)) is None]
    by_start, by_end = {a: (a, b) for a, b in pieces}, {b: (a, b) for a, b in pieces}
    rows = {}                      # (object, side) -> [(place in the row, label, size, is it open)]
    for unit in sources:
        for label in unit.labels:
            m = BESIDE.fullmatch(label)
            if m and m[1] in extents:
                rows.setdefault((m[1], m[2]), []).append((int(m[3] or 1), label, unit.sizes[label], label in unit.open))
    used = set()
    for (name, side), row in sorted(rows.items(), key=lambda item: item[0][1]):      # `next` first
        piece = by_start.get(extents[name][1]) if side == "next" else by_end.get(extents[name][0])
        if not piece or piece in used:
            continue
        used.add(piece)
        at, end = piece
        for _, label, size, is_open in sorted(row):
            unit = 8 if is_open else size           # the compiler puts every array at a multiple of 8
            at += -at % unit
            size *= (end - at) // size if is_open else 1
            if size <= 0 or at + size > end:
                break
            found[label] = (at, at + size)
            at += size
    return found


def spans(image: dict) -> list[tuple[int, int]]:
    """The program's initialized data sections, as (start, end)."""
    return [(s["address"], s["address"] + s["size"]) for s in image["sections"]
            if s["type"] == elf.SHT_PROGBITS and s["size"] and s["address"]
            and s["name"] not in (".text", "core.text")]


def place(placement, image: dict, compiler: Path, cache: Path, program_cache: Path) -> tuple[dict, list, dict]:
    """The definitions this program takes: ({label: (address, size, object, section)}, [(label, why not)],
    {name: address} of the places they point at that have no name in C)."""
    sources = units(compiler, cache)
    if not sources:
        return {}, [], {}
    data = spans(image)
    whole = [(s["address"], s["address"] + s["memsz"]) for s in image["segments"] if s["type"] == elf.PT_LOAD]
    taken = sorted((a, a + n) for a, n in placement.tables.values())
    # The global pointer's value is no object: it can lie inside one.
    defined = {label for unit in sources for label in unit.labels}
    named = sorted({a for symbol, a in placement.values.items() if a != levels.GP or symbol in defined})
    starts = sorted({*named, *(edge for span in taken + data for edge in span)})
    names = {a: symbol for symbol, a in placement.values.items() if not symbol.startswith("ref_")}
    names.update({a: symbol for symbol, (a, _, _, _) in placement.placed.items()})
    placed, differ, unnamed = {}, [], {}
    where, extents, held = {}, {}, set()
    for unit in sources:
        for label in unit.labels:
            address = placement.values.get(label)
            if address is None or address in held or not any(lo <= address < hi for lo, hi in data):
                continue             # (two names of one place: the first definition stands)
            held.add(address)
            size = unit.sizes[label]
            if label in unit.open and unit.labels[label]:
                size *= (starts[bisect.bisect_right(starts, address)] - address) // size
            where[label], extents[label] = address, (address, address + size)
    # The constants the compiler wrote for a function's file can have a neighbour too.
    # So can the start of a section (`section_legal_data_next`).
    pools = {path: (a, a + n) for (path, _), (a, n) in placement.tables.items()}
    neighbours = extents | {f"{name}_rodata": pools[path] for name, (_, _, path, _) in placement.placed.items()
                            if path in pools}
    for section in image["sections"]:
        if (section["address"], section["address"] + section["size"]) in data:
            label = "section_" + re.sub(r"\W+", "_", section["name"]).strip("_")
            label += "_2" * (label in neighbours)      # (the boot has two sections mc1.data)
            neighbours[label] = (section["address"], section["address"])
    ends = {}
    for label, (address, end) in beside(sources, neighbours, [a for a in named if any(lo <= a < hi for lo, hi in data)],
                                        data, taken, placement.retail).items():
        where[label], ends[label] = address, end
    for unit in sources:
        here = {k: where[k] for k in unit.labels if k in where}
        if not here:
            continue
        values, targets, layouts = {}, {}, {}
        for label, address in here.items():
            if unit.labels[label]:
                size, layout = unit.sizes[label], unit.layouts[label]
                stop = ends.get(label) or starts[bisect.bisect_right(starts, address)]
                count = (stop - address) // size if label in unit.open else 1
                layouts[label] = size * count, [[size * i + at, *rest] for i in range(count) for at, *rest in layout]

        def target(word: int) -> str | None:
            if not any(lo <= word < hi for lo, hi in whole):
                return None
            targets[word] = f"p_{word:08X}"
            return targets[word]
        wrong = {}
        for label, address in here.items():
            if unit.labels[label]:
                try:
                    values[label] = render(layouts[label][1], placement.retail(address, layouts[label][0]), target)
                except ValueError as error:
                    wrong[label] = str(error)
        symbols = "".join(f'extern char {p}[] __asm__("{names.get(a, p)}");\n' for a, p in sorted(targets.items()))
        directory = program_cache / unit.name
        out, stamp = directory / "unit.o", directory / "unit.key"
        key = digest(unit.key, symbols, json.dumps(values, sort_keys=True))
        if not (out.is_file() and stamp.is_file() and stamp.read_text() == key):
            unit.write(directory, values, symbols)
            compile_unit(unit.source, directory, compiler, out)
            stamp.write_text(key)
        obj = elf.read_object(out)
        index = {s["name"]: i for i, s in enumerate(obj["sections"])}
        address_of = {names.get(a, p): a for a, p in targets.items()}
        unnamed.update({p: a for a, p in targets.items() if a not in names})
        for label, address in here.items():
            why = wrong.get(label) or fits(obj, index[f".data.{label}"], address, placement, address_of, data, taken)
            if why:
                differ.append((label, why))
                continue
            size = obj["sections"][index[f".data.{label}"]]["size"]
            placed[label] = (address, size, out, f".data.{label}")
            taken.append((address, address + size))
    return placed, differ, unnamed


def fits(obj: dict, index: int, address: int, placement, address_of: dict, data: list, taken: list) -> str | None:
    """Why section INDEX of OBJ cannot stand for the program's bytes at ADDRESS, or None."""
    section = obj["sections"][index]
    size, bytes_ = section["size"], bytearray(section["data"])
    if address % section.get("align", 1):
        return "starts where the compiler puts no object of its type"
    if not any(lo <= address and address + size <= hi for lo, hi in data):
        return "runs past its section"
    if any(address < hi and lo < address + size for lo, hi in taken):
        return "overlaps other data that is C"
    for at, kind, symbol in obj["relocations"].get(index, []):
        symbol = obj["symbols"][symbol]
        # An object of the same file is named by its section: `.data.` and its label.
        name = symbol["name"] or obj["sections"][symbol["section"]]["name"].removeprefix(".data.")
        if kind != elf.R_MIPS_32 or name not in address_of:
            return f"unexpected relocation to {name}"
        struct.pack_into("<I", bytes_, at, (address_of[name] + struct.unpack_from("<I", bytes_, at)[0]) & 0xFFFFFFFF)
    return None if bytes(bytes_) == placement.retail(address, size) else "its bytes differ"


RECORD = re.compile(r"/\*\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})(?:\s+[0-9A-Fa-f]+)?\s*\*/")
LABEL = re.compile(r"^\s*([A-Za-z_.$][\w.$]*):\s*$")


def first_address(text: str) -> int | None:
    m = RECORD.search(text)
    return int(m[1], 16) if m else None


def around(text: str, end: int, blocks: list[tuple[int, int]], retail, prefix: str
           ) -> tuple[list[tuple[int, int, str]], str, dict[str, int]]:
    """TEXT, a data file's assembly up to END, without BLOCKS ((start, end), sorted, apart, inside it).

    Returns what is left as ([(start, end, section name)], assembly) with a section of its own for
    each stretch, and the labels the blocks held. A one-word record keeps its text, and with it
    the symbol it names; any other is written from the program's own bytes, so that no `.align`
    or string padding has to be interpreted."""
    records, labels = [], []
    for line in text.splitlines():
        m = RECORD.search(line)
        if m:
            records.append((int(m[1], 16), labels, line))
            labels = []
        elif LABEL.match(line):
            labels.append(LABEL.match(line)[1])
    pieces, out, inside, k = [], [], {}, 0
    current = None

    def stretch(address: int) -> None:
        nonlocal current
        current = [address, address, f".{prefix}_{len(pieces)}"]
        pieces.append(current)
        out.append(f'.section {current[2]}, "aw", @progbits')
    for i, (address, held, line) in enumerate(records):
        stop = records[i + 1][0] if i + 1 < len(records) else end
        while k < len(blocks) and blocks[k][1] <= address:
            k += 1
            current = None
        covered = k < len(blocks) and blocks[k][0] <= address
        if covered:
            inside.update({name: address for name in held})
        elif held:
            if current is None:
                stretch(address)
            for name in held:
                out.append(f".globl {name}\n{name}:")
        whole = k >= len(blocks) or stop <= blocks[k][0]
        if not covered and whole and stop - address == 4 and address % 4 == 0 and re.search(r"\*/\s*\.word\s", line):
            if current is None or current[0] % 4:
                stretch(address)
            out.append(line[line.index("*/") + 2:].strip())
            current[1] = stop
            continue
        at = address
        while at < stop:
            while k < len(blocks) and blocks[k][1] <= at:
                k += 1
                current = None
            if k < len(blocks) and blocks[k][0] <= at:
                at, current = min(stop, blocks[k][1]), None
                continue
            upto = min(stop, blocks[k][0]) if k < len(blocks) else stop
            if current is None:
                stretch(at)
            out.append(".byte " + ", ".join(f"{b:#x}" for b in retail(at, upto - at)))
            at = current[1] = upto
    return [tuple(p) for p in pieces], "\n".join(out) + "\n", inside


def main() -> None:
    if sys.argv[1:] != ["check"]:
        sys.exit(__doc__)
    bad = [f"{s.relative_to(ROOT)}: {p}" for s in sorted(SOURCES.rglob("*.c")) for p in problems(s.read_text())]
    bad += [f"{s.relative_to(ROOT)}: {p}" for s in sorted(SOURCES.rglob("*.h")) for p in header_problems(s.read_text())]
    print("\n".join(bad) or f"src/data: {sum(len(definitions(s.read_text())) for s in SOURCES.rglob('*.c'))} definitions, no value")
    sys.exit(bool(bad))


if __name__ == "__main__":
    main()
