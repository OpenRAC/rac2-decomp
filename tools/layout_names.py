"""Apply evidenced link aliases and unit-local type and member decisions."""
from collections import defaultdict
import re

import names
import units

# Match whole C tokens, including protected regions, before considering identifiers.
TOKEN = re.compile(r"""(?m:^[ \t]*\#(?!define\b)(?:[^\n\\]|\\.)*|^[ \t]*(?:INCLUDE_ASM|ASM_FUNC|LINKER_REMNANT)\(.*?$)
    |/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'
    |\bSDATA\s*\([^)]*\)|\b[A-Za-z_]\w*\b""", re.X | re.S)


def rows(table):
    for line in (names.ROOT / "config" / table).read_text().splitlines():
        if line and not line.startswith("#"):
            yield line.split("\t")


def decisions():
    local = defaultdict(list)
    links = {}
    for path, kind, old, new in rows("type_names.tsv"):
        if kind not in ("type", "member", "share", "scalar", "alias") or not all(
                names.IDENT.fullmatch(w) for w in (old, new)):
            raise ValueError(f"{path}: invalid type or member row for {old}")
        local[path].append((kind, old, new))
    for sym, new, evidence in rows("layout_names.tsv"):
        if not names.SYMBOL.fullmatch(sym) or not names.IDENT.fullmatch(new) or not evidence.strip():
            raise ValueError(f"{sym}: supply an identifier and evidence")
        if sym in links or new in links.values():
            raise ValueError(f"{sym}: duplicate symbol or name {new}")
        links[sym] = new
    return local, links


def transform(text, local, links):
    if not local and not any(w in text for w in links):
        return text
    used = set(re.findall(r"\b\w+\b", names.strip_c(text)))
    replace = {k: v for k, v in links.items() if k in used}
    scalars = set()
    for kind, old, new in local:
        if kind == "share" and f'structs/{new}.h' in text:
            continue
        if old not in used:
            if new in used:
                continue
            raise ValueError(f"{old}: identifier missing, check the original unit")
        if kind == "share":
            header = f"structs/{new}.h"
            definition = (names.ROOT / "include" / header).read_text().split("\n\n")[1]
            if text.count(definition) != 1:
                raise ValueError(f"{old}: layout differs from {header}, keep it local")
            text = text.replace(definition, f'#include "{header}"')
            continue
        if kind in ("scalar", "alias"):
            text, n = re.subn(rf"(?m)^typedef [\w ]+ {old};\n", "", text)
            if (not n and kind != "alias") or new not in "s8 s16 s32 s64 u8 u16 u32 u64 f32 f64".split():
                raise ValueError(f"{old}: check the scalar typedef and project type")
            if kind == "scalar":
                scalars.add(new)
        elif new in used or new in replace.values() or new in links.values():
            raise ValueError(f"{new}: choose an unused name in this unit")
        if old in replace:
            raise ValueError(f"{old}: duplicate rename")
        replace[old] = new
    result = TOKEN.sub(lambda m: replace.get(m[0], m[0]), text)
    # A removed alias can leave an otherwise empty local include guard.
    if scalars:
        result = re.sub(r"(?m)^#ifndef (RAC2_T_\w+)\n#define \1\n#endif\n", "", result)
    if scalars and "DATA_TYPES_H" not in result:
        common = '#include "common.h"'
        if common in result:
            # Some units originally declared the alias before including common.h.
            if any(re.search(rf"\b{w}\b", names.strip_c(result.split(common)[0])) for w in scalars):
                result = common + "\n" + result.replace(common, "", 1)
        else:
            # Standalone units use the project's scalar declarations locally.
            # Pulling in the inline functions in common.h changes compiler labels.
            declarations = (names.ROOT / "include/common.h").read_text()
            for w in sorted(scalars):
                result = re.sub(rf"(?m)^typedef [\w ]+ {w};\n", "", result)
                definition = re.search(rf"(?m)^typedef [\w ]+ {w};", declarations)[0]
                result = " ".join(definition.split()) + "\n" + result
    if links.keys() & replace.keys():
        result = names.ensure_names_include(result, set(links.values()))
    return result


def main():
    local, links = decisions()
    current = names.read_table()
    by_symbol = {r["symbol"]: r["name"] for r in current if r["tier"] != "candidate"}
    occupied = names.identifiers_in_use() | set(by_symbol.values())
    for symbol, new, evidence in rows("layout_names.tsv"):
        if by_symbol.get(symbol) == new:
            continue
        if new in occupied or symbol in by_symbol:
            raise ValueError(f"{symbol}: existing name or collision with {new}")
        current.append(dict(symbol=symbol, name=new, tier="descriptive",
                            source="config/layout_names.tsv", evidence=evidence, alts=""))
    edits = {}
    paths = dict(units.pairs("file_names.tsv"))
    for path in (names.ROOT / "src/data").rglob("*"):
        if path.suffix in (".c", ".h"):
            key = path.relative_to(names.ROOT).as_posix()
            paths[key] = key
    if local.keys() - paths.keys():
        raise ValueError("use original paths from file_names.tsv for local decisions")
    for old, path in paths.items():
        p = names.ROOT / path
        original = p.read_text()
        try:
            output = transform(original, local.get(old, []), {} if old.startswith("src/data/") else links)
        except ValueError as e:
            raise ValueError(f"{path}: {e}") from e
        if original != output:
            edits[p] = output
    names.write_table(current)
    names.header()
    for p, text in edits.items():
        p.write_text(text)
    print(f"{len(edits)} source files updated")
