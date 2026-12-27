#include "common.h"
#include "missions.h"
#include "pvars/siberius_ship.h"
#include "structs/level_chunks.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "vector_math.h"
#include "moby_classes.h"
#include "structs/camera.h"

#include "structs/music.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby.h"
extern void path_compute_centers_and_radii(void *);
extern void flag_block_clear(void *);
extern void ship_start_chain_pal(void *);
extern void ship_start_second_phase_pal(void *, int);
extern void ship_move_riders_along_path_pal(void *);
extern void ship_run_sequence_events_pal(void *);
extern void ship_update_attached_parts_pal(void *);
extern void boss_enter_second_phase_pal(void *);
extern float math_approach_target_with_direction_mode(void *, void *, float, float, float, float, int);
extern void level_load_chunk_pal(int, int);
extern void hero_reset_position_and_direction_pal(void *, void *, int, int);
extern int g_ship_update_pending_flag __attribute__((sda));
extern LevelChunks g_level_chunks_l07 NOT_SDA;
extern int g_ship_update_done_flag;
extern u8 g_visited_tabora;
extern int g_current_map_index;
extern u8 g_saved_mission_flags[];
extern float g_black_fade_l07;
extern CameraSystem g_camera_l07;
extern float g_ship_fade_seconds_param __attribute__((sda));
extern float g_ship_approach_minutes_param __attribute__((sda));
extern float g_ship_roll_approach_rate __attribute__((sda));
extern float g_ship_roll_lerp_start __attribute__((sda));
extern float g_ship_angular_speed_deg __attribute__((sda));
extern float g_ship_velocity_z_param __attribute__((sda));
extern float g_ship_local_offset_vecs[2] __attribute__((sda));
extern struct {
    s16 f0;
    s16 f2;
    int f4;
} D_L07_001B2024;

/* Main update for the Siberius ship objects (moby classes 4569 to 4573): starts them, runs the ride along the path, and plays the final crash sequence (PAL: 50 Hz timings). */
void siberius_ship_update_pal(Moby *ship)
{
    Vec4 saved_pos, saved_rot, v, w, x, y;
    SiberiusShipVars *vars = ship->pvars;
    float bounce_speed, spin, offset_x, fade_state;
    int i;

    if (!vars)
        return;

    switch (ship->state) {
    case 0:
        ship->flags |= MOBY_HIDDEN;
        ship->in_view = 0;
        path_compute_centers_and_radii(ship);
        vars->sound = -1;
        if (vars->pathid == -1) {
            if (ship->oclass == MOBY_CLASS_SIBERIUS_SHIP)
                moby_set_state(ship, 3, -1);
            else
                moby_set_state(ship, 4, -1);
        } else {
            ship->update_dist = 255;
            flag_block_clear(ship);
            ship_start_chain_pal(ship);
            moby_set_state(ship, 2, -1);
        }
        break;
    case 2:
        if (g_ship_update_pending_flag) {
            g_ship_update_pending_flag = 0;
            ship_start_second_phase_pal(vars->target_100, vars->mode);
        }
        if (g_level_chunks_l07.current) {
            moby_set_state(ship, 1, -1);
            vars->sound_id = PlayMobySound(2, 4, ship);
            vars->tilt_goal = 6.0f;
        }
        break;
    case 1:
        g_hero.quick_drops = 1;
        g_ship_update_done_flag = 1;
        ship_move_riders_along_path_pal(ship);
        ship_run_sequence_events_pal(ship);
        break;
    case 3:
        if (moby_enters_state(ship))
            PlayMobySound(1, 0, ship);
        ship_update_attached_parts_pal(ship);
        if (g_visited_tabora || MISSION_IS_DONE(ship->mission)) {
            ship_update_attached_parts_pal(ship);
            ship->flags |= MOBY_NO_UPDATE;
            break;
        }
        if (g_hero.ground_moby == ship) {
            if (vars->hatch_angle >= 0.5f)
                PlayMobySound(1, 0, ship);
            math_approach_target_with_direction_mode(&vars->hatch_angle, &vars->hatch_velocity, -1.0f, PAL_ACCEL(DEG_PER_SEC(6)),
                          PAL_ACCEL(DEG_PER_SEC(6)), PAL_SPEED(PER_SEC(DEG(360))), 0);
            if (vars->hatch_angle <= -1.0f) {
                timer_start_countdown(1, 8.0f);
                if (g_black_fade_l07 >= 1.0f) {
                    saved_pos.q = 0;
                    saved_rot.q = 0;
                    saved_pos.f[0] = 191.58f;
                    saved_pos.f[1] = 501.15f;
                    saved_pos.f[2] = 457.69f;
                    saved_rot.f[2] = PI;
                    level_load_chunk_pal(1, 0);
                    hero_reset_position_and_direction_pal(&saved_pos, &saved_rot, 0, 1);
                }
            }
        } else {
            math_approach_target_with_direction_mode(&vars->hatch_angle, &vars->hatch_velocity, 0.5f, PAL_ACCEL(DEG_PER_SEC(6)),
                          PAL_ACCEL(DEG_PER_SEC(6)), PAL_SPEED(PER_SEC(DEG(360))), 0);
        }
        break;
    case 5:
        if (vars->engine_scale >= 1.0f && g_black_fade_l07 >= 1.0f) {
            if (g_music_state.secondary.state != STREAM_READY || g_music_state.secondary.track >= 6000)
                break;
            g_camera_l07.follow.black_fade_hold = 0;
            snd_resume_music_stream();
        }
        saved_pos.q = *(VecQuad *)ship->position;
        saved_rot.q = *(VecQuad *)ship->rot;
        if (vars->engine_scale > 0.0f) {
            math_step_value_toward_target(ship->position, &vars->fly_height, 400.0f, 0.0f, g_ship_approach_minutes_param * PAL_ACCEL(PER_SEC_SQ(1)),
                          g_ship_fade_seconds_param * PAL_SPEED(PER_SEC(1)));
            vars->engine_scale = (ship->position[0] - 400.0f) * 0.014285714f;
            ship->rot[2] = math_lerp_float(g_ship_roll_lerp_start, 0.0f, vars->engine_scale);
            ship->rot[0] = math_lerp_float(0.7853975f, 0.0f, vars->engine_scale);
            ship->position[2] = 213.0f - vars->engine_scale * 3.0f;
        } else if ((fade_state = g_black_fade_l07) == 0.0f) {
            matrix_mul_vec3(&v, g_ship_local_offset_vecs, ((float *)ship->rot_rows[0]));
            vars->roll_speed += ship->rot[0] * PAL_ACCEL(DEG_PER_SEC_SQ(15)) + PAL_ACCEL(DEG_PER_SEC_SQ(15));
            ship->rot[0] += vars->roll_speed;
            if (ship->rot[0] > (PI / 2)) {
                ship->rot[0] = (PI / 2);
                bounce_speed = math_fabs(vars->roll_speed);
                if (bounce_speed < PAL_SPEED(DEG_PER_SEC(2)))
                    timer_start_countdown(1, 12.0f);
                else
                    vars->roll_speed *= -0.333f;
                if (!vars->has_bounced) {
                    g_camera_l07.shake[0].frames_max = 0;
                    g_camera_l07.shake[2].frames = 75;
                    g_camera_l07.shake[2].amplitude = 0.02f;
                    vars->has_bounced = 1;
                }
            }
            euler_rotation_basis(((float *)ship->rot_rows[0]), ship->rot);
            matrix_mul_vec3(&w, g_ship_local_offset_vecs, ((float *)ship->rot_rows[0]));
            FastVecSub(&v, &w, &v);
            FastVecSub(ship->position, ship->position, &v);
        } else if (fade_state >= 1.0f) {
            boss_enter_second_phase_pal(ship);
            break;
        }

        g_weapon_wheel_slot_seven_l07.f4 = 1;
        ApproachValue(&vars->height_offset, 1.0f, g_ship_roll_approach_rate * PAL_ACCEL(PER_SEC_SQ(1)));
        offset_x = vars->fly_height + vars->height_offset;
        if (offset_x > 0.0f)
            offset_x = 0.0f;
        v.q = *(VecQuad *)g_camera_l07.pos;
        v.f[0] += offset_x;
        v.f[2] += g_ship_velocity_z_param * PAL_SPEED(PER_SEC(1));
        cam_set_pose_position(&v);

        qzero_nc(&w);
        x.q = *(VecQuad *)ship->position;
        x.f[2] += 6.0f;
        w.f[2] = fast_arc_tan(ship->position[0] - g_camera_l07.pos[0], ship->position[1] - g_camera_l07.pos[1]);
        w.f[1] = fast_arc_tan(vec_distance_xy(&x, g_camera_l07.pos), g_camera_l07.pos[2] - x.f[2]);
        w.f[0] = g_ship_angular_speed_deg * DEG(1);
        cam_set_pose_rotation(&w);

        moby_build_matrix(ship);

        spin = vars->engine_scale * PAL_SPEED(DEG_PER_SEC(150)) + 0.010471977f;
        for (i = 0; i < 8; i++)
            *(float *)((u8 *)vars + 0x15B4 + i * 0x20) = FastAddRotations(*(float *)((u8 *)vars + 0x15B4 + i * 0x20), spin);

        FastVecSub(&y, ship->position, &saved_pos);
        moby_ride_from_poses(&vars->ride, &y, &saved_rot, ship->rot);
        break;
    }
}
