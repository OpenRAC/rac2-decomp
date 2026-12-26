#include "names.h"
/* Creates the child, copies both full vectors and initializes its motion.
 * Returns the created object or null; the fifth integer slot and float input are preserved. */
#include "common.h"
#include "pvars/yeedil_homing_shot.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern float g_homing_shot_speed_scale __attribute__((sda));
extern int g_homing_shot_spark_count __attribute__((sda));

extern void moby_init_child_from_parent(u8 *, u8 *);
extern float math_random_angle(void);
extern float math_random_float_range(float a, float b);
extern float IntToFloat(int);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, float);
extern void part_l11_spawn_spark_ring(char *, int);
extern int snd_play_from_class_bank(int, int, char *, int);

/* Creates a homing shot (moby class 4855) at a position, aimed at a target, and returns it. */
char *homing_l20_shot_spawn(char *template, char *position, char *direction, char *target_pos, int travel_frames,
                        float power) {
    Moby *shot;
    YeedilHomingShotVars *state;
    char *pos;
    VecQuad predicted;
    float value;

    shot = CreateMoby(0x12F7 /* moby class 4855 */);
    if (shot != 0) {
        moby_init_child_from_parent((u8 *)shot, (u8 *)template);
        pos = shot->position;
        qcopy(pos, position);
        shot->scale =
            *(float *)((u32)((u8 *)shot->pclass) + 0x24) * g_homing_shot_speed_scale;
        state = shot->pvars;
        qcopy(state, direction);
        state->power = power;
        state->unk_24 = math_random_angle();
        state->speed = math_random_float_range(0.052359886f, 0.10471977f);
        *(int *)&state->unk_30 = 0;
        value = IntToFloat(travel_frames);
        state->unk_34 = 1.0f / value;
        FastVecScale(&predicted, direction, (float)(travel_frames >> 1));
        FastVecAdd(&predicted, &predicted, position);
        FastVecSub(state->unk_10, target_pos, &predicted);
        value = FastVecLength(state);
        vec_scale_to_length(state->unk_10, state->unk_10, value);
        part_l11_spawn_spark_ring(pos, g_homing_shot_spark_count);
        snd_play_from_class_bank(0, 0, shot, 0x12F7);
    }
    return shot;
}
