"""Keep report identities and compile order stable across source moves."""
from functools import lru_cache
from pathlib import Path


@lru_cache(None)
def pairs(table):
    path = Path(__file__).resolve().parents[1] / "config" / table
    if not path.exists():
        return {}
    return dict(row.split("\t") for row in path.read_text().splitlines() if row and not row.startswith("#"))


def report_unit(path):
    name = path.removeprefix("src/").removesuffix(".c")
    return pairs("unit_aliases.tsv").get(name, name)


@lru_cache(None)
def origins():
    return {v: k for k, v in pairs("file_names.tsv").items()}
