#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyFadeVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 timer;
} MobyFadeVars;

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad bits; float f[4]; } Vector;

extern char *slot_get_by_index(int);
extern void FastVecCross(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void mat_transform_via_copy(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);

/* Builds a rotation from the input direction and places the owner's part with it, then fixes up its position. */
void moby_l00_place_part_from_direction(Moby *owner, char *input)
{
    Vector local[7];
    char *transform = slot_get_by_index(*(int *)(owner->pvars + 0x48));
    qcopy(&local[3], input);
    qcopy(&local[0], &local[3]);
    local[4].bits = 0;
    local[4].f[2] = 1.0f;
    FastVecCross(&local[1], &local[0], &local[4]);
    vec_scale_to_length(&local[1], &local[1], 1.0f);
    FastVecCross(&local[2], &local[1], &local[0]);
    mat_transform_via_copy(transform + 0x10, &local[0]);
    moby_transform_joint_to_world(owner, 0, &local[5]);
    matrix_mul_vec3(&local[3], input, owner->rot_rows);
    FastVecAdd(&local[6], &local[3], &local[5]);
}

/* Builds a rotation from the input direction and places the owner's part with it, then fixes up its position. */
void moby_l00_place_part_from_direction_2(Moby *owner, char *input)
{
    Vector local[7];
    char *transform = slot_get_by_index(*(int *)(owner->pvars + 0x48));
    qcopy(&local[3], input);
    qcopy(&local[0], &local[3]);
    local[4].bits = 0;
    local[4].f[2] = 1.0f;
    FastVecCross(&local[1], &local[0], &local[4]);
    vec_scale_to_length(&local[1], &local[1], 1.0f);
    FastVecCross(&local[2], &local[1], &local[0]);
    mat_transform_via_copy(transform + 0x10, &local[0]);
    moby_transform_joint_to_world(owner, 0, &local[5]);
    matrix_mul_vec3(&local[3], input, owner->rot_rows);
    FastVecAdd(&local[6], &local[3], &local[5]);
}

extern int fast_dec_word_timer(int *);
extern float IntToFloat(int);
extern int FloatToInt(float);
/* Counts down a timer in the moby's pvars and sets its color from how much of 30 frames is left:
   neutral grey (128, 128, 128) at 30, shifting to light red (255, 64, 64) at zero. */
void moby_fade_colour_by_countdown(Moby *object)
{
    Vector colour;
    MobyFadeVars *pvars = object->pvars;
    float fraction;
    unsigned int red, green, blue, alpha_green;
    colour.bits = 0;
    colour.f[0] = 128.0f;
    colour.f[1] = 128.0f;
    colour.f[2] = 128.0f;
    colour.f[3] = 255.0f;
    fast_dec_word_timer((int *)&pvars->timer);
    fraction = IntToFloat(pvars->timer);
    fraction /= IntToFloat(30);
    red = FloatToInt((colour.f[0] - 255.0f) * fraction + 255.0f);
    green = FloatToInt((colour.f[1] - 64.0f) * fraction + 64.0f);
    blue = FloatToInt((colour.f[2] - 64.0f) * fraction + 64.0f);
    alpha_green = (green << 8) | 0xFF000000;
    object->glow_color = ((blue << 16) | alpha_green) | red;
}

extern int g_current_map_index[] __attribute__((sda));
extern int g_lens_flare_active[];
extern float g_lens_flare_visibility[];
extern int g_lens_flare_textures[] __attribute__((sda));
extern Quad g_lens_flare_quads[4] SDATA(D_L00_001AECC0);
extern float lens_flare_get_visibility(void *);
extern void sparkle_init_table(void *);
extern void DrawLevelLensFlare(void *);
extern void gfx_add_draw_callback_first(void (*)(void *), void *);
/* Updates the lens flare object. At first it picks which sun to show for the current level; after that it measures how visible the sun is and draws the flare. */
void lens_flare_update(Moby *object)
{
    Quad *data=object->pvars;
    switch (object->state) {
    case 0: {
        int level;
        int index=0;
        object->update_dist=255;
        object->state=1;
        g_lens_flare_active[0]=0;
        level=g_current_map_index[0];
        if (level==0) g_lens_flare_textures[0]=0x49;
        else if (level==3) g_lens_flare_textures[0]=0x40;
        else if (level==7) { g_lens_flare_textures[0]=0x3F; index=1; }
        else if (level==12) { g_lens_flare_textures[0]=0x41; index=2; }
        else if (level==14) { g_lens_flare_textures[0]=0x4D; index=3; }
        *data=g_lens_flare_quads[index];
        sparkle_init_table(object);
        break;
    }
    case 1: {
        g_lens_flare_visibility[0]=lens_flare_get_visibility(object);
        gfx_add_draw_callback_first(DrawLevelLensFlare,object);
        break;
    }
    }
}
