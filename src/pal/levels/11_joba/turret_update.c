/* turret_update_pal, the PAL copy of TurretUpdate: the same C, where the frame-based
 * delays, rates and speeds take their 50 Hz values and the barrel's fire test becomes
 * math_is_value_within_step_pal. -frac2-gcse-unsplit-edges gives the mount branches their shared address setup.
 */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/camera.h"
#include "game/particles.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "globals/l11_turret_muzzle_offset.h"
#include "globals/turret_beam_entry.h"
#include "structs/pad.h"
#include "structs/camera.h"
typedef struct {
 u8 pad0[0x10]; L11TurretMuzzleOffset unused; u8 pad20[0x20];
 s16 unk40, mount_delay; f32 pitch; s32 unk48, unk4C;
 u8 pad50[2]; s16 dismount_delay, barrel; u8 pad56[6];
 f32 rest_z, yaw_speed, pitch_speed; s32 beam, beam_frames;
 u8 matrix[0x40]; f32 aim[4]; u8 padC0[0x30]; s32 sound;
} TurretVars;
extern struct { u8 pad0[0x6c]; void *owner; u8 slots[0]; } g_sound_state __attribute__((nosda));
extern s32 g_enemy_freeze_flag __attribute__((nosda));
extern s32 g_hero_invert_flags[] __attribute__((sda));
extern s32 g_hero_l11_action_block_flag SDATA(D_L11_001A8FB4);
extern s32 D_L11_001A8FB4_block[] __asm__("D_L11_001A8FB4") __attribute__((sda));
extern PadState g_pad_state __attribute__((nosda));
extern f32 g_l11_turret_shot_radius __attribute__((sda)), g_l11_turret_shot_height_offset __attribute__((sda));
extern L11TurretMuzzleOffset g_l11_turret_muzzle_offset SDATA(D_L11_001B0CA0);
extern TurretBeamEntry g_turret_beam_table[];
extern CameraSystem g_camera_l11_state;
extern s32 math_is_value_within_step_pal(void *, f32);
extern char *robot_spawn_debris(void *, void *, void *, s32, f32);
extern void overlay_set_shared_flag(void);
extern void hud_add_moby_marker(void *, s32, s32, s32, s32, s32, f32, f32, f32);

/* Updates a turret the hero can climb into. While mounted it follows the hero's stick to turn
   and tilt the gun, fires shots with a beam, and lets the hero climb out again (PAL: 50 Hz
   timings). */
void turret_update_pal(Moby *moby) {
    L11TurretMuzzleOffset seat;
    L11TurretMuzzleOffset offset;
    L11TurretMuzzleOffset work;
    L11TurretMuzzleOffset shot;
    L11TurretMuzzleOffset muzzle;
    L11TurretMuzzleOffset dir;
    L11TurretMuzzleOffset rnd;
    TurretVars *vars;
    TurretBeamEntry *beam;
    float stick_length;
    float stick_y;
    float yaw;
    int frame;
    int i;
    int invert;

    vars = (TurretVars *)moby->pvars;
    if (g_enemy_freeze_flag || moby->state == 6) return;
    moby->flags &= ~4;
    moby_transform_joint_to_world(moby, 3, &seat);
    seat.unk_000[2] += 0.4f;
    if (moby->state >= 4) {
        if (FastDecTimer(&vars->mount_delay) != 0 && moby->command == 1 &&
            g_hero.state.control_mode != HERO_MODE_DYING && g_hero.state.control_mode != HERO_MODE_HURT && g_hero.state.current != HERO_STATE_DYING && g_hero_l11_action_block_flag == 0) {
            qcopy_nc((L11TurretMuzzleOffset *)g_hero.motion.pos, &seat);
            qcopy_nc((L11TurretMuzzleOffset *)g_hero.motion.rot, moby->rot);
            offset.unk_000[0] = FastCos(g_hero.motion.rot[2]) * -0.4f;
            offset.unk_000[1] = FastSin(g_hero.motion.rot[2]) * -0.4f;
            offset.unk_000[2] = 0.0f;
            FastVecAdd((L11TurretMuzzleOffset *)g_hero.motion.pos, (L11TurretMuzzleOffset *)g_hero.motion.pos, &offset);
            FastMemZero16(g_hero.motion.velocity, 0xA0);
            if (g_pad_state.pressed & 0x10) {
                cam_set_mode_state(0);
                hero_l11_set_move_state(HERO_STATE_IDLE, 1);
                moby->command = 2;
                moby->state = 4;
                moby->anim_speed = 1.0f;
                anim_start_blended(moby, 0, 0, 1);
            } else {
                if (moby->state != 5) {
                    vars->dismount_delay = 2;
                    SetCamera5Pose(g_hero.moby->position, g_hero.moby->rot, 0, 0, 0);
                    if (moby->next_seq != 4) {
                        anim_start_blended(moby, 4, 0, 4);
                    }
                }
                moby->state = 5;
                moby->anim_speed = 2.0f;
            }
        } else if (moby->command == 2) {
            if (fast_vec_dist(&seat, g_hero.moby->position) > 1.2f || g_hero.ground_moby != moby) {
                moby->command = 0;
                vars->mount_delay = 50;
            }
        } else if (g_hero.state.control_mode != HERO_MODE_DYING && g_hero.state.control_mode != HERO_MODE_HURT &&
                   g_hero.state.current != HERO_STATE_DYING && g_hero.ground_moby == moby &&
                   fast_vec_dist(&seat, g_hero.moby->position) < 1.2f && vars->mount_delay == 0 && D_L11_001A8FB4_block[0] == 0) {
            moby->command = 1;
            hero_l11_set_move_state(HERO_STATE_RIDE, 1);
        }
    }
    switch (moby->state) {
    case 0:
        moby->state = 4;
        vars->rest_z = moby->position[2];
        vars->pitch = 0.0f;
        moby->rot[2] = 0.0f;
        vars->beam = -1;
        vars->mount_delay = 0;
        vars->unk48 = 0;
        vars->unk4C = 0;
        vars->unk40 = 0;
        g_sound_state.owner = moby;
        return;
    case 4:
        if (vec_distance_xy(moby->position, (L11TurretMuzzleOffset *)g_hero.motion.pos) < 4.0f) {
            moby->position[2] += ((vars->rest_z - 1.0f) - moby->position[2]) * 0.11f;
            if (g_hero.ground_moby != moby) {
                yaw = FastAddRotations(vars->yaw_speed,
                FastAddRotations(fast_subtract_rotations(
                    fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]),
                    moby->rot[2]), 3.14159298f) * 0.01f) * 0.9f;
                vars->yaw_speed = yaw;
                moby->rot[2] = FastAddRotations(moby->rot[2], yaw);
            } else vars->yaw_speed = 0.0f;
            matrix_mul_vec3(&work, &g_l11_turret_muzzle_offset, ((unsigned char *)moby->rot_rows[0]));
            FastVecAdd(&work, &work, &seat);
            if (vars->beam == -1) {
                vars->beam_frames = 0;
                vars->beam = part_l00_alloc_effect_slot_2(&work, 0.4f, 0.0f, 4.0f, 4.0f, 4.0f);
                PlayMobySound(2, 0, moby);
            } else {
                beam = &g_turret_beam_table[vars->beam];
                beam->pos[0] = work.unk_000[0];
                beam->pos[1] = work.unk_000[1];
                beam->pos[2] = work.unk_000[2];
                frame = ++vars->beam_frames;
                if (frame > 40 || !(frame & 4)) {
                    beam->size = 4.0f;
                    beam->alpha = 0.4f;
                } else if (frame >= 25 && (frame & 0xA) == 0xA) {
                    beam->size = 4.0f;
                    beam->alpha = 0.4f;
                } else {
                    beam->alpha = 0.0f;
                }
            }
        } else {
            if (moby->position[2] < vars->rest_z) {
                moby->position[2] += 0.020000001f;
            } else {
                moby->position[2] = vars->rest_z;
            }
            if (g_hero.ground_moby != moby && vars->beam != -1) {
                PlayMobySound(0, 0, moby);
                gfx_free_point_light(vars->beam);
                vars->beam = -1;
            }
        }
        break;
    case 5:
        g_sound_state.owner = moby;
        if (moby->position[2] < vars->rest_z) {
            moby->position[2] += 0.020000001f;
        } else {
            moby->position[2] = vars->rest_z;
        }
        work.unk_000[0] = g_hero.stick_x;
        invert = -1;
        if (g_hero_invert_flags[0]) invert = 1;
        stick_y = -g_hero.stick_y * invert;
        work.unk_000[1] = stick_y;
        stick_length = vec_length_xy(&work);
        if (stick_length > 1.0f) {
            divide_vector_xyz(&work, &work, stick_length);
        }
        vars->yaw_speed += -work.unk_000[0] * 0.0012566373f;
        if (work.unk_000[0] == 0.0f) vars->yaw_speed = 0.0f;
        if (vars->yaw_speed != 0.0f) {
            u8 *slot = (u8 *)&g_sound_state + vars->sound * 0x70;
            if (*(u8 **)(slot + 0x88) != moby || !slot[0x74])
                vars->sound = PlayMobySound(3, 4, moby);
        } else {
            if (vars->sound != -1) {
                u8 *slot = (u8 *)&g_sound_state + vars->sound * 0x70;
                if (*(u8 **)(slot + 0x88) == moby && slot[0x74])
                    snd_stop_voice(vars->sound);
            }
            vars->sound = -1;
        }
        vars->pitch_speed += -work.unk_000[1] * 0.00045378567f;
        if (work.unk_000[1] == 0.0f) vars->pitch_speed = 0.0f;
        moby->rot[2] = FastAddRotations(moby->rot[2], vars->yaw_speed);
        vars->pitch = FastAddRotations(vars->pitch, vars->pitch_speed);
        if (vars->pitch < -0.52359885f) {
            vars->pitch = -0.52359885f;
            vars->pitch_speed = 0.0f;
        } else if (vars->pitch > 0.52359885f) {
            vars->pitch = 0.52359885f;
            vars->pitch_speed = 0.0f;
        }
        vars->yaw_speed *= 0.97f;
        vars->pitch_speed *= 0.97f;
        vars->aim[1] = -vars->pitch;
        joint_turn_update(moby, vars->matrix, 2, 0.0432f, 0.43200004f);
        if (g_pad_state.held & 0x20) {
            if (g_pad_state.pressed & 0x20) {
                anim_start_blended(moby, vars->barrel == 0 ? 3 : 2, 0, 1);
            } else if (moby->seq == 2) {
                if (math_is_value_within_step_pal(moby, 1.1666667f)) {
                    vec_build_spherical_offset(&shot, 1.2f, moby->rot[2], vars->pitch);
                    moby_transform_joint_to_world(moby, 0, &muzzle);
                    robot_spawn_debris(moby, &shot, &muzzle, 0, 6.0f);
                    PlayMobySound(1, 0, moby);
                    g_camera_l11_state.shake[0].amplitude = 0.03f;
                    g_camera_l11_state.shake[0].frames = 8;
                    g_camera_l11_state.shake[1].amplitude = 0.03f;
                    g_camera_l11_state.shake[1].frames = 6;
                    g_camera_l11_state.shake[0].frames_max = 0;
                    vars->barrel = 0;
                    for (i = 0; i < 5; i++) {
                        *(VecQuad *)rnd.unk_000 = 0;
                        rnd.unk_000[0] = math_random_float_range(-1.0f, 1.0f);
                        rnd.unk_000[1] = math_random_float_range(-1.0f, 1.0f);
                        rnd.unk_000[2] = math_random_float_range(-1.0f, 1.0f);
                        *(VecQuad *)dir.unk_000 = *(VecQuad *)rnd.unk_000;
                        vec_scale_to_length(&dir, &dir, FastVecLength(&shot) * 0.5799999f);
                        FastVecAdd(&dir, &shot, &dir);
                        vec_scale_to_length(&dir, &dir, math_random_float_range(0.060000002f, 0.120000005f));
                        part_spawn_velocity_particle(&muzzle, &dir, 0x5F2F4F6F, math_random_int_range(4, 8), 50000.0f);
                    }
                    vec_scale_to_length(&shot, &shot, 0.010000001f);
                    part_spawn_velocity_particle(&muzzle, &shot, 0x2F4F7F7F, math_random_int_range(3, 6), 500000.0f);
                } else if (moby->anim_flags & 2) {
                    anim_start_blended(moby, 3, 0, 1);
                }
            } else if (moby->seq == 3) {
                if (math_is_value_within_step_pal(moby, 1.1666667f)) {
                    vec_build_spherical_offset(&shot, 1.2f, moby->rot[2], vars->pitch);
                    moby_transform_joint_to_world(moby, 1, &muzzle);
                    robot_spawn_debris(moby, &shot, &muzzle, 0, 6.0f);
                    PlayMobySound(1, 0, moby);
                    g_camera_l11_state.shake[0].amplitude = 0.03f;
                    g_camera_l11_state.shake[0].frames = 8;
                    g_camera_l11_state.shake[1].amplitude = 0.03f;
                    g_camera_l11_state.shake[1].frames = 6;
                    g_camera_l11_state.shake[0].frames_max = 0;
                    vars->barrel = 1;
                    for (i = 0; i < 5; i++) {
                        *(VecQuad *)rnd.unk_000 = 0;
                        rnd.unk_000[0] = math_random_float_range(-1.0f, 1.0f);
                        rnd.unk_000[1] = math_random_float_range(-1.0f, 1.0f);
                        rnd.unk_000[2] = math_random_float_range(-1.0f, 1.0f);
                        *(VecQuad *)dir.unk_000 = *(VecQuad *)rnd.unk_000;
                        vec_scale_to_length(&dir, &dir, FastVecLength(&shot) * 0.5799999f);
                        FastVecAdd(&dir, &shot, &dir);
                        vec_scale_to_length(&dir, &dir, math_random_float_range(0.060000002f, 0.120000005f));
                        part_spawn_velocity_particle(&muzzle, &dir, 0x5F2F4F6F, math_random_int_range(4, 8), 50000.0f);
                    }
                    vec_scale_to_length(&shot, &shot, 0.010000001f);
                    part_spawn_velocity_particle(&muzzle, &shot, 0x2F4F7F7F, math_random_int_range(3, 6), 500000.0f);
                } else if (moby->anim_flags & 2) {
                    anim_start_blended(moby, 2, 0, 1);
                }
            }
        } else if (moby->next_seq != 4 && (moby->anim_flags & 2)) {
            anim_start_blended(moby, 4, 0, 1);
        }
        if (FastDecTimer(&vars->dismount_delay) != 0) {
            refresh_moby_spatial_bounds(moby);
            moby->flags |= 4;
            overlay_set_shared_flag();
            moby_transform_joint_to_world(moby, 2, &work);
            vec_build_spherical_offset(&shot, g_l11_turret_shot_radius, moby->rot[2], vars->pitch);
            shot.unk_000[2] += g_l11_turret_shot_height_offset;
            FastVecAdd(&muzzle, &work, &shot);
            object_copy_vector_to_selected(&muzzle);
            dir.unk_000[0] = 0.0f;
            dir.unk_000[1] = -vars->pitch;
            dir.unk_000[2] = moby->rot[2];
            cam_set_state_rotation(&dir);
        }
        hud_add_moby_marker(moby, 0xFF0F0FFF, 0, 0xD, -1, 4, 1.0f, 0.0f, 90.0f);
        break;
    }
}
