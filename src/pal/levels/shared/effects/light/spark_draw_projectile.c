#include "common.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "game/render.h"
#include "vector_math.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SparkDrawVars {
    /* 0x00 */ u8 pad_00[0x4C];
    /* 0x4C */ f32 unk_4C;
} SparkDrawVars;

extern void effect_draw_slot_sprites(char *a0);
extern void spark_process_owned_records(char *a0);

/* Opens the block, lays seven oriented sprites over it from two helper draws and the shared
   colour word, then runs the two slot-table passes and closes the block. */
void spark_draw_projectile_pal(Moby *moby)
{
    SparkDrawVars *ctx;

    ctx = moby->pvars;
    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);

    gfx_draw_billboard_quad(moby->position, 0x2C,
                  (math_random_int_range(0x80, 0xC8) << 24) | 0x72FF, 1,
                  math_random_float_range(0.38500002f, 0.415f) * ctx->unk_4C,
                  -0.01f, math_random_angle());
    gfx_draw_billboard_quad(moby->position, 0x2D,
                  (math_random_int_range(4, 0x28) << 24) | 0x00DDB973, 1,
                  ctx->unk_4C * 1.225f, 0.0f, math_random_angle());
    gfx_draw_billboard_quad(moby->position, 0x29,
                  (math_random_int_range(4, 0x28) << 24) | 0x00DDB973, 1,
                  ctx->unk_4C * 0.6f, 0.0f, math_random_angle());
    gfx_draw_billboard_quad(moby->position, 0x2A,
                  (math_random_int_range(4, 0x2D) << 24) | 0x00DDB973, 1,
                  math_random_float_range(0.975f, 1.025f) * ctx->unk_4C,
                  0.0f, math_random_angle());
    gfx_draw_billboard_quad(moby->position, 0x2A,
                  (math_random_int_range(4, 0x2D) << 24) | 0x00DDB973, 1,
                  math_random_float_range(0.975f, 1.025f) * ctx->unk_4C,
                  0.0f, math_random_angle());
    effect_draw_slot_sprites(moby);
    spark_process_owned_records(moby);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
}
