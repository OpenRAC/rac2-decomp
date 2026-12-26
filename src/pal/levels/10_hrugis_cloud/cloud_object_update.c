#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct CloudObjectUpdateVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad_18[0x10];
    /* 0x28 */ s32 unk_28;
} CloudObjectUpdateVars;

extern int math_random_int_below(int);
extern float math_random_float_range(float, float);
extern int fast_dec_word_timer(void *);
extern char g_cloud_path_points[];
extern char g_cloud_target_pos[16] __attribute__((sda));
extern float vec_spring_to_target(void *, void *, void *, float, float, float);
extern float fast_vec_dist(void *, void *);
extern void moby_set_state(void *, int, int);
extern void FastVecAdd(void *, void *, void *);
extern float FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, float);
extern float FastAddRotations(float, float);
extern int cloud_check_object_blocked(void *);
extern char *moby_spawn_explosion_effect_pal(void *, int, int, int, int, int, int, int, float);
extern char *moby_spawn_large_explosion_pal(void *, int, int, int, int, int, int, int, int, int, int, float);
extern void DeleteMoby(void *);
extern void cloud_object_bounce_velocity_pal(void *);
extern void cloud_drop_reward(char *, int);
extern char *cloud_spawn_object_pal(int);

/* Update of a cloud object spawned by func_PAL_L10_00433CD0. State 0 waits for the timer at
   work+0x1C; state 1 steers to its point in D_L10_002BAC40 (state 2 within 2 units); state 2
   steers to the 16-byte target D_L10_001B1790 and bursts there. Then the velocity at work+0
   moves the object and decays, the angles spin, and leaving the 2..1021 box (or
   func_L10_0042E590) bursts it as well; otherwise func_PAL_L10_004342B0 runs on a random half of the frames.
   -G16 for the $gp target; -frac2-gcse-unsplit-edges keeps the object+0x10 PRE copy in the
   dispatch block, as retail (the split edge of the state-0 timer test would get its own). */
void cloud_object_update_pal(Moby *object)
{
    CloudObjectUpdateVars *st = object->pvars;

    switch (object->state) {
    case 0:
        if (fast_dec_word_timer((char *)st + 0x1C))
            moby_set_state(object, 1, -1);
        break;
    case 1: {
        float speed = math_random_float_range(2.0f, 4.0f) * 0.020000001f;
        vec_spring_to_target(object->position, g_cloud_path_points + st->unk_28 * 16, (char *)st + 0x18,
                      0.0012f, 0.040000003f, speed);
        if (fast_vec_dist(object->position, g_cloud_path_points + st->unk_28 * 16) < 2.0f)
            moby_set_state(object, 2, -1);
        break;
    }
    case 2:
        vec_spring_to_target(object->position, g_cloud_target_pos, (char *)st + 0x18, 0.0048f, 0.0048f,
                      0.16000001f);
        if (fast_vec_dist(object->position, g_cloud_target_pos) < 0.5f) {
            if (object->oclass == 0x1315)
                moby_spawn_explosion_effect_pal(object->position, 0, 0, 0, 0, 15, 0, 1, 0.7f);
            else
                moby_spawn_large_explosion_pal(object->position, 0, 0, 0, 0, 10, 20, 1, 1, 0, 0, 0.7f);
            cloud_spawn_object_pal(st->unk_14);
            DeleteMoby(object);
            return;
        }
        break;
    }
    FastVecAdd(object->position, object->position, st);
    vec_scale_to_length(st, st, FastVecLength(st) * 0.9875f);
    object->rot[2] = FastAddRotations(object->rot[2], 0.03f);
    object->rot[0] = FastAddRotations(object->rot[0], 0.01f);
    object->rot[1] = FastAddRotations(object->rot[1], -0.02f);
    if (cloud_check_object_blocked(object) || object->position[0] < 2.0f || object->position[0] > 1021.0f ||
        object->position[1] < 2.0f || object->position[1] > 1021.0f ||
        object->position[2] < 2.0f || object->position[2] > 1021.0f) {
        cloud_drop_reward(object, 0);
        if (object->oclass == 0x1315)
            moby_spawn_explosion_effect_pal(object->position, 0, 0, 0, 0, 30, 0, 1, 0.7f);
        else
            moby_spawn_large_explosion_pal(object->position, 0, 0, 0, 0, 20, 40, 1, 1, 0, 0, 0.7f);
        cloud_spawn_object_pal(st->unk_14);
        DeleteMoby(object);
    } else if (math_random_int_below(2)) {
        cloud_object_bounce_velocity_pal(object);
    }
}
