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

/* Frees the old part data of a light and rebuilds its sections. */
/* One slot of the moby-part table the loader walks: six 16-bit indices into a
   shared index array, and the array itself. The table's address differs from
   program to program, so it carries no address in its name. */

typedef struct { int off, size; } UploadPair;
typedef struct { char p0[0x3e24]; int base; char p1[0x48f0-0x3e28]; UploadPair entries[1]; } UploadTable;

/* Fills four A+D qwords (low dwords only) at out: a TEX1-style word
   (MXL bits from the second word of row arg5 of the 3-dword table
   g_tex_draw_packets, MMAG 1, MMIN arg2, K arg1), then arg3 | arg4 << 2 |
   arg5 << 24, then the row's first and third words. A negative arg5 has
   no row: -2 and -3 take the rows g_mirror_gs_regs and g_level_frame_count_alt (and 5 for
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
extern PartsToc g_disc_table;
/* The record a part load reads: per part, its offset and a count. */
typedef struct { int offset, count; } PartEntry;
typedef struct {
    char pad0[0x30];
    int index;             /* 0x30 */
    char pad34[0x70 - 0x34];
    PartEntry *rec;        /* 0x70 */
    int parts[0x46];       /* 0x74 */
} PartsState;
extern PartsState g_scene_playback_state;

/* Loads a set of parts from the disc into the record buffer and points each part at its data. */
void load_parts_set_from_disc_pal(int index, int flag)
{
    PartEntry *entry;
    int i;

    load_start_disc_read((int)g_scene_playback_state.rec, g_disc_table.files[index].sector + g_disc_table.base,
                  g_disc_table.files[index].size);
    if (flag != 0) {
        snd_pump_music_and_disc_read_pal(0);
        FadeToBlack(flag);
    }
    g_scene_playback_state.index = index;
    snd_pump_music_and_disc_read_pal(1);
    for (i = 0, entry = g_scene_playback_state.rec; i < 0x46 && entry->count != 0; i++, entry++) {
        int offset = entry->offset + 0x800;
        g_scene_playback_state.parts[i] = (int)g_scene_playback_state.rec + offset;
    }
}
