#include "common.h"
#include "structs/checkpoint.h"
#include "game/moby.h"
#include "game/collision.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"

extern CheckpointState g_level_checkpoint_l19;

#include "pvars/yeti_group_spawner.h"
#include "structs/moby.h"
#include "pvars/yeti.h"

extern u16 *g_moby_group_lists_l19[];
extern Moby *g_moby_pool_start_l19[] __attribute__((sda));
extern s32 g_moby_group_count_l19[] __attribute__((sda));
extern s32 g_current_map_index __attribute__((sda));
extern char g_moby_kill_counts[];
extern s32 g_active_yeti_count __attribute__((sda));
extern s32 g_max_active_yetis __attribute__((sda));
extern s32 weapon_select_aim_target(u8 *, s32, f32, f32, s32, s32);
extern void part_spawn_masked_debris_pal(u8 *, s32, void *, s32, f32, f32, f32, f32);
#define FOR_EACH_ID(p, off) \
    for (p = D_L19_001FB5A0[*(s32 *)(state + off)]; \
         (*(s32 *)(state + off) & 0xFF) != 0xFF && *(s32 *)(state + off) <= D_L19_001B2A38[0] && p != 0 && \
         ((p != 0 && (s16)p[-1] >= 0) || p == D_L19_001FB5A0[*(s32 *)(state + off)]); \
         p++)

typedef struct {
    /* 0x000 */ u8 pad_000[0x64];
    /* 0x064 */ s32 unk_064;
    /* 0x068 */ u8 pad_068[0xB8];
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ u8 pad_124[0x14];
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ s32 unk_13C;
} YetiGroupSpawnerVars2;

typedef struct {
    /* 0x000 */ u8 pad_000[0x22C];
    /* 0x22C */ f32 unk_22C;
    /* 0x230 */ u8 pad_230[0x3C];
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ u8 pad_270[0x4];
    /* 0x274 */ s32 unk_274;
} YetiGroupSpawnerVars2_;

/* Controls a group of Y.E.T.I.s kept at this spot. It lets them out one at a time while fewer than the allowed number are active. (PAL version) */
void yeti_group_spawner_update_pal(Moby *moby)
{
    u8 *state;
    s32 saved_count;

    if (moby_is_in_selected_zone(moby->position) == 0)
        return;
    state = moby->pvars;
    if (((YetiGroupSpawnerVars2 *)state)->unk_120 == -1 ||
        (moby->mission != MISSION_NONE &&
         (g_level_checkpoint_l19.mobys.gone[(s16)(u16)moby->uid] != 0 ||
          ((saved_count = *(u8 *)(g_moby_kill_counts + (((s16) (u16)moby->uid >> 1) + (g_current_map_index << 10)))),
           ((u16)moby->uid & 1) ? ((saved_count >> 4) & 7) != 0 : (saved_count & 7) != 0)))) {
        DeleteMoby(moby);
        return;
    }
    switch (moby->state) {
    case 0: {
        u16 *p;
        Moby *other_moby;
        u8 *other_vars;
        f32 ground_height;

        ground_height = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        ground_height -= math_random_float_range(0.1f, 0.3f);
        moby->parts_left = 0x1F;
        moby->anim_speed = 0;
        moby->position[2] = ground_height;
        FOR_EACH_ID(p, 0x120) {
            other_moby = &g_moby_pool_start_l19[0][*p & 0x7FFF];
            if (other_moby == 0)
                break;
            if (other_moby->oclass == MOBY_CLASS_YETI) {
                other_vars = other_moby->pvars;
                ((YetiGroupSpawnerVars2_ *)other_vars)->unk_22C = ((YetiGroupSpawnerVars *)state)->force + 10.0f;
                ((YetiGroupSpawnerVars2_ *)other_vars)->unk_26C = 1;
                ((YetiGroupSpawnerVars2_ *)other_vars)->unk_274 = 1;
            }
        }
        moby_set_state(moby, 1, -1);
        break;
    }
    case 1: {
        Moby *other_moby;
        f32 burst_vec[4];
        s32 gone;

        weapon_select_aim_target(moby, -1, ((YetiGroupSpawnerVars *)state)->force, ((YetiGroupSpawnerVars *)state)->force, 0, 0);
        gone = 0;
        if (((YetiGroupSpawnerVars2 *)state)->unk_138 == -1) {
            gone = 1;
        } else {
            other_moby = &g_moby_pool_start_l19[0][((YetiGroupSpawnerVars2 *)state)->unk_138];
            if (other_moby == 0 || other_moby->state == MOBY_FREE || other_moby->state == MOBY_DELETED)
                gone = 1;
        }
        if (((YetiGroupSpawnerVars2 *)state)->unk_064 == 1 && gone) {
            qzero(burst_vec);
            burst_vec[2] = 0.18f;
            moby->parts_left = 0;
            part_spawn_masked_debris_pal(moby, 0x1F, burst_vec, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
            PlayMobySound(0, 0, moby);
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    case 3: {
        u16 *p;
        Moby *other_moby;
        u8 *other_vars;
        s32 found = 0;

        FOR_EACH_ID(p, 0x120) {
            other_moby = &g_moby_pool_start_l19[0][*p & 0x7FFF];
            if (other_moby == 0)
                break;
            if (other_moby->oclass == MOBY_CLASS_YETI) {
                other_vars = other_moby->pvars;
                if (((YetiGroupSpawnerVars2_ *)other_vars)->unk_26C == 1) {
                    qcopy(other_moby->position, moby->position);
                    qcopy(other_vars + 0x210, moby->position);
                    other_moby->position[2] = coll_probe_ground_height_below(other_moby->position, 0, 1.0f);
                    found = 1;
                    ((YetiGroupSpawnerVars2_ *)other_vars)->unk_26C = 0;
                    other_moby->flags &= ~MOBY_HIDDEN_BY_SCENE;
                    break;
                }
            }
        }
        if (!found) {
            moby_set_state(moby, 4, -1);
        } else {
            ((YetiGroupSpawnerVars2 *)state)->unk_13C = 167;
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    case 2: {
        u16 *p;
        Moby *other_moby;
        u8 *other_vars;
        s32 idle_count;

        weapon_select_aim_target(moby, -1, ((YetiGroupSpawnerVars *)state)->force + 10.0f, ((YetiGroupSpawnerVars *)state)->force, 0, 0);
        if (((YetiGroupSpawnerVars2 *)state)->unk_064 == 1) {
            idle_count = 0;
            FOR_EACH_ID(p, 0x120) {
                other_moby = &g_moby_pool_start_l19[0][*p & 0x7FFF];
                if (other_moby == 0)
                    break;
                if (other_moby->oclass == MOBY_CLASS_YETI) {
                    other_vars = other_moby->pvars;
                    if (((YetiGroupSpawnerVars2_ *)other_vars)->unk_26C == 0) {
                        if (other_moby->state != MOBY_FREE) {
                            if (other_moby->state != MOBY_DELETED)
                                idle_count++;
                        }
                    }
                }
            }
            if (g_active_yeti_count < g_max_active_yetis) {
                if (idle_count < 3) {
                    if (fast_dec_word_timer(state + 0x13C))
                        moby_set_state(moby, 3, -1);
                }
            }
        }
        break;
    }
    }
}
