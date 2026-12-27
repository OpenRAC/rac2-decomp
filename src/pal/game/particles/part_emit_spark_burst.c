#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "game/audio.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/ui.h"

#include "pvars/falling_chunk.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "game/render.h"
#include "structs/water_pool.h"

extern void *part_spawn_water_drop_pal(char *p, float *q, int angle, int speed);

/* Per frame: scales the value one helper returns by the factor another helper returns, stores both scaled samples and a third sample into a three-float record, and hands the record to a setter with two selector results. */
void part_emit_spark_burst_pal(Moby *self)
{
    float velocity[3];
    float angle;
    float speed;
    int i;
    int lifetime;
    int spark_type;

    for (i = 47; i >= 0; i--) {
        angle = math_random_angle();
        speed = math_random_float_range(0.0f, 0.060000002f);
        velocity[0] = FastCos(angle) * speed;
        velocity[1] = FastSin(angle) * speed;
        velocity[2] = math_random_float_range(0.060000002f, PAL_SPEED(PER_SEC(6.5f)));
        lifetime = math_random_int_range(90, 120);
        spark_type = math_random_int_below(2);
        part_spawn_water_drop_pal(self->position, velocity, spark_type, lifetime);
    }
}

extern CollisionHit g_collision_hit;
extern void STUB_printf(const char *, ...);
extern char g_str_hero_under_falling_debug[];
extern int g_ripple_surfaces[] __attribute__((sda));
extern int g_ripple_surface_count[] __attribute__((sda));

/* Checks whether a falling chunk is over the hero: the chunk lands on the hero, ripples the
   water, counts the hit and may resume the music (PAL: same as USA v1.01). */
void hero_check_under_falling_object_pal(Moby *self)
{
    Moby *hero_slot = g_collision_hit.moby;
    FallingChunkVars *vars = self->pvars;
    Moby *object;
    WaterControl *player_vars;
    FallingChunkVars *player_vars2;
    float aux_vec[4];
    float ground_vec[4];
    int mode;

    if (hero_slot == 0) {
        if (vars->lock_mode != 2)
            return;
    }
    mode = vars->lock_mode;
    object = hero_slot;
    if (mode == 2)
        object = vars->player;
    if (object->pclass->type == MOBY_TYPE_WATER) {
        player_vars = object->pvars;
        if (player_vars != 0) {
            if (player_vars->freeze_timer == 0) {
                *(int *)ground_vec = 0;
                if (mode != 2)
                    SampleSurfaceHeightMap(ground_vec, aux_vec, self->position[0], self->position[1], self->position[2]);
                else
                    SampleSurfaceHeightMap(ground_vec, aux_vec, vars->wave_position[0], vars->wave_position[1], vars->wave_position[2]);
                player_vars2 = object->pvars;
                if (self->position[2] > ground_vec[0] && player_vars2->velocity[3] == 0.0f) {
                    vars->player = object;
                    vars->lock_mode = 2;
                    return;
                }
                if (player_vars->is_frozen == 0) {
                    RippleDisturb(g_ripple_surfaces[0], g_ripple_surface_count[0], 1, self->position[0], self->position[1], 0.5f, -0.03f);
                    if (stub_empty_30() == 0) {
                        object->command += 1;
                        if (object->command >= 25) {
                            if (g_music_state.secondary.state == STREAM_READY && g_music_state.secondary.track < 6000)
                                snd_resume_music_stream();
                        }
                        if (object->group != MOBY_NO_GROUP)
                            moby_set_group_command(object->group, object->command);
                    }
                }
                vars->has_burst = 0;
            } else {
                vars->has_burst = 1;
            }
        } else {
            STUB_printf(g_str_hero_under_falling_debug, object->oclass);
        }
        vars->lock_mode = 1;
    } else {
        vars->lock_mode = 0;
    }
}
