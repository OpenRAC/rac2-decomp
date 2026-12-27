#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/audio.h"

#include "pvars/thrown_projectile3707.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern int coll_sweep_from_object(void *, void *, float, int, float, float, int, int, int);
extern char *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void part_spawn_two_glow_effects(void);
extern float g_projectile_coll_radius __attribute__((sda));
extern int g_spark_puff_color __attribute__((sda));
extern CollisionHit g_collision_hit_l11 NOT_SDA;

/* Per-frame update of a thrown Joba projectile: it spins and flies with a spark trail, then explodes on a hit, when it falls below the floor, or on mode 111 (PAL version). */
void thrown_l11_projectile_update_2_pal(Moby *moby)
{
    float next_pos[4], velocity[4], unused_zero[4];
    ThrownProjectile3707Vars *vars = moby->pvars;
    Impact *effect_slot;
    float size_a, size_b;
    switch (moby->state) {
    case 0:
        moby->rot[0] = FastAddRotations(moby->rot[0], vars->spin * 0.7f);
        moby->rot[1] = FastAddRotations(moby->rot[1], vars->spin * 0.5f);
        moby->rot[2] = FastAddRotations(moby->rot[2], vars->spin);
        FastVecAdd(next_pos, moby->position, vars);
        if (coll_test_point(next_pos, 0, moby, g_projectile_coll_radius) &&
            (char *)g_collision_hit_l11.moby && (char *)g_collision_hit_l11.moby != vars->owner) {
            moby_set_state(moby, 1, -1);
            return;
        }
        qcopy(moby->position, next_pos);
        FastVecScale(velocity, vars, -0.5f);
        vec_clear_128(unused_zero);
        size_a = math_random_float_range(2.5f, 3.0f) * 210000.0f;
        size_b = math_random_float_range(0.2f, 0.4f) * 210000.0f;
        part_spawn_gravity_fade(moby->position, velocity, 15, g_spark_puff_color, 3, 80, 0, size_a, size_b, 0.0f, 0);
        if (vars->split_height < moby->position[2] && vars->split_height > 0.0f)
            moby_set_state(moby, 2, -1);
        effect_slot = moby_get_hit(moby, 0x10000, 0);
        if (effect_slot) {
            vars->health -= effect_slot->damage;
            if (vars->health <= 0.0f) moby_set_state(moby, 1, -1);
        }
        if (g_hero.state.current == HERO_STATE_STAND_STILL) moby_set_state(moby, 2, -1);
        break;
    case 1:
        coll_sweep_from_object(moby, moby->position, 3.0f, 0x10001, vars->damage, 1.0f, 0, 1, 0);
        SpawnExplosion_pal(moby->position, 1, 2, 2, 5, 10, 2, 1, 3.0f, 0.0f, 0, 1, 0, 0);
        DeleteMoby(moby);
        return;
    case 2:
        SpawnExplosion_pal(moby->position, 0, 10, 2, 10, 5, 2, 1, 2.0f, 0.0f, 0, 1, 0, 0);
        DeleteMoby(moby);
        return;
    }
    gfx_add_draw_callback_third(part_spawn_two_glow_effects, moby);
}

extern void part_l11_spawn_spark_ring_pal(void *, int);
extern float g_swirl_effect_scale __attribute__((sda));
extern int g_swirl_effect_arg __attribute__((sda));
typedef struct {
    float velocity[4];
    char *owner;
    float parameter_a;
    float parameter_b;
    float heading;
    float turn;
    float parameter_d;
} SpawnState;

/* Creates the object-type 0xE7B effect for an owner: copies the start velocity and position,
   picks a random heading and turn rate, and registers it. Returns the new object or NULL. */
char *joba_swirl_effect_create_pal(Moby *owner, void *velocity, void *position, float param_a, float param_b,
                        float scale, float param_d)
{
    Moby *obj = (Moby *)CreateMoby(MOBY_CLASS_THROWN_PROJECTILE_2);

    if (obj) {
        SpawnState *state;
        int arg;

        obj->update_dist = 255;
        obj->draw_dist = 255;
        obj->in_view = 1;
        obj->state = 0;
        obj->light = (long long)owner->light;
        qcopy(obj->position, position);

        state = obj->pvars;
        qcopy(state, velocity);
        state->owner = owner;
        state->parameter_a = param_a;
        state->parameter_b = param_b;
        state->heading = math_random_angle();
        state->turn = math_random_float_range(PAL_SPEED(PER_SEC(DEG(180))), PAL_SPEED(PER_SEC(DEG(360))));
        state->parameter_d = param_d;

        obj->alpha = 255;
        obj->flags = 8;
        arg = g_swirl_effect_arg;
        obj->scale = g_swirl_effect_scale * scale;
        obj->flags = 0x1008;
        part_l11_spawn_spark_ring_pal(obj->position, arg);
        snd_play_from_class_bank(0, 0, obj, 0xE7B);
    }
    return (char *)obj;
}
