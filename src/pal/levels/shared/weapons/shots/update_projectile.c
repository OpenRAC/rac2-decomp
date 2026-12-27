#include "common.h"
#include "structs/moby.h"
#include "structs/collision.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"

/* UpdateProjectile_pal, the PAL copy of UpdateProjectile: the same C, where rename projectile_apply_impact_sparks becomes projectile_impact_spawn_l05_pal; rename part_spawn_shockwave_burst becomes moby_spawn_large_explosion_pal; lit 10 becomes 8. */
#include "pvars/projectile4482.h"

/* Same shape as space_pickup_home_and_reward_a, on its own data slot and with its own tail. */
/* Turns the object towards the global target and clamps its aim cone; a target within
   half a unit takes the fast path, the rest the slow one (an angle step and an update). */
extern void projectile_impact_spawn_l05_pal(void *, void *, void *);
extern void *moby_spawn_large_explosion_pal(void *, int, int, int, int, int, int, int, int, int, int, float);
extern float g_projectile_hit_radius_alt __attribute__((sda));
extern float g_projectile_hit_radius_normal __attribute__((sda));
extern CollisionHit g_collision_hit_l05;
extern u8 *g_particle_texture_table_l05[] NOT_SDA;

/* End of a shot's flight: the optional burst, then the object is removed. */
static __inline__ void ShotEndFlight(Moby *object, Projectile4482Vars *state)
{
    if (state->has_trail) {
        if (state->is_large)
            moby_spawn_large_explosion_pal(object->position, 0, 50, 30, 30, 30, 40, 1, 1, 1, 1, 2.0f);
        space_explosion_allocate_slot(object->position, 0, 0);
    }
    DeleteMoby(object);
}

/* Per-frame update of a shot: moves it, removes it when it leaves the 2..1021 world box or expires
 * (with a last collision test), and otherwise tests for a hit and leaves a three-step trail.
 * The end-of-flight code is expanded once per exit and jump2 cross-jumps the copies. The two
 * collision.point loads merge through their shared REG_EQUIV constant, which leaves a dead lui
 * before the impact code, so one shared label does not reproduce it.
 */
void UpdateProjectile_pal(Moby *object)
{
    float previous_position[4], trail_position[4], trail_step[4], trail_velocity[4];
    Projectile4482Vars *state = object->pvars;
    int hit;
    int i;
    Particle *particle;
    float value;
    float angle;
    float radius;
    float x;
    CollisionHit *collision;

    qcopy(previous_position, object->position);
    FastVecAdd(object->position, object->position, state);
    object->scale += 0.07f;
    if (object->scale > object->pclass->scale)
        object->scale = object->pclass->scale;
    if (fast_dec_word_timer(&state->frames_left)) {
        DeleteMoby(object);
        return;
    }
    x = object->position[0];
    value = 2.0f;
    if (x < value || x > 1021.0f
        || object->position[1] < value || object->position[1] > 1021.0f
        || object->position[2] < value || object->position[2] > 1021.0f) {
        DeleteMoby(object);
        return;
    }
    if (fast_dec_word_timer(&state->spawn_delay)) {
        hit = 0;
        radius = state->is_large ? g_projectile_hit_radius_alt : g_projectile_hit_radius_normal;
        if (coll_test_point(object->position, 16, state->target, radius)) {
            hit = 1;
            qcopy(object->position, g_collision_hit_l05.pushed.i);
        }
        if (hit || CollLine(previous_position, object->position, 16, state->target, 0)) {
            collision = &g_collision_hit_l05;
            if (collision->moby) {
                snd_play_from_class_bank(7, 0, object, 0xFBF);
                qcopy(object->position, &collision->point.f);
                projectile_impact_spawn_l05_pal(object, state, object->position);
                ShotEndFlight(object, state);
                return;
            }
        }
        ShotEndFlight(object, state);
        return;
    }
    if (GetCollHitMaterial() != 6) {
        hit = 0;
        radius = 1.0f;
        if (state->is_large)
            radius = 1.5f;
        if (coll_test_point(object->position, 16, state->target, radius)) {
            hit = 1;
            qcopy(object->position, g_collision_hit_l05.pushed.i);
        }
        if (hit || CollLine(previous_position, object->position, 16, state->target, 0)) {
            snd_play_from_class_bank(7, 0, object, 0xFBF);
            qcopy(object->position, (f32 (*)[4])g_collision_hit_l05.point.i);
            projectile_impact_spawn_l05_pal(object, state, object->position);
            ShotEndFlight(object, state);
            return;
        }
    }
    qcopy(trail_position, previous_position);
    FastVecSub(trail_step, object->position, previous_position);
    FastVecScale(trail_step, trail_step, 0.333f);
    for (i = 2; i >= 0; i--) {
        FastVecAdd(trail_position, trail_position, trail_step);
        value = math_random_angle();
        angle = math_random_angle();
        vec_build_spherical_offset(trail_velocity, 0.015000001f, value, angle);
        if (state->is_large) {
            particle = part_spawn_trailing_spark(trail_position, trail_velocity, 0x4FFF0040, 0x1FFF0040, 8, 1, 30000.0f);
            if (particle)
                particle->texture = g_particle_texture_table_l05[97][7];
            particle = part_spawn_trailing_spark(trail_position, trail_velocity, 0x4FFF2040, 0x1FFF2040, 8, 1, 15000.0f);
        } else {
            particle = part_spawn_trailing_spark(trail_position, trail_velocity, 0x4F00FF20, 0x1F00FF20, 8, 1, 30000.0f);
            if (particle)
                particle->texture = g_particle_texture_table_l05[97][7];
            particle = part_spawn_trailing_spark(trail_position, trail_velocity, 0x4F20FF20, 0x1F20FF20, 8, 1, 15000.0f);
        }
        if (particle)
            particle->texture = g_particle_texture_table_l05[97][7];
    }
}
