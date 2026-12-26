#include "common.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/gameplay.h"
/* eased_platform_update (UpdateMoby_4687): a platform that eases from its start
 * position to path point state[0x80] of g_linked_moby_table.  Mode 0 records the start
 * (or, when already triggered, jumps straight to the end and retires the moby),
 * mode 1 waits for a trigger, mode 2 eases along a half cosine, mode 3 waits for the
 * linked moby state[0x94] to release it.  Same family as rising_l20_platform_update.
 * Built -G8 (g_current_map_index and g_group_l20_member_table through $gp).
 * The end-of-path copies use qcopy_nc: the only accesses around them read the path
 * table pointer and state[0x80], never the moby's position/rotation being written,
 * and retail keeps the table base and the scaled index across the first copy. */
#include "pvars/eased_platform.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern s32 g_current_map_index __attribute__((sda));
extern u8 *g_group_l20_member_table __attribute__((sda));
extern u8 g_moby_group_flags[][16] __attribute__((nosda));
extern struct { u8 header[0x464]; u8 collected[0]; } g_collected_l20_flags_2;
typedef struct { u8 pad[0x30]; VecQuad pos; u8 pad2[0x30]; VecQuad rot; } PathPoint;
extern PathPoint *g_linked_moby_table;

extern void hero_exit_vehicle_mode_us2(s32);

/* Moves a platform (moby class 4687) smoothly from its start to the end of a path once it is triggered, then removes it. */
void eased_platform_update_us2(Moby *moby) {
    EasedPlatformVars *state = moby->pvars;
    VecQuad start_pos, start_rot, offset;

    qcopy(&start_pos, moby->position);
    qcopy(&start_rot, moby->rot);
    switch (moby->state) {
    case 0:
        if (state->target_cuboid == -1) {
            moby->flags |= MOBY_NO_UPDATE;
            moby_set_state(moby, 4, -1);
            return;
        }
        state->progress = 0.0f;
        state->ride.flags |= 1;
        qcopy(state->start_position, moby->position);
        qcopy(state->start_rotation, moby->rot);
        moby->flags |= MOBY_OWN_MATRIX;
        if (g_collected_l20_flags_2.collected[state->needed_flag] != 0
            || (moby->mission != MISSION_NONE && state->uses_mission != 0
                && (g_moby_group_flags[g_current_map_index][moby->mission] & 0x80))
            || (state->region != -1
                && coll_point_inside_region(((u32 *)g_hero.motion.pos), state->region) != 0)) {
            /* Already triggered: snap to the end of the path. */
            qcopy_nc(moby->position, &g_linked_moby_table[state->target_cuboid].pos);
            qcopy_nc(moby->rot, &g_linked_moby_table[state->target_cuboid].rot);
            DeleteMoby(moby);
            return;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby->command != 0 || flag_is_third_pending_set(moby) != 0
            || state->needed_flag == -1
            || g_group_l20_member_table[(state->needed_flag << 8) + 0x20] == 0xFE
            || g_group_l20_member_table[(state->needed_flag << 8) + 0x20] == 0xFD
            || (moby->mission != MISSION_NONE && state->uses_mission != 0
                && (g_moby_group_flags[g_current_map_index][moby->mission] & 0x80))
            || (state->region != -1
                && coll_point_inside_region(((u32 *)g_hero.motion.pos), state->region) != 0)) {
            if (state->switch_moby != -1) {
                g_group_l20_member_table[(state->switch_moby << 8) + 0xBC] = 1;
            }
            if (state->uses_switch != 0) {
                moby_mark_table_entry_flagged(moby->mission);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2: {
        float t, ease;

        state->progress += 1.0f / state->move_frames;
        if (state->progress > 1.0f) {
            state->progress = 1.0f;
        }
        t = state->progress;
        ease = (1.0f - FastCos(t * 3.1415927f)) * 0.5f;
        vec_scale_to_length(moby->rot_rows[2], moby->rot_rows[2], 1.0f - ease);
        FastVecSub(&offset, &g_linked_moby_table[state->target_cuboid].pos, state->start_position);
        FastVecScale(&offset, &offset, ease);
        FastVecAdd(moby->position, state->start_position, &offset);
        if (state->progress >= 1.0f) {
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    case 3:
        if (state->switch_moby == -1
            || g_group_l20_member_table[(state->switch_moby << 8) + 0xBC] == 0) {
            if (state->uses_flag != 0) {
                hero_exit_vehicle_mode_us2(0);
            }
            DeleteMoby(moby);
            return;
        }
        break;
    }
    if (moby->state < 3) {
        FastVecSub(&offset, moby->position, &start_pos);
        moby_ride_from_poses(&state->ride, &offset, &start_rot, moby->rot);
    }
}
