#include "common.h"
#include "structs/draw.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "globals/loader_archives.h"
#include "structs/disc_table.h"
#include "globals/hero_moby_default.h"
#include "structs/gs_packet.h"


typedef struct { long w[12]; } GsLoadImage __attribute__((aligned(16)));

/* The callee at 0x00132828 (the catalogue names it snd_ResolveBankXREFS). */
/* As in RAC1: the disc wait-frame count, a flag set once the load has
   been stepped back, and a mode word that is 1 until then. */
/* The two sound bank statuses: -1 while a load is pending. */


/* Frozen Batch A A02-list-add-88; acknowledged claim 38ceeb041b6ba12996de10c402ca54295587db96246845b83b2ec894986b096f. */
typedef unsigned char BatchA_A02_u8;

typedef int BatchA_A02_s32;


typedef struct Table1 { char pad[19264]; DiscHeldItem slots[48]; } Table1;

typedef struct Table2 { char pad[52]; s32 slots[4]; } Table2;


/* Frees the old part data of a light and rebuilds its sections. */
/* One slot of the moby-part table the loader walks: six 16-bit indices into a
   shared index array, and the array itself. The table's address differs from
   program to program, so it carries no address in its name. */


typedef struct { int off, size; } UploadPair;
typedef struct { char p0[0x3e24]; int base; char p1[0x48f0-0x3e28]; UploadPair entries[1]; } UploadTable;
extern UploadTable upload_table __asm__("D_0014B540");


/* Fills four A+D qwords (low dwords only) at out: a TEX1-style word
   (MXL bits from the second word of row arg5 of the 3-dword table
   r1_D_0019E640, MMAG 1, MMIN arg2, K arg1), then arg3 | arg4 << 2 |
   arg5 << 24, then the row's first and third words. A negative arg5 has
   no row: -2 and -3 take the rows r1_D_0019E7C0 and r1_D_0019E7D8 (and 5 for
   the second word), -1 a fixed constant and 0. The row is read before
   the sign test, as in retail. The OR operands are named locals so fold
   does not move the 0x20 to the end of the chain. */
/* Turns the offsets stored in one asset block into real addresses. */
/* The streamed parts table: the base sector at 0x3E24 and a sector/size
   pair per set of parts. */
typedef struct { int sector, size; } PartsFile;
typedef struct {
    char pad0[0x3E24];
    int base;              /* 0x3E24 */
    PartsFile files[1];    /* 0x3E28 */
} PartsToc;
extern PartsToc parts_toc __asm__("D_0014B540");
/* The record a part load reads: per part, its offset and a count. */
typedef struct { int offset, count; } PartEntry;
typedef struct {
    char pad0[0x30];
    int index;             /* 0x30 */
    char pad34[0x70 - 0x34];
    PartEntry *rec;        /* 0x70 */
    int parts[0x46];       /* 0x74 */
} PartsState;
extern PartsState parts_state __asm__("D_001B8840");

/* Loads a set of parts from the disc into the record buffer and points each part at its data. */
void load_parts_set_from_disc_pal(int index, int flag)
{
    PartEntry *entry;
    int i;

    load_start_disc_read((int)parts_state.rec, parts_toc.files[index].sector + parts_toc.base,
                  parts_toc.files[index].size);
    if (flag != 0) {
        snd_pump_music_and_disc_read_pal(0);
        FadeToBlack(flag);
    }
    parts_state.index = index;
    snd_pump_music_and_disc_read_pal(1);
    for (i = 0, entry = parts_state.rec; i < 0x46 && entry->count != 0; i++, entry++) {
        int offset = entry->offset + 0x800;
        parts_state.parts[i] = (int)parts_state.rec + offset;
    }
}
