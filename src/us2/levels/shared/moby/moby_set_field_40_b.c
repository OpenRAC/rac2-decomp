#include "common.h"
#include "structs/ui_us2.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/vector.h"


/* Measured partial layouts; original type and game roles are unknown. */
typedef struct SmallConditional52Owner {
    unsigned char unknown_00[0x7d];
    unsigned char value_7d;
    short value_7e;
    unsigned char unknown_80[6];
    short identity_86;
} SmallConditional52Owner;


#define SDA_OBJ __attribute__((section(".sdata")))

extern char *g_camera_def_table SDA_OBJ;


/* runs a fixed sequence of seven callees on one object handle, passing the address of two stack floats to the third callee and then their values to the fourth */
/* selects one of three scale factors from a flag byte in a fixed global table, builds two 16-byte stack values through two callees, then applies two transforms rooted at object+48 against two fixed global tables */
/* func_L00_00426560 is defined in L00_00426560-helpers.c. */

/* clears the seven words of the sub-object at +0x70 (the last after a refresh call), then
   clears the flag word and the identity word-16 of the table entry and the owner's +0x7E. */
/* when the mode halfword at +0x86 is 4 or 0x51, raises the flag halfword of the table entry
   selected by the owner's index halfword at +0x84. */


/* When the sub-object at +0x70 gains its flag word at +0x40, clears the byte at +0x89 and
   fades the block at +0x30 to a half-turn target. */
/* Refreshes a child sub-structure through a setup helper, folds four float pairs (one measured against a fixed half-turn constant) through a shared two-float helper, and hands the resulting four-field block to a second helper. */

/* 128-bit copies reach lq/sq only through TImode. */

/* func_L00_00427BE8 is defined in L00_00427BE8-helpers.c. */

/* resets a sub-object reached through field +112 of its argument: two int zeros through a pointer 176 bytes in, twelve float constants (0.3/0.04/0.07/1.0/0.99) and three int zeros over offsets 40..172, then four calls (sub-object, +80, +144, the argument) and a 16-bit zero at +126 */
/* func_L00_00427D50 is defined in L00_00427D50-g8.c. */


/* func_L00_004282F0 is defined in L00_004282F0-spawn.c. */

/* Reads two floats from a data block, differences them against two globals, calls a two-float helper with the difference pair, refines the returned float through a second helper, then selects one of two small state codes and clears a flag byte according to two float thresholds. */
/* func_L00_004284B0 is defined in L00_004284B0-helpers.c. */

/* func_L00_00428588 is in L00_00428588.c. */


/* runs a fixed pair of callees on the same object handle */
/* When the global identity differs from the signed owner identity at offset 0x86 and the global mode is not 6, clear the owner byte at offset 0x7D and write signed short value 3 at offset 0x7E. */
#define MACRO_ADDR __attribute__((section(".sdata")))

extern char * r1_D_L10_0015F050 MACRO_ADDR;

extern char *r1_D_L10_0015F050 MACRO_ADDR;

/* rac1-decomp src/overlays/shared/vendor_00299AF0.c: func_L10_002F6E10 */
/* Adapted from Lombyte (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/overlays/shared/gameplay_vendor_002e3de8.c, FUN_L10_002f5a50. */

/* rac1-decomp src/overlays/shared/rocket_and_path_camera.c: func_L00_004290C0 */
/* Adapted from Lombyte's project (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/overlays/shared/gameplay_vendor_002e3de8.c, FUN_L10_002f5a78. */

/* func_L00_00429CE8 is defined in L00_00429CE8.c. */

/* func_L00_00429F68 is defined in L00_00429F68.c. */


/* Looks the owner's table entry up (index half-word at +0x84, 0x20 bytes per entry, the
   entry's own pointer at +0x1C) and clears its flag half-word at +0x26 and its word at
   +0x20, but only when the entry is still idle, the global gate allows it and the extra
   check accepts the owner. */
/* Distinct empty callbacks, each independently entered from dispatch data. */
/* clears the word at +0x20 and the halfword at +0x26 of the table entry selected by the
   index argument. */
/* func_L00_0042A698 is defined in L00_00426340-g8.c. */

/* func_L00_0042A908 is defined in L00_0042A908-g8.c. */

/* The actor hook receives its owner even when this implementation returns no index. */
/* func_L00_0042AC18 is defined in L00_0042AC18.c. */

/* func_L00_0042AD98 is defined in L00_0042AD98.c. */


/* rac1-decomp src/overlays/shared/music_box_voices.c: func_L00_0042B038 */
/* refreshes the object, installs the block at +0x30 and returns the object. */
/* Store the supplied unsigned 32-bit word at owner byte offset 0x 44. */
/* Store the supplied unsigned 32-bit word at owner byte offset 0x 40. */
/* Store the supplied unsigned 32-bit word at owner byte offset 0x 40. */
/* Stores a value in the object. */
void moby_set_field_40_b_us2(int owner, unsigned int value)
{
  *(unsigned int *)(owner + 0x40) = value;
  return;
}

/* Store the supplied unsigned 32-bit word at owner byte offset 0x 44. */
/* Return the complete supplied unsigned-long 64-bit value unchanged. */
/* Target: FUN_003427B0 â€” identity function returning its first argument */
/* Disassembly: jr ra; move v0,a0 (MIPS delay slot) */
/* Compiled with: -O2 -G0 -ffunction-sections */

