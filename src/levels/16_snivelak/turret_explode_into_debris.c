#include "common.h"
#include "pvars/rotation_cycle.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/snivelak_turret.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/camera.h"
#include "game/audio.h"

extern char g_turret_debris_vectors[];

/* lays the object's ten measurement points out along a ring and asks the engine to arm them */
void turret_explode_into_debris(Moby *moby) {
    char buf0[0x10];
    char buf1[0x10];
    f32 speed;
    f32 size;
    s16 classId;
    s32 i;

    FastVecSub(buf0, g_turret_debris_vectors, moby->position);
    vec_scale_to_length(buf0, buf0, 1.0f);
    part_spawn_blast_effect_moby(moby, moby->position, buf0, 0.0f);
    PlayMobySound(0, 0, moby);
    for (i = 0; i < 5; i++) {
        vec_random_direction(buf1, 0.0833333358168602f, 0.25f);
        *(f32 *)(buf1 + 8) = math_fabs(*(f32 *)(buf1 + 8));
        classId = moby->oclass;
        speed = math_random_signed_float_range(90.0f, 180.0f);
        size = math_random_float_range(10.0f, 20.0f);
        cam_moby_create(moby, 2, classId, i, moby->position, moby->rot, buf1, 0xFF, speed, size);
    }
}

/* the horizontal speed the object carries in its data block */
f32 turret_get_horizontal_speed(Moby *moby) {
    return *(f32 *)(moby->pvars + 0x78);
}

/* cam_update_turret_follow uses its dedicated quadword-copy and G16 profile. */

/* the model index the object's data block points at */
s32 turret_get_model_index(Moby *moby) {
    SnivelakTurretVars *vars = moby->pvars;
    return vars->target_index;
}

extern void func_00315728(char *, char *, s32, char *, f32);
extern void func_00315948(char *, char *);

extern void gfx_submit_subobject_angle_scale(char *);

/* Controls the timed rotation cycle and restores the original settings. */
void rotation_cycle_update(Moby *self) {
    RotationCycleVars *vars = self->pvars;
    f32 firstTime, secondTime, savedAngle;
    switch (self->state) {
    case 0:
        vars->unk_00 = 0;
        vars->angle = 0;
        vars->unk_08 = 0;
        vars->unk_0C = 0;
        vars->frames = 0;
        firstTime = vars->timer_14;
        savedAngle = self->rot[0];
        secondTime = vars->timer_18;
        vars->saved_angle = savedAngle;
        vars->unk_24 = self->command;
        vars->second_rate = secondTime;
        vars->first_rate = firstTime;
        moby_set_state(self, 1, -1);
        break;
    case 1:
        if (self->command)
            moby_set_state(self, 4, -1);
        break;
    case 4:
        if (vars->frames < 180) {
            self->rot[0] = FastAddRotations(self->rot[0], 0.0872664749622345f);
            vars->frames += 5;
        } else moby_set_state(self, 2, -1);
        break;
    case 2:
        if (fast_dec_float_timer(&vars->timer_14)) moby_set_state(self, 3, -1);
        break;
    case 3:
        if (fast_dec_float_timer(&vars->timer_18)) moby_set_state(self, 5, -1);
        gfx_submit_subobject_angle_scale(self);
        break;
    case 5:
        if (vars->frames > 0) {
            self->rot[0] = fast_subtract_rotations(self->rot[0], 0.0872664749622345f);
            vars->frames -= 5;
        } else {
            self->command = *(u8 *)&vars->unk_24;
            vars->timer_14 = vars->first_rate;
            vars->timer_18 = vars->second_rate;
            firstTime = vars->saved_angle;
            self->rot[0] = firstTime;
            moby_set_state(self, 1, -1);
        }
        break;
    }
}

extern void *part_spawn_hero_relative(char *, char *, u32, f32, u32, u32, u32);

/* spawns the level's score pickup effect for this object */
void part_spawn_score_particle(Moby *moby) {
    char buf[0x10];
    char *vars = moby->pvars;
    char *particle;
    s32 color;
    s32 alpha;

    FastVecSub(buf, moby->position, vars);
    color = math_random_int_range(3, 7) & 0xFF;
    alpha = math_random_int_below(0xFF) & 0xFF;
    particle = (char *)part_spawn_hero_relative(buf, vars, 0x60006080, 2.5f, color, alpha, 0);
    if (particle == 0)
        return;
    particle[9] = (u8)(FloatToInt(4.0f) - 16);
}
