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

extern void *part_spawn_water_drop_pal(char *p, float *q, int angle, int speed);

/* Per frame: scales the value one helper returns by the factor another helper returns, stores both scaled samples and a third sample into a three-float record, and hands the record to a setter with two selector results. */
void part_emit_spark_burst_pal(char *self)
{
    float velocity[3];
    float angle;
    float speed;
    int i;
    int life;
    int kind;

    for (i = 47; i >= 0; i--) {
        angle = math_random_angle();
        speed = math_random_float_range(0.0f, 0.060000002f);
        velocity[0] = FastCos(angle) * speed;
        velocity[1] = FastSin(angle) * speed;
        velocity[2] = math_random_float_range(0.060000002f, PAL_SPEED(PER_SEC(6.5f)));
        life = math_random_int_range(90, 120);
        kind = math_random_int_below(2);
        part_spawn_water_drop_pal(self + 16, velocity, kind, life);
    }
}

extern CollisionHit g_collision_hit;
extern void STUB_printf(const char *, ...);
extern char g_str_hero_under_falling_debug[];
extern int g_ripple_surfaces[] __attribute__((sda));
extern int g_ripple_surface_count[] __attribute__((sda));
extern int stub_empty_30(void);

/* Checks whether a falling chunk is over the hero: the chunk lands on the hero, ripples the
   water, counts the hit and may resume the music (PAL: same as USA v1.01). */
void hero_check_under_falling_object_pal(Moby *self)
{
    unsigned char *target = (unsigned char *)g_collision_hit.moby;
    FallingChunkVars *state = self->pvars;
    Moby *object;
    unsigned char *obj_state;
    FallingChunkVars *object_vars;
    float unused_hit[4];
    float surface_point[4];
    int mode;

    if (target == 0) {
        if (state->lock_mode != 2)
            return;
    }
    mode = state->lock_mode;
    object = target;
    if (mode == 2)
        object = state->player;
    if (object->pclass->type == 18) {
        obj_state = object->pvars;
        if (obj_state != 0) {
            if (*(short *)(obj_state + 0x16) == 0) {
                *(int *)surface_point = 0;
                if (mode != 2)
                    SampleSurfaceHeightMap(surface_point, unused_hit, self->position[0], self->position[1], self->position[2]);
                else
                    SampleSurfaceHeightMap(surface_point, unused_hit, state->wave_position[0], state->wave_position[1], state->wave_position[2]);
                object_vars = object->pvars;
                if (self->position[2] > surface_point[0] && object_vars->velocity[3] == 0.0f) {
                    state->player = object;
                    state->lock_mode = 2;
                    return;
                }
                if (obj_state[0x14] == 0) {
                    RippleDisturb(g_ripple_surfaces[0], g_ripple_surface_count[0], 1, self->position[0], self->position[1], 0.5f, -0.03f);
                    if (stub_empty_30() == 0) {
                        object->command += 1;
                        if (object->command >= 25) {
                            if (g_music_state.secondary.state == STREAM_READY && g_music_state.secondary.track < 6000)
                                snd_resume_music_stream();
                        }
                        if (object->group != MOBY_NO_GROUP)
                            moby_set_byte_on_group(object->group, object->command);
                    }
                }
                state->has_burst = 0;
            } else {
                state->has_burst = 1;
            }
        } else {
            STUB_printf(g_str_hero_under_falling_debug, object->oclass);
        }
        state->lock_mode = 1;
    } else {
        state->lock_mode = 0;
    }
}
