#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/joba_beam_shot.h"
extern void vec_scale_to_length(char *a0, void *a1, float f12);
extern void math_build_axis_angle_quat(void *a0, void *a1, float f12);
extern void FastVecScale(char *a0, void *a1, float f12);
extern void vec_rotate_by_quaternion(void *a0, void *a1, void *a2);
extern void FastVecAdd(void *a0, void *a1, void *a2);
extern float fast_subtract_rotations(float a, float b);
extern void gfx_add_draw_callback_first(void *a0, void *a1);
extern void joba_effect_update_particles(char *p);
extern float g_effect_offset_angle __attribute__((sda));

/* Rebuilds the state's offset block from its rotation and installs the next handler. */
void joba_effect_prepare_offsets_pal(Moby *p)
{
    JobaBeamShotVars *q = p->pvars;
    float v[4];

    vec_scale_to_length((char *)v, q->unk_40, 1.0f);
    math_build_axis_angle_quat(v, v, q->angle);
    FastVecScale(q->unk_10, q, q->unk_60);
    vec_rotate_by_quaternion(q->unk_10, q->unk_10, v);
    q->unk_20[0] = -q->unk_10[0];
    q->unk_20[1] = -q->unk_10[1];
    q->unk_20[2] = -q->unk_10[2];
    FastVecAdd(q->unk_10, p->position, q->unk_10);
    FastVecAdd(q->unk_20, p->position, q->unk_20);
    q->angle = fast_subtract_rotations(q->angle,
                                         g_effect_offset_angle * 0.0003490659f);
    gfx_add_draw_callback_first(joba_effect_update_particles, p);
}
