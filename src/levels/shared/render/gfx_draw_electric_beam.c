#include "names.h"
/* func_L13_0041AD00: electric beam draw (RAC1 draw_electric_beam shape).
 * Spill slots follow gcse's PRE hash-bucket order, S = (insns at gcse / 2) | 1;
 * retail's order needs S = 181. The set-once constant locals and copies of d
 * read inside the loops each add one insn at gcse and leave the final code
 * unchanged (cprop folds them); j is declared before n for the PRE numbering.
 */
#include "common.h"
#include "structs/moby.h"

typedef struct Pkt {
    float corner[4][4];
    unsigned int color[4];
    float uv[4][2];
    long zero;
    long tex;
    long state;
    long flags;
} Pkt;

typedef struct {
    int idx;
    char pad4[0x10];
    int color;
    unsigned char cnt[4];
    char pad1c[4];
    float pts[64][4];
    float seg[4][4][4];
} Beam;

extern void euler_to_matrix(void *, void *);
extern void matrix_from_basis_rows(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void vec_clear_128(void *);
extern void FastVecCross(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float IntToFloat(int);
extern long GetEffectTextureDescriptor(int);
extern void draw_world_quad(void *, void *, int);
extern char g_camera_l13_position[];
extern int g_electric_beam_texture __attribute__((sda));
extern int g_electric_beam_tex_flags_a __attribute__((sda));
extern int g_electric_beam_tex_flags_b __attribute__((sda));
extern int g_electric_beam_tex_flags_c __attribute__((sda));
extern int g_electric_beam_tex_flags_d __attribute__((sda));
extern float g_electric_beam_uv_table[4][2] SDATA(D_L13_001B1660);

/* Draws the electric beam as a few glowing strips running through its points. */
void gfx_draw_electric_beam(Moby *moby) {
    Beam *beam = moby->pvars;
    Pkt quads[3];
    float world_mtx[16] __attribute__((aligned(16)));
    float to_local_mtx[16] __attribute__((aligned(16)));
    float camera_local[4] __attribute__((aligned(16)));
    float prev_side[4] __attribute__((aligned(16)));
    float side[4] __attribute__((aligned(16)));
    float view_dir[4] __attribute__((aligned(16)));
    float segment_dir[4] __attribute__((aligned(16)));
    long tex;
    long flags;
    int j;
    int n;
    int k;
    int c;
    int corner;
    Beam *color_source = beam;
    int corners = 4;

    euler_to_matrix(world_mtx, (char *)beam + 0x650);
    matrix_from_basis_rows(to_local_mtx, world_mtx);
    qcopy_nc(&world_mtx[12], moby->position);
    FastVecSub(camera_local, g_camera_l13_position, moby->position);
    matrix_mul_vec3(camera_local, camera_local, to_local_mtx);
    tex = GetEffectTextureDescriptor(g_electric_beam_texture);
    flags = (long)g_electric_beam_tex_flags_a;
    flags |= (long)g_electric_beam_tex_flags_b << 2;
    flags |= (long)g_electric_beam_tex_flags_c << 4;
    flags |= (long)g_electric_beam_tex_flags_d << 6;
    flags |= 0x8000L << 24;
    quads[0].state = quads[1].state = quads[2].state = 0xFF9000000260L;
    quads[0].tex = quads[1].tex = quads[2].tex = tex;
    quads[0].zero = quads[1].zero = quads[2].zero = 0;
    quads[0].flags = quads[1].flags = quads[2].flags = flags;
    for (corner = 0; corner < corners; corner++) {
        float tex_v = g_electric_beam_uv_table[corner][1];
        int color;
        quads[2].uv[corner][1] = tex_v;
        quads[1].uv[corner][1] = tex_v;
        quads[0].uv[corner][1] = tex_v;
        color = color_source->color;
        quads[2].color[corner] = color;
        quads[1].color[corner] = color;
        quads[0].color[corner] = color;
    }
    vec_clear_128(side);
    {
        int i;
        int segs = 31;
        int last = 30;
        int kh = 2;
        int odd2 = 1;
        int odd = 1;
        int mode = 0;
        Beam *path = beam;
        Beam *near = beam;
        Beam *far = beam;
        Beam *mid = beam;
        Beam *ahead = beam;
        for (i = 0; i < segs; i++) {
            qcopy(prev_side, side);
            if (i < last) {
                FastVecSub(segment_dir, path->pts[i], ahead->pts[i + 2]);
                FastVecSub(view_dir, mid->pts[i + 1], camera_local);
                FastVecCross(side, view_dir, segment_dir);
                vec_scale_to_length(side, side, 0.1f);
            } else {
                vec_clear_128(side);
            }
            for (k = 0; k < 4; k++) {
                if (k < kh) {
                    qcopy(quads[0].corner[k], near->pts[i]);
                    if (k & odd)
                        FastVecAdd(quads[0].corner[k], quads[0].corner[k], prev_side);
                    else
                        FastVecSub(quads[0].corner[k], quads[0].corner[k], prev_side);
                } else {
                    qcopy(quads[0].corner[k], far->pts[i + 1]);
                    if (k & odd2)
                        FastVecAdd(quads[0].corner[k], quads[0].corner[k], side);
                    else
                        FastVecSub(quads[0].corner[k], quads[0].corner[k], side);
                }
                quads[0].uv[k][0] = g_electric_beam_uv_table[k][0] + IntToFloat(i - i / 4 * 4) * 0.25f;
            }
            draw_world_quad(&quads[0], world_mtx, mode);
        }
    }
    {
        int beams = 4;
        int cmax = 0x1F;
        int rlast = 2;
        int kh2 = 2;
        int odd4 = 1;
        int odd3 = 1;
        int mode2 = 0;
        Beam *cnt = beam;
        Beam *seg = beam;
        int cnone = 0;
        Beam *near2 = beam;
        Beam *mid2 = beam;
        Beam *ahead2 = beam;
        for (j = 0; j < beams; j++) {
            vec_clear_128(side);
            c = cnt->cnt[j];
            if (c >= cmax)
                continue;
            if (c < cnone)
                continue;
            for (n = 0; n < 3; n++) {
                qcopy(prev_side, side);
                if (n < rlast) {
                    FastVecSub(segment_dir, seg->seg[n][j], ahead2->seg[n + 2][j]);
                    FastVecSub(view_dir, mid2->seg[n + 1][j], camera_local);
                    FastVecCross(side, view_dir, segment_dir);
                    vec_scale_to_length(side, side, 0.1f);
                } else {
                    vec_clear_128(side);
                }
                if (n == 0)
                    qcopy(prev_side, side);
                for (k = 0; k < 4; k++) {
                    if (k < kh2) {
                        qcopy(quads[0].corner[k], near2->seg[n][j]);
                        if (k & odd3)
                            FastVecAdd(quads[0].corner[k], quads[0].corner[k], prev_side);
                        else
                            FastVecSub(quads[0].corner[k], quads[0].corner[k], prev_side);
                    } else {
                        qcopy(quads[0].corner[k], beam->seg[n + 1][j]);
                        if (k & odd4)
                            FastVecAdd(quads[0].corner[k], quads[0].corner[k], side);
                        else
                            FastVecSub(quads[0].corner[k], quads[0].corner[k], side);
                    }
                    quads[0].uv[k][0] = g_electric_beam_uv_table[k][0] + IntToFloat(n - n / 4 * 4) * 0.25f;
                }
                draw_world_quad(&quads[0], world_mtx, mode2);
            }
        }
    }
}
