"""tools/data_in_c.py on invented data: none of it is the game's."""
import struct
import sys
import unittest
from pathlib import Path
from types import SimpleNamespace

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import data_in_c  # noqa: E402

VALUED = 'f32 D_L02_00300010[2] DATA_SECTION(D_L02_00300010) = {\n#include "data_inc/D_L02_00300010.inc"\n};\n'


class Sources(unittest.TestCase):
    def test_accepts_types_names_extents_and_zeros(self):
        text = '/* Two\n   objects. */\n#include "data.h"\n\n' + VALUED + "Moby *g_target DATA_SECTION(D_00140000) = 0;\n" \
               + "s32 D_00140010[4] DATA_SECTION(D_00140010) = {0};\n"
        self.assertEqual(data_in_c.problems(text), [])
        self.assertEqual([m["label"] for m in data_in_c.definitions(text)],
                         ["D_L02_00300010", "D_00140000", "D_00140010"])

    def test_refuses_any_value(self):
        for text in ("s32 D_00140010 DATA_SECTION(D_00140010) = 7;\n",
                     "s32 D_00140010[2] DATA_SECTION(D_00140010) = {0, 7};\n",
                     "s32 D_00140010[2] DATA_SECTION(D_00140010) = {0x7};\n",
                     'char D_00140010[] DATA_SECTION(D_00140010) = "text";\n',
                     "#define SPEED 7\n", "static const int speed = 7;\n",
                     '#include "data_inc/D_00140010.inc"\n'):
            with self.subTest(text=text):
                self.assertTrue(data_in_c.problems(text))

    def test_an_open_extent_is_accepted(self):
        text = VALUED.replace("[2]", "[][3]")
        self.assertEqual(data_in_c.problems(text), [])
        self.assertTrue(data_in_c.definitions(text)[0]["extent"].startswith("[]"))

    def test_headers_hold_only_types(self):
        fine = '#ifndef T_H\n#define T_H\n#include "common.h"\ntypedef struct {\n    f32 x[4];\n} Row;\n' \
               '#define DATA_SECTION(label) __attribute__((section(".data." #label)))\n#endif\n'
        self.assertEqual(data_in_c.header_problems(fine), [])
        for bad in ("#define SPEED 7\n", "static int speed = 7;\n", '#define NAME "text"\n'):
            with self.subTest(bad=bad):
                self.assertTrue(data_in_c.header_problems(fine + bad))

    def test_refuses_another_labels_values_and_doubles(self):
        self.assertTrue(data_in_c.problems(VALUED.replace("inc/D_L02_00300010", "inc/D_L02_00300020")))
        self.assertTrue(data_in_c.problems(VALUED + VALUED))


class Beside(unittest.TestCase):
    """Data that no code names is placed by the object it stands next to."""

    def place(self, rows, extents, starts, data, taken=(), raw=b"\1" * 64, open_rows=()):
        unit = SimpleNamespace(labels=dict.fromkeys(rows, True), sizes=rows, open=set(open_rows))
        return data_in_c.beside([unit], extents, starts, data, list(taken), lambda a, n: raw[a - 0x100:a - 0x100 + n])

    def test_padding_is_zeros_up_to_an_alignment(self):
        self.assertEqual(data_in_c.padding(0x101, 0x102, b"\0"), 2)
        self.assertEqual(data_in_c.padding(0x101, 0x104, b"\0" * 3), 4)
        self.assertEqual(data_in_c.padding(0x104, 0x108, b"\0" * 4), 8)
        self.assertEqual(data_in_c.padding(0x104, 0x110, b"\0" * 12), 16)
        self.assertIsNone(data_in_c.padding(0x104, 0x108, b"\0\0\0\1"))
        self.assertIsNone(data_in_c.padding(0x100, 0x108, b"\0" * 8))      # already aligned: an object
        self.assertIsNone(data_in_c.padding(0x104, 0x10C, b"\0" * 8))

    def test_free_is_what_no_stretch_covers(self):
        self.assertEqual(data_in_c.free([(0, 16), (32, 48)], [(4, 8), (6, 10), (32, 48)]), [(0, 4), (10, 16)])

    def test_rows_after_and_before_an_object(self):
        rows = {"D_a_next": 2, "D_a_next2": 4, "D_b_prev": 4}
        found = self.place(rows, {"D_a": (0x100, 0x104), "D_b": (0x118, 0x11C)}, [0x100, 0x110, 0x118], [(0x100, 0x11C)])
        self.assertEqual(found, {"D_a_next": (0x104, 0x106), "D_a_next2": (0x108, 0x10C)})     # 0x110 is a named place
        found = self.place(rows, {"D_b": (0x118, 0x11C)}, [0x118], [(0x110, 0x11C)])
        self.assertEqual(found, {"D_b_prev": (0x110, 0x114)})

    def test_an_open_row_takes_the_rest(self):
        found = self.place({"D_a_next": 4}, {"D_a": (0x100, 0x104)}, [0x100], [(0x100, 0x11C)], open_rows=["D_a_next"])
        self.assertEqual(found, {"D_a_next": (0x108, 0x11C)})

    def test_nothing_is_placed_in_padding_or_over_other_data(self):
        extents = {"D_a": (0x100, 0x104)}
        self.assertEqual(self.place({"D_a_next": 4}, extents, [0x100, 0x108], [(0x100, 0x110)], raw=bytes(64)), {})
        self.assertEqual(self.place({"D_a_next": 4}, extents, [0x100], [(0x100, 0x110)], [(0x104, 0x110)]), {})


class Values(unittest.TestCase):
    def test_layout_is_read_from_the_compilers_numbers(self):
        one, three = struct.unpack("<2I", struct.pack("<2f", 1, 3))
        lines = ["\t.half\t1", "\t.byte\t2", "\t.space\t1", f"\t.word\t0x{three:x}\t\t# 3 (float)", "\t.word\t4", "\t.dword\t0x5"]
        self.assertEqual(data_in_c.fields(lines, 20), [[0, "int", 2], [2, "int", 1], [4, "float", 4], [8, "int", 4], [12, "int", 8]])
        with self.assertRaises(ValueError):
            data_in_c.fields(["\t.word\t2"], 4)       # a union or a bit field moves the numbers
        with self.assertRaises(ValueError):
            data_in_c.fields([f"\t.word\t0x{one:x}"], 4)  # not marked as a float: 1's bits are no 1

    def test_elements_past_the_end_are_not_the_objects(self):
        self.assertEqual(data_in_c.fields(["\t.half\t1", "\t.half\t2", "\t.half\t3"], 4), [[0, "int", 2], [2, "int", 2]])
        with self.assertRaises(ValueError):
            data_in_c.fields(["\t.half\t1", "\t.word\t2"], 4)

    def test_renders_each_field_in_its_form(self):
        layout = [[0, "float", 4], [4, "int", 4], [8, "int", 2], [10, "int", 1], [12, "int", 4]]
        raw = struct.pack("<fIhBxI", 1.5, 0x300020, -2, 3, 9)
        text = data_in_c.render(layout, raw, lambda w: "p_00300020" if w == 0x300020 else None)
        self.assertEqual(text, "1.500000000e+00f, (int)p_00300020, 0xfffe, 0x3, 0x9,\n")

    def test_a_word_that_is_no_float_is_refused(self):
        for word in (0x7F800000, 0x7FC00000, 0x00000001, 0x80000001):
            with self.subTest(word=hex(word)), self.assertRaises(ValueError):
                data_in_c.float_literal(struct.pack("<I", word))
        self.assertEqual(data_in_c.float_literal(bytes(4)), "0")

    def test_every_literal_reads_back(self):
        for word in (0x3DCCCCCD, 0x40490FDB, 0xC47A0000, 0x7F7FFFFF, 0x00800000 + 0x800000, 0x80000000):
            raw = struct.pack("<I", word)
            self.assertEqual(struct.pack("<f", float(data_in_c.float_literal(raw)[:-1])), raw)


class Fits(unittest.TestCase):
    """What data_in_c.fits lets stand for a program's bytes."""
    BYTES = struct.pack("<3I", 7, 0x2000, 9)

    def why(self, *, data=struct.pack("<3I", 7, 0, 9), align=4, address=0x1000, taken=(), symbol="target"):
        obj = {"sections": {1: {"name": ".data.D_00001000", "size": len(data), "data": data, "align": align}},
               "symbols": [{"name": symbol, "section": 0}], "relocations": {1: [(4, data_in_c.elf.R_MIPS_32, 0)]}}
        placement = SimpleNamespace(retail=lambda a, n: (self.BYTES + bytes(16))[a - 0x1000:a - 0x1000 + n])
        return data_in_c.fits(obj, 1, address, placement, {"target": 0x2000}, [(0x1000, 0x1010)], list(taken))

    def test_equal_bytes_and_pointers_fit(self):
        self.assertIsNone(self.why())

    def test_refuses_what_is_not_the_programs(self):
        for reason, change in {"bytes differ": {"data": struct.pack("<3I", 8, 0, 9)},
                               "no object of its type": {"align": 8, "address": 0x1004},
                               "past its section": {"data": bytes(20)},
                               "overlaps": {"taken": [(0x1008, 0x1010)]},
                               "unexpected relocation": {"symbol": "other"}}.items():
            with self.subTest(reason=reason):
                self.assertIn(reason, self.why(**change))


class Surroundings(unittest.TestCase):
    BASE = 0x300000
    IMAGE = bytes(range(1, 41))
    TEXT = """.section .data, "wa"

.globl d_00300000
d_00300000:
    /* 1000 00300000 04030201 */ .word 0x04030201
    /* 1004 00300004 08070605 */ .word d_00300010
.globl d_00300008
d_00300008:
    /* 1008 00300008 */ .asciz "abc"
    /* 61626300 */
    .align 3
.globl d_00300010
d_00300010:
    /* 1010 00300010 14131211 */ .word 0x14131211
    /* 1014 00300014 1615 */ .short 0x1615
    /* 1016 00300016 17 */ .byte 0x17
    /* 1017 00300017 18 */ .byte 0x18
    /* 1018 00300018 1C1B1A19 */ .word 0x1C1B1A19
    /* 101C 0030001C 201F1E1D */ .word 0x201F1E1D
"""

    def retail(self, address, size):
        return self.IMAGE[address - self.BASE:address - self.BASE + size]

    def left(self, *blocks):
        rest, text, inside = data_in_c.around(self.TEXT, self.BASE + 0x20, list(blocks), self.retail, "rest")
        return [(a - self.BASE, b - self.BASE) for a, b, _ in rest], text, inside

    def test_leaves_every_other_byte_and_its_symbols(self):
        rest, text, inside = self.left((0x300008, 0x300014))
        self.assertEqual(rest, [(0, 8), (0x14, 0x20)])
        self.assertIn(".word d_00300010", text)
        self.assertEqual(inside, {"d_00300008": 0x300008, "d_00300010": 0x300010})
        self.assertNotIn("asciz", text)

    def test_cuts_a_record_in_two(self):
        rest, text, _ = self.left((0x300002, 0x300004), (0x300019, 0x30001A))
        self.assertEqual(rest, [(0, 2), (4, 0x19), (0x1A, 0x1C), (0x1C, 0x20)])
        self.assertIn(".byte 0x1, 0x2\n", text)
        self.assertIn(".byte 0x1b, 0x1c\n", text)

    def test_a_string_keeps_its_padding(self):
        rest, text, _ = self.left((0x300010, 0x300020))
        self.assertEqual(rest, [(0, 0x10)])
        self.assertIn(".byte " + ", ".join(hex(b) for b in self.IMAGE[8:16]), text)

    def test_adjacent_blocks_leave_nothing_between_them(self):
        rest, _, _ = self.left((0x300000, 0x300008), (0x300008, 0x300020))
        self.assertEqual(rest, [])


if __name__ == "__main__":
    unittest.main()
