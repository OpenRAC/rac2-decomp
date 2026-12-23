#include "common.h"

typedef int VectorBits __attribute__((mode(TI)));
typedef union { VectorBits bits; float f[4]; } __attribute__((aligned(16))) BeamVector;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct { float vertices[4][4]; unsigned int colors[4]; float uv[4][2]; u64 registers[4]; } __attribute__((aligned(16))) BeamQuad;
extern void blast_reset_record_large(char *);
extern void FastVecScale(void *, void *, float);
extern float IntToFloat(int);


#define RAC2_T_VEC16_FC936841D

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec16;

typedef struct {
    void *object;
    int index;
    int unused0;
    float scale;
    int unused1[4];
} Entry;

extern char *g_blast_l00_pool __attribute__((sda));

extern void func_002833F0_1(char *a, char *b);

extern float func_00283198_1(float value);

extern void func_00282D30_3(char *a, char *b, float value);

extern float func_00283B98_3(float value, float scale);

extern int moby_is_in_special_class_range(char *object);

extern float *moby_get_private_value_0(char *object);

extern void func_00282D30_2(char *dst, char *src, float scale);

extern float func_00283B98_2(float, float);

extern float math_fast_sin_or_cos_a(float);

extern float math_fast_sin_or_cos_b(float);

extern void func_00282CF0_9(char *local, char *first, char *second);

extern void func_00282CC0_15(char *target, char *first, char *local);

extern int func_002A7820_2(int, int);

extern float func_002A7878_5(float, float);

extern float func_002A7940_2(void);

extern void gfx_draw_billboard_quad(char *, int, int, int, float, float, float);

extern void ref_L00_003E4948_00(void);

extern int D_L00_001B05DC_2 __attribute__((sda));

extern int D_L00_001B2B50_1 __attribute__((sda));

extern int D_L00_001B05DC_1 __attribute__((sda));

extern int save_is_record_value(short id, int mode);

extern int math_fast_helper_a(Vec16 *v, float scale);

extern void moby_mark_spawned(char *object);

extern void blast_draw_ring_mesh_large(char *object);

extern void blast_draw_ring_mesh_small(char *object);

extern void blast_draw_screen_flash(char *object);

extern void blast_draw_shell_mesh(char *object);

extern void blast_draw_ripple_mesh(char *object);

extern void blast_finish_effect_records(char *object);

extern int math_fast_float_d(void *p);

extern int func_001163B0(void);

extern char *AllocateOwnedEffectParticle(char *rec, int a, float b, float c, int d);

extern void part_update_owned_effect(char *rec);

extern void part_spawn_for_owned_pieces(char *object);

extern int FloatToInt(float value);

extern int FastTweenColor(char *object, int index, float scale);

extern void set_moby_color(int handle, int a, int b, int c);

extern Entry g_fading_moby_list[];

#ifndef RAC2_T_VEC16_FC936841D
#endif

extern char g_hero_state_block[];
extern unsigned char *g_effect_param_pointer_b;
extern char g_camera_l00_position[];
extern char D_L00_001A8F20_1[] __attribute__((sda));
extern void FastVecSub(char *, char *, char *);
extern float mat_fast_helper_a(float, float);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern float FastAddRotations(float, float);
extern void vec_build_spherical_offset(float *, float, float, float);
extern int math_random_int_below(int);
extern char *SpawnSpinningSparkParticle(float *, float, float, int, float *, float, float, unsigned, int);
extern char *func_002C16C0_1(float *, float *, int, int, unsigned, int, float, float, float, float, float);
/* Emit twenty paired particles around a position, optionally adding two final flashes. */
/* Bursts of sparks fly out from a point, with two extra flashes if asked. */
void part_l00_spawn_spark_burst_3(float *pos, int unused, int extra)
{
    float to_camera[4], velocity[4], spawn_pos[4];
    float camera_angle, speed, scale, pitch, yaw;
    int id, i, color_seed;
    char *particle, *extra_data;
    FastVecSub((char *)to_camera, g_camera_l00_position, (char *)pos);
    camera_angle = mat_fast_helper_a(to_camera[0], to_camera[1]);
    for (i = 19; i >= 0; i--) {
        FastVecScale(velocity, g_hero_state_block, -(math_random_float_range(0.2f, 3.0f) * 0.01666666753590107f));
        id = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        speed = math_random_float_range(0.3f, 0.75f) * 210000.0f;
        spawn_pos[0] = pos[0] + math_random_signed_float_range(0.0f, 0.2f);
        spawn_pos[1] = pos[1] + math_random_signed_float_range(0.0f, 0.2f);
        spawn_pos[2] = pos[2] + math_random_signed_float_range(0.0f, 0.2f);
        particle = SpawnSpinningSparkParticle(spawn_pos, 0.0f, 1.0f, id, velocity, 1.01f, speed, 0x7F202020, 1);
        if (particle) {
            particle[3] = 68;
            *(short *)(particle + 10) = 90;
            extra_data = particle + 32;
            particle[9] = FloatToInt(4.0f) + 64;
            *(float *)(extra_data + 28) = IntToFloat(5);
            *(int *)(extra_data + 4) = 3;
            extra_data[10] = 48;
            extra_data[11] = particle[10];
        }
        scale = math_random_float_range(1.0f, 2.0f);
        pitch = math_random_float_range(0.0f, 1.396263599395752f);
        yaw = FastAddRotations(camera_angle, math_random_signed_float_range(0.0f, 1.396263599395752f));
        vec_build_spherical_offset(velocity, scale * 0.01666666753590107f, yaw, pitch);
        spawn_pos[0] = pos[0] + math_random_signed_float_range(0.0f, 0.1f);
        spawn_pos[1] = pos[1] + math_random_signed_float_range(0.0f, 0.1f);
        spawn_pos[2] = pos[2] + math_random_signed_float_range(0.0f, 0.1f);
        func_002C16C0_1(spawn_pos, velocity, 30, 127, 0x7F7F7F, id,
            math_random_float_range(0.1f, 0.5f) * 210000.0f, 500.0f, 1.0f, 0.0f, 1.0f);
    }
    if (extra == 1) {
        char *last;
        speed = 525000.0f;
        color_seed = math_random_int_below(255);
        last = func_002C16C0_1(pos, (float *)D_L00_001A8F20_1, 5, 127, 0x207080, color_seed, speed, 0.0f, 1.0f, 0.0f, 1.0f);
        if (last) last[2] = *g_effect_param_pointer_b;
        last = func_002C16C0_1(pos, (float *)D_L00_001A8F20_1, 5, 127, 0x207080, (color_seed + 128) & 255, speed, 0.0f, 1.0f, 0.0f, 1.0f);
        if (last) last[2] = *g_effect_param_pointer_b;
    }
}

extern char g_camera_l00_position[];

extern void FastVecSub(char *dst, char *src, char *arg);

extern float mat_fast_helper_a(float, float);

extern float math_random_float_range(float, float);

extern float math_random_signed_float_range(float, float);

extern float FastAddRotations(float, float);

extern void vec_build_spherical_offset(float *, float, float, float);

extern void *part_spawn_burst(float *, float *, int, int, unsigned int, int,
                          float, float, float, float, float);

/* Twenty rounds that spawn a particle at the point: each round draws a step and a random
   magnitude, jitters the point on each axis and hands the result to the spawn helper with
   210000.0f, 500.0f, 1.0f, 0.0f and 1.0f; the original game role is unknown. */
/* Sprays twenty small sparks from a point. */
void part_spawn_small_spark_spray(float *pos)
{
    float to_camera[4];
    float velocity[4];
    float spawn_pos[4];
    float camera_angle;
    float yaw;
    float step;
    float pitch;
    float speed;
    int id;
    int i;

    FastVecSub((char *)to_camera, g_camera_l00_position, (char *)pos);
    camera_angle = mat_fast_helper_a(to_camera[0], to_camera[1]);

    for (i = 19; i >= 0; i--) {
        step = math_random_float_range(0.25f, 0.5f);
        id = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        math_random_float_range(0.05f, 0.2f);
        speed = 210000.0f;
        pitch = math_random_float_range(0.0f, 1.396263599395752f);
        yaw = FastAddRotations(camera_angle, math_random_signed_float_range(0.0f, 1.396263599395752f));
        vec_build_spherical_offset(velocity, step * 0.01666666753590107f, yaw, pitch);
        spawn_pos[0] = pos[0] + math_random_signed_float_range(0.0f, 0.075f);
        spawn_pos[1] = pos[1] + math_random_signed_float_range(0.0f, 0.075f);
        spawn_pos[2] = pos[2] + math_random_signed_float_range(0.0f, 0.075f);
        part_spawn_burst(spawn_pos, velocity, 15, 127, 0x007F7F7F, id,
                      math_random_float_range(0.05f, 0.2f) * speed, 500.0f, 1.0f, 0.0f, 1.0f);
    }
}

/* Family 40487154aa250cc8: fixed-field addend writes into one resource record. */
/* Sets the colour scale of an object from three values that slowly settle. */
void moby_update_color_scale(char *object)
{
    char *data;
    float scale_x;
    float scale_y;
    float scale_z;

    data = *(char **)(object + 104);
    func_002833F0_1(object + 192, object + 240);
    scale_x = func_00283198_1(*(float *)(data + 4)) * 0.15f + 0.35000002f;
    scale_y = func_00283198_1(*(float *)(data + 8)) * 0.15f + 0.35000002f;
    scale_z = func_00283198_1(*(float *)(data + 12)) * 0.15f + 0.35000002f;
    func_00282D30_3(object + 192, object + 192, scale_x);
    func_00282D30_3(object + 208, object + 208, scale_y);
    func_00282D30_3(object + 224, object + 224, scale_z);
    *(float *)(data + 4) = func_00283B98_3(*(float *)(data + 4), 0.5f);
    *(float *)(data + 8) = func_00283B98_3(*(float *)(data + 8), 0.5f);
    *(float *)(data + 12) = func_00283B98_3(*(float *)(data + 12), 0.5f);
}

/* calls two guards and returns 1 only when both succeed and the object's float field is not positive */
/* Tells if an object is a living target that can still be hit. */
int coll_is_living_hittable_target(char *object)
{
    float *health;

    if (moby_is_in_special_class_range(object) != 0)
        return 0;
    health = moby_get_private_value_0(object);
    if (health == 0)
        return 0;
    if (0.0f < *health)
        return 0;
    return 1;
}

/* func_L00_003E4508 is defined in L00_003E4508-g8.c. */

/* Calls a helper that does nothing more on its own. */
void blast_call_helper_no_args(void)
{
    ref_L00_003E4948_00();
}

extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float math_random_signed_float_range(float, float);
extern int math_random_int_below(int);
extern void *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);
extern char g_effect_definitions[];
extern char g_default_vector[] __attribute__((sda));
/* Throws out bright particles in a short line from an object's position. */
void part_spawn_line_at_moby(char *moby) {
    float origin[4];
    float back_offset[4];
    float up_step[4];
    float jittered[4];
    char *table;
    int color_seed;
    char *particle;
    char *vars;
    float size;
    int i;

    vars = *(char **)(moby + 0x68);
    { float *p = (float *)(vars + 0x14);
    origin[0] = p[0];
    origin[1] = p[1];
    origin[2] = p[2]; }
    origin[3] = 0.0f;
    FastVecScale(back_offset, moby + 0xD0, -0.1f);
    FastVecAdd(origin, origin, back_offset);
    FastVecScale(up_step, moby + 0xE0, 0.15f);
    FastVecAdd(origin, origin, up_step);
    FastVecScale(up_step, moby + 0xE0, -0.033333335f);
    table = g_effect_definitions;
    for (i = 8; i >= 0; i--) {
        jittered[0] = origin[0] + math_random_signed_float_range(0.0f, 0.1f);
        jittered[1] = origin[1] + math_random_signed_float_range(0.0f, 0.1f);
        jittered[2] = origin[2] + math_random_signed_float_range(0.0f, 0.1f);
        color_seed = math_random_int_below(0xFF);
        size = 42000.0f;
        part_spawn_gravity_fade(jittered, g_default_vector, 4, 0x808080, color_seed, 0x7F, 0x7F, size, size, 0.0f, 1);
        size = 273000.0f;
        particle = part_spawn_gravity_fade(origin, g_default_vector, 4, 0x406080, color_seed, 0x10, 0x10, size, size, 0.0f, 1);
        if (particle != 0)
            *(unsigned char *)(particle + 2) = *(unsigned char *)(*(unsigned *)(table + 0xD4));
        FastVecAdd(origin, origin, up_step);
    }
}

/* func_L00_003E4B80 is defined in L00_003E4B80-g.c. */


/* func_L00_003E51C0 is defined in L00_003E51C0-g8.c. */

/* Clears a saved object pointer. */
void blast_clear_saved_pointer(void)
{
    D_L00_001B05DC_2 = 0;
}

/* clears two words of the shared state block; the second store reaches through
   $gp because it lands in the return delay slot */
/* Clears the blast data pointer and the saved object pointer. */
void blast_clear_state(void)
{
    D_L00_001B2B50_1 = 0;
    D_L00_001B05DC_1 = 0;
}

extern float FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, float);
extern void vec_fast_divide_helper(void *, void *, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern float math_random_angle(void);
extern int math_random_int_range(int, int);
extern void ref_L00_003E5340_00(float *, float *, int, int, int);

/* Emits ten particles at POSITION: one thrown towards D_L00_001B8DC0 with a random spread, then
   nine at random upward angles turned by the object's matrix, about a third of them (rand() % 3
   == 0) in mode 1. */
/* Throws out ten sparks from a point, some upward and some toward the camera. */
void part_spawn_blast_sparks(char *object, float *position)
{
    Vector delta, velocity, random;
    float distance;
    int divisor = 3;
    int i = 8;
    int mode;

    FastVecSub((char *)delta, g_camera_l00_position, (char *)position);
    distance = FastVecLength(delta);
    *(VectorBits *)random = 0;
    random[0] = math_random_float_range(-1.0f, 1.0f);
    random[1] = math_random_float_range(-1.0f, 1.0f);
    random[2] = math_random_float_range(-1.0f, 1.0f);
    delta[2] += distance * 0.5f;
    *(VectorBits *)velocity = *(VectorBits *)random;
    vec_scale_to_length(velocity, velocity, distance * 0.0033333336468786f);
    vec_scale_to_length(delta, delta, (distance + distance) * 0.01666666753590107f);
    FastVecAdd(velocity, velocity, delta);
    vec_fast_divide_helper(velocity, velocity, 0.1666666716337204f);
    ref_L00_003E5340_00(position, velocity, math_random_int_range(60, 90), 0, 0);
    for (; i >= 0; i--) {
        float pitch, yaw, speed;

        mode = 0;
        pitch = math_random_float_range(0.2617994248867035f, 1.3089970350265503f);
        yaw = math_random_angle();
        speed = math_random_float_range(8.0f, 12.0f);
        vec_build_spherical_offset(random, speed * 0.01666666753590107f, yaw, pitch);
        random[2] += 0.05000000447034836f;
        if (func_001163B0() % divisor == 0)
            mode = 1;
        matrix_mul_vec3(random, random, object + 0xC0);
        ref_L00_003E5340_00(position, random, math_random_int_range(60, 90), mode, 0);
    }
}

#include "common.h"

/* func_L00_003E5650 is defined in L00_003E5650-qcopy.c. */

/* func_L00_003E5710 is defined in L00_003E3258-g8.c. */

/* func_L00_003E5978 is defined in L00_003E3258-g8.c. */


/* func_L00_003E6030 is defined in L00_003E6030-g8.c. */


/* Walks the shared table of 0x50-byte records and, for the one owned by OBJECT, either
   releases the owner when the record is busy, or (half of the time) runs the effect helper
   twice with a zero amount; the record is then closed. The amount is converted from an int
   so that the compiler keeps it in a saved register across the calls, as the retail code
   does. */
/* Goes through the blast's effect records and keeps the ones owned by this object updating. */
void blast_update_effect_records(char *object)
{
    char *rec;
    int zero = 0;
    float amount = (float)zero;
    int offset = 0;
    int i = 0;

    do {
        i--;
        rec = (char *)(offset + (int)D_L00_001B2B50_1);
        if (*(int *)(rec + 0x30) == (int)object) {
            if (math_fast_float_d(rec + 0x34) != 0) {
                if (*(int *)(rec + 0x38) == 0) {
                    *(int *)(rec + 0x30) = 0;
                }
            } else if ((func_001163B0() & 1) == 0) {
                AllocateOwnedEffectParticle(rec, 0, amount, amount, 0);
                AllocateOwnedEffectParticle(rec, 0, amount, amount, 0);
            }
            part_update_owned_effect(rec);
        }
        offset += 0x50;
    } while (i >= 0);
}
/* Goes through the blast's effect records and tidies up the ones owned by this object. */
void blast_finish_effect_records(char *object)
{
    char *rec;
    int i;
    int offset;

    offset = 0;
    i = 0;
    do {
        i--;
        rec = (char *)(offset + (int)D_L00_001B2B50_1);
        if (*(int *)(rec + 0x30) == (int)object)
            part_spawn_for_owned_pieces(rec);
        offset += 0x50;
    } while (i >= 0);
}

/* func_L00_003E6778 is defined in L00_003E6778.c. */


extern char *g_blast_l00_pool_2 __attribute__((sda));
extern void ref_L00_003E6F48_01(char *rec, float f1, int a1, int a2, int a3,
                                float f2, int a4, float f3);

/* Same body as func_L00_003F09A0, with this function's own callees. */
extern char *g_blast_owned_piece_pool __attribute__((sda));
/* Finds every piece owned by the object and spawns a small effect for it. */
void part_spawn_for_owned_pieces(char *owner)
{
    char *piece;
    int index;

    for (index = 0; index < 320; index++) {
        piece = (char *)(index * 128 + (int)g_blast_owned_piece_pool);
        if (*(int *)(piece + 0x7C) == (int)owner)
            ref_L00_003E6F48_01(piece, *(float *)(piece + 0x48), *(int *)(piece + 0x68),
                                *(int *)(piece + 0x60), 46, *(float *)(piece + 0x34),
                                *(int *)(piece + 0x70), 0.25f);
    }
}

/* resets a state record: zero words, plus/minus one float flags and two 64-bit fields in the retail store order */
/* Resets a record to its starting values. */
void blast_reset_record(char *record)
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

/* Scales four consecutive 16-byte XYZ vectors in place by one scalar through a vector helper. */
/* Makes four vectors bigger or smaller by the same amount. */
void vec_scale_four_b(char *vectors, float scale)
{
    func_00282D30_2(vectors, vectors, scale);
    func_00282D30_2(vectors + 16, vectors + 16, scale);
    func_00282D30_2(vectors + 32, vectors + 32, scale);
    func_00282D30_2(vectors + 48, vectors + 48, scale);
}

/* func_L00_003E70B8 is defined in L00_003E70B8.c. */

/* func_L00_003E7650 is defined in L00_003E7650-qcopy.c. */

/* Does nothing. */
void blast_hook_empty(void)
{
}

/* func_L00_003E7C88 is in L00_003E3258-fade.c */

/* func_L00_003E7E40 lives in L00_003E7E40-trails.c. */

/* Sets the see-through level and colour of one fading object. */
void moby_set_fading_alpha_color(int slot, char *object)
{
    int color;
    int blue;

    *(char *)((char *)g_fading_moby_list[slot].object + 0x23) =
        FloatToInt(g_fading_moby_list[slot].scale * 96.0f);
    color = FastTweenColor(object, g_fading_moby_list[slot].index,
                      g_fading_moby_list[slot].scale);
    blue = (color >> 16) & 0xFF;
    set_moby_color((int)g_fading_moby_list[slot].object, color & 0xFF, (color >> 8) & 0xFF,
                  blue);
}

/* func_L00_003E8180 uses small data in L00_003E8180-g8.c. */

/* func_L00_003E9490 is defined in L00_003E9490-qcopy.c. */

/* Component-wise cubic interpolation, with exact endpoint vector copies. */
/* Works out a smooth point along a curve between two points. */
void math_interpolate_curve_point(float *out, float *start, float *end, float *previous, float *next, float t)
{
    float t_squared, t_cubed, curve_a, curve_b, curve_c;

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

    curve_a = (next[0] - end[0]) - (previous[0] - start[0]);
    curve_b = (previous[0] - start[0]) - curve_a;
    curve_c = end[0] - previous[0];
    out[0] = curve_a * t_cubed + curve_b * t_squared + curve_c * t + start[0];

    curve_a = (next[1] - end[1]) - (previous[1] - start[1]);
    curve_b = (previous[1] - start[1]) - curve_a;
    curve_c = end[1] - previous[1];
    out[1] = curve_a * t_cubed + curve_b * t_squared + curve_c * t + start[1];

    curve_a = (next[2] - end[2]) - (previous[2] - start[2]);
    curve_b = (previous[2] - start[2]) - curve_a;
    curve_c = end[2] - previous[2];
    out[2] = curve_a * t_cubed + curve_b * t_squared + curve_c * t + start[2];
    out[3] = 0.0f;
}

/* Shared native body; original game role is unknown. */
/* Moves each entry in a list of wave values forward and works out its new offsets. */
void part_update_wave_offsets(int unused, float *points, int count)
{
    float *cursor;
    int remaining;
    if (count <= 0)
        return;
    cursor = points;
    remaining = count;
    do {
        cursor[0] = func_00283B98_2(cursor[0], cursor[3]);
        cursor[1] = func_00283B98_2(cursor[1], cursor[4]);
        cursor[2] = func_00283B98_2(cursor[2], cursor[5]);
        cursor[9] = func_00283B98_2(cursor[9], cursor[12]);
        cursor[10] = func_00283B98_2(cursor[10], cursor[13]);
        cursor[11] = func_00283B98_2(cursor[11], cursor[14]);
        cursor[20] = math_fast_sin_or_cos_a(cursor[0]) * cursor[6];
        cursor[21] = math_fast_sin_or_cos_b(cursor[1]) * cursor[7];
        cursor[22] = -math_fast_sin_or_cos_b(cursor[2]) * cursor[8];
        cursor[24] = math_fast_sin_or_cos_a(cursor[9]) * cursor[15];
        cursor[25] = math_fast_sin_or_cos_b(cursor[10]) * cursor[16];
        cursor[26] = -math_fast_sin_or_cos_b(cursor[11]) * cursor[17];
        cursor += 32;
    } while (--remaining != 0);
}

/* Derives a 16-byte element at index-1 from its index-2 and index-3 neighbours through two bound helpers; original game role is unknown. */
/* Works out the next point in a list from the two points before it. */
void vec_extend_from_neighbours(Vec16 *object, int index)
{
    char local[16];

    func_00282CF0_9(local, (char *)&object[index - 2], (char *)&object[index - 3]);
    func_00282CC0_15((char *)&object[index - 1], (char *)&object[index - 2], local);
}

/* Draws one billboard quad (texture 44) at a position, with a random roll, a random alpha
   between half of max_alpha and max_alpha, and a random size from 1.5 to 2 times max_size. */
void part_spawn_random_effect(int unused, int position, int color, int max_alpha, float max_size)
{
    int alpha;
    float size;
    float roll;

    alpha = func_002A7820_2(max_alpha >> 1, max_alpha);
    color = color | (alpha << 24);
    size = func_002A7878_5(max_size * 0.75f, max_size);
    size = size + size;
    roll = func_002A7940_2();
    gfx_draw_billboard_quad((char *)position, 44, color, 1, size, 0.08f, roll);
}

/* Draw a two-layer ribbon along a sequence of sampled beam points. */
/* func_L00_003E9B90 is defined in L00_003E9B90-ribbon.c. */


/* straight-line constant-store body (no calls, no branches, no loads) */
/* Sets a record to its starting values with a larger size. */
void blast_reset_record_large(char *record)
{
    *(long long *)(record + 112) = 0LL;
    *(int *)(record + 80) = 0;
    *(int *)(record + 88) = 0;
    *(float *)(record + 96) = 1.0f;
    *(float *)(record + 104) = 1.0f;
    *(int *)(record + 84) = 0;
    *(float *)(record + 92) = 1.0f;
    *(int *)(record + 100) = 0;
    *(float *)(record + 108) = 1.0f;
    *(float *)(record + 8) = -2.0f;
    *(float *)(record + 24) = 2.0f;
    *(float *)(record + 40) = -2.0f;
    *(float *)(record + 56) = 2.0f;
    *(float *)(record + 4) = -2.0f;
    *(float *)(record + 36) = 2.0f;
    *(int *)(record + 0) = 0;
    *(int *)(record + 16) = 0;
    *(int *)(record + 32) = 0;
    *(int *)(record + 48) = 0;
    *(float *)(record + 12) = 1.0f;
    *(float *)(record + 28) = 1.0f;
    *(float *)(record + 44) = 1.0f;
    *(long long *)(record + 128) = 280993940374112LL;
    *(float *)(record + 20) = -2.0f;
    *(float *)(record + 52) = 2.0f;
    *(float *)(record + 60) = 1.0f;
}
