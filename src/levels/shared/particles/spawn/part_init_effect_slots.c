/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "common.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"


/* Moby.pvars of a tether ring. */
typedef struct {
    u8 unk_00[0x10];
    /* 0x10 */ f32 axis[4]; /* axis[3]: an angle, 45 to 90 degrees to either side (assumed) */
    u8 unk_20[0x20];
    /* 0x40 */ u16 unk_40[4]; /* the same value from the level in each */
    u8 unk_48[8];
    /* 0x50 */ f32 unk_50[4]; /* random, 0 to 254 */
    /* 0x60 */ Particle *particles[8]; /* one for each anchor */
} RingVars;

extern u16 ref_L22_003FBBF0_00 __attribute__((sda)); /* the linker's name for a value of the level */
extern float g_effect_anchor_init_length __attribute__((sda));
extern Moby *g_effect_owner_moby; /* the one that turns the anchors */
extern f32 g_effect_anchor_table[][4], g_effect_anchor_axes[][4];
extern void euler_rotation_basis(void *out, void *rotation);

/* Sets up the pvars of a ring. The first one also makes the eight anchors that all rings share, and the axis that each
   anchor turns around. */
void part_init_effect_slots(Moby *moby)
{
    RingVars *vars = moby->pvars;
    int i;
    float yaw, pitch;

    for (i = 0; i < 4; i++) {
        vars->unk_50[i] = (float)math_random_int_below(255);
    }
    {
        u16 value = ref_L22_003FBBF0_00;

        for (i = 3; i >= 0; i--) {
            vars->unk_40[i] = value;
        }
    }
    for (i = 7; i >= 0; i--) {
        vars->particles[i] = 0;
    }
    if (g_effect_owner_moby == 0) {
        f32 *x = moby->rot_rows[0], *y, *z = moby->rot_rows[2];
        f32 (*anchors)[4], (*axes)[4];

        euler_rotation_basis(x, moby->rot);
        g_effect_owner_moby = moby;
        moby->update_dist = 255;
        anchors = g_effect_anchor_table;
        vec_scale_to_length(anchors[0], x, g_effect_anchor_init_length);
        axes = g_effect_anchor_axes;
        *(VecQuad *)axes[0] = *(VecQuad *)z;
        y = moby->rot_rows[1];
        vec_scale_to_length(anchors[1], y, g_effect_anchor_init_length);
        *(VecQuad *)axes[1] = *(VecQuad *)x;
        vec_scale_to_length(anchors[2], z, g_effect_anchor_init_length);
        *(VecQuad *)axes[2] = *(VecQuad *)y;
        FastVecAdd(anchors[3], x, z);
        vec_scale_to_length(anchors[3], anchors[3], g_effect_anchor_init_length);
        FastVecCross(axes[3], anchors[3], y);
        FastVecAdd(anchors[4], x, y);
        vec_scale_to_length(anchors[4], anchors[4], g_effect_anchor_init_length);
        FastVecCross(axes[4], anchors[4], z);
        FastVecSub(anchors[5], y, z);
        vec_scale_to_length(anchors[5], anchors[5], g_effect_anchor_init_length);
        FastVecCross(axes[5], anchors[5], x);
        FastVecSub(anchors[6], x, z);
        vec_scale_to_length(anchors[6], anchors[6], g_effect_anchor_init_length);
        FastVecCross(axes[6], anchors[6], y);
        FastVecSub(anchors[7], x, y);
        vec_scale_to_length(anchors[7], anchors[7], g_effect_anchor_init_length);
        FastVecCross(axes[7], anchors[7], z);
    }
    yaw = math_random_float_range(0.0f, 6.2831855f);
    pitch = math_random_float_range(-1.5707964f, 1.5707964f);
    vec_build_spherical_offset(vars->axis, 1.0f, yaw, pitch);
    vars->axis[3] = math_random_signed_float_range(0.785398f, 1.5707964f);
}
