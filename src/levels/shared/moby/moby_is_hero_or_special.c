#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PartSpawnVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x20];
    /* 0x50 */ f32 unk_50;
} PartSpawnVars;

/* The private data of the object, as far as this file uses it. */
typedef struct SharedCounterVars {
    /* 0x00 */ u8 pad_00[0x2EB];
    /* 0x2EB */ u8 unk_2EB;
    /* 0x2EC */ u8 pad_2EC[0x18];
    /* 0x304 */ void *counter;
} SharedCounterVars;

/* The private data of the object, as far as this file uses it. */
typedef struct Trooper2Vars {
    /* 0x00 */ u8 pad_00[0x2F8];
    /* 0x2F8 */ void *parent;
} Trooper2Vars;

/* The private data of the object, as far as this file uses it. */
typedef struct ProjectileInitVars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ u8 pad_40[0x1C];
    /* 0x5C */ f32 unk_5C;
} ProjectileInitVars;

/* The private data of the object, as far as this file uses it. */
typedef struct Projectile2Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ u8 pad_40[0x10];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ u8 pad_54[0x8];
    /* 0x5C */ f32 angle;
} Projectile2Vars;

/* The private data of the object, as far as this file uses it. */
typedef struct PathAdvanceVars {
    /* 0x00 */ u8 pad_00[0x78];
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ u8 pad_7C[0x9C];
    /* 0x118 */ s16 unk_118;
    /* 0x11A */ s16 unk_11A;
} PathAdvanceVars;

/* The private data of the object, as far as this file uses it. */
typedef struct PathStartVars {
    /* 0x00 */ u8 pad_00[0x118];
    /* 0x118 */ s16 unk_118;
} PathStartVars;

/* The private data of the object, as far as this file uses it. */
typedef struct MobyDestroyVars {
    /* 0x00 */ u8 pad_00[0x2F8];
    /* 0x2F8 */ s32 unk_2F8;
} MobyDestroyVars;

/* The private data of the object, as far as this file uses it. */
typedef struct PathIsVars {
    /* 0x00 */ u8 pad_00[0x134];
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 pad_138[0x92];
    /* 0x1CA */ s16 unk_1CA;
} PathIsVars;

/* The private data of the object, as far as this file uses it. */
typedef struct EnemyApplyVars {
    /* 0x00 */ u8 pad_00[0x308];
    /* 0x308 */ s32 unk_308;
} EnemyApplyVars;

typedef int TI128 __attribute__((mode(TI)));

typedef struct {
    char b0[16];
    char b1[16];
    char b2[16];
    char b3[16];
    int k0, k1, k2, k3;
    int z80, z84, z88;
    float f92, f96;
    int z100;
    float f104, f108;
    long long v112, v120, v128, v136;
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float v192, v196, v200, v204;
    float v208, f212, f216, v220;
} LOC;



extern unsigned int g_path_l09_table[];

extern unsigned int g_track_entry_table[];

extern char *g_moby_record_table __attribute__((sda));

extern int moby_get_kind_slot(u8 *object);


extern int path_follow_nodes(char *object, unsigned int entry);

extern int path_set_follower_nodes(void *object, void *entry, int count, int value);

extern int vec_find_point_nearest_wanted_distance(char *object, char *entry, float base);

extern float path_l01_compute_segment_lengths(void *entry);

extern int AdvancePointAlongPolyline(char *object, unsigned int entry, void *out, int current, int direction, float step);

extern void FastVecAdd(char *first, char *second, char *third);

extern void FastVecCross(char *first, char *second, char *third);

extern void vec_scale_to_length(char *dst, char *src, float x);

extern float math_random_angle(void);

extern void math_build_axis_angle_quat(void *a, void *b, float f);

extern void FastVecScale(char *a, char *b, float f);

extern void lerp_vector(char *dst, char *src, char *extra, float f);

extern void vec_rotate_by_quaternion(char *a, char *b, char *c);

extern float fast_subtract_rotations(float a, float b);

extern void gfx_add_draw_callback_first(char *table, char *object);

extern char g_projectile_draw_callback[];

extern void sprite_reset_large_record(void *p);

extern long long GetEffectTextureDescriptor(int id);

extern int math_random_int_range(int lo, int hi);

extern float fast_arc_tan(float x, float y);

extern float func_00282E80_1(char *a, char *b);

extern float math_random_angle(void);

extern void euler_to_matrix(void *dst, void *src);

extern float math_random_float_range(float lo, float hi);

extern void draw_world_quad(void *dst, void *src, int flag);

extern char D_L09_001BF98C0[];

extern char g_hero_l09_aux_state[];

extern void func_003AEFD0(void *out);

extern float func_00316AC0(float lo, float hi);

extern void func_002EA4D0(char *dst, char *src, char *extra, float f);

extern int func_002E2828(int id);

extern int func_001163B0(void);

extern int func_00316A68(int lo, int hi);

extern float func_002EAB28(float a, float b);

extern float func_00316B88(float f);

extern void func_002EACF0(char *dst, char *src);

extern void func_002E6C68(char *dst, char *src, int flag);

extern void part_spawn_spark_strips(char *object, char *v);

extern void func_0031F728(char *object, char *a1, char *a2, float f1, float f2, float f3);

extern void func_0031F7E0(char *object, char *a1, char *a2, float f1, float f2, float f3);

extern float func_002EB478(float a, float b);

extern int func_L09_0033E8B0_1(char *object, int index, void *out, int a, int b, float f);

extern int path_move_moby_turn_speed(char *object, void *buf, float f);

extern float func_00282E48_2(char *a, int b);

extern int func_L06_00382850_1(char *object, unsigned int entry, float value);

extern int func_002B6228_1(char *object, unsigned int entry, int value, int flag);

extern int FastDecTimer(void *p);

extern int fast_dec_byte_timer(void *p);

extern int PlayMobySound(int a, int b, char *c);

extern void SetDeathBits(char *a, int b, int c);

extern void DeleteMoby(void *entry);

extern char *SpawnExplosion(void *p, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                          float f1, float f2, int s1, int s2, int s3, int s4);

extern float fast_vec_dist(char *a, char *b);

extern void moby_update_ground_check(void *object);

extern char g_camera_l09_position[];

extern int fast_dec_word_timer(void *a0);

extern void get_moby_color(char *object, int *out0, int *out1, int *out2);

extern void set_moby_color(char *object, int a, int b, int c);

extern void DeleteMoby(void *entry);

extern float vec_distance_xy(char *a, int b);

extern int func_L09_0033E690_1(char *object, int index, float value);

extern int func_L09_00329178_1(char *object, int index, int value, int flag);

extern void ref_L09_003F8858_00(char *object, int value);

/* index -> entry of a per-level table; a live entry's first word is a one-based id. */



/* Returns 1 if the object is the hero or is in one of a few special states, otherwise 0. */
int moby_is_hero_or_special(u8 *object)
{
    int state;

    if (object == g_hero.moby)
        return 1;
    state = moby_get_kind_slot(object);
    if (state == 255 || state == 10 || state == 18 || state == 53 || state == 14
        || state == 17 || state == 12)
        return 1;
    return 0;
}

/* Looks up the entry for an index in the level table and checks it against the object. Returns 0 if there is no entry. */
int path_check_entry_for_moby(char *object, int index)
{
    unsigned int entry;

    if (index == -1)
        return 0;
    entry = g_path_l09_table[index];
    if (entry == 0)
        return 0;
    return path_follow_nodes(object, entry);
}

/* Looks up the entry for an index in the level table and applies a count and a value to it for the object. Returns 0 if there is no entry. */
int path_apply_entry_to_moby(char *object, int index, int count, int value)
{
    unsigned int entry;

    if (index == -1)
        return 0;
    entry = g_path_l09_table[index];
    if (entry == 0)
        return 0;
    return path_set_follower_nodes(object, (void *)entry, count, value);
}

/* func_L09_003364E0 is matched in its own unit, src/levels/shared/particles/spawn/part_spawn_sized.c (default flags). */

/* func_L09_0033E658 is matched in L09_0033E658-rc2.c. */


/* Looks up the entry for an index in the level table and measures the object against it. Returns -1 if there is no entry. */
int path_measure_moby_against_entry(char *object, int index, float base)
{
    unsigned int entry;

    if (index == -1)
        return -1;
    entry = g_path_l09_table[index];
    if (entry == 0)
        return -1;
    return vec_find_point_nearest_wanted_distance(object, (char *)entry, base);
}

/* Looks up the entry for an index in the level table and returns its length. Returns -1 if there is no entry. */
float path_get_entry_length(int index)
{
    unsigned int entry;

    if (index == -1)
        return -1.0f;
    entry = g_path_l09_table[index];
    if (entry == 0)
        return -1.0f;
    return path_l01_compute_segment_lengths((void *)entry);
}

/* Looks up the entry for an index in the level table and steps one point along it in the given direction. Returns -1 if there is no entry. */
int path_step_along_entry(char *object, int index, void *out, int current, int direction, float step)
{
    unsigned int entry;

    if (index == -1)
        return -1;
    entry = g_path_l09_table[index];
    if (entry == 0)
        return -1;
    return AdvancePointAlongPolyline(object, entry, out, current, direction, step);
}

/* func_L09_0037FCE8 is defined in L09_0037FCE8-g8.c. */


/* func_L09_003A01D8 is matched in src/levels/shared/particles/spawn/part_spawn_falling.c (-G8). */

/* func_L09_003A06B0 is defined in L09_003A06B0-helpers.c. */

/* func_L09_003AE8C8 is matched in its own unit, src/levels/shared/weapons/shots/projectile_spawn.c (-g). */

/* func_L09_003AEA88 is matched in its own unit, src/levels/shared/weapons/shots/projectile_update_2.c (default flags). */

/* Sets up the starting direction and size of a new projectile. */
void projectile_init_direction(Moby *object)
{
    ProjectileInitVars *vars = object->pvars;
    char *position = object->position;

    FastVecAdd(vars, position, vars->unk_30);
    FastVecCross(vars, vars, position);
    vec_scale_to_length(vars, vars, 0.25f);
    vars->unk_5C = math_random_angle();
}

/* rebuilds the object's orientation matrix from its stored angles and hands it to the stage */
void projectile_update_orientation(Moby *object)
{
    Projectile2Vars *vars = object->pvars;
    float matrix[4];
    char *position = object->position;
    char *basis = &vars->unk_10;

    vec_scale_to_length((char *)matrix, vars->unk_30, 1.0f);
    math_build_axis_angle_quat(matrix, matrix, vars->angle);
    FastVecScale(basis, vars, vars->unk_50);
    vec_rotate_by_quaternion(basis, basis, (char *)matrix);
    vars->unk_20[0] = -vars->unk_10;
    vars->unk_20[1] = -vars->unk_14;
    vars->unk_20[2] = -vars->unk_18;
    FastVecAdd(basis, position, basis);
    FastVecAdd(vars->unk_20, position, vars->unk_20);
    vars->angle = fast_subtract_rotations(vars->angle, 0.3141593039035797f);
    gfx_add_draw_callback_first(g_projectile_draw_callback, object);
}

/* func_L09_003AF060 is defined in L09_003AF060.c. */

/* the effect's record: four blocks, four colour words, a matrix and a vector */

/* measures the object against the level's target point and hands the effect to the stage */
void part_spawn_targeted_spark_quad(Moby *object)
{
    LOC local;
    PartSpawnVars *frame;
    char *data;
    float len;
    float scale;
    int color;

    frame = object->pvars;
    sprite_reset_large_record(&local);
    local.v120 = GetEffectTextureDescriptor(11);
    local.v128 = 0xFF9000000260LL;
    local.v136 = 0x0000008000000048LL;
    local.v112 = 0;
    color = (math_random_int_range(0x20, 0x30) << 24) + 0x103080;
    local.k0 = local.k1 = local.k2 = local.k3 = color;
    data = D_L09_001BF98C0;
    local.v220 = 0.0f;
    local.f216 = fast_arc_tan(*(float *)(data + 0x140) - object->position[0],
                               *(float *)(data + 0x144) - object->position[1]);
    len = func_00282E80_1(object->position, data + 0x140);
    local.f212 = -fast_arc_tan(len, *(float *)(data + 0x148) - object->position[2]);
    local.v208 = math_random_angle();
    euler_to_matrix(&local.m00, &local.v208);
    local.v192 = object->position[0];
    local.v196 = object->position[1];
    local.v200 = object->position[2];
    local.v204 = 1.0f;
    scale = math_random_float_range(0.35f, 0.45f) * frame->unk_50;
    FastVecScale((char *)&local.b0, (char *)&local.b0, scale);
    FastVecScale((char *)&local.b1, (char *)&local.b1, scale);
    FastVecScale((char *)&local.b2, (char *)&local.b2, scale);
    FastVecScale((char *)&local.b3, (char *)&local.b3, scale);
    draw_world_quad(&local, &local.m00, 0);
}

/* builds the effect's frame, colour word and query box, then hands the result to the stage */
void part_spawn_targeted_trail_sparks(Moby *object)
{
    LOC local;
    float pos[3];
    PartSpawnVars *frame = object->pvars;
    char *data;
    float len;
    float scale;
    int color;

    sprite_reset_large_record(&local);
    lerp_vector(pos, frame->unk_10, frame->unk_20, math_random_float_range(0.0f, 1.0f));
    pos[0] += math_random_float_range(-0.1f, 0.1f) * frame->unk_50;
    pos[1] += math_random_float_range(-0.1f, 0.1f) * frame->unk_50;
    pos[2] += math_random_float_range(-0.1f, 0.1f) * frame->unk_50;
    local.v120 = GetEffectTextureDescriptor(11);
    local.v128 = 0xFF9000000260LL;
    local.v112 = 0;
    local.v136 = 0x0000008000000040LL | ((long long)(func_001163B0() % 2 + 1) << 2);
    color = math_random_int_range(0x40, 0x7F) << 24;
    local.v220 = 0.0f;
    local.k0 = local.k1 = local.k2 = local.k3 = color + 0x103080;
    data = g_hero_l09_aux_state;     /* the level's target point: three floats at +0x140 */
    local.f216 = fast_arc_tan(*(float *)(data + 0x140) - pos[0],
                               *(float *)(data + 0x144) - pos[1]);
    len = func_00282E80_1(pos, data + 0x140);
    local.f212 = -fast_arc_tan(len, *(float *)(data + 0x148) - pos[2]);
    local.v208 = math_random_angle();
    euler_to_matrix(&local.m00, &local.v208);
    local.v192 = pos[0];
    local.v196 = pos[1];
    local.v200 = pos[2];
    local.v204 = 1.0f;
    scale = math_random_float_range(0.05f, 0.15f) * frame->unk_50;
    FastVecScale(&local.b0, &local.b0, scale);
    FastVecScale(&local.b1, &local.b1, scale);
    FastVecScale(&local.b2, &local.b2, scale);
    FastVecScale(&local.b3, &local.b3, scale);
    draw_world_quad(&local, &local.m00, 0);
    local.k0 = local.k1 = local.k2 = local.k3 = color + 0x7F7F7F;
    FastVecScale(&local.b0, &local.b0, 0.5f);
    FastVecScale(&local.b1, &local.b1, 0.5f);
    FastVecScale(&local.b2, &local.b2, 0.5f);
    FastVecScale(&local.b3, &local.b3, 0.5f);
    draw_world_quad(&local, &local.m00, 0);
    part_spawn_spark_strips(object, pos);
}


/* func_L09_003B6550 is in L09_003B6550-zp-g8.c. */

/* snapshots the object's frame and re-seeds its four steering angles from the new one */
/* func_L09_003E99E0 is matched in its own unit, src/levels/shared/moby/moby_ease_turn_angles.c (-frac2-qcopy -frac2-qcopy-barrier). */

/* func_L09_003E9AA0 is matched in src/levels/shared/particles/spawn/part_spawn_falling.c ($gp-relative small data). */

/* Defined in L09_003E9E60.c. */

/* steps the run's frame index and hands the sample it lands on to the linked stage */
int path_advance_index_and_move(Moby *object, int index) {
    PathAdvanceVars *frame = object->pvars;
    char buf[16];
    short value = frame->unk_118;
    int dir = value < frame->unk_11A ? 1 : -1;
    float distance;
    int off;
    unsigned int base;

    frame->unk_118 =
        func_L09_0033E8B0_1(object, index, buf, value, dir, frame->unk_78 * 10.0f);
    base = g_path_l09_table[index];
    off = (frame->unk_11A << 4) + 0x10;
    distance = func_00282E48_2(object->position, base + off);
    return path_move_moby_turn_speed(object, buf, distance);
}

/* func_L09_003EA108 is in L09_003EA108-qcopy.c. */

/* Starts the object moving along the level table entry for an index. Returns the current point, or -1 if there is no entry. */
int path_start_moby_on_entry(Moby *object, int index, int value)
{
    unsigned int entry = g_path_l09_table[index];
    PathStartVars *vars = object->pvars;
    int result;

    if (entry != 0) {
        result = func_L06_00382850_1(object->position, entry, 0.0f);
        result = func_002B6228_1(object, entry, value, result);
        return vars->unk_118;
    }
    vars->unk_118 = 0;
    return -1;
}

/* func_L09_003EA360 is defined in L09_003EA360-g8.c. */

/* func_L09_003EA798 is defined in L09_003EA798-g8.c. */

/* Adds one to the object frame counter (up to its limit) and restarts two timers. */
void enemy_bump_frame_counter(Moby *object)
{
    unsigned short count = object->state_time;
    char *vars = object->pvars;

    if (count <= 0xFFFE)
        object->state_time = count + 1;
    FastDecTimer(vars + 0x36A);
    fast_dec_byte_timer(vars + 0x368);
}

/* Plays a sound, spawns an explosion at the object and destroys it. */
void moby_destroy_with_explosion(char *object)
{
    PlayMobySound(2, 0, object);
    SetDeathBits(object, 0, 3);
    SpawnExplosion(object + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1,
                  1.0f, 20.0f, 1, 1, 0, 0);
    DeleteMoby(object);
}

/* func_L09_003F65E0 is in L09_003F65E0-g8.c. */

/* Defined in L09_003F65E0.c. */

/* Per-frame update for trooper torso objects: when the hero is close, wakes them up and switches them to their next state. */
void trooper_torso_update(char *object)
{
    if (*(unsigned char *)(object + 0x31) != 0) {
        if (fast_vec_dist(object + 0x10, g_camera_l09_position) < 24.0f) {
            moby_update_ground_check(object);
            *(unsigned char *)(object + 0x6F) = 0x16;
        }
    }
}

/* func_L09_003F71C8 is defined in L09_002B7238-g8.c (it reads the group count through $gp). */

/* func_L09_003F72A8 is defined in L09_002B7238-g8.c (it reads the group count through $gp). */

/* spawns one measured stage with the object's placement lifted by DY */
/* func_L09_003F7370 is matched in its own unit, src/levels/shared/particles/spawn/part_spawn_small_burst.c (default flags). */

/* Gives back the shared counter this object was holding, if it had taken one. */
void shared_counter_release(Moby *object)
{
    SharedCounterVars *vars = object->pvars;

    if (object->group != 0xFF && vars->unk_2EB != 0) {
        fast_dec_word_timer(vars->counter);
    }
    vars->unk_2EB = 0;
}

/* Takes one use of the shared counter if the object does not hold it yet. */
void shared_counter_acquire(Moby *object)
{
    SharedCounterVars *vars = object->pvars;
    char *counter;

    if (object->group == 0xFF)
        return;
    if (vars->unk_2EB != 0)
        return;
    counter = vars->counter;
    (*(int *)counter)++;
    vars->unk_2EB = 1;
}

/* Clears a value on the object and on its parent Megacorp Trooper Torso, unless they are already gone. */
void trooper_clear_value_self_torso(Moby *object)
{
    Moby *parent;

    Trooper2Vars *vars;

    vars = object->pvars;
    object->collision = 0;
    parent = vars->parent;
    if (parent == 0)
        return;
    if (parent->oclass != MOBY_CLASS_MEGACORP_TROOPER_TORSO)
        return;
    if (parent->state == MOBY_FREE)
        return;
    if (parent->state != MOBY_DELETED)
        parent->collision = 0;
}

/* shared native body of family cd6f3d9eca5f8edd */
/* attempt 1 - shape read straight off the disassembly:
   save object's word 152 from its owner's field 16, then repeat for a second
   object found through two pointer hops, skipping the sentinel byte values. */

/* Copies a value from the owner of the object and of its linked Megacorp Trooper Torso into each of them. */
void trooper_copy_owner_value_self_torso(Moby *moby)
{
    char *owner;
    Trooper2Vars *vars;
    Moby *linked;
    int linkedOwner;

    if (moby == 0)
        return;
    if (moby->state == MOBY_FREE)
        return;
    if (moby->state == MOBY_DELETED)
        return;

    owner = moby->pclass;
    vars = moby->pvars;
    moby->collision = *(int *)(owner + 16);

    linked = vars->parent;
    if (linked == 0)
        return;
    if (linked->oclass != MOBY_CLASS_MEGACORP_TROOPER_TORSO)
        return;
    if (linked->state == MOBY_FREE)
        return;
    if (linked->state == MOBY_DELETED)
        return;

    linkedOwner = (int)linked->pclass;
    linked->collision = *(int *)(linkedOwner + 16);
}

/* func_L09_003F7518 is in L09_003F7518-g8.c. */

/* Copies the color of one object onto another. */
void moby_copy_color(char *object, char *target)
{
    int out0, out1, out2;

    get_moby_color(object, &out0, &out1, &out2);
    set_moby_color(target, out0, out1, out2);
}

/* Destroys the objects linked to this one and clears the links. */
void moby_destroy_linked(Moby *object)
{
    MobyDestroyVars *descriptor = object->pvars;
    char *slots;
    int i;

    if (descriptor->unk_2F8 != 0) {
        DeleteMoby((void *)descriptor->unk_2F8);
        descriptor->unk_2F8 = 0;
    }
    slots = (char *)descriptor + 0x2F0;
    for (i = 0; i < 2; ++i) {
        if (*(int *)(slots + i * 4) != 0) {
            DeleteMoby(*(void **)(slots + i * 4));
            *(int *)(slots + i * 4) = 0;
        }
    }
}


/* reports whether the index still names a reachable entry, or whether the frame moved close enough */
int path_is_entry_reachable(Moby *object, int index) {
    PathIsVars *frame = object->pvars;
    int entry = path_check_entry_for_moby(object, index);

    if (entry == 0 && index != -1) {
        int off = (frame->unk_1CA << 4) + 0x10;

        if (vec_distance_xy(object->position, g_path_l09_table[index] + off) <
            frame->unk_134)
            entry = 1;
    }
    return entry;
}



/* func_L09_003F7CE0 is defined in L09_003F7CE0-g8.c. */

/* func_L09_003F8598 is defined in L09_003F8598-g8.c. */

/* Marks every Megacorp Trooper Legs object in a group so it knows to react. */
void trooper_flag_legs_in_group(char *unused, int index)
{
    unsigned int entry;
    unsigned short *idList;

    if (index == 0xFF)
        return;
    entry = g_track_entry_table[index];
    if (entry == 0)
        return;
    idList = (unsigned short *)entry;
    do {
        Moby *target = g_moby_record_table + ((idList[0] & 0x7FFF) << 8);

        if ((signed char)target->state >= 0 && target->oclass == MOBY_CLASS_MEGACORP_TROOPER_LEGS)
            *(unsigned char *)((int)target->pvars + 0x2EA) = 1;
    } while ((short)*idList++ >= 0);
}

/* Passes two stored values of the object to a shared helper, one after the other. */
void enemy_apply_stored_values_helper(Moby *object)
{
    EnemyApplyVars *vars = object->pvars;

    ref_L09_003F8858_00(object, object->group);
    ref_L09_003F8858_00(object, vars->unk_308);
}

/* func_L09_003F8898 lives in the L09_002B7238-g8.c sibling: its four counters are small data. */



/* func_L09_003F9108 is defined in L09_003F9108-partner.c. */
