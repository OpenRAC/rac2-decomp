#include "common.h"
#include "pvars/yeti_group_spawner.h"
#include "structs/moby.h"

extern u16 *g_group_ptr_table[];
extern u8 *g_moby_l19_array[] __attribute__((sda));
extern s32 g_max_l19_group_index[] __attribute__((sda));
extern s32 g_current_map_index __attribute__((sda));
extern char g_moby_nibble_table[];

extern void DeleteMoby(u8 *);

extern struct { u8 header[0x464]; u8 entries[0]; } g_trigger_active_table;
extern s32 g_active_yeti_count __attribute__((sda));
extern s32 g_max_active_yetis __attribute__((sda));

extern s32 moby_is_in_selected_zone(void *);
extern float coll_probe_ground_height_below(void *, s32, f32);
extern float math_random_float_range(f32, f32);
extern s32 weapon_select_aim_target(u8 *, s32, f32, f32, s32, s32);
extern void part_spawn_masked_debris(u8 *, s32, void *, s32, f32, f32, f32, f32);
extern s32 PlayMobySound(s32, s32, u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 fast_dec_word_timer(void *);

#define GROUP(off) (*(s32 *)(state + (off)))
#define FOR_EACH_ID(p, off) \
    for (p = D_L19_001FB5A0[GROUP(off)]; \
         (GROUP(off) & 0xFF) != 0xFF && GROUP(off) <= D_L19_001B2A38[0] && p != 0 && \
         ((p != 0 && (s16)p[-1] >= 0) || p == D_L19_001FB5A0[GROUP(off)]); \
         p++)

/* Controls a group of Y.E.T.I.s kept at this spot. It lets them out one at a time while fewer than the allowed number are active. */
void yeti_group_spawner_update(Moby *moby)
{
    u8 *state;
    s32 saved_count;

    if (moby_is_in_selected_zone(moby->position) == 0)
        return;
    state = moby->pvars;
    if (GROUP(0x120) == -1 ||
        (moby->mission != 0xFF &&
         (g_trigger_active_table.entries[(s16)(u16)moby->uid] != 0 ||
          ((saved_count = *(u8 *)(g_moby_nibble_table + (((s16) (u16)moby->uid >> 1) + (g_current_map_index << 10)))),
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
        *(s32 *)&moby->anim_speed = 0;
        moby->position[2] = ground_height;
        FOR_EACH_ID(p, 0x120) {
            other_moby = g_moby_l19_array[0] + ((*p & 0x7FFF) << 8);
            if (other_moby == 0)
                break;
            if (other_moby->oclass == MOBY_CLASS_YETI) {
                other_vars = other_moby->pvars;
                *(f32 *)(other_vars + 0x22C) = ((YetiGroupSpawnerVars *)state)->force + 10.0f;
                *(s32 *)(other_vars + 0x26C) = 1;
                *(s32 *)(other_vars + 0x274) = 1;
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
        if (GROUP(0x138) == -1) {
            gone = 1;
        } else {
            other_moby = g_moby_l19_array[0] + (GROUP(0x138) << 8);
            if (other_moby == 0 || other_moby->state == MOBY_FREE || other_moby->state == MOBY_DELETED)
                gone = 1;
        }
        if (GROUP(0x64) == 1 && gone) {
            qzero(burst_vec);
            burst_vec[2] = 0.15f;
            moby->parts_left = 0;
            part_spawn_masked_debris(moby, 0x1F, burst_vec, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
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
            other_moby = g_moby_l19_array[0] + ((*p & 0x7FFF) << 8);
            if (other_moby == 0)
                break;
            if (other_moby->oclass == MOBY_CLASS_YETI) {
                other_vars = other_moby->pvars;
                if (*(s32 *)(other_vars + 0x26C) == 1) {
                    qcopy(other_moby->position, moby->position);
                    qcopy(other_vars + 0x210, moby->position);
                    other_moby->position[2] = coll_probe_ground_height_below(other_moby->position, 0, 1.0f);
                    found = 1;
                    *(s32 *)(other_vars + 0x26C) = 0;
                    other_moby->flags &= 0xFF7F;
                    break;
                }
            }
        }
        if (!found) {
            moby_set_state(moby, 4, -1);
        } else {
            GROUP(0x13C) = 200;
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
        if (GROUP(0x64) == 1) {
            idle_count = 0;
            FOR_EACH_ID(p, 0x120) {
                other_moby = g_moby_l19_array[0] + ((*p & 0x7FFF) << 8);
                if (other_moby == 0)
                    break;
                if (other_moby->oclass == MOBY_CLASS_YETI) {
                    other_vars = other_moby->pvars;
                    if (*(s32 *)(other_vars + 0x26C) == 0) {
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
