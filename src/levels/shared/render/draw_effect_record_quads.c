#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/collision.h"
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    float vertex[4][4];
    unsigned int color[4];
    float uv[4][2];
    char tail[32];
} __attribute__((aligned(16))) DrawBatch;
extern float g_beam_quad_angle_rate __attribute__((sda));
extern int g_beam_quad_color_start __attribute__((sda));
extern int g_beam_quad_color_end __attribute__((sda));
extern float g_beam_quad_growth_limit __attribute__((sda));
extern CameraSystem g_camera_l00;
extern int g_spherical_world_l00[] MACRO_ADDR;
extern Vec4 g_zero_vector_l00 MACRO_ADDR;
extern short g_beam_quad_shape_table[][4][2] SDATA(D_L00_001AF6D8);
extern short g_beam_quad_uv_table[][4][2] MACRO_ADDR;
extern float g_quad_beam_directions[][4];
extern float g_quad_beam_corner_uvs[][2];

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ f32 distance;
    /* 0x20 */ f32 unk_20;
} DrawEffectRecordQuadsRecord;

/* Builds and submits the two quads for each active effect record. */
void DrawEffectRecordQuads(Moby *object)
{
    DrawBatch first, second __attribute__((aligned(16)));
    Vector forward, right, up;
    Vector position, normal;
    Vector scaled, local, rotated;
    int corner;
    char *base;
    float alphaScale = 128.0f;
    int stride = 112;
    *(VecQuad *)normal = 0;
    normal[2] = 1.0f;
    normal[3] = 1.0f;
    base = level_get_slot_body(MOBY_CLASS_PULSE_RIFLE, *(short *)(object->pvars + 26));
    gfx_init_quad_packet_state(&first, 54, 0, 128);
    gfx_init_quad_packet_state(&second, 54, 1, 128);
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON)
        alphaScale = 32.0f;
    {
        int index, texture;
        DrawEffectRecordQuadsRecord *record = 0;
        unsigned int color = 0;
        float age, radius, distance, sine, cosine, width;
        float *weight = 0;
        short (*shapeRow)[2];
        short (*uvRow)[2];
        float scale, angle, wave, blend, growth;
        int side, i;
        for (i = 0; i < 80; ++i) {
            record = base + i * stride;
            if (record->unk_12) {
                age = (float)record->unk_10 * record->unk_20;
                scale = alphaScale * age;
                color = (unsigned int)FloatToInt(scale) << 24;
                angle = age * PI * g_beam_quad_angle_rate;
                wave = FastSin(math_wrap_angle_to_pi(angle));
                blend = math_fabs(wave);
                color |= FastTweenColor(g_beam_quad_color_start, g_beam_quad_color_end, blend);
                first.color[3] = color;
                first.color[2] = color;
                first.color[1] = color;
                first.color[0] = color;
                second.color[3] = color;
                second.color[2] = color;
                second.color[1] = color;
                second.color[0] = color;
                distance = record->distance;
                growth = g_beam_quad_growth_limit - distance;
                radius = distance + growth * age;
                qcopy(position, record);
                FastVecSub(forward, g_camera_l00.pos, position);
                vec_scale_to_length(forward, forward, 1.0f);
                if (g_spherical_world_l00[0])
                    gravity_get_up_direction(position, normal, 1);
                FastVecCross(right, forward, normal);
                vec_scale_to_length(right, right, 1.0f);
                FastVecCross(up, right, forward);
                forward[3] = right[3] = up[3] = 0.0f;
                position[3] = 1.0f;
                sine = FastCos(record->unk_14);
                cosine = FastSin(record->unk_14);
                {
                    float *weights = (float *)((u8 *)record + 40);
                    for (side = 0; side < 4; ++side) {
                        shapeRow = g_beam_quad_shape_table[side];
                        uvRow = g_beam_quad_uv_table[side];
                        for (corner = 0; corner < 4; ++corner) {
                            index = shapeRow[corner][0];
                            texture = uvRow[corner][0];
                            weight = weights + index;
                            if (*weight != 0.0f)
                                vec_scale_to_length(scaled, g_quad_beam_directions[index], *weight);
                            else
                                qcopy(scaled, &g_zero_vector_l00);
                            FastVecAdd(local, g_quad_beam_directions[index], scaled);
                            rotated[0] = local[0];
                            rotated[3] = 1.0f;
                            rotated[1] = local[1] * sine - local[2] * cosine;
                            rotated[2] = local[1] * cosine + local[2] * sine;
                            FastVecScale(first.vertex[corner], rotated, radius);
                            first.uv[corner][0] = g_quad_beam_corner_uvs[texture][0];
                            first.uv[corner][1] = g_quad_beam_corner_uvs[texture][1];
                            width = (1.0f - age) * 0.075f;
                            FastVecScale(scaled, right, width);
                            FastVecAdd(second.vertex[corner], first.vertex[corner], scaled);
                            FastVecScale(scaled, up, width);
                            FastVecAdd(second.vertex[corner], first.vertex[corner], scaled);
                            second.uv[corner][0] = g_quad_beam_corner_uvs[texture][0];
                            second.uv[corner][1] = g_quad_beam_corner_uvs[texture][1];
                        }
                        draw_world_quad(&first, forward, 0);
                        draw_world_quad(&second, forward, 0);
                    }
                }
            }
        }
    }
}
