#include "include_asm.h"
#include "moby_classes.h"
#include "names.h"

typedef unsigned char u8;
typedef short s16;

extern u8 *g_moby_l04_pool;
extern u8 *g_route_path_table[];
extern int g_current_lap[] __attribute__((sda));
extern int g_race_time_ticks[] __attribute__((sda));
extern float math_random_float_range(float, float);
extern int FloatToInt(float);

/* Collects the racers, sorts their recorded times, and records each rank and
   the next racer in the ordered list. */
void race_sort_racers_by_finish_time(u8 *player) {
    u8 *racers[24], **next_racer;
    u8 *vars = *(u8 **)(player + 0x68), *racer, *racer_vars, *route;
    int *racer_slot = (int *)(vars + 0x1E4);
    int i, j, racer_count = 1, finish_a, finish_b, slots_left;
    float length, distance;

    next_racer = racers + 1;
    *(u8 **)(vars + 0x39C) = player;
    racers[0] = player;
    for (slots_left = 19; slots_left >= 0; slots_left--, racer_slot++) {
        if (*racer_slot != -1) {
            racer = g_moby_l04_pool + (*racer_slot << 8);
            racer_vars = *(u8 **)(racer + 0x68);
            *next_racer++ = racer;
            racer_count++;
            if (*(int *)(racer_vars + 0x1A0) == 0) {
                route = g_route_path_table[*(int *)(vars + 0x1A8)];
                length = (float)*(int *)route * *(float *)(route + 0x1C);
                distance = length - *(float *)(racer_vars + 0x11C) +
                           length * (float)(g_current_lap[0] - *(int *)(racer_vars + 0x160));
                if (distance <= 0.0f) {
                    distance = math_random_float_range(10.0f, 20.0f);
                }
                *(int *)(racer_vars + 0x1A0) = FloatToInt(distance * 3.0f);
                if (*(int *)(racer_vars + 0x1A0) < 6) {
                    *(int *)(racer_vars + 0x1A0) = 6;
                }
                *(int *)(racer_vars + 0x1A0) += g_race_time_ticks[0];
            }
        }
    }
    {
        int i;
        for (i = 0; i < racer_count - 1; i++) {
            for (j = 0; j < racer_count - i - 1; j++) {
                finish_a = 0;
                finish_b = 0;
                {
                    u8 *racer = racers[j];
                    if (*(s16 *)(racer + 0xAA) == 0xBBC /* moby class 3004 */) {
                        finish_a = g_race_time_ticks[0];
                    } else if (*(s16 *)(racer + 0xAA) == MOBY_CLASS_ENEMY_HOVERBIKE) {
                        finish_a = *(int *)(*(u8 **)(racer + 0x68) + 0x1A0);
                    }
                }
                {
                    u8 *racer = racers[j + 1];
                    if (*(s16 *)(racer + 0xAA) == 0xBBC /* moby class 3004 */) {
                        finish_b = g_race_time_ticks[0];
                    } else if (*(s16 *)(racer + 0xAA) == MOBY_CLASS_ENEMY_HOVERBIKE) {
                        finish_b = *(int *)(*(u8 **)(racer + 0x68) + 0x1A0);
                    }
                }
                if (finish_b < finish_a) {
                    u8 *racer = racers[j];
                    racers[j] = racers[j + 1];
                    racers[j + 1] = racer;
                }
            }
        }
    }
    *(u8 **)(vars + 0x39C) = racers[0];
    for (i = 0; i < racer_count; i++) {
        u8 *racer, *racer_vars;
        racer = racers[i];
        if (*(s16 *)(racer + 0xAA) == 0xBBC /* moby class 3004 */) {
            *(int *)(vars + 0x320) = i + 1;
            if (i == racer_count - 1) {
                *(u8 **)(vars + 0x3A0) = 0;
            } else {
                *(u8 **)(vars + 0x3A0) = racers[i + 1];
            }
        } else if (*(s16 *)(racer + 0xAA) == MOBY_CLASS_ENEMY_HOVERBIKE) {
            racer_vars = *(u8 **)(racer + 0x68);
            racer_vars[0xA2] = i + 1;
            if (i == racer_count - 1) {
                *(u8 **)(racer_vars + 0x1A4) = 0;
            } else {
                *(u8 **)(racer_vars + 0x1A4) = racers[i + 1];
            }
        }
    }
}

typedef unsigned int u32;

/* Copies one quadword (16 bytes) from src to dst. */
static __inline__ void qcopy(void *dst, const void *src) {
    __asm__ __volatile__("lq $2,0x0(%1)\n\tsq $2,0x0(%0)"
                         : : "r"(dst), "r"(src) : "$2", "memory");
}

/* Eight-sample trail records; the retail loop visits 140 entries of stride 0x150. */
typedef struct Trail {
    float points[8][4];
    float velocities[8][4];
    float origin[4];
    float *offset, *impulse;
    short ages[8], landed[8];
    int count, lifetime;
    u32 colour;
    int active;
    char *owner;
    int tail;
} Trail;
extern Trail g_racer_trail_pool[] __attribute__((sda));
extern unsigned char g_hero_state[];
extern int g_race_bike_mode __attribute__((sda));
extern void *g_race_controller __attribute__((sda));
extern void FastVecAdd(float *, float *, float *);
extern void FastVecScale(float *, float *, float);
extern void matrix_mul_vec3(float *, float *, char *);
extern int fast_dec_word_timer(int *);
extern int FastTweenColor(int, int, float);
extern void trail_update_active_entries(void *);
extern void gfx_add_draw_callback_first(void (*)(void *), void *);
/* Moves the trails left behind by the racers: drops them to the ground, ages them, adds new points and fades finished ones away. */
void racer_update_trails(void)
{
    float offset[4] __attribute__((aligned(16)));
    float floor_z, impulse_scale;
    Trail *trail;
    float *point, *velocity;
    float gravity;
    short *age;
    int i, j, count;
    char *owner;
    for (i = 0; i < 140; i++) {
        trail = &g_racer_trail_pool[i];
        if (!trail->active)
            continue;
        owner = trail->owner;
        count = trail->count;
        if (*(short *)(owner + 0xaa) == 0xbbc /* moby class 3004 */) {
            /* Through a pointer, as retail keeps the hero base in a register. */
            unsigned char *hero = g_hero_state;
            floor_z = *(float *)(hero + 0x318) + 0.1f;
        } else {
            floor_z = *(float *)(owner + 0x18) - 0.25f;
        }
        for (j = 0; j < count; j++) {
            float widthStep = 0.0009f;
            gravity = 0.0019444445f;
            point = trail->points[j];
            age = &trail->ages[j];
            velocity = trail->velocities[j];
            /* velocities[j][2], addressed from the point as retail does. */
            if ((*age)++ > 10)
                ((float *)((char *)point + 0x80))[2] -= gravity;
            impulse_scale = 1.0f;
            impulse_scale -= (*age - 5) * 0.01f;
            FastVecAdd(point, point, velocity);
            FastVecScale(offset, trail->impulse, impulse_scale);
            FastVecAdd(point, point, offset);
            if (point[2] < floor_z) {
                point[2] = floor_z;
                trail->landed[j] = 1;
            }
            point[3] = trail->ages[0] * widthStep + 0.01f + *age * widthStep;
        }
        if (count < 8 &&
            ((*(short *)(trail->owner + 0xaa) == 0xbbc /* moby class 3004 */ && g_race_bike_mode) ||
             (*(short *)(trail->owner + 0xaa) == MOBY_CLASS_ENEMY_HOVERBIKE &&
              *(int *)(*(char **)(trail->owner + 0x68) + 0x244)))) {
            if (trail->ages[count - 1] < 3)
                continue;
            point = trail->points[count];
            matrix_mul_vec3(offset, trail->origin, trail->owner + 0xc0);
            FastVecAdd(point, trail->offset, offset);
            FastVecAdd(point, point, trail->impulse);
            qcopy(trail->velocities[count], offset);
            point[3] = 0.005f;
            trail->ages[count] = 0;
            trail->count++;
        } else if (trail->landed[count - 1] == 1) {
            if (fast_dec_word_timer(&trail->lifetime)) {
                trail->active = 0;
            } else {
                trail->colour = FastTweenColor(0x00858585, 0x80858585,
                    trail->lifetime * 0.033333335f);
            }
        }
    }
    gfx_add_draw_callback_first(trail_update_active_entries, g_race_controller);
}
