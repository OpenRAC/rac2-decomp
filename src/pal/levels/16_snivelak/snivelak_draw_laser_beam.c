#include "names.h"
/* snivelak_draw_laser_beam_pal, the PAL copy of snivelak_draw_laser_beam: the same C, where rename part_spawn_cloud becomes part_spawn_cloud_pal; rename part_spawn_trail_2 becomes part_spawn_trail_2_pal; scale math_random_int_range(D_L16_001B1840_GP, g_snivelak_beam_texture_range[1]). */
#include "common.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/render.h"
#include "globals/particle_template.h"
#include "structs/gs_packet.h"

extern void moby_transform_joint_point(struct Moby *moby, int joint_index, void *out);

/* The private data of the object, as far as this file uses it. */
typedef struct LaserBeamVars {
    /* 0x00 */ u8 pad_00[0x1F0];
    /* 0x1F0 */ void *body;
    /* 0x1F4 */ u8 pad_1F4[0x1C];
    /* 0x210 */ f32 unk_210[4];
    /* 0x220 */ u8 pad_220[0x2C];
    /* 0x24C */ void *unk_24C;
    /* 0x250 */ f32 length;
    /* 0x254 */ f32 unk_254;
    /* 0x258 */ s32 unk_258;
} LaserBeamVars;

typedef struct {
    float position[4][4];
    u32 color[4];
    float uv[4][2];
    unsigned long packet[4];
} BeamBatch __attribute__((aligned(16)));
extern float g_snivelak_muzzle_offset[4] __attribute__((sda));
extern float g_laser_beam_side_offsets[2] __attribute__((sda));
extern int g_laser_beam_texture_table[2] __attribute__((sda));
extern float g_laser_beam_uv_table[4][2] MACRO_ADDR;
extern float g_laser_beam_uv_table_gp[4][2] SDATA(D_L16_001B1800);
extern u32 g_laser_beam_color_table[2] __attribute__((sda));
extern int g_laser_spark_count __attribute__((sda));
extern u32 g_laser_spark_color __attribute__((sda));
extern float g_laser_spark_speed_table[4] MACRO_ADDR;
extern float g_laser_spark_speed_table_gp SDATA(D_L16_001B1830);
extern int g_snivelak_beam_texture_range[2];
extern int g_snivelak_beam_texture_range_gp SDATA(D_L16_001B1840);
extern float g_snivelak_beam_size_range[2];
extern float g_snivelak_beam_size_range_gp SDATA(D_L16_001B1848);
extern CameraSystem g_camera_l16;
extern CollisionHit g_collision_hit_l16;
extern Vec4 g_zero_vector_l16 MACRO_ADDR;
extern int g_level_frame_count_l16;
extern float turret_get_horizontal_speed(char *);
extern void make_hit_descriptor(char *, int, int, float, ParticleTemplate *);
/* Particle calls consume six/three GPR inputs and five/one FP inputs.
 * Both return their allocated pointer or null; this caller ignores those results. */
extern void *part_spawn_cloud_pal(void *, void *, int, int, int, int, float, float, float, float, float);
extern void *part_spawn_trail_2_pal(void *, void *, int, float);

/* Draws the boss's laser beam from its body to its target, hurts whatever it hits and sprays sparks along the beam. */
void snivelak_draw_laser_beam_pal(Moby *moby)
{
    BeamBatch batch[2];
    float bone[16] __attribute__((aligned(16)));
    float side[4] __attribute__((aligned(16)));
    float camera[4] __attribute__((aligned(16)));
    float ray[4] __attribute__((aligned(16)));
    float start[4] __attribute__((aligned(16)));
    float end[4] __attribute__((aligned(16)));
    float target[4] __attribute__((aligned(16)));
    char effect[48] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float sample[4] __attribute__((aligned(16)));
    LaserBeamVars *state = moby->pvars;
    Moby *object;
    int j, k, texture, seed;
    float size, speed;
    float *pos;
    /* These named values are what retail's slot order measures: gcse's reaching registers
       take spill slots in hash-bucket order, with 157 buckets (312 insns when gcse starts)
       and the counter's pseudo at 145 or above. The block around the counter's loop serves
       the same purpose. Removing or adding one moves the spill slots. */
    int joint = 2;
    float drop = -0.1f;
    int layers = 0x90001;
    int ignore = 0;
    int lower_row = 2;
    int draw_first = 0;
    int draw_count = 1;
    void *body;
    float *muzzle;
    float *eye;
    Vec4 *damage;
    int shift = 24;
    float length;

    body = state->body;
    moby_transform_joint_point(body, joint, bone);
    muzzle = g_snivelak_muzzle_offset;
    transform_vector(start, muzzle, bone);
    object = state->unk_24C;
    if (object) {
        qcopy(target, object->position);
        target[2] = turret_get_horizontal_speed((char *)object);
    } else qcopy(target, state->unk_210);
    FastVecSub(end, moby->position, target);
    end[2] = drop;
    length = state->length;
    vec_set_length_xy(end, end, length);
    FastVecAdd(end, end, target);
    damage = &g_zero_vector_l16;
    make_hit_descriptor(effect, (int)moby, layers, (float)((u8 *)state)[0x36], damage);
    if (CollLine(start, end, ignore, moby, effect))
        qcopy_nc(end, g_collision_hit_l16.point.f);
    eye = g_camera_l16.pos;
    FastVecSub(camera, eye, start);
    FastVecSub(ray, end, start);
    FastVecCross(side, ray, camera);
    vec_scale_to_length(side, side, 1.0f);
    {
        int i;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 4; j++) {
                batch[i].color[j] = FastTweenColor(g_laser_beam_color_table[i] & 0xff000000,
                    g_laser_beam_color_table[i], state->unk_254);
                batch[i].uv[j][0] = g_laser_beam_uv_table_gp[j][0];
                batch[i].uv[j][1] = g_laser_beam_uv_table[j][1];
                pos = batch[i].position[j];
                if (j & 1)
                    FastVecScale(pos, side, g_laser_beam_side_offsets[i]);
                else FastVecScale(pos, side, -g_laser_beam_side_offsets[i]);
                if (j < lower_row) FastVecAdd(pos, pos, start);
                else FastVecAdd(pos, pos, end);
                pos[3] = 1.0f;
            }
            batch[i].packet[1] = GetEffectTextureDescriptor(g_laser_beam_texture_table[i]);
            batch[i].packet[0] = 0;
            batch[i].packet[2] = GS_TEX1_SMOOTH;
            batch[i].packet[3] = GS_BLEND_ADD | GS_BLEND_FIXED(128);
        }
    }
    draw_world_quad(batch, draw_first, draw_count);
    draw_world_quad(&batch[1], draw_first, draw_count);
    if (state->unk_258 != g_level_frame_count_l16) {
        state->unk_258 = g_level_frame_count_l16;
        FastVecSub(delta, end, start);
        for (k = 0; k < g_laser_spark_count; k++) {
            texture = PAL_FRAMES(math_random_int_range(g_snivelak_beam_texture_range_gp, g_snivelak_beam_texture_range[1]));
            seed = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
            size = math_random_float_range(g_snivelak_beam_size_range_gp, g_snivelak_beam_size_range[1]) * 210000.0f;
            speed = math_random_float_range(g_laser_spark_speed_table[2], g_laser_spark_speed_table[3]);
            vec_scale_to_length(velocity, delta, speed * PAL_SPEED(PER_SEC(1)));
            lerp_vector(sample, end, start, math_random_float_range(0.0f, 1.0f));
            part_spawn_cloud_pal(sample, velocity, texture, (int)g_laser_spark_color >> shift,
                g_laser_spark_color & 0xffffff, seed, size,
                500.0f, 1.0f, 0.0f, 1.0f);
            size = math_random_float_range(10.0f, 20.0f);
            part_spawn_trail_2_pal(sample, velocity, texture, size * PAL_ACCEL(PER_SEC_SQ(1)));
            vec_random_direction(velocity, g_laser_spark_speed_table_gp * PAL_SPEED(PER_SEC(1)),
                g_laser_spark_speed_table[1] * PAL_SPEED(PER_SEC(1)));
            velocity[2] += math_random_float_range(g_laser_spark_speed_table[2], g_laser_spark_speed_table[3]) * PAL_SPEED(PER_SEC(1));
            part_spawn_trail_2_pal(end, velocity, texture, 0.00584f);
        }
    }
}
