#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/moby_class_file.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "globals/scene_playback_state.h"

extern void FlushCache(int);

extern int g_moby_class_count __attribute__((section(".sdata")));
extern int g_class_cache_next __attribute__((section(".sdata")));
extern unsigned char g_moby_class_slots[];
extern short g_moby_class_ids[];
extern MobyClassFile *g_moby_classes[];
extern int g_class_cache_sizes[];

/* Adds a loaded moby class to the class tables, or only reserves a slot when there is no file. */
void register_moby_class(MobyClassFile *file, void *textures, u8 *class_textures, int id)
{
    if (file == 0) {
        moby_queue_class_update(id, 1);
        g_moby_class_slots[id] = g_class_cache_next;
        g_class_cache_next = g_class_cache_next + 1;
    } else {
        g_moby_class_ids[g_moby_class_count] = id;
        g_moby_class_slots[id] = g_moby_class_count;
        g_moby_classes[g_moby_class_count] = file;
        g_class_cache_sizes[g_moby_class_count] = file->size_kb << 10;
        if (file->size_kb == 255)
            g_class_cache_sizes[g_moby_class_count] = 0x100000;
        moby_queue_class_update(id, 0);
        ++g_moby_class_count;
        moby_class_relocate(file, textures, class_textures, id);
    }
}

/* The part list a moby hangs its parts from. */
typedef struct PartList {
    u8 pad00[6];
    u8 flag;             /* 0x06 */
    u8 pad07[5];
    u8 used;             /* 0x0C */
    u8 pad0D[0x3B];
    u32 entries[1];      /* 0x48 */
} PartList;

/* What the render globals point at for the colour a new moby takes. */
typedef struct ColorSrc {
    u8 pad00[0x38];
    u64 color;           /* 0x38 */
} ColorSrc;

/* A moby: the engine's object. */

/* The model record of a chunk: its parts, in the order the record lists them. */
typedef struct ModelRec {
    u16 flags;        /* 0x00 */
    u8 pad02[2];
    u32 part_count;   /* 0x04 */
    u16 pad08;        /* 0x08 */
    u8 pad0A[2];
    u16 num_parts;    /* 0x0C */
    u8 pad0E[2];
    u32 end_off;      /* 0x10 */
    int part_off[1];  /* 0x14 */
} ModelRec;

extern ScenePlaybackState g_scene_playback_state;
extern Moby *g_moby_spare_start __attribute__((sda));

/* The table of the two slots a load reserves. */
typedef struct LoadSlots {
    char pad00[0x34];
    int slot[4];
} LoadSlots;

extern LoadSlots g_load_slots;
extern int g_class_cache_slot __attribute__((sda));

/* Release the slot the object holds: remember its entry in the table of the two
   slots, then clear the object's own reference to it. */
void load_release_class_cache_slot(int *entry, int doRelease)
{
    if (doRelease != 0) {
        if (entry[1] >= 0) {
            g_load_slots.slot[entry[1]] = entry[0];
            if (entry[1] == g_class_cache_slot) {
                g_class_cache_slot = entry[1] ^ 1;
            }
        }
    }
    *entry = -1;
}

/* UpdateWorldObjectAnimation: relocate the model record loaded for the current chunk and
   hook each of its parts to a moby, spawning one and initialising it the first time; each
   part's pointer table is made absolute. */
void load_relocate_world_object_parts(void)
{
    ModelRec *rec;
    Moby *moby;
    int *partOffsets;
    int *partData;
    int i;
    int k;
    int partIndex;
    int classId;
    int partOffset;
    int modelEnd;
    int partCount;

    FlushCache(0);
    fast_decompress(g_scene_playback_state.destination, (int)g_scene_playback_state.start);
    FlushCache(0);

    rec = g_scene_playback_state.start;
    g_scene_playback_state.tick = 0;
    partOffsets = rec->part_off;
    g_scene_playback_state.end = rec->flags;
    partCount = rec->part_count;
    g_scene_playback_state.wait = rec->pad08;
    g_scene_playback_state.count = rec->num_parts;
    g_scene_playback_state.keys = (u32)rec + rec->end_off;
    if (partCount < 0x400) {
        g_scene_playback_state.buffer = 0;
    } else {
        g_scene_playback_state.buffer = (u32)rec + partCount;
    }

    for (i = 0; i < g_scene_playback_state.count; i++) {
        partOffset = *partOffsets++;
        partData = (int *)((u8 *)rec + partOffset);
        classId = partData[0];
        partData = (int *)((u8 *)partData + 0xC);
        modelEnd = (int)rec + partData[0];
        partData = (int *)((u8 *)partData + 4);
        if (classId == 0x215 /* moby class 533 */ || classId == 0x10D1 /* moby class 4305 */) {
            classId = MOBY_CLASS_PLAYER_SHIP;
        }
        moby = g_scene_playback_state.objects[i];
        if (moby == 0) {
            if (classId == 0) {
                moby = g_moby_spare_start;
                moby_init_instance(moby, 0);
            } else {
                moby = CreateMoby(classId);
            }
            moby->draw_dist = 0x1FF;
            moby->flags |= MOBY_NO_UPDATE | MOBY_NO_BOUNDS;
            moby->lod_dist = 0xFF;
            moby->collision = 0;
            if (g_hero.moby == 0) {
                moby->light = 0x38383800000000ULL;
            } else {
                moby->light = (((ColorSrc *)g_hero.moby))->color;
            }
            if (((PartList *)moby->pclass)->flag) {
                moby->metal_dist = 0x18;
            }
            partIndex = ((PartList *)moby->pclass)->used;
            ((PartList *)moby->pclass)->used = partIndex + 1;
            moby->seq = partIndex;
            moby->next_seq = partIndex;
            g_scene_playback_state.objects[i] = moby;
            if (moby->oclass == MOBY_CLASS_PLAYER_SHIP) {
                g_scene_playback_state.equipment_moby = (u32)moby;
            }
        }
        *(u32 *)&moby->pvars = modelEnd;
        ((PartList *)moby->pclass)->entries[moby->seq] = (u32)partData;
        for (k = 0; k < ((u8 *)partData)[0x10]; k++) {
            int *w = (int *)((u8 *)partData + 0x1C);

            w[k] = (int)partData + w[k];
        }
    }
}
