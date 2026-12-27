#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/particles.h"
/* Creates the child, copies both full vectors and initializes its motion.
 * Returns the created object or null; the fifth integer slot and float input are preserved. */
#include "moby_classes.h"
#include "pvars/yeedil_homing_shot.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float g_homing_shot_speed_scale __attribute__((sda));
extern int g_homing_shot_spark_count __attribute__((sda));


/* Creates a homing shot (moby class 4855) at a position, aimed at a target, and returns it. */
char *homing_shot_spawn_l20(char *template, char *position, char *direction, char *target_pos, int travel_frames,
                        float power) {
    Moby *shot;
    YeedilHomingShotVars *state;
    char *pos;
    VecQuad predicted;
    float value;

    shot = CreateMoby(MOBY_CLASS_HOMING_SHOT_5);
    if (shot != 0) {
        moby_init_child_from_parent(shot, template);
        pos = shot->position;
        qcopy(pos, position);
        shot->scale =
            shot->pclass->scale * g_homing_shot_speed_scale;
        state = shot->pvars;
        qcopy(state, direction);
        state->power = power;
        state->angle = math_random_angle();
        state->speed = math_random_float_range(PER_SEC(DEG(180)), PER_SEC(DEG(360)));
        state->homing = 0;
        value = IntToFloat(travel_frames);
        state->homing_step = 1.0f / value;
        FastVecScale(&predicted, direction, (float)(travel_frames >> 1));
        FastVecAdd(&predicted, &predicted, position);
        FastVecSub(state->direction, target_pos, &predicted);
        value = FastVecLength(state);
        vec_scale_to_length(state->direction, state->direction, value);
        part_spawn_spark_ring_l11(pos, g_homing_shot_spark_count);
        snd_play_from_class_bank(0, 0, shot, 0x12F7);
    }
    return shot;
}
