#include "common.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "globals/scene_played_bits.h"
#include "globals/scene_playback_state.h"

/* Small data: the three tables the function reaches through $gp. Their addresses
   differ from program to program, so they carry no level address and are named
   after the function's own place in level 00. */
extern unsigned int g_overlay_quad_packet_header __attribute__((sda));
extern unsigned int g_overlay_quad_corner_vectors __attribute__((sda));
extern unsigned int g_overlay_quad_origin __attribute__((sda));

extern int g_current_map_index;
extern unsigned long long g_overlay_quad_packet;
extern float g_overlay_scale_table[];

/* Builds the four quads of one draw call: the scale comes from the resident
   mode word indexing a float table, every quad carries the grey 0x80808080,
   and the block copied out of small data also carries the four render packet
   words. */
void gfx_draw_overlay_quads(void)
{
    unsigned char verts[4][16];
    int colors[4];
    unsigned char buf[0x40];
    unsigned long long packet;
    unsigned int mode;
    float scale = 1.0f;
    int i;

    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(128) | GS_FAIL_COLOUR_AND_ALPHA | GS_DEPTH_ALWAYS);

    packet = g_overlay_quad_packet;

    *(unsigned long long *)(buf + 0x20) = 0;
    *(unsigned long long *)(buf + 0x28) = packet;
    *(unsigned long long *)(buf + 0x30) = GS_TEX1_SMOOTH;
    *(unsigned long long *)(buf + 0x38) = GS_BLEND_MIX | GS_BLEND_FIXED(128);
    FastMemCopy(buf, (unsigned char *)&g_overlay_quad_packet_header, 0x20);

    mode = g_current_map_index;
    if (mode < 0x13) {
        scale = g_overlay_scale_table[mode];
    }

    for (i = 0; i < 4; i++) {
        colors[i] = 0x80808080;
        FastVecScale(verts[i], (unsigned char *)&g_overlay_quad_corner_vectors + i * 16, scale);
        FastVecAdd(verts[i], verts[i], (unsigned char *)&g_overlay_quad_origin);
    }

    draw_world_quad(verts[0], 0, 0);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
}

/* The state word this function reads and the word it writes back live in the
   program's own memory, so they carry no level address. */
extern int g_scene_sequence_id __attribute__((sda));
extern int g_scene_sequence_end_state;

extern ScenePlayedBits g_scene_played_bits;
extern char g_scene_music_state[];
extern int PlayBonusReelWithGameLoop(int);
extern int mpeg_play_movie_by_id(int);

/* Acts on the state the program names: raises the flag bits that belong to
   that state in the resident state block, then has the two state machines
   take it (each one stops the rest when it answers that it is busy). The
   selector's pending byte is cleared on the way in and set on the way out,
   and the program is told the selection ended in state 6. */
void scene_start_sequence_for_state(void)
{
    int stateId = g_scene_sequence_id;

    g_scene_music_state[7] = 0;

    if (stateId == 0xA9) {
        g_scene_played_bits.unk_000 |= 2;
        g_scene_played_bits.unk_0A8 |= 0x600;
        if (!PlayBonusReelWithGameLoop(0xA9)) {
            if (!mpeg_play_movie_by_id(1)) {
                PlayBonusReelWithGameLoop(0xAA);
            }
        }
    } else if (stateId == 0x17) {
        mpeg_play_movie_by_id(0x17);
    } else if (stateId == 0xAB) {
        g_scene_played_bits.unk_0A8 |= 0x800;
        g_scene_played_bits.unk_018 = (g_scene_played_bits.unk_018 & 0xFEFFFFFF) | 0x1000000;
        g_scene_played_bits.fac |= 0x1000;
        if (!PlayBonusReelWithGameLoop(0xAB)) {
            if (!mpeg_play_movie_by_id(0x18)) {
                PlayBonusReelWithGameLoop(0xAC);
            }
        }
    } else if (stateId == 0xAD) {
        g_scene_played_bits.unk_018 = (g_scene_played_bits.unk_018 & 0xFDFFFFFF) | 0x2000000;
        g_scene_played_bits.fac |= 0x6000;
        if (!PlayBonusReelWithGameLoop(0xAD)) {
            if (!mpeg_play_movie_by_id(0x19)) {
                PlayBonusReelWithGameLoop(0xAE);
            }
        }
    } else if (stateId == 0x1A) {
        mpeg_play_movie_by_id(0x1A);
    } else if (stateId == 0x1B) {
        mpeg_play_movie_by_id(0x1B);
    } else if (stateId == 0xAF) {
        g_scene_played_bits.fac |= 0x8000;
        g_scene_played_bits.unk_01C = (g_scene_played_bits.unk_01C & 0xEFFFFFFF) | 0x10000000;
        g_scene_played_bits.unk_0B0 = (g_scene_played_bits.unk_0B0 & 0xFFFEFFFF) | 0x10000;
        if (!PlayBonusReelWithGameLoop(0xAF)) {
            if (!mpeg_play_movie_by_id(0x1C)) {
                PlayBonusReelWithGameLoop(0xB0);
            }
        }
    }
    g_scene_music_state[7] = 1;
    { int six = 6; g_scene_sequence_end_state = six; }
}

typedef struct PartList {
    u8 pad00[6];
    u8 flag;
    u8 pad07[5];
    u8 used;
    u8 pad0D[0x3B];
    u32 entries[1];
} PartList;

typedef struct ModelRec {
    u16 flags;
    u8 pad02[2];
    u32 part_count;
    u16 pad08;
    u8 pad0A[2];
    u16 num_parts;
    u8 pad0E[2];
    u32 end_off;
    int part_off[1];
} ModelRec;

extern ScenePlaybackState g_scene_playback_state;
extern Moby *g_scene_class_zero_moby __attribute__((sda));

/* Creates a moby for every part of a model record and links the parts to the model data. */
void moby_spawn_model_parts(void)
{
    ModelRec *rec;
    Moby *mob;
    int *partOffsets;
    int *partData;
    int i;
    int k;
    int idx;
    int id;
    int off;
    int endp;
    int tableOffset;

    FlushCache(0);
    fast_decompress(g_scene_playback_state.destination, (int)g_scene_playback_state.start);
    FlushCache(0);

    rec = g_scene_playback_state.start;
    g_scene_playback_state.tick = 0;
    partOffsets = rec->part_off;
    g_scene_playback_state.end = rec->flags;
    tableOffset = rec->part_count;
    g_scene_playback_state.wait = rec->pad08;
    g_scene_playback_state.count = rec->num_parts;
    g_scene_playback_state.keys = (u32)rec + rec->end_off;
    if (tableOffset < 0x400) {
        g_scene_playback_state.buffer = 0;
    } else {
        g_scene_playback_state.buffer = (u32)rec + tableOffset;
    }

    for (i = 0; i < g_scene_playback_state.count; i++) {
        off = *partOffsets++;
        partData = (int *)((u8 *)rec + off);
        id = partData[0];
        partData = (int *)((u8 *)partData + 0xC);
        endp = (int)rec + partData[0];
        partData = (int *)((u8 *)partData + 4);
        if (id == 0x215 /* moby class 533 */) {
            id = 0xD54 /* moby class 3412 */;
        }
        mob = g_scene_playback_state.objects[i];
        if (mob == 0) {
            if (id == 0) {
                mob = g_scene_class_zero_moby;
                moby_init_instance(mob, 0);
            } else {
                mob = CreateMoby(id);
            }
            mob->draw_dist = 0x1FF;
            mob->flags |= 6;
            mob->lod_dist = 0xFF;
            mob->light = 0x20202000000000ULL;
            mob->collision = 0;
            if (((PartList *)mob->pclass)->flag) {
                if (mob->oclass == 0xD54 /* moby class 3412 */) {
                    mob->metal_dist = 0;
                } else {
                    mob->metal_dist = 8;
                }
            }
            idx = ((PartList *)mob->pclass)->used;
            ((PartList *)mob->pclass)->used = idx + 1;
            mob->seq = idx;
            mob->next_seq = idx;
            g_scene_playback_state.objects[i] = mob;
            if (mob->oclass == 0xD54 /* moby class 3412 */) {
                g_scene_playback_state.equipment_moby = (u32)mob;
            }
        }
        *(u32 *)&mob->pvars = endp;
        ((PartList *)mob->pclass)->entries[mob->seq] = (u32)partData;
        for (k = 0; k < ((u8 *)partData)[0x10]; k++) {
            int *w = (int *)((u8 *)partData + 0x1C);

            w[k] = (int)partData + w[k];
        }
    }
}
