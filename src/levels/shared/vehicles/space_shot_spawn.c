#include "common.h"
#include "structs/moby.h"

/* The fields of the spawned object and of its state that this function fills. */
typedef struct {
    float velocity[4];          /* 0x00 */
    int a2;                     /* 0x10 */
    int zero;                   /* 0x14 */
    int lifetime;               /* 0x18 */
    float rate;                 /* 0x1C */
    char *owner;                /* 0x20 */
    int variant;                /* 0x24 */
    int value;                  /* 0x28 */
} SpawnState;


extern Moby *CreateMoby(int);
extern int FloatToInt(float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern float g_effect_time_scale __attribute__((sda));
extern float g_effect_count_divisor __attribute__((sda));
extern int g_effect_state_value __attribute__((sda));

/* Creates a shot moby (class 0x1173, or 0x12D8 for the variant) at `position`, flying along
   `direction` and owned by `owner`, sets its velocity and lifetime and builds its orientation
   from the owner's up row. Returns the shot, or 0. */
Moby *space_shot_spawn(float *position, float *direction, int a2, Moby *owner, int variant)
{
    Moby *shot;

    if (variant != 0)
        shot = CreateMoby(0x12D8);
    else
        shot = CreateMoby(0x1173);
    if (shot != 0) {
        SpawnState *pvars;
        float speed;
        float one;
        int lifetime;

        shot->in_view = 1;
        shot->state = 1;
        shot->update_dist = 0xFF;
        pvars = shot->pvars;
        shot->draw_dist = 0x1FF;
        speed = g_effect_time_scale * (1.0f / 60.0f);
        pvars->variant = variant;
        one = 1.0f;
        lifetime = FloatToInt(g_effect_count_divisor);
        pvars->lifetime = lifetime;
        pvars->value = g_effect_state_value;
        pvars->a2 = a2;
        pvars->owner = (char *)owner;
        pvars->zero = 0;
        pvars->rate = one / g_effect_count_divisor;
        qcopy(shot->position, position);
        shot->scale = shot->scale * 0.5f;
        vec_scale_to_length(pvars, direction, speed);
        vec_scale_to_length(shot->rot_rows[0], pvars, one);
        FastVecCross(shot->rot_rows[1], shot->rot_rows[0], owner->rot_rows[2]);
        vec_scale_to_length(shot->rot_rows[1], shot->rot_rows[1], one);
        FastVecCross(shot->rot_rows[2], shot->rot_rows[1], shot->rot_rows[0]);
    }
    return shot;
}
