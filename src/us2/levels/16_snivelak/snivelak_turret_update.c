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
extern int subtitle_request_voice_line_us2(int, int);
extern int flag_set_first_pending(char *), PlayMobySound(int, int, char *);
extern void hero_reset_position_and_direction(char *, char *, int, int), SetCamera5Pose(char *, char *, int, int, int);
extern float math_fabs(float), vec_distance_xy(char *, char *), fast_arc_tan(float, float), FastAddRotations(float, float), fast_subtract_rotations(float, float), FastDiffRots(float, float);
extern float math_step_value_toward_target(float *, float *, float, float, float, float);
extern f32 math_approach_target_with_direction_mode(float *, float *, float, float, float, float, int);
extern void snd_stop_voice(int), turret_set_camera_matrices(char *), FireAlternatingMuzzleShot(char *), cam_update_turret_follow(char *), UpdateSnivelakSteering(char *), turret_reset_camera_state(char *), turret_explode_into_debris(char *);
extern void hud_add_moby_marker(char *, unsigned, int, int, int, int, float, float, float);
extern char *moby_get_hit(char *, int, int);
extern void AdjustPlayerHealth_us2(int), module_l00_call_handler_with_arg_4_us2(int);
extern f32 ApproachValue(float *, float, float);
extern int FloatToInt(float);

/* Updates the turret the player can climb into: waiting, being used, aiming, firing and being destroyed (USA v2.00 copy). */
void snivelak_turret_update_us2(Moby *self) {
    char offset_pos[16];
    SnivelakTurretVars *vars = self->pvars;
    char *effect_slot;
    float angle;
    int state;
    Global *hero;
    switch (self->state) {
    case 0:
        if (vars->unk_60 == -1) {
            DeleteMoby(self);
            return;
        }
        coll_get_ground_distance_below(self->position, self, self->position);
        self->flags |= 0x4000;
        qcopy(vars->unk_70, self->position);
        vars->unk_70[3] = self->rot[2];
        vars->unk_94 = 4.0f;
        moby_set_state(self, 1, -1);
        if (g_snivelak_voice_cue_count >= 2 && g_turret_stage_value < 3)
            subtitle_request_voice_line_us2(0xa0b, 0x62);
        break;
    case 1:
    case 4:
        if (flag_set_first_pending(self))
            PlayMobySound(3, 0, self);
        state = self->state;
        if ((state == 4 && g_hero.ground_moby != self) || ((hero = ((Global *)&g_hero)), *(short *)((u8 *)hero + 0x34e) >= 20))
            self->state = 1;
        else if (state == 1 && hero->target == self && hero->active) {
            matrix_mul_vec3(offset_pos, (char *)&g_turret_local_offset, self->rot_rows);
            FastVecAdd(offset_pos, offset_pos, self->position);
            hero_reset_position_and_direction(offset_pos, self->rot, 0x31, 0);
            g_hero.ship_moby = self;
            SetCamera5Pose(g_turret_debris_vectors, g_turret_debris_vectors + 0x10, 3, 60, 0);
            g_turret_target_id = 0xffff;
            g_snivelak_target = (int)self;
            moby_set_state(self, 2, -1);
            break;
        }
        if (math_fabs(self->position[2] - vars->unk_70[2] + g_turret_angle_offset) > 0.01f)
            math_step_value_toward_target(&self->position[2], &vars->unk_98, vars->unk_70[2] - g_turret_angle_offset, 0.0005555555690079927f, 0.0005555555690079927f, 0.03333333507180214f);
        if (vec_distance_xy(self->position, (char *)g_hero.motion.pos) > g_turret_hero_range) {
            angle = FastAddRotations(fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]), 3.1415927410125732f);
            math_approach_target_with_direction_mode(&self->rot[2], (float *)((char *)vars + 0x9c), angle, 0.0017453294713050127f, 0.0017453294713050127f, 0.10471977293491364f, 0);
        }
        break;
    case 2:
        if (flag_set_first_pending(self)) {
            PlayMobySound(3, 0, self);
            vars->unk_90 = 0;
        }
        angle = fast_arc_tan(*(float *)((u8 *)((char *)((vars->unk_64 << 8) + (int)g_moby_instance_table)) + 0x10) - self->position[0], *(float *)((u8 *)((char *)((vars->unk_64 << 8) + (int)g_moby_instance_table)) + 0x14) - self->position[1]);
        math_step_value_toward_target(&self->position[2], &vars->unk_98, vars->unk_70[2], 0.0016666667070239782f, 0.0016666667070239782f, 0.10000000894069672f);
        math_approach_target_with_direction_mode(&self->rot[2], (float *)((char *)vars + 0x9c), angle, 0.0011635529808700085f, 0.0011635529808700085f, 0.10471977293491364f, 0);
        if (math_fabs(fast_subtract_rotations(self->rot[2], angle)) < 0.174532949924469f) {
            if (vars->unk_A4 != -1) {
                Effect *effect = (Effect *)(vars->unk_A4 * 0x70 + (int)g_sound_state);
                if (effect->owner == self && effect->active)
                    snd_stop_voice(vars->unk_A4);
            }
            vars->unk_A4 = -1;
        } else {
            Effect *effect = (Effect *)(vars->unk_A4 * 0x70 + (int)g_sound_state);
            if (effect->owner != self || !effect->active) vars->unk_A4 =
                PlayMobySound(4, 4, self);
        }
        if (math_fabs(self->position[2] - vars->unk_70[2]) <= vars->unk_98 && FastDiffRots(self->rot[2], angle) <= 0.0872664749622345f)
            moby_set_state(self, 3, -1);
        g_turret_target_id = 0xffff;
        turret_set_camera_matrices(self);
        FireAlternatingMuzzleShot(self);
        cam_update_turret_follow(self);
        break;
    case 5:
    case 6:
        break;
    case 3:
        hud_add_moby_marker(self, 0x600fff0f, 0, 0x26, -1, 4, 1.0f, 0.0f, 90.0f);
        if ((g_pad_held_flags & 16) || g_hero.state.current != HERO_STATE_RIDE) {
            turret_reset_camera_state(self);
            moby_set_state(self, 4, -1);
            if (vars->unk_A4 != -1) {
                Effect *effect = (Effect *)(vars->unk_A4 * 0x70 + (int)g_sound_state);
                if (effect->owner == self && effect->active)
                    snd_stop_voice(vars->unk_A4);
            }
            vars->unk_A4 = -1;
            g_snivelak_turret_state = 2;
            g_snivelak_turret_timer = 30;
        } else {
            UpdateSnivelakSteering(self);
            FireAlternatingMuzzleShot(self);
            cam_update_turret_follow(self);
            turret_set_camera_matrices(self);
        }
        break;
    }
    effect_slot = moby_get_hit(self, 1, 0);
    if (!effect_slot)
        return;
    if (*(char **)((u8 *)effect_slot + 0x20) && *(short *)((u8 *)*(char **)((u8 *)effect_slot + 0x20) + 0xaa) == 0x12be)
        ApproachValue(&vars->unk_94, 0.0f, 1.0f);
    if (*(char **)((u8 *)effect_slot + 0x20) && (*(short *)((u8 *)*(char **)((u8 *)effect_slot + 0x20) + 0xaa) == 0xf79 || *(short *)((u8 *)*(char **)((u8 *)effect_slot + 0x20) + 0xaa) == 0x9b0 || vars->unk_94 == 0.0f)) {
        self->flags = (self->flags | 0x41) & 0xefff;
        self->collision = 0;
        if ((unsigned)(self->state - 2) < 2)
            turret_reset_camera_state(self);
        moby_set_state(self, 6, -1);
        self->hit_slot = 0xff;
        turret_explode_into_debris(self);
    } else if ((!*(char **)((u8 *)effect_slot + 0x20) || *(short *)((u8 *)*(char **)((u8 *)effect_slot + 0x20) + 0xaa) != 0xea7) && self->state == 3 && g_hero.state.current == HERO_STATE_RIDE && g_hero.invulnerable_frames == 0) {
        AdjustPlayerHealth_us2(FloatToInt(*(float *)((u8 *)effect_slot + 0x2c)));
        if (g_hero.health.hp == 0) {
            turret_reset_camera_state(self);
            moby_set_state(self, 4, -1);
        } else {
            g_hero.invulnerable_frames = 60;
        }
        module_l00_call_handler_with_arg_4_us2(360);
    }
    self->hit_slot = 0xff;
}
