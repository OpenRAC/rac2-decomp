#include "common.h"
#include "structs/vector.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/pad.h"
#include "structs/impact.h"
#include "game/math.h"
#include "game/collision.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/animation.h"
#include "game/gameplay.h"

#include "structs/voice.h"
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
extern Vec4 g_camera_eye_alt2;
extern int g_snivelak_voice_cue_count;
extern unsigned short g_turret_stage_value __attribute__((nosda)), g_turret_target_id __attribute__((nosda));
extern Moby *g_moby_pool_start_l16;
extern int g_snivelak_target, g_notice_owner_l16;
extern int g_notice_style_l16 __attribute__((sda));
extern int g_turret_local_offset __attribute__((sda));
extern float g_turret_angle_offset __attribute__((sda)), g_turret_hero_range __attribute__((sda));
extern int subtitle_request_voice_line_pal(int, int);
extern void hero_reset_position_and_direction_pal(char *, char *, int, int);
extern f32 math_approach_target_with_direction_mode(float *, float *, float, float, float, float, int);
extern void turret_set_camera_matrices(char *), FireAlternatingMuzzleShot_pal(char *), cam_update_turret_follow(char *), UpdateSnivelakSteering_pal(char *), turret_reset_camera_state(char *), turret_explode_into_debris_pal(char *);
extern void hud_add_moby_marker(char *, unsigned, int, int, int, int, float, float, float);
extern void AdjustPlayerHealth_pal(int), ui_show_meter_l00_pal(int);

/* Updates the turret the player can climb into: waiting, being used, aiming, firing and being destroyed (PAL). This is the per-frame update of moby class 4334. */
void snivelak_turret_update_pal(Moby *self) {
    char offset_pos[16];
    SnivelakTurretVars *vars = self->pvars;
    Impact *effect_slot;
    float angle;
    int state;
    Hero *hero;
    switch (self->state) {
    case 0:
        if (vars->target_index == -1) {
            DeleteMoby(self);
            return;
        }
        coll_get_ground_distance_below(self->position, self, self->position);
        self->flags |= 0x4000;
        qcopy(vars->home, self->position);
        vars->home[3] = self->rot[2];
        vars->strength = 4.0f;
        moby_set_state(self, 1, -1);
        if (g_snivelak_voice_cue_count >= 2 && g_turret_stage_value < 3)
            subtitle_request_voice_line_pal(0xa0b, 0x62);
        break;
    case 1:
    case 4:
        if (flag_set_first_pending(self))
            PlayMobySound(3, 0, self);
        state = self->state;
        if ((state == 4 && g_hero.ground_moby != self) || ((hero = ((Global *)&g_hero)), hero->air_frames >= 17))
            self->state = 1;
        else if (state == 1 && (char *)hero->ground_moby == self && hero->grounded_frames) {
            matrix_mul_vec3(offset_pos, &g_turret_local_offset, self->rot_rows);
            FastVecAdd(offset_pos, offset_pos, self->position);
            hero_reset_position_and_direction_pal(offset_pos, self->rot, 0x31, 0);
            g_hero.ship_moby = self;
            SetCamera5Pose(&g_camera_eye_alt2, (char *)((u8 *)&g_camera_eye_alt2 + 0x10), 3, 60, 0);
            g_turret_target_id = 0xffff;
            g_snivelak_target = (int)self;
            moby_set_state(self, 2, -1);
            break;
        }
        if (math_fabs(self->position[2] - vars->home[2] + g_turret_angle_offset) > 0.01f)
            math_step_value_toward_target(&self->position[2], &vars->height_speed, vars->home[2] - g_turret_angle_offset, PAL_ACCEL(PER_SEC_SQ(2)), PAL_ACCEL(PER_SEC_SQ(2)), PAL_SPEED(PER_SEC(2)));
        if (vec_distance_xy(self->position, g_hero.motion.pos) > g_turret_hero_range) {
            angle = FastAddRotations(fast_arc_tan(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]), PI);
            math_approach_target_with_direction_mode(&self->rot[2], (float *)(&vars->turn_velocity), angle, PAL_ACCEL(DEG_PER_SEC(6)), PAL_ACCEL(DEG_PER_SEC(6)), PAL_SPEED(PER_SEC(DEG(360))), 0);
        }
        break;
    case 2:
        if (flag_set_first_pending(self)) {
            PlayMobySound(3, 0, self);
            vars->turn_offset = 0;
        }
        angle = fast_arc_tan(g_moby_pool_start_l16[vars->second_index].position[0] - self->position[0], g_moby_pool_start_l16[vars->second_index].position[1] - self->position[1]);
        math_step_value_toward_target(&self->position[2], &vars->height_speed, vars->home[2], 0.0024f, 0.0024f, 0.120000005f);
        math_approach_target_with_direction_mode(&self->rot[2], (float *)(&vars->turn_velocity), angle, PAL_ACCEL(DEG_PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))), 0);
        if (math_fabs(fast_subtract_rotations(self->rot[2], angle)) < DEG(10)) {
            if (vars->handle != -1) {
                VoicePoolRow *effect = VOICE_ROW(vars->handle);
                if ((char *)effect->voice.moby == self && effect->voice.state)
                    snd_stop_voice(vars->handle);
            }
            vars->handle = -1;
        } else {
            VoicePoolRow *effect = VOICE_ROW(vars->handle);
            if ((char *)effect->voice.moby != self || !effect->voice.state) vars->handle =
                PlayMobySound(4, 4, self);
        }
        if (math_fabs(self->position[2] - vars->home[2]) <= vars->height_speed && FastDiffRots(self->rot[2], angle) <= PAL_TO_USA_SPEED(PER_SEC(DEG(360))))
            moby_set_state(self, 3, -1);
        g_turret_target_id = 0xffff;
        turret_set_camera_matrices(self);
        FireAlternatingMuzzleShot_pal(self);
        cam_update_turret_follow(self);
        break;
    case 5:
    case 6:
        break;
    case 3:
        hud_add_moby_marker(self, 0x600fff0f, 0, 0x26, -1, 4, 1.0f, 0.0f, 90.0f);
        if ((g_pad_state.pressed & PAD_TRIANGLE) || g_hero.state.current != HERO_STATE_RIDE) {
            turret_reset_camera_state(self);
            moby_set_state(self, 4, -1);
            if (vars->handle != -1) {
                VoicePoolRow *effect = VOICE_ROW(vars->handle);
                if ((char *)effect->voice.moby == self && effect->voice.state)
                    snd_stop_voice(vars->handle);
            }
            vars->handle = -1;
            g_notice_owner_l16 = 2;
            g_notice_style_l16 = 25;
        } else {
            UpdateSnivelakSteering_pal(self);
            FireAlternatingMuzzleShot_pal(self);
            cam_update_turret_follow(self);
            turret_set_camera_matrices(self);
        }
        break;
    }
    effect_slot = moby_get_hit(self, 1, 0);
    if (!effect_slot)
        return;
    if (effect_slot->source && effect_slot->source->oclass == MOBY_CLASS_FRAGMENT_SHOCKWAVE)
        ApproachValue(&vars->strength, 0.0f, 1.0f);
    if (effect_slot->source && (effect_slot->source->oclass == 0xf79 || effect_slot->source->oclass == MOBY_CLASS_LAMP_CONTROLLER || vars->strength == 0.0f)) {
        self->flags = (self->flags | 0x41) & 0xefff;
        self->collision = 0;
        if ((unsigned)(self->state - 2) < 2)
            turret_reset_camera_state(self);
        moby_set_state(self, 6, -1);
        self->hit_slot = 0xff;
        turret_explode_into_debris_pal(self);
    } else if ((!effect_slot->source || effect_slot->source->oclass != MOBY_CLASS_FLYING_PROJECTILE) && self->state == 3 && g_hero.state.current == HERO_STATE_RIDE && g_hero.invulnerable_frames == 0) {
        AdjustPlayerHealth_pal(FloatToInt(effect_slot->damage));
        if (g_hero.health.hp == 0) {
            turret_reset_camera_state(self);
            moby_set_state(self, 4, -1);
        } else {
            g_hero.invulnerable_frames = 50;
        }
        ui_show_meter_l00_pal(300);
    }
    self->hit_slot = 0xff;
}
