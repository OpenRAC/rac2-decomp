#include "common.h"
#include "units.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "pvars/ribbon_trail_points.h"
#include "game/collision.h"
#include "game/math.h"


/* One bolt's row of the level's vertex table (640 bytes): the jittered points
 * along the path, then the same points displaced by the wave. */
typedef struct { Vec4A core[20]; Vec4A wave[20]; } BoltBuffer;

/* An entry of the level's path table: a point count, then the points. */
typedef struct { int count; int pad[3]; Vec4A points[1]; } Path;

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

extern int g_lightning_point_count __attribute__((sda));
extern Path *g_path_l11_table[];
extern BoltBuffer g_ribbon_row_table[];
extern float g_lightning_bolt_length __attribute__((sda));
extern float g_lightning_start_angle __attribute__((sda));
extern float g_lightning_l11_horizontal_phase __attribute__((sda));
extern float g_lightning_horizontal_phase_step __attribute__((sda));
extern float g_lightning_vertical_amplitude __attribute__((sda));
extern float g_lightning_horizontal_amplitude __attribute__((sda));
extern float g_lightning_vertical_angle __attribute__((sda));
extern float g_lightning_vertical_angle_rate __attribute__((sda));
extern float g_lightning_vertical_angle_step __attribute__((sda));
extern float g_lightning_l11_noise_min __attribute__((sda));
extern float g_lightning_l11_noise_max __attribute__((sda));
extern char g_identity_l11_matrix[] __attribute__((sda));
extern void make_hit_descriptor(void *, void *, int, void *, float);

/* Rebuilds a lightning bolt along its path: each point gets a random jitter
 * (core), a copy of it is displaced by a travelling wave (wave), and every
 * second segment spawns a spark effect. */
void lightning_rebuild_bolt_points(Moby *object)
{
    Vec4A position;
    Vec4A direction;
    Vec4A delta;
    Vec4A step;
    Vec4A perpendicular;
    char effect[48] __attribute__((aligned(16)));
    RibbonTrailPointsVars *state;
    Path *path;
    Vec4A *wave, *prev;
    float phase, angle, amplitude, horizontalAmplitude, nx, nz, ny, f;
    float scale = g_lightning_bolt_length / (float)g_lightning_point_count;
    int i;

    state = object->pvars;
    g_lightning_start_angle = math_random_angle();
    g_lightning_l11_horizontal_phase = math_random_angle();
    g_lightning_vertical_angle = FastAddRotations(g_lightning_vertical_angle, g_lightning_vertical_angle_rate);
    vec_clear_128(&position);
    state->unk_2C = g_lightning_point_count;
    FastVecSub(&direction, &state->last_position, &state->pad_00);
    vec_scale_to_length(&direction, &direction, 1.0f);
    FastVecScale(&step, &direction, scale);
    path = g_path_l11_table[state->path];
    qcopy_nc(&g_ribbon_row_table[state->row].core[0], &path->points[0]);
    qcopy_nc(&g_ribbon_row_table[state->row].wave[0], &path->points[0]);
    for (i = 1; i < g_lightning_point_count; i++) {
        nz = math_random_signed_float_range(g_lightning_l11_noise_min, g_lightning_l11_noise_max);
        nx = math_random_signed_float_range(g_lightning_l11_noise_min, g_lightning_l11_noise_max);
        ny = math_random_signed_float_range(g_lightning_l11_noise_min, g_lightning_l11_noise_max);
        qcopy_nc(&g_ribbon_row_table[state->row].core[i], &path->points[i]);
        f = (float)i;
        g_ribbon_row_table[state->row].core[i].z += nz;
        g_ribbon_row_table[state->row].core[i].x += nx;
        g_ribbon_row_table[state->row].core[i].y += ny;
        /* Previous point: the row's points from index -1. */
        prev = &g_ribbon_row_table[state->row].core[-1];
        FastVecSub(&delta, &g_ribbon_row_table[state->row].core[i], &prev[i]);
        phase = math_wrap_angle_to_pi(g_lightning_l11_horizontal_phase + f * g_lightning_horizontal_phase_step);
        angle = math_wrap_angle_to_pi(g_lightning_vertical_angle + f * g_lightning_vertical_angle_step);
        amplitude = g_lightning_vertical_amplitude * FastSin(angle);
        /* Column i of the wave points, then this bolt's row. */
        qcopy_nc(&g_ribbon_row_table[0].wave[i] + state->row * 40,
                 &g_ribbon_row_table[state->row].core[i]);
        nz = amplitude * FastSin(phase) + math_random_signed_float_range(0.0f, 0.1f);
        g_ribbon_row_table[state->row].wave[i].z += nz;
        angle = FastAddRotations(fast_arc_tan(delta.x, delta.y), DEG(90));
        horizontalAmplitude = g_lightning_horizontal_amplitude * FastCos(phase);
        perpendicular.x = FastCos(angle) * horizontalAmplitude;
        perpendicular.y = FastSin(angle) * horizontalAmplitude;
        perpendicular.z = 0.0f;
        wave = g_ribbon_row_table[state->row].wave;
        FastVecAdd(&wave[i], &wave[i], &perpendicular);
        if (i > 1 && (i == g_lightning_point_count - 1 || !(i & 1))) {
            make_hit_descriptor(effect, object, 1, g_identity_l11_matrix, 10.0f);
            *(unsigned short *)(effect + 0x1A) = (u16)object->oclass;
            CollLine(&path->points[i - 2], &path->points[i], 16, object, effect);
        }
    }
}
