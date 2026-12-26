#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "pvars/rise_fall_moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SurfaceGrid2Vars {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 pad_30[0x10];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 pad_44[0x8];
    /* 0x4C */ u32 unk_4C;
} SurfaceGrid2Vars;

typedef struct { float position, height, reserved08[2], noise, reserved14[3]; } SurfaceSample;
typedef struct { Vec4f position[4]; u32 color[4]; float uv[4][2]; } SurfacePacketView;
extern Vec4f g_surface_grid_positions[];
extern SurfaceSample g_surface_grid_samples[];
#define SURFACE_NOISE(column, row) (g_surface_grid_samples[((row) % 8) * 8 + (column) % 8].noise)

/* Fill one vertex, color and a pair of perturbed repeating surface coordinates. */
/* Fills in one corner of a surface square with its position, colour and wobbling texture coordinates. */
void surface_grid_fill_vertex(Moby *object, SurfacePacketView *packet, int column, int row, int vertex)
{
    RiseFallMobyVars *state = object->pvars;
    int cell = row * 8 + column;
    int k = state->surface * 64 + cell;
    Vec4f *destination = &packet->position[vertex];
    float u, v, sum, sum2;
    u32 shade, colour;
    destination->x = ((Vec4f *)(k * sizeof(Vec4f) + (unsigned int)g_surface_grid_positions))->x;
    destination->y = g_surface_grid_positions[k].y;
    destination->z = g_surface_grid_positions[k].z;
    destination->w = 1.0f;
    if (~state->surface_flags & 0x40) {
        shade = (int)(g_surface_grid_samples[cell].height * 48.0f + 80.0f);
        colour = (shade << 8) | 0x80000000U;
        packet->color[vertex] = ((shade << 16) | colour) | 0x80;
    }
    if (~state->surface_flags & 0x20) {
        u = (float)column * state->unk_28;
        packet->uv[vertex][0] = u;
        sum = SURFACE_NOISE(column, row) + SURFACE_NOISE(column + 1, row)
            + SURFACE_NOISE(column - 1, row) + SURFACE_NOISE(column, row + 1)
            + SURFACE_NOISE(column, row - 1);
        packet->uv[vertex][0] = u + state->unk_2C * sum;
        v = (float)row * state->unk_28;
        packet->uv[vertex][1] = v;
        sum2 = SURFACE_NOISE(column + 4, row + 4) + SURFACE_NOISE(column + 5, row + 4)
            + SURFACE_NOISE(column + 3, row + 4) + SURFACE_NOISE(column + 4, row + 5)
            + SURFACE_NOISE(column + 4, row + 3);
        packet->uv[vertex][1] = v + state->unk_2C * sum2;
    }
}
