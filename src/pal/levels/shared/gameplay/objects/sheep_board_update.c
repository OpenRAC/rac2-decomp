#include "common.h"
#include "structs/impact.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"

/* sheep_board_update_pal, the PAL copy of sheep_board_update (src/levels/shared/gameplay/objects/sheep_board_update.c):
 * the same C, with the frame steps at 50 Hz and the lift delay rescaled. Built with -G8
 * (gp-relative vectors) and the qcopy and gcse-unsplit-edges profile in config/cflags.txt.
 *
 * `scan = 0, remaining = 0` are dead initial values (each loop's `for` sets its counter
 * again); they size gcse's expression table (171 buckets; 167 also gives retail's s0/s1
 * order, 169 swaps them). Dropping either or both swaps &board->timer and the gp vector
 * between s0 and s1. The USA copy keeps `scan = 0` for the same reason; this copy needs both.
 * Unlike the USA copy, the clamp constants are literals (no `one` or `half` local), so that
 * loop.c hoists only 1.0 and the divisor 6. The hazard nop between `mtc1 $0,$f0` and `c.lt.s`
 * behind the clamp's `b` is the assembler's: gas keeps it after an unconditional branch
 * (tools/compiler/transformers/restrict_mtc1_exemption.py).
 */
#include "structs/moby.h"
#include "structs/vector.h"

typedef struct {
    char pad00[0x24];
    char *cls;
    char pad28[0x34 - 0x28];
    u16 flags;
} Tile;

typedef struct {
    char pad00[0x50];
    float x;
    float y;
    float pad58;
    float sway;
    char pad60[0x6C - 0x60];
    s32 liftTimer;
    s32 rounds;
    float drop;
    s32 timer;
} Board;

extern char *g_sheep_board_tiles[24];
extern float g_sheep_board_base_vector[4] SDATA(D_L00_001AED40);
extern float g_sheep_board_row_step[4] __attribute__((sda));
extern float g_sheep_board_column_step[4] SDATA(D_L00_001AEDE0);
extern float g_sheep_board_y_limit __attribute__((sda));
extern float g_sheep_board_sway_speed __attribute__((sda));
extern float g_sheep_board_scale __attribute__((sda));
extern float g_sheep_board_velocity_length __attribute__((sda));
extern CameraSystem g_camera_l00;

extern Impact *moby_get_hit(void *, s32, s32);
extern void part_spawn_goal_score_pal(void *, void *);
extern void func_PAL_002A0F68(void *);
extern void refresh_moby_spatial_bounds(char *);
extern char *hoverbomb_create_projectile(char *, void *, void *);

/* Updates the sheep board: moves the grid of tiles, respawns it when all are cleared, and lets a random live tile launch a hoverbomb (PAL: 50 Hz timings). */
void sheep_board_update_pal(Moby *obj)
{
    Board *board;
    float base[4] __attribute__((aligned(16)));
    union { VecQuad q; float f[4]; } vec_a;
    float vec_b[4] __attribute__((aligned(16)));
    float vec_c[4] __attribute__((aligned(16)));
    int all, i, hit, pick;
    int scan = 0, remaining = 0, count;
    float blend;

    board = obj->pvars;
    if (0.0f < board->drop)
        ApproachValue(&board->drop, 0.0f, PAL_SPEED(PER_SEC_SQ(15)));
    else
        ApproachValue(&board->drop, -0.2f, PAL_SPEED(0.00033333333f));
    all = 1;
    for (scan = 0; scan < 24; scan++) {
        if ((((Tile *)g_sheep_board_tiles[scan])->flags ^ 1) & 1) {
            all = 0;
            break;
        }
    }
    if (all) {
        board->timer = 0x2D;
        board->drop = 0.5f;
        board->rounds++;
        for (remaining = 0; remaining < 24; remaining++) {
            ((Tile *)g_sheep_board_tiles[remaining])->flags &= ~0x41;
            ((Tile *)g_sheep_board_tiles[remaining])->flags |= 0x1000;
            *(s32 *)(g_sheep_board_tiles[remaining] + 0x98) = *(s32 *)(((Tile *)g_sheep_board_tiles[remaining])->cls + 0x10);
        }
    }
    if (board->timer != 0 && board->timer % 5 == 0)
        PlayMobySound(0, 0, g_sheep_board_tiles[0]);
    fast_dec_word_timer(&board->timer);
    vec_copy(base, g_sheep_board_base_vector);
    base[1] += board->x - board->drop;
    base[2] += board->y;
    if (board->sway == 0.0f)
        board->sway = g_sheep_board_sway_speed * PAL_SPEED(PER_SEC(1));
    board->y += board->sway;
    if (g_sheep_board_y_limit < board->y)
        board->sway = -(g_sheep_board_sway_speed * PAL_SPEED(PER_SEC(1)));
    else if (board->y < -g_sheep_board_y_limit)
        board->sway = g_sheep_board_sway_speed * PAL_SPEED(PER_SEC(1));

    hit = 0;
    for (i = 0; i < 24; i++) {
        FastVecScale(vec_a.f, g_sheep_board_row_step, (float)(i / 8));
        FastVecScale(vec_b, g_sheep_board_column_step, (float)(i % 8));
        FastVecAdd(vec_a.f, vec_a.f, vec_b);
        FastVecAdd(vec_a.f, vec_a.f, base);
        matrix_mul_vec3(g_sheep_board_tiles[i] + 0x10, vec_a.f, g_camera_l00.matrix[0]);
        FastVecAdd(g_sheep_board_tiles[i] + 0x10, g_sheep_board_tiles[i] + 0x10, g_camera_l00.pos);
        *(float *)(g_sheep_board_tiles[i] + 0x2C) = *(float *)(((Tile *)g_sheep_board_tiles[i])->cls + 0x24) * g_sheep_board_scale;
        if ((((Tile *)g_sheep_board_tiles[i])->flags ^ 1) & 1) {
            hit++;
            if (moby_get_hit(g_sheep_board_tiles[i], -1, 0)) {
                if (!math_random_int_below(3))
                    PlayMobySound(0, 0, g_sheep_board_tiles[i]);
                ((Tile *)g_sheep_board_tiles[i])->flags |= 0x41;
                ((Tile *)g_sheep_board_tiles[i])->flags &= 0xEFFF;
                *(s32 *)(g_sheep_board_tiles[i] + 0x98) = 0;
                *(u8 *)(g_sheep_board_tiles[i] + 0xA8) = 0xFF;
                vec_scale_to_length(vec_c, g_sheep_board_tiles[i] + 0xE0, 0.05f);
                FastVecAdd(vec_c, vec_c, g_sheep_board_tiles[i] + 0x10);
                part_spawn_goal_score_pal(g_sheep_board_tiles[i], vec_c);
            }
            func_PAL_002A0F68(g_sheep_board_tiles[i]);
            refresh_moby_spatial_bounds(g_sheep_board_tiles[i]);
        }
    }
    pick = math_random_int_below(hit);
    if (hit != 0 && fast_dec_word_timer(&board->liftTimer)) {
        for (count = 0; count < 24; count++) {
            if (!((((Tile *)g_sheep_board_tiles[count])->flags ^ 1) & 1))
                continue;
            if (--pick != 0)
                continue;
            blend = 1.0f / ((float)(board->rounds + 1) * 0.5f);
            if (1.0f < blend)
                blend = 1.0f;
            else if (blend < 0.0f)
                blend = 0.0f;
            board->liftTimer = PAL_FRAMES(math_lerp_int(1, 0xF0, blend));
            vec_a.q = 0;
            vec_a.f[2] = 0.05f;
            matrix_mul_vec3(vec_a.f, vec_a.f, g_sheep_board_tiles[count] + 0xC0);
            FastVecAdd(vec_a.f, vec_a.f, g_sheep_board_tiles[count] + 0x10);
            vec_scale_to_length(vec_b, g_sheep_board_tiles[count] + 0xC0, g_sheep_board_velocity_length * PAL_SPEED(PER_SEC(1)));
            hoverbomb_create_projectile(g_sheep_board_tiles[count], vec_a.f, vec_b);
        }
    }
}
