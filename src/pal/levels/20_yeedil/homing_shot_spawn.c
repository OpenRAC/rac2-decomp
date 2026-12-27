#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
/* homing_l20_shot_spawn_pal, the PAL copy of homing_l20_shot_spawn: the same C, where the motion
 * range constants are scaled by 6/5 and the rate takes the 50 Hz scale. */
/* Creates the child, copies both full vectors and initializes its motion.
 * Returns the created object or null; the fifth integer slot and float input are preserved. */
#include "moby_classes.h"
#include "pvars/yeedil_homing_shot.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float g_homing_shot_speed_scale __attribute__((sda));
extern int g_homing_shot_spark_count __attribute__((sda));

extern void part_l11_spawn_spark_ring_pal(char *, int);

char *homing_l20_shot_spawn_pal(char *template, char *position, char *direction, char *target_pos, int travel_frames,
                        float speed) {
    Moby *homing_shot;
    YeedilHomingShotVars *state;
    char *dst;
    VecQuad buf;
    float r;

    homing_shot = CreateMoby(MOBY_CLASS_HOMING_SHOT_5);
    if (homing_shot != 0) {
        moby_init_child_from_parent(homing_shot, template);
        dst = homing_shot->position;
        qcopy(dst, position);
        homing_shot->scale =
            homing_shot->pclass->scale * g_homing_shot_speed_scale;
        state = homing_shot->pvars;
        qcopy(state, direction);
        state->power = speed;
        state->angle = math_random_angle();
        state->speed = math_random_float_range(PAL_SPEED(PER_SEC(DEG(180))), PAL_SPEED(PER_SEC(DEG(360))));
        state->homing = 0;
        r = IntToFloat(travel_frames);
        state->homing_step = 1.0f / ((r * 5.0f + 2.0f) * 0.16666667f);
        FastVecScale(&buf, direction, (float)(travel_frames >> 1));
        FastVecAdd(&buf, &buf, position);
        FastVecSub(state->direction, target_pos, &buf);
        r = FastVecLength(state);
        vec_scale_to_length(state->direction, state->direction, r);
        part_l11_spawn_spark_ring_pal(dst, g_homing_shot_spark_count);
        snd_play_from_class_bank(0, 0, homing_shot, 0x12F7);
    }
    return homing_shot;
}
