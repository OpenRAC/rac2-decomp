"""Every relative link in the repository's Markdown points to a file that exists, and docs/README.md
lists every page of docs/."""
import re
import subprocess
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LINK = re.compile(r"\[[^\]]*\]\(([^)\s]+)\)")


def markdown_files() -> list[str]:
    listed = subprocess.run(["git", "ls-files", "--cached", "--others", "--exclude-standard", "*.md"],
                            cwd=ROOT, capture_output=True, text=True, check=True).stdout.splitlines()
    return [path for path in listed if (ROOT / path).is_file()]


def links(path: str) -> list[str]:
    """The page's relative link targets, without their anchors. Links inside code are examples."""
    text = re.sub(r"```.*?```", "", (ROOT / path).read_text(encoding="utf-8"), flags=re.S)
    text = re.sub(r"`[^`\n]*`", "", text)
    return [target.split("#")[0] for target in LINK.findall(text) if not re.match(r"[a-z]+:|#", target)]


class Docs(unittest.TestCase):
    def test_relative_links_exist(self):
        broken = [f"{path}: {target}" for path in markdown_files() for target in links(path)
                  if not (ROOT / path).parent.joinpath(target).exists()]
        self.assertEqual(broken, [])

    def test_index_lists_every_page(self):
        listed = {(ROOT / "docs" / target).resolve() for target in links("docs/README.md")}
        missing = [path for path in markdown_files() if path.startswith("docs/") and path != "docs/README.md"
                   and (ROOT / path).resolve() not in listed]
        self.assertEqual(missing, [])


if __name__ == "__main__":
    unittest.main()
