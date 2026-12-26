#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

/* part_spawn_timed_effect_near_anchor_pal, the PAL copy of part_spawn_timed_effect_near_anchor: the same C, where the timer's reload
   value is scaled to 50 Hz and 1.0f / 60.0f becomes 0.020000001f. g_timed_effect_duration is a word: USA's
   halfword load is its narrowing to the u16 timer, which the scale here no longer allows. */


extern float *arena_get_center_point(void *);
extern char *joba_swirl_effect_create_pal(void *, void *, void *, float, float, float, float);
extern s32 g_timed_effect_duration __attribute__((sda));
extern s32 g_timed_effect_chance __attribute__((sda));
extern float g_timed_effect_gravity __attribute__((sda));
extern float g_timed_effect_radius __attribute__((sda));

typedef struct JobObject JobObject;

/* The record behind an object's +0x68 pointer for the kind handled by this function. */
typedef struct {
    u8 pad00[0x20];
    float health;           /* +0x20 */
    u8 pad24[0x34 - 0x24];
    u8 f34;
    u8 pad35[0x1FC - 0x35];
    u16 spawn_timer;         /* +0x1FC */
} JobState;

struct JobObject {
    u8 pad00[0x68];
    JobState *state;        /* +0x68 */
};

/* Spawns the effect at a random point around the object's anchor when its timer runs out. */
void part_spawn_timed_effect_near_anchor_pal(JobObject *object)
{
    float position[4], velocity[4], acceleration[4];
    JobState *state = object->state;
    float angle;
    float *base;
    int chance;
    u16 timer;

    if (FastDecTimer(&state->spawn_timer)) {
        timer = (g_timed_effect_duration * 5 + 2) / 6;
        chance = g_timed_effect_chance;
        state->spawn_timer = timer;
        if (!math_random_int_below(chance)) {
            qcopy(position, ((VecQuad *)g_hero.motion.pos));
            FastVecSub(velocity, position, arena_get_center_point(object));
            velocity[2] = 0;
            vec_scale_to_length(velocity, velocity, g_timed_effect_radius);
            FastVecAdd(position, velocity, arena_get_center_point(object));
            position[2] += 5.0f;
        } else {
            angle = math_random_float_range(-3.1415927410125732f, 3.1415927410125732f);
            base = arena_get_center_point(object);
            position[0] = base[0] + g_timed_effect_radius * FastCos(angle);
            base = arena_get_center_point(object);
            position[1] = base[1] + g_timed_effect_radius * FastSin(angle);
            position[2] = arena_get_center_point(object)[2] + 5.0f;
        }
        *(VecQuad *)acceleration = 0;
        acceleration[2] = g_timed_effect_gravity * 0.020000001f;
        *(VecQuad *)velocity = *(VecQuad *)acceleration;
        joba_swirl_effect_create_pal(object, velocity, position, state->health, (float)state->f34, 1.0f,
                          550.0f);
    }
}
