#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/snivelak_turret.h"
typedef struct {
    char pre[0x80];
    float x, y;
    char pad[0x154];
    short timer;
    char pad2[0x15e];
    char *target;
    int active;
    char pad3[0x14ec];
    char *owner;
    char pad4[0xa60];
    int mode;
    char pad5[0x234];
    int flag;
} Global;
extern char g_turret_debris_vectors[];
typedef struct {
    char pre[0x74];
    unsigned char active;
    char pad[0x13];
    char *owner;
} Effect;
extern char g_sound_state[];
extern int g_snivelak_voice_cue_count, g_pad_held_flags __attribute__((nosda));
extern unsigned short g_turret_stage_value __attribute__((nosda)), g_turret_target_id __attribute__((nosda));
extern char *g_moby_instance_table;
extern int g_snivelak_target, g_snivelak_turret_state;
extern int g_snivelak_turret_timer __attribute__((sda));
extern int g_turret_local_offset __attribute__((sda));
extern float g_turret_angle_offset __attribute__((sda)), g_turret_hero_range __attribute__((sda));
extern void DeleteMoby(char *), moby_set_state(char *, int, int);
extern float coll_get_ground_distance_below(char *, char *, char *);
extern void matrix_mul_vec3(char *, char *, char *), FastVecAdd(char *, char *, char *);
extern int subtitle_request_voice_line_pal(int, int);
extern int flag_set_first_pending(char *), PlayMobySound(int, int, char *);
extern void hero_reset_position_and_direction_pal(char *, char *, int, int), SetCamera5Pose(char *, char *, int, int, int);
extern float math_fabs(float), vec_distance_xy(char *, char *), fast_arc_tan(float, float), FastAddRotations(float, float), fast_subtract_rotations(float, float), FastDiffRots(float, float);
extern float math_step_value_toward_target(float *, float *, float, float, float, float);
extern f32 math_approach_target_with_direction_mode(float *, float *, float, float, float, float, int);
extern void snd_stop_voice(int), turret_set_camera_matrices(char *), FireAlternatingMuzzleShot_pal(char *), cam_update_turret_follow(char *), UpdateSnivelakSteering_pal(char *), turret_reset_camera_state(char *), turret_explode_into_debris_pal(char *);
extern void hud_add_moby_marker(char *, unsigned, int, int, int, int, float, float, float);
extern char *moby_get_hit(char *, int, int);
extern void AdjustPlayerHealth_pal(int), module_l00_call_handler_with_arg_4_pal(int);
extern f32 ApproachValue(float *, float, float);
extern int FloatToInt(float);

/* Updates the turret the player can climb into: waiting, being used, aiming, firing and being destroyed (PAL). This is the per-frame update of moby class 4334. */
void snivelak_turret_update_pal(Moby *moby) {
    char seat_pos[16];
    SnivelakTurretVars *vars = moby->pvars;
    char *hit;
    float angle;
    int state;
    Global *hero;
    switch (moby->state) {
    case 0:
        if (vars->unk_60 == -1) {
            DeleteMoby(moby);
            return;
        }
        coll_get_ground_distance_below(moby->position, moby, moby->position);
        moby->flags |= 0x4000;
        qcopy(vars->unk_70, moby->position);
        vars->unk_70[3] = moby->rot[2];
        vars->unk_94 = 4.0f;
        moby_set_state(moby, 1, -1);
        if (g_snivelak_voice_cue_count >= 2 && g_turret_stage_value < 3)
            subtitle_request_voice_line_pal(0xa0b, 0x62);
        break;
    case 1:
    case 4:
        if (flag_set_first_pending(moby))
            PlayMobySound(3, 0, moby);
        state = moby->state;
        if ((state == 4 && g_hero.ground_moby != moby) || ((hero = ((Global *)&g_hero)), *(short *)((u8 *)hero + 0x34e) >= 17))
            moby->state = 1;
        else if (state == 1 && hero->target == moby && hero->active) {
            matrix_mul_vec3(seat_pos, (char *)&g_turret_local_offset, moby->rot_rows);
            FastVecAdd(seat_pos, seat_pos, moby->position);
            hero_reset_position_and_direction_pal(seat_pos, moby->rot, 0x31, 0);
            g_hero.ship_moby = moby;
            SetCamera5Pose(g_turret_debris_vectors, g_turret_debris_vectors + 0x10, 3, 60, 0);
            g_turret_target_id = 0xffff;
            g_snivelak_target = (int)moby;
            moby_set_state(moby, 2, -1);
            break;
        }
        if (math_fabs(moby->position[2] - vars->unk_70[2] + g_turret_angle_offset) > 0.01f)
            math_step_value_toward_target(&moby->position[2], &vars->unk_98, vars->unk_70[2] - g_turret_angle_offset, 0.00080000004f, 0.00080000004f, 0.040000003f);
        if (vec_distance_xy(moby->position, (char *)g_hero.motion.pos) > g_turret_hero_range) {
            angle = FastAddRotations(fast_arc_tan(g_hero.motion.pos[0] - moby->position[0], g_hero.motion.pos[1] - moby->position[1]), 3.1415927410125732f);
            math_approach_target_with_direction_mode(&moby->rot[2], (float *)((char *)vars + 0x9c), angle, 0.0025132746f, 0.0025132746f, 0.12566373f, 0);
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) {
            PlayMobySound(3, 0, moby);
            vars->unk_90 = 0;
        }
        angle = fast_arc_tan(*(float *)((u8 *)((char *)((vars->unk_64 << 8) + (int)g_moby_instance_table)) + 0x10) - moby->position[0], *(float *)((u8 *)((char *)((vars->unk_64 << 8) + (int)g_moby_instance_table)) + 0x14) - moby->position[1]);
        math_step_value_toward_target(&moby->position[2], &vars->unk_98, vars->unk_70[2], 0.0024f, 0.0024f, 0.120000005f);
        math_approach_target_with_direction_mode(&moby->rot[2], (float *)((char *)vars + 0x9c), angle, 0.0016755164f, 0.0016755164f, 0.12566373f, 0);
        if (math_fabs(fast_subtract_rotations(moby->rot[2], angle)) < 0.174532949924469f) {
            if (vars->unk_A4 != -1) {
                Effect *effect = (Effect *)(vars->unk_A4 * 0x70 + (int)g_sound_state);
                if (effect->owner == moby && effect->active)
                    snd_stop_voice(vars->unk_A4);
            }
            vars->unk_A4 = -1;
        } else {
            Effect *effect = (Effect *)(vars->unk_A4 * 0x70 + (int)g_sound_state);
            if (effect->owner != moby || !effect->active) vars->unk_A4 =
                PlayMobySound(4, 4, moby);
        }
        if (math_fabs(moby->position[2] - vars->unk_70[2]) <= vars->unk_98 && FastDiffRots(moby->rot[2], angle) <= 0.0872664749622345f)
            moby_set_state(moby, 3, -1);
        g_turret_target_id = 0xffff;
        turret_set_camera_matrices(moby);
        FireAlternatingMuzzleShot_pal(moby);
        cam_update_turret_follow(moby);
        break;
    case 5:
    case 6:
        break;
    case 3:
        hud_add_moby_marker(moby, 0x600fff0f, 0, 0x26, -1, 4, 1.0f, 0.0f, 90.0f);
        if ((g_pad_held_flags & 16) || g_hero.state.current != HERO_STATE_RIDE) {
            turret_reset_camera_state(moby);
            moby_set_state(moby, 4, -1);
            if (vars->unk_A4 != -1) {
                Effect *effect = (Effect *)(vars->unk_A4 * 0x70 + (int)g_sound_state);
                if (effect->owner == moby && effect->active)
                    snd_stop_voice(vars->unk_A4);
            }
            vars->unk_A4 = -1;
            g_snivelak_turret_state = 2;
            g_snivelak_turret_timer = 25;
        } else {
            UpdateSnivelakSteering_pal(moby);
            FireAlternatingMuzzleShot_pal(moby);
            cam_update_turret_follow(moby);
            turret_set_camera_matrices(moby);
        }
        break;
    }
    hit = moby_get_hit(moby, 1, 0);
    if (!hit)
        return;
    if (*(char **)((u8 *)hit + 0x20) && *(short *)((u8 *)*(char **)((u8 *)hit + 0x20) + 0xaa) == 0x12be)
        ApproachValue(&vars->unk_94, 0.0f, 1.0f);
    if (*(char **)((u8 *)hit + 0x20) && (*(short *)((u8 *)*(char **)((u8 *)hit + 0x20) + 0xaa) == 0xf79 || *(short *)((u8 *)*(char **)((u8 *)hit + 0x20) + 0xaa) == 0x9b0 || vars->unk_94 == 0.0f)) {
        moby->flags = (moby->flags | 0x41) & 0xefff;
        moby->collision = 0;
        if ((unsigned)(moby->state - 2) < 2)
            turret_reset_camera_state(moby);
        moby_set_state(moby, 6, -1);
        moby->hit_slot = 0xff;
        turret_explode_into_debris_pal(moby);
    } else if ((!*(char **)((u8 *)hit + 0x20) || *(short *)((u8 *)*(char **)((u8 *)hit + 0x20) + 0xaa) != 0xea7) && moby->state == 3 && g_hero.state.current == HERO_STATE_RIDE && g_hero.invulnerable_frames == 0) {
        AdjustPlayerHealth_pal(FloatToInt(*(float *)((u8 *)hit + 0x2c)));
        if (g_hero.health.hp == 0) {
            turret_reset_camera_state(moby);
            moby_set_state(moby, 4, -1);
        } else {
            g_hero.invulnerable_frames = 50;
        }
        module_l00_call_handler_with_arg_4_pal(300);
    }
    moby->hit_slot = 0xff;
}
