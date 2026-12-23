#include "common.h"

typedef struct {
    float b0[4];
    float b1[4];
    float b2[4];
    float b3[4];
    int k0, k1, k2, k3;
    int z80, z84, z88;
    float f92, f96;
    int z100;
    float f104, f108;
    long long v112;
    long long v120;
    long long v128;
    long long v136;
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float v192, v196, v200, v204;
    float v208, f212, f216, v220;
} LOC;

extern void func_00282D30_2(char *dst, char *src, float scale);

extern int coll_update_controller(char *a, char *b, char *c);

extern float square_root(float a);

extern int FloatToInt(float a);

extern int math_random_int_range(int lo, int hi);

extern float math_random_angle(void);

extern void part_draw_glow_sprite_flares(void *a0, unsigned int color, float f, int rand, float a, int a3,
                              int a4, float one, void *a5);

extern void ref_L11_00458DF0_00(char *p);

extern void ref_L11_00458DF0_01(char *p, float scale);

extern long long GetEffectTextureDescriptor(int id);

extern float mat_fast_helper_a(float x, float y);

extern float vec_distance_xy(char *a0, float *a1);

extern void euler_to_matrix(void *dst, void *src);

extern void draw_world_quad(void *dst, void *src, int flag);

extern float g_hero_l11_state_block[];

extern int IsPointInCuboid(void *a, int b);

extern int vec_fast_helper_b(void *a);

extern unsigned char g_hero_l11_state_data[];

/* func_L11_002C5E80 lives in L11_002C5E80-nearby-g8.c. */

/* func_L11_002CDE10 lives in L11_002CDE10-motion.c. */

/* Passes the object and two data blocks inside it (at +0x10 and +0xC0) to a shared helper. */
int moby_call_helper_with_blocks(char *moby)
{
    return coll_update_controller(moby, moby + 0x10, moby + 0xC0);
}

/* func_L11_00397C08 lives in L11_00397C08-helpers.c. */

/* func_L11_00397E68 lives in L11_00397E68-g8.c. */

/* func_L11_003CF250 lives in L11_003CF250-trigger.c. */

/* func_L11_003F4198 lives in L11_003F4198-helpers.c. */

/* Cubic interpolation of x, y and z from start to end by t, shaped by the points before and
   after them; sets w to 0, or copies start or end whole when t is exactly 0 or 1. */
void vec_l11_interpolate_cubic(float *out, float *start, float *end, float *previous, float *next, float t)
{
    float t_squared, t_cubed, cubic, quadratic, linear;

    if (t == 0.0f) {
        qcopy(out, start);
        return;
    }
    if (t == 1.0f) {
        qcopy(out, end);
        return;
    }
    t_squared = t * t;
    t_cubed = t_squared * t;

    cubic = (next[0] - end[0]) - (previous[0] - start[0]);
    quadratic = (previous[0] - start[0]) - cubic;
    linear = end[0] - previous[0];
    out[0] = cubic * t_cubed + quadratic * t_squared + linear * t + start[0];

    cubic = (next[1] - end[1]) - (previous[1] - start[1]);
    quadratic = (previous[1] - start[1]) - cubic;
    linear = end[1] - previous[1];
    out[1] = cubic * t_cubed + quadratic * t_squared + linear * t + start[1];

    cubic = (next[2] - end[2]) - (previous[2] - start[2]);
    quadratic = (previous[2] - start[2]) - cubic;
    linear = end[2] - previous[2];
    out[2] = cubic * t_cubed + quadratic * t_squared + linear * t + start[2];
    out[3] = 0.0f;
}

/* Scales four consecutive 16-byte XYZ vectors in place by one scalar through a vector helper. */
void vec_l11_scale_four_3(char *vectors, float scale)
{
    func_00282D30_2(vectors, vectors, scale);
    func_00282D30_2(vectors + 16, vectors + 16, scale);
    func_00282D30_2(vectors + 32, vectors + 32, scale);
    func_00282D30_2(vectors + 48, vectors + 48, scale);
}

/* Works out how long a thrown object takes to land, from the height gap, its launch speed and gravity. */
int projectile_compute_flight_time(float start_height, float end_height, float launch_speed, float gravity)
{
    float height_term = (gravity + gravity) * (start_height - end_height);

    return FloatToInt((launch_speed + square_root(launch_speed * launch_speed + height_term)) / gravity);
}

/* func_L11_0044FFA0 lives in L11_0044FFA0-g8.c. */

/* Draws the record's two markers, the scaled radius and the two colours, for each of the
   two record kinds the byte at 0x20 selects. */
void part_draw_shot_glow_sprites(unsigned char *moby)
{
    switch (moby[0x20]) {
    case 0:
        part_draw_glow_sprite_flares(moby + 0x10, 0x103080, *(float *)(moby + 0x2C) * 45.0f,
                         math_random_int_range(95, 111), math_random_angle(), 11, 2, 1.0f, moby);
        part_draw_glow_sprite_flares(moby + 0x10, 0x3F3F3F, *(float *)(moby + 0x2C) * 22.5f,
                         math_random_int_range(111, 127), math_random_angle(), 11, 2, 1.0f, moby);
        break;
    case 1:
        part_draw_glow_sprite_flares(moby + 0x10, 0x103080, *(float *)(moby + 0x2C) * 45.0f,
                         math_random_int_range(95, 111), math_random_angle(), 11, 2, 1.0f, moby);
        part_draw_glow_sprite_flares(moby + 0x10, 0x3F3F3F, *(float *)(moby + 0x2C) * 22.5f,
                         math_random_int_range(111, 127), math_random_angle(), 11, 2, 1.0f, moby);
        break;
    }
}

/* resets a state record: zero words, plus/minus one float flags and two 64-bit fields in the retail store order */
void part_reset_quad_record(char *record)
{
    *(long long *)(record + 112) = 0LL;
    *(int *)(record + 80) = 0;
    *(int *)(record + 84) = 0;
    *(float *)(record + 88) = 1.0f;
    *(int *)(record + 92) = 0;
    *(int *)(record + 96) = 0;
    *(float *)(record + 100) = 1.0f;
    *(float *)(record + 104) = 1.0f;
    *(float *)(record + 108) = 1.0f;
    *(float *)(record + 8) = -1.0f;
    *(float *)(record + 24) = 1.0f;
    *(float *)(record + 40) = -1.0f;
    *(float *)(record + 56) = 1.0f;
    *(float *)(record + 4) = -1.0f;
    *(float *)(record + 36) = 1.0f;
    *(float *)(record + 52) = 1.0f;
    *(int *)(record + 0) = 0;
    *(int *)(record + 16) = 0;
    *(int *)(record + 32) = 0;
    *(int *)(record + 48) = 0;
    *(float *)(record + 12) = 1.0f;
    *(float *)(record + 28) = 1.0f;
    *(float *)(record + 44) = 1.0f;
    *(long long *)(record + 128) = 280993940374112LL;
    *(float *)(record + 20) = -1.0f;
    *(float *)(record + 60) = 1.0f;
}

/* func_L11_004507B0 lives in L11_004507B0-g8.c. */

/* resets a state record: zero words, plus/minus one float flags and two 64-bit fields in the retail store order */
void part_reset_quad_record_b(char *record)
{
    *(long long *)(record + 112) = 0LL;
    *(int *)(record + 80) = 0;
    *(int *)(record + 84) = 0;
    *(float *)(record + 88) = 1.0f;
    *(int *)(record + 92) = 0;
    *(int *)(record + 96) = 0;
    *(float *)(record + 100) = 1.0f;
    *(float *)(record + 104) = 1.0f;
    *(float *)(record + 108) = 1.0f;
    *(float *)(record + 8) = -1.0f;
    *(float *)(record + 24) = 1.0f;
    *(float *)(record + 40) = -1.0f;
    *(float *)(record + 56) = 1.0f;
    *(float *)(record + 4) = -1.0f;
    *(float *)(record + 36) = 1.0f;
    *(float *)(record + 52) = 1.0f;
    *(int *)(record + 0) = 0;
    *(int *)(record + 16) = 0;
    *(int *)(record + 32) = 0;
    *(int *)(record + 48) = 0;
    *(float *)(record + 12) = 1.0f;
    *(float *)(record + 28) = 1.0f;
    *(float *)(record + 44) = 1.0f;
    *(long long *)(record + 128) = 280993940374112LL;
    *(float *)(record + 20) = -1.0f;
    *(float *)(record + 60) = 1.0f;
}

/* The 224-byte local record the level's camera update fills in. */

/* The record's reset and its four-vector scaler: a different function in every
 * level that holds them, so each place resolves its own target. */

/* The level's table of floats. */

/* Fills a local record: the level's handle, the four blocks it scales, and the
 * two vectors the level's own table gives against the object's position. */
void part_draw_billboard_sprite(char *position, void *color, void *alpha, int texture_id, int flags, float scale, float roll)
{
    LOC local;
    float pitch;

    ref_L11_00458DF0_00((char *)&local);
    local.v120 = GetEffectTextureDescriptor(texture_id);
    local.v128 = 0xFF9000000260LL;
    local.v136 = ((long long)flags << 2) | 0x0000008000000040LL;
    local.k3 = (int)color + ((int)alpha << 24);
    local.k2 = (int)color + ((int)alpha << 24);
    local.k1 = (int)color + ((int)alpha << 24);
    local.k0 = (int)color + ((int)alpha << 24);
    local.v112 = 0;
    local.v220 = 0.0f;
    local.f216 = mat_fast_helper_a(g_hero_l11_state_block[0x50] - *(float *)position,
                                g_hero_l11_state_block[0x51] - *(float *)(position + 4));
    pitch = mat_fast_helper_a(vec_distance_xy(position, g_hero_l11_state_block + 0x50),
                      g_hero_l11_state_block[0x52] - *(float *)(position + 8));
    local.f212 = -pitch;
    local.v208 = roll;
    euler_to_matrix(&local.m00, &local.v208);
    local.v192 = *(float *)position;
    local.v196 = *(float *)(position + 4);
    local.v200 = *(float *)(position + 8);
    local.v204 = 1.0f;
    ref_L11_00458DF0_01((char *)&local, scale);
    draw_world_quad(&local, &local.m00, 0);
}

/* Emits two effects at the object's position with independently sampled
 * intensities and the two colour/scale presets. */
extern int math_random_int_range(int, int);

extern float math_random_angle(void);

extern void gfx_draw_aimed_packet(void *, int, int, int, int, float, float, float);

/* Draws two glow effects at the moby's position, each with a random brightness and angle and its
   own color. */
void part_spawn_two_glow_effects(void *moby)
{
  float one;
  char *position = ((char *) moby) + 0x10;
  int brightness = math_random_int_range(0x2F, 0x3F);
  int second_roll;
  float angle;
  gfx_draw_aimed_packet(position, (float) 0x103080, brightness, 0xB, 2, 2.0f, math_random_angle(), 1.0f);
  one = 1.0f;
  second_roll = math_random_int_range(0x1F, 0x3F);
  brightness = second_roll;
  angle = math_random_angle();
  gfx_draw_aimed_packet(position, 0x606060, brightness, 0xB, 2, one, angle, one);
}


/* resets a state record: zero words, plus/minus one float flags and two 64-bit fields in the retail store order */
void part_reset_quad_record_c(char *record)
{
    *(long long *)(record + 112) = 0LL;
    *(int *)(record + 80) = 0;
    *(int *)(record + 84) = 0;
    *(float *)(record + 88) = 1.0f;
    *(int *)(record + 92) = 0;
    *(int *)(record + 96) = 0;
    *(float *)(record + 100) = 1.0f;
    *(float *)(record + 104) = 1.0f;
    *(float *)(record + 108) = 1.0f;
    *(float *)(record + 8) = -1.0f;
    *(float *)(record + 24) = 1.0f;
    *(float *)(record + 40) = -1.0f;
    *(float *)(record + 56) = 1.0f;
    *(float *)(record + 4) = -1.0f;
    *(float *)(record + 36) = 1.0f;
    *(float *)(record + 52) = 1.0f;
    *(int *)(record + 0) = 0;
    *(int *)(record + 16) = 0;
    *(int *)(record + 32) = 0;
    *(int *)(record + 48) = 0;
    *(float *)(record + 12) = 1.0f;
    *(float *)(record + 28) = 1.0f;
    *(float *)(record + 44) = 1.0f;
    *(long long *)(record + 128) = 280993940374112LL;
    *(float *)(record + 20) = -1.0f;
    *(float *)(record + 60) = 1.0f;
}

/* func_L11_00460258 is defined in L11_00460258-g32.c. */

/* func_L11_0046B9F0 lives in L11_0046B9F0-g8.c. */

/* func_L11_0046BC08 lives in L11_0046BC08-g8.c. */

/* func_L11_0046BD18 is defined in L11_0046BD18-g8.c. */

/* func_L11_0046C1E0 lives in L11_002C5E80-trail-g8.c. */

/* resets a state record: zero words, plus/minus one float flags and two 64-bit fields in the retail store order */
void part_reset_quad_record_d(char *record)
{
    *(long long *)(record + 112) = 0LL;
    *(int *)(record + 80) = 0;
    *(int *)(record + 84) = 0;
    *(float *)(record + 88) = 1.0f;
    *(int *)(record + 92) = 0;
    *(int *)(record + 96) = 0;
    *(float *)(record + 100) = 1.0f;
    *(float *)(record + 104) = 1.0f;
    *(float *)(record + 108) = 1.0f;
    *(float *)(record + 8) = -1.0f;
    *(float *)(record + 24) = 1.0f;
    *(float *)(record + 40) = -1.0f;
    *(float *)(record + 56) = 1.0f;
    *(float *)(record + 4) = -1.0f;
    *(float *)(record + 36) = 1.0f;
    *(float *)(record + 52) = 1.0f;
    *(int *)(record + 0) = 0;
    *(int *)(record + 16) = 0;
    *(int *)(record + 32) = 0;
    *(int *)(record + 48) = 0;
    *(float *)(record + 12) = 1.0f;
    *(float *)(record + 28) = 1.0f;
    *(float *)(record + 44) = 1.0f;
    *(long long *)(record + 128) = 280993940374112LL;
    *(float *)(record + 20) = -1.0f;
    *(float *)(record + 60) = 1.0f;
}

/* func_L11_00472090 is defined in L11_00472090-curve.c. */

/* Checks that the hero is in state 0x82 on this object, then repeats one hero helper call nine times. */
void hero_check_state_repeat_helper(char *moby)
{
    if (IsPointInCuboid(g_hero_l11_state_data, *(int *)(*(char **)(moby + 0x68))) == 0) return;
    if (*(int *)(g_hero_l11_state_data + 0x2214) != 0x82) return;
    vec_fast_helper_b(g_hero_l11_state_data + 0x530);
    vec_fast_helper_b(g_hero_l11_state_data + 0x530);
    vec_fast_helper_b(g_hero_l11_state_data + 0x530);
    vec_fast_helper_b(g_hero_l11_state_data + 0x530);
    vec_fast_helper_b(g_hero_l11_state_data + 0x530);
    vec_fast_helper_b(g_hero_l11_state_data + 0x530);
    vec_fast_helper_b(g_hero_l11_state_data + 0x530);
    vec_fast_helper_b(g_hero_l11_state_data + 0x530);
    vec_fast_helper_b(g_hero_l11_state_data + 0x530);
}

/* resets a state record: zero words, plus/minus one float flags and two 64-bit fields in the retail store order */
void part_reset_quad_record_e(char *record)
{
    *(long long *)(record + 112) = 0LL;
    *(int *)(record + 80) = 0;
    *(int *)(record + 84) = 0;
    *(float *)(record + 88) = 1.0f;
    *(int *)(record + 92) = 0;
    *(int *)(record + 96) = 0;
    *(float *)(record + 100) = 1.0f;
    *(float *)(record + 104) = 1.0f;
    *(float *)(record + 108) = 1.0f;
    *(float *)(record + 8) = -1.0f;
    *(float *)(record + 24) = 1.0f;
    *(float *)(record + 40) = -1.0f;
    *(float *)(record + 56) = 1.0f;
    *(float *)(record + 4) = -1.0f;
    *(float *)(record + 36) = 1.0f;
    *(float *)(record + 52) = 1.0f;
    *(int *)(record + 0) = 0;
    *(int *)(record + 16) = 0;
    *(int *)(record + 32) = 0;
    *(int *)(record + 48) = 0;
    *(float *)(record + 12) = 1.0f;
    *(float *)(record + 28) = 1.0f;
    *(float *)(record + 44) = 1.0f;
    *(long long *)(record + 128) = 280993940374112LL;
    *(float *)(record + 20) = -1.0f;
    *(float *)(record + 60) = 1.0f;
}
