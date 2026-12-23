#include "common.h"

/* Draws one beam link: two textured strips (core and glow) along the six path points, and on
 * segment `spark` possibly a pair of spark particles. The width vectors are transformed into a
 * basis built from the link's two end positions. */

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec4;
typedef struct {
    Vec4 vertex[4];
    unsigned color[4];
    float uv[4][2];
    unsigned long long flags, texture, mode, blend;
} Packet;
typedef struct { char gap[0xD4]; unsigned char *bank; } SparkBank;
struct SparkOutput { char pad00[16]; float inverse; int pad14; unsigned color; };

extern Vec4 g_camera_l09_position[], g_hero_state_block[];
extern Vec4 g_sound_slot_positions[], g_sound_slot_matrices[][4];
extern float g_beam_slot_uv_scroll[16] MACRO_ADDR;
extern float g_glow_size_peak __attribute__((sda)), g_glow_size_base __attribute__((sda));
extern float g_glow_width_scale __attribute__((sda));
extern SparkBank g_spark_bank;
extern void *g_sound_slot_ptrs[16][2];
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void transform_vector(void *, void *, void *);
extern unsigned long long GetEffectTextureDescriptor(int);
extern float math_random_float_range(float, float);
extern int level_is_resident_flag_clear(void);
extern void draw_world_quad(void *, int, int);
extern void matrix_mul_vec3(void *, void *, void *), vec_fast_divide_helper(void *, void *, float);
extern float math_fast_sin_or_cos_b(float), IntToFloat(int), math_random_angle(void);
extern void vec_build_spherical_offset(void *, float, float, float);
extern int func_001163B0(void);
extern char *part_spawn_short_lived(void *, void *, int, void *);

/* Draws one glowing beam link between two points, with a bright core and a soft glow, and sometimes throws sparks. */
void DrawBeamLinkStrip(int tex0, int tex1, void *points, int inner, int outer, int alpha, int slot, int spark)
{
    Packet packets[2];
    Vec4 width, glowWidth, mat[4], axis[3], origin, delta, next_point, prev_point, velocity;
    int i, saved;
    Vec4 *path = points;
    unsigned core_color = inner * alpha / 100;
    unsigned glow_color = outer * alpha / 100;
    unsigned long long flags, blend, mode;
    float size, initialSize;
    float fraction, spark_speed, spark_yaw, spark_pitch;
    char *particle;
    Vec4 *spark_velocity;
    struct SparkOutput *output;

    packets[0].texture = GetEffectTextureDescriptor(tex0);
    packets[0].blend = 0x8000000048ULL;
    packets[0].mode = 0xFF9000000260ULL;
    packets[0].flags = 0;
    packets[0].color[0] = packets[0].color[1] = packets[0].color[2] = packets[0].color[3] = (core_color << 24) | 0x7F3F40;
    packets[1].texture = GetEffectTextureDescriptor(tex1);
    flags = packets[0].flags;
    blend = packets[0].blend;
    mode = packets[0].mode;
    initialSize = g_glow_size_base;
    width.q = 0;
    packets[1].blend = blend;
    glow_color = (glow_color << 24) | 0xFFAF10;
    packets[1].color[0] = packets[1].color[1] = packets[1].color[2] = packets[1].color[3] = glow_color;
    packets[1].flags = flags;
    glowWidth.q = 0;
    packets[1].mode = mode;
    packets[0].uv[1][0] = packets[0].uv[0][0] = g_beam_slot_uv_scroll[slot];
    packets[0].uv[3][0] = packets[0].uv[2][0] = g_beam_slot_uv_scroll[slot] + 1.0f;
    packets[1].uv[0][0] = 1;
    packets[1].uv[0][1] = 0;
    packets[1].uv[1][0] = 1;
    packets[1].uv[1][1] = 1;
    packets[1].uv[2][0] = 0;
    packets[1].uv[2][1] = 0;
    packets[1].uv[3][0] = 0;
    packets[1].uv[3][1] = 1;
    packets[0].uv[0][1] = 0;
    packets[0].uv[1][1] = 1;
    packets[0].uv[2][1] = 0;
    packets[0].uv[3][1] = 1;
    width.f[3] = 1;
    width.f[2] = initialSize;
    glowWidth.f[3] = 1;
    glowWidth.f[2] = initialSize * g_glow_width_scale;
    qcopy(&origin, &g_sound_slot_matrices[slot][3]);
    {
        Vec4 *basis = axis;

        FastVecSub(&delta, &g_sound_slot_positions[slot], &origin);
        vec_scale_to_length(basis, &delta, 1);
        FastVecCross(&axis[1], &axis[0], g_hero_state_block);
        vec_scale_to_length(&axis[1], &axis[1], -1.0f);
        FastVecCross(&axis[2], &axis[1], &axis[0]);
        qcopy(&packets[0].vertex[0], &width);
        FastVecScale(&packets[0].vertex[1], &packets[0].vertex[0], -1.0f);
        qcopy(&packets[1].vertex[0], &glowWidth);
        FastVecScale(&packets[1].vertex[1], &packets[1].vertex[0], -1.0f);
        transform_vector(&next_point, &path[1], axis);
        transform_vector(&prev_point, path, axis);
        FastVecSub(&mat[0], &next_point, &prev_point);
        vec_scale_to_length(&mat[0], &mat[0], 1.0f);
        FastVecSub(&mat[1], g_camera_l09_position, &next_point);
        FastVecCross(&mat[2], &mat[1], &mat[0]);
        vec_scale_to_length(&mat[2], &mat[2], 1.0f);
        FastVecCross(&mat[1], &mat[0], &mat[2]);
        qcopy(&mat[3], &prev_point);
        transform_vector(&packets[0].vertex[0], &packets[0].vertex[0], mat);
        transform_vector(&packets[0].vertex[1], &packets[0].vertex[1], mat);
        transform_vector(&packets[1].vertex[0], &packets[1].vertex[0], mat);
        transform_vector(&packets[1].vertex[1], &packets[1].vertex[1], mat);
        for (i = 1; i < 6;) {
            qcopy(&packets[0].vertex[2], &width);
            FastVecScale(&packets[0].vertex[3], &packets[0].vertex[2], -1.0f);
            qcopy(&packets[1].vertex[2], &glowWidth);
            FastVecScale(&packets[1].vertex[3], &packets[1].vertex[2], -1.0f);
            transform_vector(&next_point, &path[i], axis);
            transform_vector(&prev_point, &path[i - 1], axis);
            FastVecSub(&mat[0], &next_point, &prev_point);
            vec_scale_to_length(&mat[0], &mat[0], 1.0f);
            FastVecSub(&mat[1], g_camera_l09_position, &next_point);
            FastVecCross(&mat[2], &mat[1], &mat[0]);
            vec_scale_to_length(&mat[2], &mat[2], 1.0f);
            FastVecCross(&mat[1], &mat[0], &mat[2]);
            qcopy(&mat[3], &next_point);
            transform_vector(&packets[0].vertex[2], &packets[0].vertex[2], mat);
            transform_vector(&packets[0].vertex[3], &packets[0].vertex[3], mat);
            transform_vector(&packets[1].vertex[2], &packets[1].vertex[2], mat);
            transform_vector(&packets[1].vertex[3], &packets[1].vertex[3], mat);
            if (i == 1) {
                /* The glow fades out at both ends of the strip. */
                saved = packets[1].color[0];
                packets[1].color[0] = packets[1].color[1] = 0xFFAF10;
                draw_world_quad(&packets[0], 0, 0);
                draw_world_quad(&packets[1], 0, 0);
                packets[1].color[0] = packets[1].color[1] = packets[1].color[2] = packets[1].color[3] = saved;
            } else if (i == 5) {
                saved = packets[1].color[2];
                packets[1].color[2] = packets[1].color[3] = 0xFFAF10;
                draw_world_quad(&packets[0], 0, 0);
                draw_world_quad(&packets[1], 0, 0);
                packets[1].color[0] = packets[1].color[1] = packets[1].color[2] = packets[1].color[3] = saved;
            } else {
                draw_world_quad(&packets[0], 0, 0);
                draw_world_quad(&packets[1], 0, 0);
            }
            qcopy(&packets[0].vertex[0], &packets[0].vertex[2]);
            qcopy(&packets[0].vertex[1], &packets[0].vertex[3]);
            qcopy(&packets[1].vertex[0], &packets[1].vertex[2]);
            qcopy(&packets[1].vertex[1], &packets[1].vertex[3]);
            if (i == spark && level_is_resident_flag_clear()) {
                spark_speed = math_random_float_range(.01f, .08f);
                spark_velocity = &velocity;
                spark_yaw = math_random_angle();
                spark_pitch = math_random_angle();
                vec_build_spherical_offset(spark_velocity, spark_speed, spark_yaw, spark_pitch * .25f);
                matrix_mul_vec3(spark_velocity, spark_velocity, &g_sound_slot_matrices[slot][0]);
                vec_fast_divide_helper(spark_velocity, spark_velocity, 1.0f / 30.0f);
                particle = part_spawn_short_lived(&packets[0].vertex[func_001163B0() & 3], spark_velocity, alpha * 64 / 100,
                                             g_sound_slot_ptrs[slot][0]);
                if (particle) {
                    particle[2] = *g_spark_bank.bank;
                    output = (struct SparkOutput *)(particle + 0x20);
                    output->inverse = 1.0f / IntToFloat(*(short *)(particle + 0xA));
                    output->color = 0x7F3F20;
                    *(float *)(particle + 0xC) = 150000.0f;
                    particle = part_spawn_short_lived(&packets[0].vertex[func_001163B0() & 3], spark_velocity, alpha * 127 / 100,
                                                 g_sound_slot_ptrs[slot][0]);
                    if (particle) {
                        particle[2] = *g_spark_bank.bank;
                        output = (struct SparkOutput *)(particle + 0x20);
                        output->inverse = 1.0f / IntToFloat(*(short *)(particle + 0xA));
                        output->color = 0xFFFFFF;
                        *(float *)(particle + 0xC) = 30000.0f;
                    }
                }
            }
            fraction = IntToFloat(i);
            i++;
            fraction /= IntToFloat(6);
            size = initialSize + (g_glow_size_peak - initialSize) * math_fast_sin_or_cos_b(fraction * 3.1415927f);
            packets[0].uv[1][0] = packets[0].uv[0][0] = g_beam_slot_uv_scroll[slot];
            packets[0].uv[3][0] = packets[0].uv[2][0] = g_beam_slot_uv_scroll[slot] + 1;
            packets[0].uv[0][1] = 0;
            packets[0].uv[1][1] = 1;
            packets[0].uv[2][1] = 0;
            packets[0].uv[3][1] = 1;
            width.f[2] = size;
            glowWidth.f[2] = size * g_glow_width_scale;
        }
    }
}
