#include "common.h"
#include "pal_units.h"
#include "pvars/colliding_trail_projectile.h"
#include "structs/hero.h"

#include "pvars/meteor_gun.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"

extern int g_projectile_buffers_ready SDATA(ref_L00_003DBF50_03);
extern char *g_projectile_effect_buffer_a;
extern char *g_projectile_effect_buffer_b;
extern char *g_projectile_effect_buffer_c;
extern void part_clear_effect_buffers(void);
extern int weapon_throw_along_camera_arc_pal(char *, char *);
extern float g_projectile_speed_min SDATA(ref_L00_003DBF50_13);
extern float g_projectile_speed_max SDATA(ref_L00_003DBF50_14);
extern int part_alloc_effect_slot(char *, float, float, float, int);

/* Spawns moby class 0xB2E at pos for parent and sets its state up (the three shared buffers
 * on first use), hands dir to the target record at g_hero + 0xBF8 when there is one,
 * and passes dir with a random spread and a random speed through vec_scale_to_length. */
char *projectile_spawn_small_pal(Moby *parent, int arg, char *pos, char *dir)
{
    float velocity[4];
    Moby *object = CreateMoby(MOBY_CLASS_COLLIDING_TRAIL_PROJECTILE);
    CollidingTrailProjectileVars *state;
    float length;

    if (object) {
        object->state = 0;
        state = object->pvars;
        object->update_dist = 255;
        object->draw_dist = 255;
        state->spin = math_random_angle();
        state->spin_speed = math_random_float_range(0.44680437f, PAL_SPEED(DEG(36)));
        state->save_record = parent->oclass;
        state->has_hit = 0;
        qcopy(object->position, pos);
        object->scale = math_random_float_range(0.01f, 0.0125f);
        object->flags |= MOBY_OWN_MATRIX;
        object->glow_color = 0x7f4080ff;
        state->save_index = arg;
        {
            MeteorGunVars *parentState = parent->pvars;

            if (!g_projectile_buffers_ready) {
                char *p = parentState->buffer;

                g_projectile_effect_buffer_a = p;
                p = mem_round_up_16(p + 0x100);
                g_projectile_effect_buffer_b = p;
                p = mem_round_up_16(p + 0x4b00);
                g_projectile_effect_buffer_c = p;
                mem_round_up_16(p + 0xa0);
                part_clear_effect_buffers();
                g_projectile_buffers_ready = 1;
            }
        }
        if (g_hero.aim_target) {
            length = FastVecLength(dir);
            if (length == 0.0f)
                length = 1.0f;
            vec_compute_object_to_target(g_hero.aim_target, pos, dir, length);
            qcopy(state, dir);
        } else {
            weapon_throw_along_camera_arc_pal(object, state);
        }
        qcopy(velocity, dir);
        velocity[0] += math_random_float_range(-0.15f, 0.15f);
        velocity[1] += math_random_float_range(-0.15f, 0.15f);
        length = math_random_float_range(g_projectile_speed_min * (0.020000001f),
                                     g_projectile_speed_max * (0.020000001f));
        vec_scale_to_length(velocity, velocity, length * 0.5f);
        *(int *)((char *)state + 0x6c) = 96;
        state->timer = 567;
        state->effect_slot = part_alloc_effect_slot(object, 1.0f, 1.0f, 1.0f, 0);
    }
    return object;
}
