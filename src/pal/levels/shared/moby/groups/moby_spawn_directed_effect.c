/* moby_spawn_directed_effect_pal, the PAL copy of space_shot_spawn: the same C, where the step 1/60 becomes 0.020000001f and the timer takes the 50 Hz scale, stored after the rate. */
#include "common.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"

/* The fields of the spawned object and of its state that this function fills. */
typedef struct {
    float vec[4];               /* 0x00 */
    int a2;                     /* 0x10 */
    int zero;                   /* 0x14 */
    int count;                  /* 0x18 */
    float rate;                 /* 0x1C */
    char *a3;                   /* 0x20 */
    int flag;                   /* 0x24 */
    int value;                  /* 0x28 */
} SpawnState;


extern float g_effect_time_scale __attribute__((sda));
extern float g_effect_count_divisor __attribute__((sda));
extern int g_effect_state_value __attribute__((sda));

Moby *moby_spawn_directed_effect_pal(float *pos, float *vec, int param, Moby *parent, int flag)
{
    Moby *shot;

    if (flag != 0)
        shot = CreateMoby(MOBY_CLASS_HOMING_PROJECTILE_4);
    else
        shot = CreateMoby(MOBY_CLASS_HOMING_PROJECTILE_3);
    if (shot != 0) {
        SpawnState *st;
        float step;
        int count;

        shot->in_view = 1;
        shot->state = 1;
        shot->update_dist = 0xFF;
        st = shot->pvars;
        shot->draw_dist = 0x1FF;
        step = g_effect_time_scale * (0.020000001f);
        st->flag = flag;
        count = FloatToInt(g_effect_count_divisor);
        st->count = count;
        st->a2 = param;
        st->a3 = (char *)parent;
        st->zero = 0;
        st->rate = 1.0f / g_effect_count_divisor;
        st->value = PAL_FRAMES(g_effect_state_value);
        qcopy(shot->position, pos);
        shot->scale = shot->scale * 0.5f;
        vec_scale_to_length(st, vec, step);
        vec_scale_to_length(shot->rot_rows[0], st, 1.0f);
        FastVecCross(shot->rot_rows[1], shot->rot_rows[0], parent->rot_rows[2]);
        vec_scale_to_length(shot->rot_rows[1], shot->rot_rows[1], 1.0f);
        FastVecCross(shot->rot_rows[2], shot->rot_rows[1], shot->rot_rows[0]);
    }
    return shot;
}
