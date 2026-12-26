/* func_L16_004165B0: own -G8 unit (default game profile by name). */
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
/* Field view at the effect table's original base, not its record stride. */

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
extern void func_00309C08(char *), func_0031DB68(char *, char *, char *), func_00313DD0(char *, int, int);
extern void func_002ED888(int, int), func_002E7968(char *, char *, char *), func_002E7488(char *, char *, char *);
extern int func_00321930(char *), func_00357288(int, int, char *);
extern void func_002B9578(char *, char *, int, int), func_00433528(char *, char *, int, int, int);
extern float func_002E73F8(float), func_002E7680(char *, char *), func_002E7B60(float, float), func_002E84F0(float, float), func_002E8538(float, float), func_002E85D8(float, float);
extern void func_00317348(float *, float *, float, float, float, float);
/* EE integer and FP argument banks retain their original order independently. */
extern void func_00317800(float *, float *, float, float, float, float, int);
extern void func_00356F88(int), turret_set_camera_matrices(char *), FireAlternatingMuzzleShot(char *), cam_update_turret_follow(char *), UpdateSnivelakSteering(char *), turret_reset_camera_state(char *), turret_explode_into_debris(char *);
extern void func_002D43B0(char *, unsigned, int, int, int, int, float, float, float);
extern char *func_003162B8(char *, int, int);
extern void func_003170E8(float *, float, float), func_002A6750(int), func_00305FC0(int);
extern int func_002E8648(float);

/* Updates the turret the player can climb into: waiting, being used, aiming, firing and being destroyed. This is the per-frame update of moby class 4334. */
void snivelak_turret_update(Moby *self) {
    char buf[16];
    SnivelakTurretVars *vars = self->pvars;
    char *hit;
    float angle;
    int state;
    Global *hero_view;
    switch (self->state) {
    case 0:
        if (vars->unk_60 == -1) {
            func_00309C08(self);
            return;
        }
        func_0031DB68(self->position, self, self->position);
        self->flags |= MOBY_TAKES_HITS;
        qcopy(vars->unk_70, self->position);
        vars->unk_70[3] = self->rot[2];
        vars->unk_94 = 4.0f;
        func_00313DD0(self, 1, -1);
        if (g_snivelak_voice_cue_count >= 2 && g_turret_stage_value < 3)
            func_002ED888(0xa0b, 0x62);
        break;
    case 1:
    case 4:
        if (func_00321930(self))
            func_00357288(3, 0, self);
        state = self->state;
        if ((state == 4 && g_hero.ground_moby != self) || ((hero_view = ((Global *)&g_hero)), *(short *)((u8 *)hero_view + 0x34e) >= 20))
            self->state = 1;
        else if (state == 1 && hero_view->target == self && hero_view->active) {
            func_002E7968(buf, (char *)&g_turret_local_offset, self->rot_rows);
            func_002E7488(buf, buf, self->position);
            func_002B9578(buf, self->rot, 0x31, 0);
            g_hero.ship_moby = self;
            func_00433528(g_turret_debris_vectors, g_turret_debris_vectors + 0x10, 3, 60, 0);
            g_turret_target_id = 0xffff;
            g_snivelak_target = (int)self;
            func_00313DD0(self, 2, -1);
            break;
        }
        if (func_002E73F8(self->position[2] - vars->unk_70[2] + g_turret_angle_offset) > 0.01f)
            func_00317348(&self->position[2], &vars->unk_98, vars->unk_70[2] - g_turret_angle_offset, 0.0005555555690079927f, 0.0005555555690079927f, 0.03333333507180214f);
        if (func_002E7680(self->position, (char *)&g_hero.motion) > g_turret_hero_range) {
            angle = func_002E84F0(func_002E7B60(g_hero.motion.pos[0] - self->position[0], g_hero.motion.pos[1] - self->position[1]), 3.1415927410125732f);
            func_00317800(&self->rot[2], (float *)((char *)vars + 0x9c), angle, 0.0017453294713050127f, 0.0017453294713050127f, 0.10471977293491364f, 0);
        }
        break;
    case 2:
        if (func_00321930(self)) {
            func_00357288(3, 0, self);
            vars->unk_90 = 0;
        }
        angle = func_002E7B60(*(float *)((u8 *)((char *)((vars->unk_64 << 8) + (int)g_moby_instance_table)) + 0x10) - self->position[0], *(float *)((u8 *)((char *)((vars->unk_64 << 8) + (int)g_moby_instance_table)) + 0x14) - self->position[1]);
        func_00317348(&self->position[2], &vars->unk_98, vars->unk_70[2], 0.0016666667070239782f, 0.0016666667070239782f, 0.10000000894069672f);
        func_00317800(&self->rot[2], (float *)((char *)vars + 0x9c), angle, 0.0011635529808700085f, 0.0011635529808700085f, 0.10471977293491364f, 0);
        if (func_002E73F8(func_002E8538(self->rot[2], angle)) < 0.174532949924469f) {
            if (vars->unk_A4 != -1) {
                Effect *effect = (Effect *)(vars->unk_A4 * 0x70 + (int)g_sound_state);
                if (effect->owner == self && effect->active)
                    func_00356F88(vars->unk_A4);
            }
            vars->unk_A4 = -1;
        } else {
            Effect *effect = (Effect *)(vars->unk_A4 * 0x70 + (int)g_sound_state);
            if (effect->owner != self || !effect->active) vars->unk_A4 =
                func_00357288(4, 4, self);
        }
        if (func_002E73F8(self->position[2] - vars->unk_70[2]) <= vars->unk_98 && func_002E85D8(self->rot[2], angle) <= 0.0872664749622345f)
            func_00313DD0(self, 3, -1);
        g_turret_target_id = 0xffff;
        turret_set_camera_matrices(self);
        FireAlternatingMuzzleShot(self);
        cam_update_turret_follow(self);
        break;
    case 5:
    case 6:
        break;
    case 3:
        func_002D43B0(self, 0x600fff0f, 0, 0x26, -1, 4, 1.0f, 0.0f, 90.0f);
        if ((g_pad_held_flags & 16) || g_hero.state.current != HERO_STATE_RIDE) {
            turret_reset_camera_state(self);
            func_00313DD0(self, 4, -1);
            if (vars->unk_A4 != -1) {
                Effect *effect = (Effect *)(vars->unk_A4 * 0x70 + (int)g_sound_state);
                if (effect->owner == self && effect->active)
                    func_00356F88(vars->unk_A4);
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
    hit = func_003162B8(self, 1, 0);
    if (!hit)
        return;
    if (*(char **)((u8 *)hit + 0x20) && *(short *)((u8 *)*(char **)((u8 *)hit + 0x20) + 0xaa) == 0x12be)
        func_003170E8(&vars->unk_94, 0.0f, 1.0f);
    if (*(char **)((u8 *)hit + 0x20) && (*(short *)((u8 *)*(char **)((u8 *)hit + 0x20) + 0xaa) == 0xf79 || *(short *)((u8 *)*(char **)((u8 *)hit + 0x20) + 0xaa) == 0x9b0 || vars->unk_94 == 0.0f)) {
        self->flags = (self->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xefff;
        self->collision = 0;
        if ((unsigned)(self->state - 2) < 2)
            turret_reset_camera_state(self);
        func_00313DD0(self, 6, -1);
        self->hit_slot = MOBY_NO_HIT;
        turret_explode_into_debris(self);
    } else if ((!*(char **)((u8 *)hit + 0x20) || *(short *)((u8 *)*(char **)((u8 *)hit + 0x20) + 0xaa) != 0xea7) && self->state == 3 && g_hero.state.current == HERO_STATE_RIDE && g_hero.invulnerable_frames == 0) {
        func_002A6750(func_002E8648(*(float *)((u8 *)hit + 0x2c)));
        if (g_hero.health.hp == 0) {
            turret_reset_camera_state(self);
            func_00313DD0(self, 4, -1);
        } else {
            g_hero.invulnerable_frames = 60;
        }
        func_00305FC0(360);
    }
    self->hit_slot = MOBY_NO_HIT;
}
