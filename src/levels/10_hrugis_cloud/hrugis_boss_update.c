#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "structs/flight_motion.h"
#include "pvars/hrugis_cloud_boss.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"


/* hrugis_boss_update needs -fstrict-aliasing and -g (config/cflags.txt). With strict aliasing retail
   can load the table base g_moby_pool_base ahead of the reload at 0x2B0: a pointer load cannot alias the
   int store before it. Accesses through RAC1's Vec4 union have alias set 0, so they keep their order
   against everything: the zeroed vector, the moby's position and rotation rows, and the field at
   0x180. -g supplies the two nops before div.s. */

/* As RAC1's include/vector.h. */

extern void hrugis_boss_init(u8 *);
extern void hrugis_init_group_states(u8 *);
extern void hrugis_release_group_effects(u8 *);
extern u8 *SpawnAttachedObject(u8 *,s32);
extern s32 hrugis_get_boss_difficulty(void);
extern void hrugis_update_sway_speed(u8 *);
extern void hrugis_play_carried_flash(u8 *);
extern void part_spawn_smoke_puff(u8 *,s32,f32);
extern void part_spawn_dark_smoke_radius(u8 *,s32,f32);
extern void *part_spawn_shockwave_burst(void *,s32,f32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
extern void hrugis_launch_child_on_curve(u8 *);
extern void *CreateEnergyStrip(void *,void *,s32,s32,u32,u32,f32,s32,s32,f32,f32,f32);
extern u8 *g_moby_pool_base MACRO_ADDR;
extern f32 g_boss_time_limit __attribute__((sda));
extern s32 g_boss_flag_a __attribute__((sda));
extern s32 g_boss_flag_b __attribute__((sda));
extern f32 g_boss_step_rate MACRO_ADDR;
/* Update of the Hrugis boss moby. It floats and bobs, carries two objects and throws out
   smoke. When it is hit it drops them and sends a child flying along a curve at the player,
   then waits for it to land. */
void hrugis_boss_update(Moby *moby) {
    Vec4 up;
    Vec4 probe;
    Vec4 oldpos;
    Vec4 delta;
    Vec4 tail_a, tail_b;
    Vec4 beam_start_a, beam_start_b;
    Vec4 beam_end_a, beam_end_b;
    HrugisCloudBossVars *pvars = moby->pvars;
    FlightMotion *motion_data;
    u8 *child;
    s32 hit, i;
    f32 distance, curve_t;
    u8 *child_pos, *bank;

    up.q = 0;
    up.f[2] = 1.0f;
    hit = moby_process_collision_hit(moby, 1, 1, 1);
    moby_check_player_in_view_and_range(moby, 1, 32.0f);
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        pvars->unk_2E0 = 1.0f;
        if (!state_get_stored_pointer_value())
            return;
        hrugis_boss_init(moby);
        if (pvars->unk_2B4)
            level_append_object(moby, hrugis_init_group_states, 0, hrugis_release_group_effects);
        g_boss_flag_a = 0;
        g_boss_flag_b = 0;
        g_boss_step_rate = 1.0f / (g_boss_time_limit * 60.0f);
        break;
    case 1:
        if (!pvars->list_2C0)
            pvars->list_2C0 = SpawnAttachedObject(moby, 1);
        if (!pvars->list_2C4)
            pvars->list_2C4 = SpawnAttachedObject(moby, 0);
        g_boss_time_limit = IntToFloat(hrugis_get_boss_difficulty()) * 2.5f + 30.0f;
        if (g_boss_time_limit > 60.0f)
            g_boss_time_limit = 60.0f;
        motion_data = moby_get_motion_data(moby);
        if (pvars->unk_2B0 != -1) {
            motion_data->wants_side_offset = 1;
            bank = g_moby_pool_base;
            *(u8 **)(&motion_data->target) = bank + (pvars->unk_2B0 << 8);
        }
        hrugis_update_sway_speed(moby);
        moby->rot[2] = FastAddRotations(moby->rot[2], pvars->unk_2CC);
        pvars->unk_2BC = FastAddRotations(pvars->unk_2BC, pvars->unk_2D0);
        ((Vec4 *)moby->position)->f[2] = FastSin(pvars->unk_2BC) * 4.0f + pvars->unk_2B8;
        distance = fast_vec_dist(*(u8 **)(&motion_data->target) + 0x10, moby->position);
        qcopy(&probe, moby->position);
        probe.f[3] = moby->bsphere[3] * 0.000976559997071f;
        if (fast_bsphere_check(&probe, 64.0f) != -1 && distance >= 24.0f)
            hrugis_play_carried_flash(moby);
        fast_dec_word_timer(&pvars->fire_delay);
        if (pvars->info.health < 25.0f)
            part_spawn_smoke_puff(moby, 0, math_random_float_range(2.0f, 3.0f));
        if (pvars->info.health < 15.0f)
            part_spawn_dark_smoke_radius(moby, 0, math_random_float_range(1.8f, 2.8f));
        if (!hit)
            break;
        part_spawn_shockwave_burst(((u8 *)pvars->list_2C0) + 0x10, 0, 1.0f, 50, 30, 30, 30, 40, 1, 1, 1, 0);
        part_spawn_shockwave_burst(((u8 *)pvars->list_2C4) + 0x10, 0, 1.0f, 50, 30, 30, 30, 40, 1, 1, 0, 0);
        moby_detach_manipulator(pvars->list_2C0, &pvars->part_2F0);
        moby_detach_manipulator(pvars->list_2C0, &pvars->part_330);
        moby_detach_manipulator(pvars->list_2C4, &pvars->part_370);
        moby_detach_manipulator(pvars->list_2C4, &pvars->part_3B0);
        ((u8 *)pvars)[0x2F1] = 0;
        ((u8 *)pvars)[0x331] = 0;
        ((u8 *)pvars)[0x371] = 0;
        ((u8 *)pvars)[0x3B1] = 0;
        child = *(u8 **)(*(u8 **)(((u8 *)pvars->list_2C0) + 0x68) + 0x18);
        if (child)
            DeleteMoby(child);
        child = *(u8 **)(*(u8 **)(((u8 *)pvars->list_2C4) + 0x68) + 0x18);
        if (child)
            DeleteMoby(child);
        DeleteMoby(pvars->list_2C0);
        DeleteMoby(pvars->list_2C4);
        pvars->list_2C0 = 0;
        pvars->list_2C4 = 0;
        pvars->unk_2E0 = 0;
        moby->state = 2;
        hrugis_launch_child_on_curve(moby);
        break;
    case 2:
        hrugis_update_sway_speed(moby);
        moby->rot[2] = FastAddRotations(moby->rot[2], pvars->unk_2CC);
        pvars->unk_2BC = FastAddRotations(pvars->unk_2BC, pvars->unk_2D0);
        ((Vec4 *)moby->position)->f[2] = FastSin(pvars->unk_2BC) * 4.0f + pvars->unk_2B8;
        if (pvars->childpos) {
            motion_data = moby_get_motion_data(pvars->childpos);
            if (!motion_data->is_active) {
                pvars->timer = 600;
                pvars->childpos = 0;
                break;
            }
            pvars->unk_2D4 += pvars->turn_speed;
            if (pvars->unk_2D4 > 3.1415927f) {
                curve_t = g_boss_step_rate;
                pvars->unk_2D4 = 3.1415927f;
                pvars->unk_2E0 += curve_t;
            }
            child_pos = ((u8 *)pvars->childpos) + 0x10;
            qcopy(&oldpos, child_pos);
            curve_t = (FastCos(pvars->unk_2D4 - 3.1415927f) + 1.0f) * 0.5f;
            math_l00_interpolate_cubic_vector(child_pos, pvars->segment_start, pvars->segment_end, pvars->previous, pvars->point, curve_t);
            FastVecSub(&delta, ((u8 *)pvars->childpos) + 0x10, &oldpos);
            if (FastVecLength(&delta) >= 0.0001f) {
                vec_scale_to_length(((u8 *)pvars->childpos) + 0xC0, &delta, 1.0f);
                ((Vec4 *)(((u8 *)pvars->childpos) + 0xC0))->i[3] = 0;
                FastVecCross(((u8 *)pvars->childpos) + 0xD0, ((u8 *)pvars->childpos) + 0xC0, &up);
                ((Vec4 *)(((u8 *)pvars->childpos) + 0xD0))->i[3] = 0;
                vec_scale_to_length(((u8 *)pvars->childpos) + 0xD0, ((u8 *)pvars->childpos) + 0xD0, 1.0f);
                FastVecCross(((u8 *)pvars->childpos) + 0xE0, ((u8 *)pvars->childpos) + 0xD0, ((u8 *)pvars->childpos) + 0xC0);
                ((Vec4 *)(((u8 *)pvars->childpos) + 0xE0))->i[3] = 0;
            } else {
                moby_transform_joint_to_world(pvars->childpos, 0, &tail_a);
                moby_transform_joint_to_world(pvars->childpos, 1, &tail_b);
                moby_transform_joint_to_world(pvars->childpos, 2, &beam_start_a);
                moby_transform_joint_to_world(pvars->childpos, 3, &beam_start_b);
                FastVecSub(&beam_end_a, &beam_start_a, &tail_a);
                FastVecSub(&beam_end_b, &beam_start_b, &tail_b);
                vec_scale_to_length(&beam_end_a, &beam_end_a, 4.0f);
                vec_scale_to_length(&beam_end_b, &beam_end_b, 4.0f);
                FastVecAdd(&beam_end_a, &beam_start_a, &beam_end_a);
                FastVecAdd(&beam_end_b, &beam_start_b, &beam_end_b);
                CreateEnergyStrip(&beam_start_a, &beam_end_a, 2, 0, 0x7F7F7F, 0xFF1010, 0.5f, 70, 70, 0.2f, 0.402000010014f, 1.1222499609f);
                CreateEnergyStrip(&beam_start_b, &beam_end_b, 2, 0, 0x7F7F7F, 0xFF1010, 0.5f, 70, 70, 0.2f, 0.402000010014f, 1.1222499609f);
            }
            /* Samples the flight curve in sixteen pieces; the results are not used. */
            for (i = 0; i < 16; i++) {
                math_l00_interpolate_cubic_vector(&tail_a, pvars->segment_start, pvars->segment_end, pvars->previous, pvars->point, IntToFloat(i) * 0.0625f);
                math_l00_interpolate_cubic_vector(&tail_b, pvars->segment_start, pvars->segment_end, pvars->previous, pvars->point, IntToFloat(i + 1) * 0.0625f);
            }
            if (pvars->unk_2E0 >= 1.0f) {
                pvars->timer = 0;
                moby->state = 1;
                moby_reset_action_state(pvars->childpos);
                pvars->unk_2E0 = 1.0f;
                pvars->childpos = 0;
                motion_data = moby_get_motion_data(moby);
                ((Vec4 *)&pvars->info.health)->f[0] = (f32)*(s32 *)(&motion_data->max_health);
                g_boss_flag_b = 1;
            }
        } else if (fast_dec_word_timer(&pvars->timer)) {
            hrugis_launch_child_on_curve(moby);
        }
        if (pvars->unk_2E0 <= 0.5f)
            part_spawn_dark_smoke_radius(moby, 0, math_random_float_range(1.9f, 2.25f) - pvars->unk_2E0);
        if (pvars->unk_2E0 <= 0.75f)
            part_spawn_smoke_puff(moby, 0, math_random_float_range(2.0f, 3.0f) - pvars->unk_2E0);
        break;
    }
    hrugis_update_sway_speed(moby);
}
