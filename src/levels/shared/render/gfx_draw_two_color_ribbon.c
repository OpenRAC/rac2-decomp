#include "common.h"

extern float math_random_float_range(float, float);
extern void FastVecCross(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern float IntToFloat(int);
extern int FastTweenColor(int, int, float);
extern char g_camera_l00_position[];
typedef struct {
    float corner[4][4];
    int color[4];
    float uv[8];
    unsigned long long tags[4];
} RibbonPacket;

extern void ref_L00_003BC468_00(void *, int);
extern void ref_L00_003BC468_01(char *);
typedef int Rac2TI128 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } Vec16;
extern long long func_002E67A0_2(int);
extern void func_802EE138_1(float *, float *, char *);
extern void func_802EE3D0_1(float *, float *, float);
extern void func_002EE178_1(char *, char *, float);
extern void func_802EAC30_1(char *, float *, int);
/* Draws two colored, scrolling ribbons along the supplied polyline. */
void gfx_draw_two_color_ribbon(int unused, int intensity, Vec16 *points, int count)
{
    RibbonPacket core_quad, halo_quad;
    float basis[4][4] __attribute__((aligned(16)));
    float core_edge[4] __attribute__((aligned(16)));
    float halo_edge[4] __attribute__((aligned(16)));
    int i;
    int halo_color = 0x400072FF;
    unsigned long long texture_state = 0xFF9000000260ULL;
    float fraction, tex_start, tex_end;
    core_quad.tags[1] = func_002E67A0_2(43);
    core_quad.tags[2] = texture_state;
    core_quad.tags[3] = ((unsigned long long)(unsigned int)intensity << 32) | 0x68;
    core_quad.tags[0] = 0;
    core_quad.color[0] = core_quad.color[1] = 0x7F0072FF;
    halo_quad.tags[1] = func_002E67A0_2(43);
    halo_quad.tags[2] = texture_state;
    halo_quad.tags[0] = 0;
    halo_quad.tags[3] = ((unsigned long long)(unsigned int)(intensity / 3) << 32) | 0x68;
    halo_quad.color[0] = halo_quad.color[1] = halo_color;
    *(Rac2TI128 *)core_edge = 0;
    *(Rac2TI128 *)halo_edge = 0;
    core_edge[3] = 1.0f;
    halo_edge[3] = 1.0f;
    core_edge[2] = math_random_float_range(0.005f, 0.085f) * 2.0f;
    halo_edge[2] = math_random_float_range(0.1f, 0.25f) * 2.0f;
    ref_L00_003BC468_00(points, count);
    ref_L00_003BC468_01((char *)&core_quad);
    ref_L00_003BC468_01((char *)&halo_quad);
    core_quad.uv[0] = 0; core_quad.uv[1] = 0; core_quad.uv[2] = 0; core_quad.uv[3] = 1;
    core_quad.uv[4] = 1; core_quad.uv[5] = 0; core_quad.uv[6] = 1; core_quad.uv[7] = 1;
    halo_quad.uv[0] = 0; halo_quad.uv[1] = 0; halo_quad.uv[2] = 0; halo_quad.uv[3] = 1;
    halo_quad.uv[4] = 0.33f; halo_quad.uv[5] = 0; halo_quad.uv[6] = 0.33f; halo_quad.uv[7] = 1;
    func_802EE138_1(basis[0], (float *)&points[1], (char *)points);
    func_802EE3D0_1(basis[0], basis[0], 1.0f);
    func_802EE138_1(basis[1], (float *)g_camera_l00_position, (char *)points);
    FastVecCross(basis[2], basis[1], basis[0]);
    func_802EE3D0_1(basis[2], basis[2], 1.0f);
    FastVecCross(basis[1], basis[0], basis[2]);
    qcopy(basis[3], points);
    qcopy(core_quad.corner[0], core_edge);
    func_002EE178_1((char *)core_quad.corner[1], (char *)core_quad.corner[0], -1.0f);
    transform_vector(core_quad.corner[0], core_quad.corner[0], basis[0]);
    transform_vector(core_quad.corner[1], core_quad.corner[1], basis[0]);
    qcopy(halo_quad.corner[0], halo_edge);
    func_002EE178_1((char *)halo_quad.corner[1], (char *)halo_quad.corner[0], -1.0f);
    transform_vector(halo_quad.corner[0], halo_quad.corner[0], basis[0]);
    transform_vector(halo_quad.corner[1], halo_quad.corner[1], basis[0]);
    for (i = 1; i < count - 1; i++) {
        qcopy(core_quad.corner[2], core_edge);
        func_002EE178_1((char *)core_quad.corner[3], (char *)core_quad.corner[2], -1.0f);
        qcopy(halo_quad.corner[2], halo_edge);
        func_002EE178_1((char *)halo_quad.corner[3], (char *)halo_quad.corner[2], -1.0f);
        func_802EE138_1(basis[0], (float *)&points[i + 1], (char *)&points[i]);
        func_802EE3D0_1(basis[0], basis[0], 1.0f);
        func_802EE138_1(basis[1], (float *)g_camera_l00_position, (char *)&points[i]);
        FastVecCross(basis[2], basis[1], basis[0]);
        func_802EE3D0_1(basis[2], basis[2], 1.0f);
        FastVecCross(basis[1], basis[0], basis[2]);
        qcopy(basis[3], &points[i]);
        transform_vector(core_quad.corner[2], core_quad.corner[2], basis[0]);
        transform_vector(core_quad.corner[3], core_quad.corner[3], basis[0]);
        transform_vector(halo_quad.corner[2], halo_quad.corner[2], basis[0]);
        transform_vector(halo_quad.corner[3], halo_quad.corner[3], basis[0]);
        fraction = IntToFloat(i);
        tex_start = IntToFloat(count);
        fraction = fraction / (tex_start - 2.0f);
        core_quad.color[2] = core_quad.color[3] = FastTweenColor(0x7F0072FF, 0x7FDDB973, fraction);
        halo_quad.color[2] = halo_quad.color[3] = FastTweenColor(0x7F0072FF, 0x40FF0000, fraction);

        func_802EAC30_1((char *)&core_quad, 0, 0);
        func_802EAC30_1((char *)&halo_quad, 0, 0);
        tex_start = IntToFloat(i) * 0.33f;
        tex_end = tex_start + 0.33f;
        if (tex_start >= 1.0f) { tex_start -= 1.0f; tex_end -= 1.0f; }
        core_quad.color[0] = core_quad.color[1] = core_quad.color[2];
        halo_quad.color[0] = halo_quad.color[1] = halo_quad.color[2];
        halo_quad.uv[2] = halo_quad.uv[0] = tex_start;
        halo_quad.uv[6] = halo_quad.uv[4] = tex_end;
        qcopy(core_quad.corner[0], core_quad.corner[2]);
        qcopy(core_quad.corner[1], core_quad.corner[3]);
        qcopy(halo_quad.corner[0], halo_quad.corner[2]);
        qcopy(halo_quad.corner[1], halo_quad.corner[3]);
    }
}

extern void lerp_vector(void *, void *, void *, float);
extern void ref_L00_003BCF88_00(Vec16 *, int);
extern void ref_L00_003BCF88_01(char *);
/* The same two ribbons as func_L00_003BC468, an eighth as wide, with the
   last segment's edges drawn together at their midpoint. */
/* Draws a thinner copy of the two-color ribbon, with the far end pinched to a point. */
void DrawTaperedTwoLayerRibbon(int unused, int intensity, Vec16 *points, int count)
{
    RibbonPacket core_quad, halo_quad;
    float basis[4][4] __attribute__((aligned(16)));
    float core_edge[4] __attribute__((aligned(16)));
    float halo_edge[4] __attribute__((aligned(16)));
    int i;
    int halo_color = 0x400072FF;
    unsigned long long texture_state = 0xFF9000000260ULL;
    float fraction, tex_start, tex_end;
    core_quad.tags[1] = func_002E67A0_2(43);
    core_quad.tags[2] = texture_state;
    core_quad.tags[3] = ((unsigned long long)(unsigned int)intensity << 32) | 0x68;
    core_quad.tags[0] = 0;
    core_quad.color[0] = core_quad.color[1] = 0x7F0072FF;
    halo_quad.tags[1] = func_002E67A0_2(43);
    halo_quad.tags[2] = texture_state;
    halo_quad.tags[0] = 0;
    halo_quad.tags[3] = ((unsigned long long)(unsigned int)(intensity / 3) << 32) | 0x68;
    halo_quad.color[0] = halo_quad.color[1] = halo_color;
    *(Rac2TI128 *)core_edge = 0;
    *(Rac2TI128 *)halo_edge = 0;
    core_edge[3] = 1.0f;
    halo_edge[3] = 1.0f;
    core_edge[2] = math_random_float_range(0.005f, 0.085f) * 0.25f;
    halo_edge[2] = math_random_float_range(0.1f, 0.25f) * 0.25f;
    ref_L00_003BCF88_00(points, count);
    ref_L00_003BCF88_01((char *)&core_quad);
    ref_L00_003BCF88_01((char *)&halo_quad);
    core_quad.uv[0] = 0; core_quad.uv[1] = 0; core_quad.uv[2] = 0; core_quad.uv[3] = 1;
    core_quad.uv[4] = 1; core_quad.uv[5] = 0; core_quad.uv[6] = 1; core_quad.uv[7] = 1;
    halo_quad.uv[0] = 0; halo_quad.uv[1] = 0; halo_quad.uv[2] = 0; halo_quad.uv[3] = 1;
    halo_quad.uv[4] = 0.33f; halo_quad.uv[5] = 0; halo_quad.uv[6] = 0.33f; halo_quad.uv[7] = 1;
    func_802EE138_1(basis[0], (float *)&points[1], (char *)points);
    func_802EE3D0_1(basis[0], basis[0], 1.0f);
    func_802EE138_1(basis[1], (float *)g_camera_l00_position, (char *)points);
    FastVecCross(basis[2], basis[1], basis[0]);
    func_802EE3D0_1(basis[2], basis[2], 1.0f);
    FastVecCross(basis[1], basis[0], basis[2]);
    qcopy(basis[3], points);
    qcopy(core_quad.corner[0], core_edge);
    func_002EE178_1((char *)core_quad.corner[1], (char *)core_quad.corner[0], -1.0f);
    transform_vector(core_quad.corner[0], core_quad.corner[0], basis[0]);
    transform_vector(core_quad.corner[1], core_quad.corner[1], basis[0]);
    qcopy(halo_quad.corner[0], halo_edge);
    func_002EE178_1((char *)halo_quad.corner[1], (char *)halo_quad.corner[0], -1.0f);
    transform_vector(halo_quad.corner[0], halo_quad.corner[0], basis[0]);
    transform_vector(halo_quad.corner[1], halo_quad.corner[1], basis[0]);
    for (i = 1; i < count - 1; i++) {
        qcopy(core_quad.corner[2], core_edge);
        func_002EE178_1((char *)core_quad.corner[3], (char *)core_quad.corner[2], -1.0f);
        qcopy(halo_quad.corner[2], halo_edge);
        func_002EE178_1((char *)halo_quad.corner[3], (char *)halo_quad.corner[2], -1.0f);
        func_802EE138_1(basis[0], (float *)&points[i + 1], (char *)&points[i]);
        func_802EE3D0_1(basis[0], basis[0], 1.0f);
        func_802EE138_1(basis[1], (float *)g_camera_l00_position, (char *)&points[i]);
        FastVecCross(basis[2], basis[1], basis[0]);
        func_802EE3D0_1(basis[2], basis[2], 1.0f);
        FastVecCross(basis[1], basis[0], basis[2]);
        qcopy(basis[3], &points[i]);
        transform_vector(core_quad.corner[2], core_quad.corner[2], basis[0]);
        transform_vector(core_quad.corner[3], core_quad.corner[3], basis[0]);
        transform_vector(halo_quad.corner[2], halo_quad.corner[2], basis[0]);
        transform_vector(halo_quad.corner[3], halo_quad.corner[3], basis[0]);
        fraction = IntToFloat(i);
        tex_start = IntToFloat(count);
        fraction = fraction / (tex_start - 2.0f);
        core_quad.color[2] = core_quad.color[3] = FastTweenColor(0x7F0072FF, 0x7FDDB973, fraction);
        halo_quad.color[2] = halo_quad.color[3] = FastTweenColor(0x7F0072FF, 0x40FF0000, fraction);
        if (i == count - 2) {
            lerp_vector(core_quad.corner[2], core_quad.corner[2], core_quad.corner[3], 0.5f);
            lerp_vector(halo_quad.corner[2], halo_quad.corner[2], halo_quad.corner[3], 0.5f);
            qcopy(core_quad.corner[3], core_quad.corner[2]);
            qcopy(halo_quad.corner[3], halo_quad.corner[2]);
        }
        func_802EAC30_1((char *)&core_quad, 0, 0);
        func_802EAC30_1((char *)&halo_quad, 0, 0);
        {
            float step = 0.33f;
            tex_start = IntToFloat(i) * step;
            tex_end = tex_start + step;
        }
        if (tex_start >= 1.0f) { tex_start -= 1.0f; tex_end -= 1.0f; }
        core_quad.color[0] = core_quad.color[1] = core_quad.color[2];
        halo_quad.color[0] = halo_quad.color[1] = halo_quad.color[2];
        halo_quad.uv[2] = halo_quad.uv[0] = tex_start;
        halo_quad.uv[6] = halo_quad.uv[4] = tex_end;
        qcopy(core_quad.corner[0], core_quad.corner[2]);
        qcopy(core_quad.corner[1], core_quad.corner[3]);
        qcopy(halo_quad.corner[0], halo_quad.corner[2]);
        qcopy(halo_quad.corner[1], halo_quad.corner[3]);
    }
}
