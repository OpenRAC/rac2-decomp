#include "common.h"
#include "globals/player_stats.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/hero.h"
#include "vector_math.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/collision.h"



extern char g_camera_basis_vectors_l00[], g_camera_eye_l00[], g_coll_hit_position_l00[];
extern CameraSystem g_camera_l00;
/* Incomplete sda arrays are read with the assembler's lui/load macro, as in retail. */
extern unsigned char g_cheat_mirrored_levels[] __attribute__((sda));
extern int g_level_frame_count_l00[] __attribute__((sda));
extern float g_turn_rate_table[] __attribute__((sda));
extern const float g_turn_rate_scale __attribute__((sda));
extern float g_hero_item_time_scale __attribute__((sda)), g_hero_item_step_scale __attribute__((sda));

extern int hero_is_slot_item_wrench(int);
extern char *level_get_table_entry_address(int);

/* Places the hero's held object (g_hero.object): from the weapon's mount offset and
   rotation, a turning bob angle, the blend from the transition pose while blend < 1, and a
   ground probe that limits the vertical offset to [-1.5, 0]. */
void UpdateHeroHeldObject(void) {
    Moby *obj = g_hero.items[0].moby;
    char *mount_data;
    float base_matrix[16], mount_rotation[16], offset[4], point[4], a[4], blended_quat[4];
    float bob_speed, height, scale, target;
    int allowed;

    if (!obj)
        return;
    if (obj->oclass == MOBY_CLASS_WRENCH) {
        if (!g_hero.items[0].switch_lock && !obj->state) {
            obj->in_view = 0;
            obj->flags |= 1;
        } else {
            obj->in_view = 1;
            obj->flags &= ~1;
        }
        return;
    }
    if (hero_is_slot_item_wrench(0)) {
        obj->flags |= 1;
        obj->in_view = 0;
        if (obj->update)
            obj->update(obj);
        refresh_moby_spatial_bounds(obj);
        return;
    }

    mount_data = level_get_table_entry_address(g_hero.items[0].item_id);
    copy_matrix_rotation(base_matrix, g_camera_l00.matrix[0]);
    qcopy_nc(&base_matrix[12], g_camera_l00.pos);
    base_matrix[15] = 1.0f;
    qcopy_nc(offset, mount_data);
    offset[0] += g_hero.held_offset;
    if (g_cheat_mirrored_levels[0] && !hero_is_action_allowed())
        offset[1] = -offset[1];

    /* Turn rate in degrees per second (FE4 while moving, FE0 otherwise) to radians per frame. */
    if (g_hero.motion.flat_speed > 0.02f)
        bob_speed = g_turn_rate_table[0] * DEG_PER_SEC(1);
    else
        bob_speed = g_turn_rate_scale * DEG_PER_SEC(1);
    ApproachValue(&g_hero.held_bob_speed, bob_speed, DEG(0.4f));
    g_hero.held_bob_phase = FastAddRotations(g_hero.held_bob_phase, g_hero.held_bob_speed);
    offset[2] += FastSin(g_hero.held_bob_phase) * 0.02f;

    transform_vector(obj->position, offset, base_matrix);
    if (!hero_is_action_allowed())
        FastVecAdd(obj->position, obj->position, g_hero.motion.platform_carry);
    euler_to_matrix(mount_rotation, mount_data + 0x10);
    multiply_matrix3x3(obj->rot_rows, base_matrix, mount_rotation);
    mat_get_euler_angles(obj->rot_rows, obj->rot);
    mat_build_rotation_from_angles(((float *)g_hero.view_quat), obj->rot);

    if (g_hero.item_mode_blend < 1.0f) {
        math_step_value_toward_target(&g_hero.item_mode_blend, &g_hero.item_mode_blend_vel, 1.0f,
                      g_hero_item_time_scale * PER_SEC(1), g_hero_item_step_scale * PER_SEC_SQ(1),
                      g_hero_item_time_scale * PER_SEC(1));
        matrix_mul_vec3(point, ((float *)g_hero.view_offset), ((Hero *)&g_hero));
        FastVecAdd(point, point, g_hero.motion.pos);
        lerp_vector(obj->position, point, obj->position, g_hero.item_mode_blend);
        mat_build_rotation_from_angles(a, obj->rot);
        quaternion_nlerp(blended_quat, ((float *)g_hero.view_start_quat), a, g_hero.item_mode_blend);
        quaternion_to_rotation_basis(blended_quat, obj->rot_rows);
    }

    obj->in_view = 1;
    obj->flags &= ~1;
    refresh_moby_spatial_bounds(obj);

    if ((g_level_frame_count_l00[0] ^ 1) & 1) {
        scale = 0.0009765625f;
        height = obj->bsphere[3] * scale;
        FastVecScale(point, obj->bsphere, scale);
        vec_scale_to_length(a, obj->rot_rows[1], height * -1.2f);
        FastVecAdd(a, a, point);
        if (CollLine((char *)g_camera_l00.pos, a, 0, (int)g_hero.moby, 0)) {
            target = (g_hero.held_offset - height) + fast_vec_dist(g_coll_hit_position_l00, point);
            g_hero.held_offset_goal = target;
            if (target > 0.0f)
                g_hero.held_offset_goal = 0.0f;
            else if (target < -1.5f)
                g_hero.held_offset_goal = -1.5f;
        } else {
            g_hero.held_offset_goal = 0;
        }
    }

    math_step_value_toward_target(&g_hero.held_offset, &g_hero.held_offset_vel, g_hero.held_offset_goal,
                  PER_SEC_SQ(15), PER_SEC_SQ(15), PER_SEC(5));
    copy_matrix3x4(g_hero.basis, base_matrix);
    qcopy_nc((VecQuad *)g_hero.facing, base_matrix);
    qcopy_nc((VecQuad *)g_hero.held_pose_rot, g_camera_l00.rot);

    allowed = hero_is_action_allowed();
    if (allowed)
        g_hero.items[0].button_mask |= 5;
    if (obj->update)
        obj->update(obj);
    if (allowed)
        (int)g_hero.items[0].button_mask &= ~5;
}

/* hero_update_collection_progress */
extern PlayerStats g_player_stats __attribute__((sda));
extern unsigned char g_collection_progress_flags[] MACRO_ADDR;
extern int g_scene_trigger_flag_l00;
extern unsigned short g_subtitle_history __attribute__((section(".data")));
extern int g_help_entry_state[];
extern int g_menu_choice_table[] MACRO_ADDR;
extern unsigned char g_item_owned_flags[] MACRO_ADDR;


extern int math_sum_table_entries_under_limit(int *, int *, int *);
extern void effect_controller_spawn(void);
extern void gfx_set_screen_pair_run_effect(int, int);
extern void menu_advance_chain_entry(int);
extern int g_frame_l00_counter_sda __attribute__((sda));

/* Returns 1 for item ids 12, 14, 17, 18 and 53, which count as unlocked or owned one step
   earlier than other items. */
static inline int special(int item)
{
    int is_special = 0;

    switch (item) {
    case 12:
    case 14:
    case 17:
    case 18:
    case 53:
        is_special = 1;
        break;
    }
    return is_special;
}

/* Returns 1 if the item's table entry is in state 2 or higher, or in state 1 for one of the
   special ids. */
static inline int unlocked(WeaponRow *entry, int item)
{
    if (entry->level >= 2 || (entry->level == 1 && special(item)))
        return 1;
    return 0;
}

/* Returns 1 if the item exists and counts at least two chain entries after the head, or one for
   the special ids. */
static inline int owned(int item)
{
    if ((&g_weapon_table_l00[g_item_slot_to_record[item]])->is_weapon) {
        int chain_count = menu_count_chain_entries_after_head(item);
        if (chain_count >= 2 || (chain_count == 1 && special(item)))
            return 1;
    }
    return 0;
}

/* Checks the player's weapons and gadgets each frame: updates the item count, plays the unlock effects, and gives the final reward once everything is collected. */
void hero_update_collection_progress(void)
{
    int count, item, j, all_complete;

    if ((g_level_frame_count_l00[0] & 15) == 1 && g_level_frame_count_l00[0] != 1)
        return;
    count = 4;
    {
        int *progress_table = ((int *)&g_hero.level_experience);
        math_sum_table_entries_under_limit(progress_table, progress_table - 1, &count);
    }
    for (j = 0; j < 10; j++)
        if (g_collection_progress_flags[j])
            count++;
    if (*(int *)g_player_stats.unk_000 != count) {
        if (g_frame_l00_counter_sda >= 11 && *(int *)g_player_stats.unk_000 < count) {
            if (!g_subtitle_history)
                hud_queue_hint_message(0x9A9, 0);
            effect_controller_spawn();
            module_l00_call_handler_with_arg_4(0x168);
            msg_box_show_short_text_id(0x1235, -1);
            snd_play_from_global_bank(6, 0, 0);
        }
        g_hero.health.hp = count;
        *(int *)g_player_stats.unk_000 = count;
    }

    for (item = 0; item < 56; item++) {
        if ((&g_weapon_table_l00[g_item_slot_to_record[item]])->level) {
            if (!flag_is_byte_set())
                continue;
            if (menu_count_chain_entries_after_head(item) == 1)
                continue;
        }
        {
            WeaponRow *entry = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[item]];
            int is_state_3 = 0;
            if (entry->is_weapon)
                is_state_3 = entry->level == 3;
            if (is_state_3)
                continue;
        }
        if (menu_count_chain_entries_after_head(item) <= 0)
            continue;
        {
            WeaponRow *entry = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[item]];
            if ((g_help_entry_state[item] >> 5) < entry->xp_next || entry->xp_next <= 0)
                continue;
            if (item == 31 || item == 9 || item == 45) {
                gfx_set_screen_pair_run_effect(item, (&g_weapon_table_l00[g_item_slot_to_record[item]])->next_row);
                continue;
            }
            if (g_hero.items[0].item_id == item) {
                if (!g_hero.grounded_frames)
                    continue;
                if (g_menu_choice_table[entry->slot] != item)
                    continue;
                gfx_set_screen_pair_run_effect(item, entry->next_row);
                continue;
            }
        }
        if (flag_is_byte_set()) {
            WeaponRow *entry = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[item]];
            if (!entry->is_weapon)
                continue;
            if (unlocked(entry, item)) {
                if (owned(item)) {
                    menu_advance_chain_entry(item);
                    help_show_message_for_id(item);
                }
            }
        } else {
            menu_advance_chain_entry(item);
            help_show_message_for_id(item);
        }
    }

    if ((g_level_frame_count_l00[0] & 127) || *(unsigned char *)((u8 *)&g_player_stats + 0x7A))
        return;
    all_complete = 1;
    for (item = 0; item < 56; item++) {
        int exists = (&g_weapon_table_l00[g_item_slot_to_record[item]])->is_weapon;
        if (exists && item == 10)
            continue;
        if (exists && item == 9)
            continue;
        if (exists) {
            if (!g_item_owned_flags[item]) {
                all_complete = 0;
                break;
            }
            if (item == 14 || item == 12 || item == 17 || item == 18 || item == 53)
                continue;
            if (menu_count_chain_entries_after_head(item) <= 0)
                continue;
            if (!(&g_weapon_table_l00[g_item_slot_to_record[item]])->level) {
                all_complete = 0;
                break;
            }
        }
    }
    if (all_complete && !*(unsigned char *)((u8 *)&g_player_stats + 0x7A)) {
        *(unsigned char *)((u8 *)&g_player_stats + 0x7A) = 1;
        snd_play_from_global_bank(1, 0, 0);
        msg_box_show_short_text_id(0x1233, -1);
        g_scene_trigger_flag_l00 = 1;
    }
}
