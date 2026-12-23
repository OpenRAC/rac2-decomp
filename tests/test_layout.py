"""Layout table invariants."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import move_src
import units


class Layout(unittest.TestCase):
    def test_collision_and_scope(self):
        for bad in ["src/game/B.c\tsrc/game/render/a.c", "src/game/B.c\tsrc/core/libc/b.c",
                    "src/game/B.c\tsrc/game/../a.c"]:
            with self.assertRaises(ValueError):
                move_src.mapping("src/game/A.c\tsrc/game/render/a.c\n" + bad)

    def test_defaults(self):
        paths = {"src/game/A-g8.c": "src/game/render/a.c"}
        p = Path("config/cflags.txt")
        after = move_src.rewrite(p, "", paths, False)
        self.assertIn("-G8", after)
        self.assertEqual("", move_src.rewrite(p, after, {}, True))

    def test_unit(self):
        self.assertEqual("game/example", units.report_unit("src/game/example.c"))

    def test_protected_tokens(self):
        import layout_names
        symbol = "ref_L00_002E56B0_07"
        text = f'#include "names.h"\nextern int {symbol} SDATA({symbol}); /* {symbol} */\n'
        self.assertEqual(text.replace(symbol, "g_word", 1),
                         layout_names.transform(text, [], {symbol: "g_word"}))

    def test_collision(self):
        import layout_names
        with self.assertRaises(ValueError):
            layout_names.transform("struct A {}; struct B {};", [("type", "A", "B")], {})

    def test_comment_link(self):
        paths = {"src/game/old.c": "src/game/math/new.c"}
        literal = 'char *str = "/* src/game/old.c */";'
        text = literal + " // src/game/old.c"
        self.assertEqual(literal + " // src/game/math/new.c",
                         move_src.rewrite(Path("example.c"), text, paths, False))

    def test_quotes_in_archived_notes(self):
        paths = {"src/game/old.c": "src/game/math/new.c"}
        text = "record's notes\n/* src/game/old.c isn't current */"
        self.assertEqual(text.replace("src/game/old.c", "src/game/math/new.c"),
                         move_src.rewrite(Path("example.c"), text, paths, False))

    def test_relative_link(self):
        paths = {"src/game/old.c": "src/game/math/new.c"}
        text = "../../src/game/old.c https://example.org/src/game/old.c"
        self.assertEqual("../../src/game/math/new.c https://example.org/src/game/old.c",
                         move_src.rewrite(Path("notes.md"), text, paths, False))

    def test_release_symbols(self):
        import names
        import re
        import srcnames
        for version in ("PAL", "US2", "JP", "KR"):
            for prefix in ("ref", "func", "D"):
                symbol = f"{prefix}_{version}_00280280"
                self.assertTrue(names.SYMBOL.fullmatch(symbol))
                self.assertTrue(re.fullmatch(srcnames.SYMBOL, symbol))
                self.assertEqual(version.lower(), names.part_of(symbol))

    def test_carry_uses_synthetic_paths(self):
        text = "src/us2/game/fixture.c"
        paths = {text: "src/us2/game/render/fixture.c"}
        self.assertEqual(text, move_src.rewrite(Path("tests/test_carry.py"), text, paths, False))

    def test_scalar(self):
        import layout_names
        row = [("scalar", "HashWord", "u32")]
        for header in ('#include "common.h"\n', ""):
            before = header + "typedef unsigned int HashWord;\nHashWord word;\n"
            after = layout_names.transform(before, row, {})
            self.assertIn("u32 word;", after)
            self.assertEqual(after, layout_names.transform(after, row, {}))

    def test_member(self):
        import layout_names
        text = "struct A { int f4; };\nint read(struct A *a) { return a->f4; }\n"
        self.assertEqual(text.replace("f4", "width"), layout_names.transform(
            text, [("member", "f4", "width")], {}))
