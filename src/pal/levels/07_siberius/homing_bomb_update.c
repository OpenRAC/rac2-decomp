#include "include_asm.h"

#include "common.h"
#include "pvars/homing_bomb.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern f32 func_2E5318(f32 a, f32 b);
extern f32 func_2E4918(f32 a, f32 b);
extern f32 g_unused_float_param __attribute__((sda));
extern u8 *g_moby_l07_array __attribute__((sda));
extern u8 *func_2CD050(s32 a);
extern s32 func_312FA8(u8 *a, s32 b, s32 c);
extern f32 func_313008(u8 *a, s32 b);
extern f32 g_boss_cam_distance __attribute__((sda));
extern f32 g_boss_cam_height __attribute__((sda));
extern u32 g_boss_screen_color __attribute__((sda));
extern f32 g_bomb_scale __attribute__((sda));
extern f32 g_beam_fade_in_rate __attribute__((sda));
extern f32 g_beam_fade_out_rate __attribute__((sda));
extern f32 g_beam_spin_rate __attribute__((sda));
extern f32 ApproachValue(f32 *value, f32 target, f32 step);
extern void moby_set_state(u8 *a, u8 b, s32 c);
extern f32 FastAddRotations(f32 a, f32 b);
extern s32 coll_cast_object_line(void *a, void *b, void *c, s32 d, f32 e, f32 f, s32 g, s32 h, s32 i);
extern f32 g_hero_reset_offset_z;
extern u8 g_hero_l07_reset_position __attribute__((sda));
extern u16 **g_group_l07_id_lists;
extern u8 *g_joint_record_table;
extern u8 *g_matrix_l07_record_table;
extern s32 g_ship_phase_state;
extern u8 *cam_alloc_override_slot(s32);
extern f32 func_2E49C8(f32 a, f32 b);
extern f32 func_2E5360(f32 a, f32 b);
extern f32 g_aim_yaw_turn_accel __attribute__((sda));
extern f32 g_aim_yaw_max_turn_speed __attribute__((sda));
extern u8 *g_world_info __attribute__((nosda));
extern u8 *g_snowfall_target_moby MACRO_ADDR;
extern u8 g_aim_yaw_init_flag;
extern u32 g_frame_l07_counter MACRO_ADDR;
extern f32 fast_vec_dist(u8 *a, u8 *b);
extern f32 g_bomb_scale __attribute__((sda));
extern char g_hero_position_block[];
extern u8 *g_hit_object_list[];
extern int coll_process_hit(void *, float, int, char *, void *);
extern int snd_play_from_class_bank(int, int, char *, int);
extern int coll_sweep_from_object(char *, char *, int, float, float, float, int, int, int);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern char *part_spawn_blast_effect_moby_pal(char *, char *, char *, float);
extern void homing_bomb_tick_fuse_pal(u8 *a);
extern void homing_bomb_move_to_target_pal(u8 *self, float *target);
extern void part_spawn_falling_puff_pal(u8 *a0);

/* Updates the homing bomb: it flies toward the player and, when it touches something, explodes with a sound and damage, then waits to be reset. */
void homing_bomb_update_pal(Moby *moby)
{
    HomingBombVars *vars;
    u8 *hit_ptr;
    char *position;
    char *tuning;
    f32 direction[4];
    s32 hit_count, hit_index;

    vars = moby->pvars;
    if (moby->state != 1)
        homing_bomb_tick_fuse_pal(moby);
    switch (moby->state) {
    case 2:
        moby->scale = moby->pclass->scale * g_bomb_scale;
        homing_bomb_move_to_target_pal(moby, &g_hero.motion);
        part_spawn_falling_puff_pal(moby);
        hit_count = coll_process_hit(moby->position, 0.333f, 0, (char *)moby, 0);
        if (hit_count > 0) {
            hit_ptr = (u8 *)g_hit_object_list;
            for (hit_index = hit_count; hit_index != 0; hit_index--, hit_ptr += 4) {
                u8 *hit = *(u8 **)hit_ptr;
                if (hit == moby)
                    continue;
                if (hit != moby->parent)
                    moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        snd_play_from_class_bank(6, 0, (char *)moby, 0xE5F);
        position = moby->position;
        coll_sweep_from_object((char *)moby, position, 0x10000, 6.0f, 5.0f, 1.0f, 0, 1, 0);
        coll_sweep_from_object((char *)moby, position, 1, 4.0f, (f32)vars->info.damage, 1.0f, 0, 1, 0);
        FastVecSub(direction, g_hero_position_block, position);
        vec_scale_to_length(direction, direction, 1.0f);
        part_spawn_blast_effect_moby_pal((char *)moby, position, (char *)direction, 0.0f);
        tuning = g_hero_position_block - 0x140;
        *(f32 *)(tuning + 0x180) = 0.1f;
        *(s32 *)(tuning + 0x188) = 0x4B;
        *(f32 *)(tuning + 0x160) = 0.2f;
        *(s32 *)(tuning + 0x168) = 0x32;
        *(s32 *)(tuning + 0x16C) = 0;
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby_set_state(moby, 1, -1);
        break;
    }
}
