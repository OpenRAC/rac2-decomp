/* func_PAL_L05_0039A808, the PAL copy of func_L05_003979B0: the same C, where the step 1/60 becomes 0.020000001f and the timer takes the 50 Hz scale, stored after the rate. */
#include "common.h"
#include "structs/moby.h"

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


extern Moby *CreateMoby(int);
extern int FloatToInt(float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern float g_effect_time_scale __attribute__((sda));
extern float g_effect_count_divisor __attribute__((sda));
extern int g_effect_state_value __attribute__((sda));

Moby *moby_spawn_directed_effect_pal(float *pos, float *vec, int param, Moby *parent, int flag)
{
    Moby *obj;

    if (flag != 0)
        obj = CreateMoby(0x12D8);
    else
        obj = CreateMoby(0x1173);
    if (obj != 0) {
        SpawnState *st;
        float step;
        float one;
        int count;

        obj->in_view = 1;
        obj->state = 1;
        obj->update_dist = 0xFF;
        st = obj->pvars;
        obj->draw_dist = 0x1FF;
        step = g_effect_time_scale * (0.020000001f);
        st->flag = flag;
        one = 1.0f;
        count = FloatToInt(g_effect_count_divisor);
        st->count = count;
        st->a2 = param;
        st->a3 = (char *)parent;
        st->zero = 0;
        st->rate = one / g_effect_count_divisor;
        st->value = ((s32)(g_effect_state_value) * 5 + 2) / 6;
        qcopy(obj->position, pos);
        obj->scale = obj->scale * 0.5f;
        vec_scale_to_length(st, vec, step);
        vec_scale_to_length(obj->rot_rows[0], st, one);
        FastVecCross(obj->rot_rows[1], obj->rot_rows[0], parent->rot_rows[2]);
        vec_scale_to_length(obj->rot_rows[1], obj->rot_rows[1], one);
        FastVecCross(obj->rot_rows[2], obj->rot_rows[1], obj->rot_rows[0]);
    }
    return obj;
}
