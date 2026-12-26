#include "common.h"
#include "structs/moby.h"


typedef struct { long w[12]; } GsLoadImage __attribute__((aligned(16)));
extern short snd_pump_music_and_disc_read_pal(int);


/* Frozen Batch A A02-list-add-88; acknowledged claim 38ceeb041b6ba12996de10c402ca54295587db96246845b83b2ec894986b096f. */
typedef unsigned char BatchA_A02_u8;

typedef int BatchA_A02_s32;


typedef struct Slot { s32 w; s32 rest[4]; } Slot;

typedef struct Table1 { char pad[19264]; Slot slots[48]; } Table1;

typedef struct Table2 { char pad[52]; s32 slots[4]; } Table2;


/* func_00291850 is in 00291850.c. */


/* func_00291DE0 is matched in its own unit, 00291DE0.c. */

/* func_00291EC0 is in 00291DE0.c. */


/* func_00292408 is in 00292408.c. */


typedef struct { int off, size; } UploadPair;
typedef struct { char p0[0x3e24]; int base; char p1[0x48f0-0x3e28]; UploadPair entries[1]; } UploadTable;
extern UploadTable upload_table __asm__("D_0014B540");

/* func_00292888 is in 00292888-g8.c. */


/* func_00292B88 is in 00292B88.c. */


/* rac1-decomp src/game/loaders.c: func_00203808 */
/* func_00293000 is in 00293000-g8.c. */

/* func_00293890 is in 00291758-g8.c. */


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
extern int load_start_disc_read(int, int, int);
extern void FadeToBlack(int);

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

typedef struct SegTable {
    int pad[0x1C];
    int cur;
    int entry[1];
} SegTable;


/* func_00294130 is matched in 00291758-g8.c (-G8 small data). */


/* func_00294988 is in 00294988-g8.c. */
