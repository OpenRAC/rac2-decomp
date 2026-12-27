#include "common.h"
#include "moby_classes.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/impact.h"
extern CameraSystem g_camera_l02;
extern void enemy_attach_turn_child_parts_pal(float, void *, void *, int, void *);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void actor_tear_down_pal(char *);
extern void actor_update_loop_effect(char *);
extern Vec4 g_zero_vector_l02 __attribute__((sda));
typedef struct {
    u8 pad0[0x18];
    char *p18;
    u8 pad1c[0xC];
    u8 b28;
    u8 pad29[5];
    u8 b2E;
    u8 pad2f[0x19];
    u8 b48;
    u8 pad49;
    u8 b4A;
    u8 pad4b[0x15];
    u8 x60[0x10];
    u8 b70;
    u8 pad71[0x1F];
    float f90;
    float f94;
    u8 pad98[4];
    float f9C;
    u8 pada0[8];
    int fA8;
    u8 padac[0x44];
    int fF0;
    float fF4;
    u8 padf8[0x18];
    float f110;
    float f114;
    float f118;
    float f11C;
    float f120;
    u8 pad124[0x18];
    float f13C;
    float f140;
    u8 pad144[0x370];
    float f4B4;
    u8 pad4b8[4];
    float f4BC;
    u8 x4C0[0xC];
    float f4CC;
    u8 pad4d0[0xC];
    u8 x4DC[0xE];
    short s4EA;
} St;

/* Update with a lazy start: the first call (state byte +0x20 still 0) sets the actor up (a random
   sway angle of 15 to 40 degrees, either sign, two random bytes from 15 and 12, its speed and
   timing words), registers it and runs actor_tear_down_pal; every call then fires moby_update_ground_check when
   the player is within 24 units, turns the angle by the rate at +0x4CC, updates the effect,
   and for a visible actor of state 3 or more looks for the object of class 0xA03 / 0xB89 that
   it is attached to and releases it. */
void swaying_actor_update_pal(Moby *actor) {
    St *vars = actor->pvars;
    float sway_angle;

    if (actor->state == 0) {
        vars->p18 = (char *)&vars->f110;
        sway_angle = math_random_float_range(15.0f, 40.0f) * DEG(1);
        vars->f4B4 = (math_random_int_below(2) != 0) ? -sway_angle : sway_angle;
        vars->b48 = FloatToInt(15.0f);
        vars->b4A = FloatToInt(12.0f);
        if (math_random_int_below(2) == 1)
            actor->flags |= MOBY_MIRRORED;
        vars->f4CC = 8.0f;
        vars->f90 = 0.8f;
        vars->b70 = 10;
        vars->fA8 = 5;
        vars->f94 = 0.8f;
        vars->f9C = 0.4f;
        vars->f118 = 0.4f;
        vars->f110 = 0.6f;
        vars->f114 = 0.2f;
        vars->f11C = 0.4f;
        vars->f4BC = 0.0f;
        vars->f120 = DEG(90);
        vars->f140 = DEG(30);
        vars->f13C = 0.008f;
        vars->b28 = 3;
        vars->b2E = 1;
        enemy_spawn_child_parts(actor, vars->x4C0, 0, 1);
        vars->s4EA = 0;
        actor_tear_down_pal(actor);
    }
    if (actor->in_view != 0) {
        if (fast_vec_dist(actor->position, g_camera_l02.pos) < 24.0f) {
            moby_update_ground_check(actor);
            actor->shadow_range = 0x16;
        }
    }
    vars->f4BC = FastAddRotations(vars->f4BC, vars->f4CC * DEG(1));
    enemy_attach_turn_child_parts_pal(vars->f4BC, actor, vars->x4C0, 1, &g_zero_vector_l02);
    group_sync_counter(actor, vars->x4DC);
    if (actor->in_view != 0 && actor->state >= 3) {
        Impact *contact = moby_get_hit(actor, 0x10000, 1);

        if (contact != 0 && *(char **)(&contact->source) != 0 && actor->in_view == 0 &&
            (contact->source->oclass == MOBY_CLASS_SND_EMITTER ||
             contact->source->oclass == MOBY_CLASS_BEAM_HAZARD))
            *(int *)(&contact->damage) = 0;
        if (moby_apply_damage_to_object_pal(actor, vars->x60, 0) == 5) {
            vars->fF0 = 0;
            vars->fF4 = PAL_SPEED(PER_SEC(DEG(2880)));
        }
        if (actor->state >= 2 && vars->b2E == 2)
            actor_tear_down_pal(actor);
        actor_update_loop_effect(actor);
    }
}
