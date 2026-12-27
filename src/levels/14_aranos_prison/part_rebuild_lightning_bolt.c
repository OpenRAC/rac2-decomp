#include "common.h"
#include "structs/path.h"
#include "units.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "structs/collision.h"

/* One bolt's row of the level's vertex table (640 bytes): the jittered points
 * along the path, then the same points displaced by the wave. */
typedef struct { Vec4A core[20]; Vec4A wave[20]; } BoltBuffer;

/* An entry of the level's path table: a point count, then the points. */

/* The bolt's state record (object + 0x68). */
typedef struct {
    Vec4A start;   /* 0x00 */
    Vec4A end;     /* 0x10 */
    char pad20[12];
    int count;      /* 0x2C */
    int pad30;
    int path;       /* 0x34: index into the level's path table */
    int row;        /* 0x38: this bolt's row of the vertex table */
} BoltState;

extern int g_lightning_point_count_l14 __attribute__((sda));
extern LevelPath *g_paths_l14[];
extern BoltBuffer g_ribbon_row_table_l14[];
extern float g_lightning_bolt_length_l14 __attribute__((sda));
extern float g_lightning_start_angle_l14 __attribute__((sda));
extern float g_lightning_l14_horizontal_phase __attribute__((sda));
extern float g_lightning_horizontal_spacing __attribute__((sda));
extern float g_lightning_vertical_amp __attribute__((sda));
extern float g_lightning_horizontal_amp __attribute__((sda));
extern float g_lightning_vertical_angle_l14 __attribute__((sda));
extern float g_lightning_vertical_speed __attribute__((sda));
extern float g_lightning_vertical_spacing __attribute__((sda));
extern float g_lightning_l14_noise_min __attribute__((sda));
extern float g_lightning_l14_noise_max __attribute__((sda));
extern Vec4 g_zero_vector_l14 __attribute__((sda));
extern CollisionHit g_collision_hit_l14;
extern void make_hit_descriptor(void *, void *, int, void *, float);

/* Rebuilds a lightning bolt along its path: each point gets a random jitter
 * (core), a copy of it is displaced by a travelling wave (wave), and every
 * second segment spawns a spark effect. */
void part_rebuild_lightning_bolt(Moby *object)
{
    Vec4A position;
    Vec4A direction;
    Vec4A delta;
    Vec4A step;
    Vec4A perpendicular;
    char effect[48] __attribute__((aligned(16)));
    BoltState *state;
    LevelPath *path;
    Vec4A *wave, *prev;
    float phase, angle, amplitude, horizontalAmplitude, nx, nz, ny, f;
    float scale = g_lightning_bolt_length_l14 / (float)g_lightning_point_count_l14;
    int i;

    state = object->pvars;
    g_lightning_start_angle_l14 = math_random_angle();
    g_lightning_l14_horizontal_phase = math_random_angle();
    g_lightning_vertical_angle_l14 = FastAddRotations(g_lightning_vertical_angle_l14, g_lightning_vertical_speed);
    vec_clear_128(&position);
    state->count = g_lightning_point_count_l14;
    FastVecSub(&direction, &state->end, &state->start);
    vec_scale_to_length(&direction, &direction, 1.0f);
    FastVecScale(&step, &direction, scale);
    path = g_paths_l14[state->path];
    qcopy_nc(g_ribbon_row_table_l14[state->row].core, path->points);
    qcopy_nc(g_ribbon_row_table_l14[state->row].wave, path->points);
    for (i = 1; i < g_lightning_point_count_l14; i++) {
        nz = math_random_signed_float_range(g_lightning_l14_noise_min, g_lightning_l14_noise_max);
        nx = math_random_signed_float_range(g_lightning_l14_noise_min, g_lightning_l14_noise_max);
        ny = math_random_signed_float_range(g_lightning_l14_noise_min, g_lightning_l14_noise_max);
        qcopy_nc(&g_ribbon_row_table_l14[state->row].core[i], &path->points[i]);
        f = (float)i;
        g_ribbon_row_table_l14[state->row].core[i].z += nz;
        g_ribbon_row_table_l14[state->row].core[i].x += nx;
        g_ribbon_row_table_l14[state->row].core[i].y += ny;
        /* Previous point: the row's points from index -1. */
        prev = &g_ribbon_row_table_l14[state->row].core[-1];
        FastVecSub(&delta, &g_ribbon_row_table_l14[state->row].core[i], &prev[i]);
        phase = math_wrap_angle_to_pi(g_lightning_l14_horizontal_phase + f * g_lightning_horizontal_spacing);
        angle = math_wrap_angle_to_pi(g_lightning_vertical_angle_l14 + f * g_lightning_vertical_spacing);
        amplitude = g_lightning_vertical_amp * FastSin(angle);
        /* Column i of the wave points, then this bolt's row. */
        qcopy_nc(&g_ribbon_row_table_l14[0].wave[i] + state->row * 40,
                 &g_ribbon_row_table_l14[state->row].core[i]);
        nz = amplitude * FastSin(phase) + math_random_signed_float_range(0.0f, 0.1f);
        g_ribbon_row_table_l14[state->row].wave[i].z += nz;
        angle = FastAddRotations(fast_arc_tan(delta.x, delta.y), DEG(90));
        horizontalAmplitude = g_lightning_horizontal_amp * FastCos(phase);
        perpendicular.x = FastCos(angle) * horizontalAmplitude;
        perpendicular.y = FastSin(angle) * horizontalAmplitude;
        perpendicular.z = 0.0f;
        wave = g_ribbon_row_table_l14[state->row].wave;
        FastVecAdd(&wave[i], &wave[i], &perpendicular);
        if (i > 1 && (i == g_lightning_point_count_l14 - 1 || !(i & 1))) {
            make_hit_descriptor(effect, object, 1, &g_zero_vector_l14, 0.0f);
            *(unsigned short *)(effect + 0x1A) = (u16)object->oclass;
            if (CollLine((Vec4A *)&path->points[i - 2], &path->points[i], 17, object, effect)) {
                if (g_collision_hit_l14.moby == g_hero.moby) {
                    g_hero.levitator_power = 0.0f;
                    g_hero.levitator_next_power = 0.0f;
                }
            }
        }
    }
}
