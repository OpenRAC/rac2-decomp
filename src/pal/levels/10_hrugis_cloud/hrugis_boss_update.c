#include "common.h"
#include "units.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/flight_motion.h"
#include "pvars/hrugis_cloud_boss.h"


extern void hrugis_boss_init_pal(u8 *);
extern void hrugis_init_group_states(u8 *);
extern void hrugis_release_group_effects(u8 *);
extern u8 *SpawnAttachedObject(u8 *,s32);
extern s32 hrugis_get_boss_difficulty(void);
extern void hrugis_update_sway_speed_pal(u8 *);
extern void hrugis_play_carried_flash_pal(u8 *);
extern void part_spawn_smoke_puff_pal(u8 *,s32,f32);
extern void part_spawn_dark_smoke_radius_pal(u8 *,s32,f32);
extern char *moby_spawn_large_explosion_pal(void *,s32,f32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
extern void hrugis_launch_child_on_curve_pal(u8 *);
extern void *energy_strip_create_pal(void *,void *,s32,s32,u32,u32,f32,s32,s32,f32,f32,f32);
extern Moby *g_moby_pool_start_l10 MACRO_ADDR;
extern f32 g_boss_time_limit __attribute__((sda));
extern s32 g_hover_turret_destroyed __attribute__((sda));
extern s32 g_hover_turret_repaired __attribute__((sda));
extern f32 g_boss_step_rate MACRO_ADDR;

/* Updates the Hrugis boss each frame: moves it along its curve, launches children, checks the hero and the time limit (PAL copy of hrugis_boss_update). */
void hrugis_boss_update_pal(Moby *moby) {
    Vec4 up;
    Vec4 probe;
    Vec4 oldpos;
    Vec4 delta;
    Vec4 tail_a, tail_b;
    Vec4 beam_start_a, beam_start_b;
    Vec4 beam_end_a, beam_end_b;
    HrugisCloudBossVars *vars = moby->pvars;
    FlightMotion *motion_data;
    u8 *child;
    s32 hit, i;
    f32 distance, curve_t;
    u8 *child_pos;
    Moby *bank;

    up.q = 0;
    up.f[2] = 1.0f;
    hit = moby_process_collision_hit(moby, 1, 1, 1);
    moby_check_player_in_view_and_range(moby, 1, 32.0f);
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        vars->curve_fraction = 1.0f;
        if (!state_get_stored_pointer_value())
            return;
        hrugis_boss_init_pal(moby);
        if (vars->unk_2B4)
            space_add_enemy_kind(moby, hrugis_init_group_states, 0, hrugis_release_group_effects);
        g_hover_turret_destroyed = 0;
        g_hover_turret_repaired = 0;
        g_boss_step_rate = 1.0f / (g_boss_time_limit * 50.0f);
        break;
    case 1:
        if (!vars->list_2C0)
            vars->list_2C0 = SpawnAttachedObject(moby, 1);
        if (!vars->list_2C4)
            vars->list_2C4 = SpawnAttachedObject(moby, 0);
        g_boss_time_limit = IntToFloat(hrugis_get_boss_difficulty()) * 2.5f + 30.0f;
        if (g_boss_time_limit > 60.0f)
            g_boss_time_limit = 60.0f;
        motion_data = moby_get_flight_motion(moby);
        if (vars->target_sphere != -1) {
            motion_data->wants_side_offset = 1;
            bank = g_moby_pool_start_l10;
            *(u8 **)(&motion_data->target) = (unsigned char *)&bank->bsphere[vars->target_sphere * 64];
        }
        hrugis_update_sway_speed_pal(moby);
        moby->rot[2] = FastAddRotations(moby->rot[2], vars->turn_rate);
        vars->bob_angle = FastAddRotations(vars->bob_angle, vars->bob_rate);
        ((Vec4 *)moby->position)->f[2] = FastSin(vars->bob_angle) * 4.0f + vars->home_height;
        distance = fast_vec_dist(*(u8 **)(&motion_data->target) + 0x10, moby->position);
        qcopy(&probe, moby->position);
        probe.f[3] = moby->bsphere[3] * 0.00097656f;
        if (fast_bsphere_check(&probe, 64.0f) != -1 && distance >= 24.0f)
            hrugis_play_carried_flash_pal(moby);
        fast_dec_word_timer(&vars->fire_delay);
        if (vars->info.health < 25.0f)
            part_spawn_smoke_puff_pal(moby, 0, math_random_float_range(2.0f, 3.0f));
        if (vars->info.health < 15.0f)
            part_spawn_dark_smoke_radius_pal(moby, 0, math_random_float_range(1.8f, 2.8f));
        if (!hit)
            break;
        moby_spawn_large_explosion_pal(vars->list_2C0->position, 0, 1.0f, 50, 30, 30, 30, 40, 1, 1, 1, 0);
        moby_spawn_large_explosion_pal(vars->list_2C4->position, 0, 1.0f, 50, 30, 30, 30, 40, 1, 1, 0, 0);
        moby_detach_manipulator(vars->list_2C0, &vars->part_2F0);
        moby_detach_manipulator(vars->list_2C0, &vars->part_330);
        moby_detach_manipulator(vars->list_2C4, &vars->part_370);
        moby_detach_manipulator(vars->list_2C4, &vars->part_3B0);
        vars->part_2F0.attached = 0;
        vars->part_330.attached = 0;
        vars->part_370.attached = 0;
        vars->part_3B0.attached = 0;
        child = ((HrugisCloudBossVars *)vars->list_2C0->pvars)->blocks.move;
        if (child)
            DeleteMoby(child);
        child = ((HrugisCloudBossVars *)vars->list_2C4->pvars)->blocks.move;
        if (child)
            DeleteMoby(child);
        DeleteMoby(vars->list_2C0);
        DeleteMoby(vars->list_2C4);
        vars->list_2C0 = 0;
        vars->list_2C4 = 0;
        vars->curve_fraction = 0;
        moby->state = 2;
        hrugis_launch_child_on_curve_pal(moby);
        break;
    case 2:
        hrugis_update_sway_speed_pal(moby);
        moby->rot[2] = FastAddRotations(moby->rot[2], vars->turn_rate);
        vars->bob_angle = FastAddRotations(vars->bob_angle, vars->bob_rate);
        ((Vec4 *)moby->position)->f[2] = FastSin(vars->bob_angle) * 4.0f + vars->home_height;
        if (vars->childpos) {
            motion_data = moby_get_flight_motion(vars->childpos);
            if (!motion_data->is_active) {
                vars->timer = 500;
                vars->childpos = 0;
                break;
            }
            vars->curve_angle += vars->turn_speed;
            if (vars->curve_angle > PI) {
                curve_t = g_boss_step_rate;
                vars->curve_angle = PI;
                vars->curve_fraction += curve_t;
            }
            child_pos = vars->childpos->position;
            qcopy(&oldpos, child_pos);
            curve_t = (FastCos(vars->curve_angle - PI) + 1.0f) * 0.5f;
            math_interpolate_cubic_vector_l00(child_pos, vars->segment_start, vars->segment_end, vars->previous, vars->point, curve_t);
            FastVecSub(&delta, vars->childpos->position, &oldpos);
            if (FastVecLength(&delta) >= 0.0001f) {
                vec_scale_to_length(vars->childpos->rot_rows[0], &delta, 1.0f);
                ((Vec4 *)(vars->childpos->rot_rows[0]))->i[3] = 0;
                FastVecCross(((void *)vars->childpos) + 0xD0, vars->childpos->rot_rows[0], &up);
                ((Vec4 *)(((void *)vars->childpos) + 0xD0))->i[3] = 0;
                vec_scale_to_length(((void *)vars->childpos) + 0xD0, ((void *)vars->childpos) + 0xD0, 1.0f);
                FastVecCross(((void *)vars->childpos) + 0xE0, ((void *)vars->childpos) + 0xD0, vars->childpos->rot_rows[0]);
                ((Vec4 *)(((void *)vars->childpos) + 0xE0))->i[3] = 0;
            } else {
                moby_transform_joint_to_world(vars->childpos, 0, &tail_a);
                moby_transform_joint_to_world(vars->childpos, 1, &tail_b);
                moby_transform_joint_to_world(vars->childpos, 2, &beam_start_a);
                moby_transform_joint_to_world(vars->childpos, 3, &beam_start_b);
                FastVecSub(&beam_end_a, &beam_start_a, &tail_a);
                FastVecSub(&beam_end_b, &beam_start_b, &tail_b);
                vec_scale_to_length(&beam_end_a, &beam_end_a, 4.0f);
                vec_scale_to_length(&beam_end_b, &beam_end_b, 4.0f);
                FastVecAdd(&beam_end_a, &beam_start_a, &beam_end_a);
                FastVecAdd(&beam_end_b, &beam_start_b, &beam_end_b);
                energy_strip_create_pal(&beam_start_a, &beam_end_a, 2, 0, 0x7F7F7F, 0xFF1010, 0.5f, 70, 70, 0.2f, 0.402f, 1.12225f);
                energy_strip_create_pal(&beam_start_b, &beam_end_b, 2, 0, 0x7F7F7F, 0xFF1010, 0.5f, 70, 70, 0.2f, 0.402f, 1.12225f);
            }
            for (i = 0; i < 16; i++) {
                math_interpolate_cubic_vector_l00(&tail_a, vars->segment_start, vars->segment_end, vars->previous, vars->point, IntToFloat(i) * 0.0625f);
                math_interpolate_cubic_vector_l00(&tail_b, vars->segment_start, vars->segment_end, vars->previous, vars->point, IntToFloat(i + 1) * 0.0625f);
            }
            if (vars->curve_fraction >= 1.0f) {
                vars->timer = 0;
                moby->state = 1;
                space_enemy_reset(vars->childpos);
                vars->curve_fraction = 1.0f;
                vars->childpos = 0;
                motion_data = moby_get_flight_motion(moby);
                ((Vec4 *)&vars->info.health)->f[0] = (f32)*(s32 *)(&motion_data->max_health);
                g_hover_turret_repaired = 1;
            }
        } else if (fast_dec_word_timer(&vars->timer)) {
            hrugis_launch_child_on_curve_pal(moby);
        }
        if (vars->curve_fraction <= 0.5f)
            part_spawn_dark_smoke_radius_pal(moby, 0, math_random_float_range(1.9f, 2.25f) - vars->curve_fraction);
        if (vars->curve_fraction <= 0.75f)
            part_spawn_smoke_puff_pal(moby, 0, math_random_float_range(2.0f, 3.0f) - vars->curve_fraction);
        break;
    }
    hrugis_update_sway_speed_pal(moby);
}
