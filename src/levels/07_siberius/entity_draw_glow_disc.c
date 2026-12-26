#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SiberiusEntityDrawVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 color_a;
} SiberiusEntityDrawVars;

typedef unsigned int Quadword __attribute__((mode(TI)));
typedef struct DrawPacket5070 {
    Quadword position[4];
    u32 rgba[4];
    float uv[4][2];
    u64 state[4];
} DrawPacket5070;
extern int g_glow_disc_color_pair[] __attribute__((sda));
extern int D_L07_001B0A80_gp[] SDATA(D_L07_001B0A80);
extern float g_glow_disc_quad_uvs[][2] SDATA(D_L07_001B0A60);
extern float g_glow_disc_quad_points[][4];
extern void copy_matrix_rotation(void *, void *);
extern void euler_rotation_basis(void *, void *);
extern int PulseColor(float, int, int);
extern int FastTweenColor(float, int, int);
extern void FillQuadPacket(DrawPacket5070 *, int, int, void *, void *, int);
extern void gfx_transform_and_draw_entries(DrawPacket5070 *, int, void *, int, void *);
/* Build two packets and submit them. The frame has room for a third: retail reserves 0x1B0 bytes,
   exactly 3 * sizeof(DrawPacket5070), contiguous from $sp + 0, and uses only the first two. */
/* Draws a glowing disc at the object's position, with colours that change with its state. */
void entity_draw_glow_disc(Moby *actor)
{
    DrawPacket5070 packets[3];
    float rotation[12] __attribute__((aligned(16)));
    float world[16] __attribute__((aligned(16)));
    float angle[4] __attribute__((aligned(16)));
    SiberiusEntityDrawVars *state = actor->pvars;
    int colour;
    copy_matrix_rotation(world, actor->rot_rows);
    qcopy(world + 12, actor->position);
    world[15] = 1.0f;
    *(Quadword *)angle = 0;
    angle[2] = 0.19634955f;
    euler_rotation_basis(rotation, angle);
    colour = PulseColor(state->color_a, D_L07_001B0A80_gp[0], g_glow_disc_color_pair[1]);
    colour = FastTweenColor(state->unk_18, colour & 0xffffff, colour);
    FillQuadPacket(&packets[0], 5, colour, g_glow_disc_quad_uvs, g_glow_disc_quad_points[0], 1);
    FillQuadPacket(&packets[1], 5, colour, g_glow_disc_quad_uvs, g_glow_disc_quad_points[4], 1);
    gfx_transform_and_draw_entries(packets, 2, rotation, 32, world);
}
