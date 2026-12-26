#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct CloudObjectVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad_18[0x10];
    /* 0x28 */ s32 unk_28;
} CloudObjectVars;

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
extern char *space_explosion_emit_burst(void *, int, int, int, int, int, int, int, float);
extern char *part_spawn_shockwave_burst(void *, int, int, int, int, int, int, int, int, int, int, float);
extern void DeleteMoby(void *);
extern void cloud_probe_object_obstacle(void *);
extern void cloud_drop_reward(char *, int);
extern char *cloud_spawn_object(int);

/* Update of a cloud object spawned by func_L10_0042DF10. State 0 waits for the timer at
   work+0x1C; state 1 steers to its point in D_L10_002BAC40 (state 2 within 2 units); state 2
   steers to the 16-byte target D_L10_001B1790 and bursts there. Then the velocity at work+0
   moves the object and decays, the angles spin, and leaving the 2..1021 box (or
   func_L10_0042E590) bursts it as well; otherwise func_L10_0042E4D0 runs on a random half of the frames.
   -G16 for the $gp target; -frac2-gcse-unsplit-edges keeps the object+0x10 PRE copy in the
   dispatch block, as retail (the split edge of the state-0 timer test would get its own). */
void cloud_object_update(Moby *object)
{
    CloudObjectVars *work = object->pvars;

    switch (object->state) {
    case 0:
        if (fast_dec_word_timer((char *)work + 0x1C))
            moby_set_state(object, 1, -1);
        break;
    case 1: {
        float speed = math_random_float_range(2.0f, 4.0f) * 0.016666668f;
        vec_spring_to_target(object->position, g_cloud_path_points + work->unk_28 * 16, (char *)work + 0x18,
                      0.00083333335f, 0.027777778f, speed);
        if (fast_vec_dist(object->position, g_cloud_path_points + work->unk_28 * 16) < 2.0f)
            moby_set_state(object, 2, -1);
        break;
    }
    case 2:
        vec_spring_to_target(object->position, g_cloud_target_pos, (char *)work + 0x18, 0.0033333334f, 0.0033333334f,
                      0.13333334f);
        if (fast_vec_dist(object->position, g_cloud_target_pos) < 0.5f) {
            if (object->oclass == 0x1315 /* moby class 4885 */)
                space_explosion_emit_burst(object->position, 0, 0, 0, 0, 15, 0, 1, 0.7f);
            else
                part_spawn_shockwave_burst(object->position, 0, 0, 0, 0, 10, 20, 1, 1, 0, 0, 0.7f);
            cloud_spawn_object(work->unk_14);
            DeleteMoby(object);
            return;
        }
        break;
    }
    FastVecAdd(object->position, object->position, work);
    vec_scale_to_length(work, work, FastVecLength(work) * 0.9875f);
    object->rot[2] = FastAddRotations(object->rot[2], 0.03f);
    object->rot[0] = FastAddRotations(object->rot[0], 0.01f);
    object->rot[1] = FastAddRotations(object->rot[1], -0.02f);
    if (cloud_check_object_blocked(object) || object->position[0] < 2.0f || object->position[0] > 1021.0f ||
        object->position[1] < 2.0f || object->position[1] > 1021.0f ||
        object->position[2] < 2.0f || object->position[2] > 1021.0f) {
        cloud_drop_reward(object, 0);
        if (object->oclass == 0x1315 /* moby class 4885 */)
            space_explosion_emit_burst(object->position, 0, 0, 0, 0, 30, 0, 1, 0.7f);
        else
            part_spawn_shockwave_burst(object->position, 0, 0, 0, 0, 20, 40, 1, 1, 0, 0, 0.7f);
        cloud_spawn_object(work->unk_14);
        DeleteMoby(object);
    } else if (math_random_int_below(2)) {
        cloud_probe_object_obstacle(object);
    }
}
