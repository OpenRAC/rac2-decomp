#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyInitVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 pad_20[0x10];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 pad_40[0x140];
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 pad_184[0x34];
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ u8 pad_1C4[0xA4];
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ u8 pad_270[0x80];
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ s32 unk_2F4;
} MobyInitVars;

/* The private data of the object, as far as this file uses it. */
typedef struct Record2Vars {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
} Record2Vars;

/* The private data of the object, as far as this file uses it. */
typedef struct EmitScaledParticleBurstVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad_30[0xC];
    /* 0x3C */ s32 unk_3C;
} EmitScaledParticleBurstVars;

/* The private data of the object, as far as this file uses it. */
typedef struct MobySpawn2Vars {
    /* 0x00 */ u8 pad_00[0x268];
    /* 0x268 */ s32 unk_268;
} MobySpawn2Vars;

extern float func_332BB0(float, float);
extern int func_307778(float);
extern int func_332AF8(int, int);
extern void func_332C60(void *, float, float);
extern char *func_352B28(void *, void *, int, int, int, int, int, int, float, float, float);
extern float func_306CD0(float, float);
extern float func_307620(float, float);
extern char *func_347040(void *, int, void *, int, float, float, float, float, int);
extern float func_307768(int);
typedef struct {
    char pad[0x140];
    float pos[4];
} HeroPositionView;
extern HeroPositionView g_camera_l05_state;
extern unsigned char *g_part_tex_l05_by_type[];
typedef struct {
    int v[2];
} __attribute__((packed)) ParticleColors99268;
extern ParticleColors99268 g_record_particle_colors;
extern void func_33B330(void *, float, float, float);

extern int g_player_view_mode;
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);
extern int CollLine(void *, void *, int, void *, int);
extern char *g_hit_l05_result;
extern void copy_matrix_rotation(void *, void *);
extern void mat_get_euler_angles(void *, void *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern int fast_bsphere_check(void *, float);

extern char *moby_get_motion_data(char *);

extern void follower_set_state(char *, int);

extern int func_002A7820_1(int, int);

extern int func_001163B0(void);

extern int g_feltzin_challenge_state[];

extern int g_group_release_limit;

extern /* Clears all the link fields of an object so it is free again. */
void moby_clear_links(char *);

extern void group_swap_with_free_member(char *);

extern void group_free_members_and_self(char *);

extern void group_layout_members_in_grid(char *);

extern float func_332B50(float, float);

extern char *func_379CA0(char *);

extern void func_379FA0(char *, int, int, int, float, float, float, float, int, int, int);

extern int func_332AB8(int);

extern void func_3719A8(int, int, char *, int);

extern void func_306AD8(void *, void *, void *);

extern void func_306630(void *, void *, void *);

typedef struct {
    float f[38];
    int timer;
    char *owner;
    int active;
    int pad;
    int dying;
    int pad2;
} Record;
extern Record g_effect_records[24];
extern void gfx_draw_jittered_curve(char *, char *);
extern float math_random_float_range(float, float);
extern void gfx_draw_billboard_quad(void *, int, int, int, float, float, float);

extern void FastVecAdd(void *, void *, void *);
extern float FastAddRotations(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecSub(void *, void *, void *);
extern void lerp_vector(void *, void *, void *, float);
extern int fast_dec_word_timer(void *);

typedef unsigned int Quadword __attribute__((mode(TI)));
extern char g_camera_l05_position[];
extern void vec_scale_to_length(void *, void *, float);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern char *part_spawn_ground_effect(void *, int, float, float, int, int, int, void *, int, float);
extern float math_random_signed_float_range(float, float);
extern int math_random_int_below(int);
extern int FloatToInt(float);

/* Marks the moby's motion data as started and counts it in the challenge state, switches its
   follower state to 4 (or 7 if its state value is 5) and arms a random timer of 120 to 500. When
   the word at +0x11C of the motion data is set it also picks two random signs. */
void moby_start_movement_state(char *moby)
{
    char *motion;

    motion = (char *)moby_get_motion_data(moby);
    if (motion == 0)
        return;
    if (*(int *)(motion + 288) == 0)
        return;
    if (*(int *)(motion + 284) != 0) {
        int *challenge_state = g_feltzin_challenge_state;
        int one = 1;

        *(int *)(motion + 280) = one;
        challenge_state[3] += one;
        if (moby_get_state_value(moby) != 5) {
            follower_set_state(moby, 4);
            *(float *)(motion + 120) = (func_001163B0() & 1) ? -1.0f : 1.0f;
            if (func_001163B0() & 1)
                *(float *)(motion + 116) = -1.0f;
            else
                *(float *)(motion + 116) = 1.0f;
            *(int *)(motion + 252) = one;
            *(int *)(motion + 112) = 0;
            *(int *)(motion + 124) = 0;
        } else {
            follower_set_state(moby, 7);
        }
        *(int *)(motion + 304) = func_002A7820_1(120, 500);
    } else {
        int *challenge_state = g_feltzin_challenge_state;

        *(int *)(motion + 280) = 1;
        challenge_state[3] += 1;
        if (moby_get_state_value(moby) != 5)
            follower_set_state(moby, 4);
        else
            follower_set_state(moby, 7);
        *(int *)(motion + 304) = func_002A7820_1(120, 500);
        *(int *)(motion + 252) = 0;
    }
}





/* Checks if the player is close enough, in front of the object and visible, and sets two flags for it. */
void moby_check_player_in_view_and_range(Moby *moby, int require_on_screen, float max_distance)
{
    float angles[4];
    float matrix[16];
    float bounds[4];
    char *motion = (char *)moby_get_motion_data(moby);
    float yaw_difference;
    float pitch_difference;
    float view_half_angle;
    if (!motion)
        return;
    if (!*(char **)(motion + 0x120))
        return;
    *(int *)(motion + 0x104) = 0;
    *(int *)(motion + 0x108) = 0;
    view_half_angle = 0.7068582773f;
    if (g_player_view_mode == 1)
        return;
    if (fast_vec_dist(*(char **)(motion + 0x120) + 0x10, moby->position) > max_distance)
        return;
    if (CollLine(moby->position, *(char **)(motion + 0x120) + 0x10, 0, moby, 0)) {
        if (!g_hit_l05_result)
            return;
        if (*(short *)(g_hit_l05_result + 0xAA) != *(short *)(*(char **)(motion + 0x120) + 0xAA))
            return;
    }
    copy_matrix_rotation(matrix, moby->rot_rows);
    mat_get_euler_angles(matrix, angles);
    yaw_difference = FastDiffRots(fast_arc_tan(
        *(float *)(*(char **)(motion + 0x120) + 0x10) - moby->position[0],
        *(float *)(*(char **)(motion + 0x120) + 0x14) - moby->position[1]), angles[2]);
    pitch_difference = vec_distance_xy(*(char **)(motion + 0x120) + 0x10, moby->position);
    pitch_difference = FastDiffRots(fast_arc_tan(pitch_difference,
        *(float *)(*(char **)(motion + 0x120) + 0x18) - moby->position[2]), 0.0f);
    if (yaw_difference <= view_half_angle && pitch_difference <= view_half_angle)
        *(int *)(motion + 0x104) = 1;
    if (require_on_screen) {
        qcopy(bounds, moby->position);
        bounds[3] = 0.1f;
        if (fast_bsphere_check(bounds, 256.0f) == -1)
            return;
    }
    *(int *)(motion + 0x108) = 1;
}

extern void func_3065F8(int);

typedef struct MobyLinkRecord {
    char pad0[0x10];
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
} MobyLinkRecord;

/* Releases the link record func_379CA0 returns for the moby and resets its link fields, so that
   it is free again. */
void moby_clear_links(char *moby)
{
    MobyLinkRecord *links = (MobyLinkRecord *)func_379CA0(moby);

    if (links == 0)
        return;
    func_3065F8((int)links);
    links->f20 = -1;
    links->f1C = -1;
    links->f14 = 0;
    links->f18 = -1;
    links->f10 = 0;
}

/* Returns the object's link value, or zero. */
int moby_get_link_value(char *moby)
{
    int *motion = (int *)moby_get_motion_data(moby);

    if (motion == 0)
        return 0;
    return motion[5];
}

/* Returns 1 if the object is in use, else 0. */
int moby_is_in_use(char *moby)
{
    int *motion = (int *)moby_get_motion_data(moby);

    if (motion == 0)
        return 0;
    if (motion[5] == 0 && motion[4] == 0)
        return 0;
    return 1;
}

/* Frees an object from its parent and rearranges the remaining group members. */
void moby_release_from_group(char *moby)
{
    int *motion = (int *)moby_get_motion_data(moby);
    char *group_moby;
    int *group_motion;

    if (motion == 0)
        return;
    if (moby_get_link_value(moby) != 0)
        group_swap_with_free_member(moby);
    group_moby = (char *)motion[4];
    group_motion = (int *)moby_get_motion_data(group_moby);
    group_motion[6] = group_motion[6] - 1;
    moby_clear_links(moby);
    if (group_motion[6] < g_group_release_limit)
        group_free_members_and_self(group_moby);
    else
        group_layout_members_in_grid(group_moby);
}

/* func_L05_0037BF48 is in L05_0037BF48.c. */

/* func_L05_0037C160 is in L05_0037C160.c. */

/* Stores a value on the object. */
void moby_l05_set_state_value(char *moby, int value)
{
    int *motion = (int *)moby_get_motion_data(moby);

    if (motion != 0)
        *(int *)((char *)motion + 0x114) = value;
}


/* Returns the value stored on the object, or zero. */
int moby_get_state_value(char *moby)
{
    int *motion = (int *)moby_get_motion_data(moby);

    if (motion == 0)
        return 0;
    return *(int *)((char *)motion + 0x114);
}

/* func_L05_0037CEE0 is in L05_0037CEE0-g8.c. */


typedef struct SpawnEntry {
    char pad0[0xC];
    int f0C;
    int f10;
    int f14;
    char pad1[0x10];
} SpawnEntry;

extern SpawnEntry g_spawn_entry_table[];

extern int table_find_last_used_entry(int);

/* Copies the default values into the working values of 15 table entries and picks one entry from a lookup. */
void table_reset_working_values(void)
{
    int i;

    for (i = 0; i < 15; i++)
        g_spawn_entry_table[i].f14 = g_spawn_entry_table[i].f0C;
    g_spawn_entry_table[7].f14 = g_spawn_entry_table[7].f0C;
    g_spawn_entry_table[13].f14 = g_spawn_entry_table[13].f0C;
    i = table_find_last_used_entry(6);
    g_spawn_entry_table[i].f14 = g_spawn_entry_table[i].f10;
}



/* Emits count pairs of particles at position, jittering it each time; each pair drifts at a random
   angle around the flattened direction from position to the camera, and rises at a random speed. */
void EmitParticlePairBurst(float *position, int count, int color, int duration)
{
    float velocity[4], point[4], direction[4], axis[4], half[4];
    float size, angle;
    int sign, i;
    char *particle;
    *(Quadword *)axis = 0;
    axis[2] = 1.0f;
    axis[3] = 1.0f;
    FastVecSub(direction, g_camera_l05_position, position);
    vec_scale_to_length(half, direction, 0.5f);
    direction[2] = 0;
    for (i = 0; i < count; i++) {
        size = math_random_float_range(0.5f, 2.0f);
        sign = math_random_int_below(2);
        if (!sign) --sign;
        angle = math_random_float_range(-1.0471977f, 1.0471977f);
        math_apply_axis_rotation_to_quat(velocity, direction, axis, angle);
        vec_scale_to_length(velocity, velocity, math_random_float_range(0.05f, 3.0f) * (1.0f/60.0f));
        velocity[2] = math_random_float_range(1.0f, 5.0f) * (1.0f/60.0f);
        FastVecAdd(point, position, half);
        position[0] += math_random_signed_float_range(0, 0.15f);
        position[1] += math_random_signed_float_range(0, 0.15f);
        position[2] += math_random_signed_float_range(0, 0.15f);
        particle = part_spawn_ground_effect(position, duration, size * 0.1f, size, color, 0, sign, velocity, 0, 0.002f);
        if (particle) {
            particle[2] = g_part_tex_l05_by_type[0x61][6];
            particle[9] = FloatToInt(4.0f) + 0x70;
        }
        particle = part_spawn_ground_effect(position, duration, size * 0.07f, size * 0.7f, 0x7f7f7f7f, 1, -sign, velocity, 0, 0.002f);
        if (particle) {
            particle[2] = g_part_tex_l05_by_type[0x61][6];
            particle[9] = FloatToInt(4.0f) + 0x70;
        }
    }
}

/* func_L05_003979B0 is in L05_003979B0-g8.c. */

/* func_L05_00397B30 is in L05_0037B6D0-g8.c. */

/* func_L05_00397F48 is in L05_00397F48-g8.c. */

/* Walks the twenty-four records, and for each one the object owns updates it and, while it is
   not active, lays the three colours over its vector. */
void record_update_owned_effects(char *owner)
{
    int i;
    for (i = 0; i < 24; i++) {
        Record *record = &g_effect_records[i];
        float *position = &record->f[12];
        if (record->owner == owner) {
            gfx_draw_jittered_curve(owner, (char *)record);
            if (record->active == 0) {
                gfx_draw_billboard_quad(position, 0x31, 0x3F0000FF, 1, math_random_float_range(0.065f, 0.1f) * 5.0f, 1.25f, 0.0f);
                gfx_draw_billboard_quad(position, 0x31, 0x5F7F7F7F, 1, math_random_float_range(0.0325f, 0.06f) * 5.0f, 1.24f, 0.0f);
                gfx_draw_billboard_quad(position, 0xB, 0x1000003F, 1, math_random_float_range(0.07f, 0.15f) * 5.0f, 1.23f, 0.0f);
            }
        }
    }
}


/* Walks the twenty-four records: for each one the object owns, jitters its position, moves it to
   the object carrying its offset along, steps its six angles (faster while active), rebuilds its two
   vectors and interpolates between position and end; both timers then retire the record. */
void record_animate_owned(Moby *moby)
{
    float delta[4] __attribute__((aligned(16)));
    int i;
    Record2Vars *pvars = moby->pvars;
    for (i = 0; i < 24; i++) {
        Record *record = &g_effect_records[i];
        if (record->owner == moby) {
            Record *p = record;
            float *end = &p->f[16];
            float *pos = &p->f[8];
            p->f[8] += math_random_float_range(-0.1f, 0.1f);
            p->f[9] += math_random_float_range(-0.1f, 0.1f);
            p->f[10] += math_random_float_range(-0.1f, 0.1f);
            FastVecSub(delta, end, pos);
            qcopy(pos, moby->position);
            FastVecAdd(end, pos, delta);
            if (p->active) {
                p->f[20] = FastAddRotations(p->f[20], p->f[23] * 100.0f);
                p->f[21] = FastAddRotations(p->f[21], p->f[24] * 100.0f);
                p->f[22] = FastAddRotations(p->f[22], p->f[25] * 100.0f);
                p->f[29] = FastAddRotations(p->f[29], p->f[32] * 100.0f);
                p->f[30] = FastAddRotations(p->f[30], p->f[33] * 100.0f);
                p->f[31] = FastAddRotations(p->f[31], p->f[34] * 100.0f);
            } else {
                p->f[20] = FastAddRotations(p->f[20], p->f[23] * 50.0f);
                p->f[21] = FastAddRotations(p->f[21], p->f[24] * 50.0f);
                p->f[22] = FastAddRotations(p->f[22], p->f[25] * 50.0f);
                p->f[29] = FastAddRotations(p->f[29], p->f[32] * 50.0f);
                p->f[30] = FastAddRotations(p->f[30], p->f[33] * 50.0f);
                p->f[31] = FastAddRotations(p->f[31], p->f[34] * 50.0f);
            }
            p->f[0] = FastCos(p->f[20]) * p->f[26];
            p->f[1] = FastSin(p->f[21]) * p->f[27];
            p->f[2] = -FastSin(p->f[22]) * p->f[28];
            p->f[4] = FastCos(p->f[29]) * p->f[35];
            p->f[5] = FastSin(p->f[30]) * p->f[36];
            p->f[6] = -FastSin(p->f[31]) * p->f[37];
            if (pvars->unk_24)
                lerp_vector(&p->f[12], &p->f[8], &p->f[16], 0.55f);
            else
                lerp_vector(&p->f[12], &p->f[8], &p->f[16], 0.4f);
            if (fast_dec_word_timer(&p->active)) {
                if (p->dying == 0) p->dying = 1;
                if (fast_dec_word_timer(&p->timer)) p->owner = 0;
            }
        }
    }
}

/* func_L05_00398A38 is in L05_00398A38.c. */

/* func_L05_00398F18 is in L05_00398F18.c. */

/* Spawns a burst of particles around the object: debris, smoke and sparks. */
void EmitScaledParticleBurst(Moby *moby)
{
    float pos[4];
    float vel[4];
    ParticleColors99268 colors;
    EmitScaledParticleBurstVars *pvars = moby->pvars;
    int i, j, k, sign;
    float hero_yaw;
    char *particle, *particle_data;

    for (i = 0; i < pvars->unk_20; i++) {
        int type, lifetime;
        float scale;

        type = func_307778(func_332BB0(2.0f, 5.0f));
        lifetime = func_332AF8(30, 50);
        pos[0] = moby->position[0] + func_332BB0(0.0f, 0.1f) * pvars->unk_14;
        pos[1] = moby->position[1] + func_332BB0(0.0f, 0.1f) * pvars->unk_14;
        pos[2] = moby->position[2] + func_332BB0(0.0f, 0.1f) * pvars->unk_14;
        scale = func_332B50(0.6f, 1.0f) * pvars->unk_14;
        func_332C60(vel, 0.06f, 0.1f);
        func_352B28(pos, vel, lifetime, 0x102FFF, type, 255, 0, 1, scale * 210000.0f, scale * 105000.0f, 0.0019444444915279746f);
    }

    for (j = 0; j < pvars->unk_24; j++) {
        int type, lifetime;
        float scale;

        type = func_307778(func_332BB0(2.0f, 5.0f));
        lifetime = func_332AF8(30, 50);
        pos[0] = moby->position[0] + func_332BB0(0.0f, 0.1f) * pvars->unk_14;
        pos[1] = moby->position[1] + func_332BB0(0.0f, 0.1f) * pvars->unk_14;
        pos[2] = moby->position[2] + func_332BB0(0.0f, 0.1f) * pvars->unk_14;
        scale = func_332B50(0.75f, 1.5f) * pvars->unk_14;
        func_332C60(vel, 0.5f, 0.8f);
        func_352B28(pos, vel, lifetime, 0x8FFF, type, 127, 127, 5, scale * 210000.0f, pvars->unk_14 * 2100.0f, 0.004055555909872055f);
    }

    hero_yaw = func_306CD0(g_camera_l05_state.pos[0] - moby->position[0], g_camera_l05_state.pos[1] - moby->position[1]);
    sign = 1;
    for (k = 0; (float)k < (float)pvars->unk_2C * 3.0f + (float)(pvars->unk_3C * 10); k++) {
        float scale, elevation, yaw_offset;

        pos[0] = moby->position[0] + func_332BB0(0.0f, 0.5f) * pvars->unk_14;
        sign = -sign;
        pos[1] = moby->position[1] + func_332BB0(0.0f, 0.5f) * pvars->unk_14;
        pos[2] = moby->position[2] + func_332BB0(0.0f, 0.5f) * pvars->unk_14;
        scale = func_332B50(0.01666666753590107f, 0.02500000223517418f) * pvars->unk_14;
        elevation = func_332BB0(0.0f, 1.396263599395752f);
        yaw_offset = func_332BB0(0.0f, 1.5707964897155762f);
        func_33B330(vel, scale, func_307620(hero_yaw, yaw_offset), elevation);
        particle = func_347040(pos, sign, vel, pvars->unk_3C ? 0xD10572 : 0x5A182, 0.0f, 1.0f, 1.01f, pvars->unk_14 * 31500.001953125f, 0);
        colors = g_record_particle_colors;
        if (particle) {
            particle_data = particle + 0x20;
            {
                int index = func_001163B0() % 2;
                particle[3] = colors.v[index];
            }
            if (pvars->unk_3C)
                *(short *)(particle + 0xA) = func_332AF8(120, 150);
            else
                *(short *)(particle + 0xA) = func_332AF8(90, 120);
            particle[9] = func_307778(4.0f) + 64;
            *(int *)(particle_data + 4) = 3;
            *(float *)(particle_data + 0x1C) = func_307768(func_332AF8(1, 10));
            particle_data[0xA] = func_332AF8(64, 128);
            particle_data[0xB] = particle[0xA];
            if (func_332AB8(4) != 0)
                particle[2] = g_part_tex_l05_by_type[34][0];
            else
                particle[2] = g_part_tex_l05_by_type[105][0];
        }
    }
}

/* func_L05_003CD1A8 is in L05_003CD1A8-g8.c. */


/* Sets up the pvars of the four pulsing glow sprites (drawn by func_L05_003CD598): a random
   phase, a phase rate, a staggered alpha timer and a size for each. */
void moby_init_private_vars(Moby *moby)
{
    MobyInitVars *pvars = moby->pvars;
    float *phase = (float *)pvars;
    int *alpha_timer;
    int i;
    int j;
    int alpha;

    for (i = 3; i >= 0; i--)
        *phase++ = (float)func_332AB8(0xFF);
    pvars->unk_10 = -1.0f;
    pvars->unk_14 = -2.25f;
    pvars->unk_18 = 1.25f;
    pvars->unk_1C = 2.5f;
    j = 3;
    alpha_timer = (int *)((char *)pvars + 0x2C);
    alpha = 0xFF;
    for (; j >= 0; j--) {
        *alpha_timer = alpha;
        alpha_timer = (int *)((char *)alpha_timer - 4);
        alpha -= 0x40;
    }
    pvars->unk_30 = 2.8f;
    pvars->unk_34 = 3.5f;
    pvars->unk_3C = 2.8f;
    pvars->unk_38 = 3.5f;
}


/* func_L05_003CEFA0 is in L05_003CEFA0.c. */

/* func_L05_003CF040 is in L05_003CF040-g8.c. */

/* func_L05_003CF350 is in L05_003CF350-g8.c. */

/* func_L05_003CFAB8 is in L05_0037B6D0-g8.c. */

/* Converts an object id into a table index. */
int moby_class_id_to_table_index(int class_id)
{
    if (class_id == 0x971)
        return 4;
    return class_id - 0x953;
}

/* func_L05_003CFC48 is in L05_003CFC48-g8.c. */

/* func_L05_003CFCF0 is in L05_003CFCF0-g8.c. */

/* func_L05_003CFF90 is in L05_003CFF90.c. */

extern int g_feltzin_challenge_state[];

extern char *g_feltzin_enemy_table __attribute__((sda));

extern void func_37AEC0(char *, int);

extern float func_332C18(void);

extern void func_33B330(void *, float, float, float);

/* Initializes a moby of the space challenge: sets its state to 1 and scale to 0.06, clears its
   pvars timers, and places it at a random point in a sphere around the center of the spawn
   cuboid that the challenge state selects. */
void moby_init_reach_and_position(Moby *moby)
{
    MobyInitVars *pvars = moby->pvars;
    char *spawn_cuboid;
    float radius, angle_a, angle_b;

    moby->state = 1;
    moby->flags = moby->flags | 0x100;
    *(int *)(func_379CA0(moby) + 0x148) = 1;
    func_37AEC0(moby, 1);
    spawn_cuboid = g_feltzin_enemy_table + g_feltzin_challenge_state[0] * 128;
    pvars->unk_1BC = -1;
    pvars->unk_1C0 = -1;
    pvars->unk_180 = 1.0f;
    pvars->unk_1B8 = 0;
    moby->scale = 0.06f;
    radius = func_332B50(0.0f, *(float *)spawn_cuboid);
    angle_a = func_332C18();
    angle_b = func_332C18();
    func_33B330(moby->position, radius, angle_a, angle_b);
    func_306630(moby->position, spawn_cuboid + 0x30, moby->position);
}


/* func_L05_003D0728 is in the sibling unit L05_003D0728-g8.c. */

/* Picks a random point inside a box and moves it by a matrix. */
void math_random_point_in_box_transformed(float *out, char *matrix)
{
    out[0] = func_332B50(-1.0f, 1.0f);
    out[1] = func_332B50(-1.0f, 1.0f);
    out[2] = func_332B50(-1.0f, 1.0f);
    out[3] = 1.0f;
    func_306AD8(out, out, matrix);
    func_306630(out, out, matrix + 0x30);
}

/* func_L05_003D0960 is in L05_003D0960-g8.c. */

/* func_L05_003D0B20 is in L05_003D0B20-g8.c. */

extern void gravity_get_up_direction(char *a0, char *a1, int a2);

extern float *moby_get_private_value_0(char *a0);

extern void FastVecScale(void *a0, void *a1, float a2);

extern void FastVecAdd(void *a0, void *a1, void *a2);

extern void moby_rotate_toward_vector(void *a0, void *a1, void *a2, void *a3,
                              float f0, float f1, float f2, void *a4);

/* Turns a direction vector at a position towards a target moby, aiming at a point offset from
   the target by a direction from gravity_get_up_direction scaled by a value of the target.
   Does nothing without a target or when the target's state is 0xFD or 0xFE. */
void moby_build_timer_vectors_from_matrix(char *position, char *direction, char *target, char *spring_state, float f0, float f1, float f2)
{
    float lead_direction[4];
    float lead_offset[4];
    float aim_point[4];
    float *target_values;

    if (target == 0)
        return;
    if (*(unsigned char *)(target + 0x20) == 0xFE)
        return;
    if (*(unsigned char *)(target + 0x20) == 0xFD)
        return;
    gravity_get_up_direction(position, (char *)lead_direction, 1);
    target_values = moby_get_private_value_0(target);
    FastVecScale(lead_offset, lead_direction, *(float *)((char *)target_values + 0x10));
    FastVecAdd(aim_point, (float *)(target + 0x10), lead_offset);
    moby_rotate_toward_vector(position, direction, aim_point, spring_state, f0, f1, f2, lead_direction);
}

extern void FastVecSub(void *out, void *a, void *b);

extern float FastVecLength(void *v);

extern void FastVecCross(void *out, void *a, void *b);

extern float FastVecDot(void *a, void *b);

extern void vec_scale_to_length(void *out, void *in, float scale);

extern void FastVecScale(void *out, void *in, float scale);

extern float math_fabs(float x);

extern float FastArcSin(float x);

extern float FastSin(float x);

extern float FastCos(float x);

extern void mat_build_rotation_toward_vector(void *out, void *in, void *tmp, int mode, float value);

extern void vec_rotate_by_quaternion(void *out, void *in, void *v);

extern float math_step_spring_damper_stored(void *obj, float p1, float p2, float p3, float p4, float p5);

/* Rotates an object onto a vector: builds the axis vectors, then hands the object a
   quaternion-like value scaled by the angle it makes with the target. */
void moby_rotate_toward_vector(void *position, void *direction, void *aim_point, void *spring_state,
                      float f0, float f1, float f2, void *fallback_axis)
{
    float to_target[4];
    float axis[4];
    float side[4];
    float distance;
    float dot;
    float length_product;
    float angle_term;
    float angle_error;
    float half_angle;

    FastVecSub(to_target, aim_point, position);
    distance = FastVecLength(to_target);
    if (distance == 0.0f)
        return;
    if (distance < 1.5f) {
        mat_build_rotation_toward_vector(direction, direction, to_target, 0, 0.5f);
        return;
    }
    FastVecCross(axis, to_target, direction);
    dot = FastVecDot(direction, to_target);
    length_product = FastVecLength(direction) * FastVecLength(to_target);
    if (length_product == 0.0f)
        return;
    angle_term = FastArcSin(dot / length_product);
    angle_error = 1.5707964f - angle_term;
    if (math_fabs(angle_error) > 2.879793643951416f) {
        FastVecCross(side, direction, fallback_axis);
        FastVecCross(axis, side, direction);
    }
    vec_scale_to_length(axis, axis, 1.0f);
    half_angle = math_step_spring_damper_stored(spring_state, 0.0f, angle_error * 0.5f, f0, f1, f2);
    FastVecScale(axis, axis, FastSin(half_angle));
    axis[3] = FastCos(half_angle);
    vec_rotate_by_quaternion(direction, direction, axis);
}

/* func_L05_003D1368 is in L05_003D1368-g8.c. */

/* func_L05_003D15E8 is in L05_003D15E8.c. */

/* Like moby_init_reach_and_position for another kind of moby: sets its state to 1 and scale to
   0.04, resets its pvars and places it at a random point around the center of the selected spawn
   cuboid. */
void moby_init_state_and_position(Moby *moby)
{
    MobyInitVars *pvars = moby->pvars;
    char *spawn_cuboid;
    float radius, angle_a, angle_b;

    moby->state = 1;
    moby->flags = moby->flags | 0x100;
    *(int *)(func_379CA0(moby) + 0x148) = 5;
    func_37AEC0(moby, 1);
    spawn_cuboid = g_feltzin_enemy_table + g_feltzin_challenge_state[0] * 128;
    pvars->unk_180 = 5.0f;
    pvars->unk_2F0 = -1;
    pvars->unk_2F4 = -1;
    pvars->unk_268 = 0;
    moby->scale = 0.04f;
    radius = func_332B50(0.0f, *(float *)spawn_cuboid);
    angle_a = func_332C18();
    angle_b = func_332C18();
    func_33B330(moby->position, radius, angle_a, angle_b);
    func_306630(moby->position, spawn_cuboid + 0x30, moby->position);
    pvars->unk_26C = 0;
}



/* If the moby has motion data with a target and its cooldown in the pvars is zero, fires a space
   projectile, plays a sound one time in three and sets the cooldown to 60. */
void moby_spawn_effect_after_guards(Moby *moby)
{
    MobySpawn2Vars *pvars = moby->pvars;
    char *motion;

    motion = func_379CA0(moby);
    if (motion == 0)
        return;
    if (*(int *)(motion + 0x120) == 0)
        return;
    if (pvars->unk_268 != 0)
        return;
    func_379FA0(moby, 0x60000090, 1, 0, 0.6f, 2.0f, 1.0f, 1.3f, 0, -1, 0);
    if (func_332AB8(3) == 0)
        func_3719A8(0, 0, moby, 0x97C);
    pvars->unk_268 = 0x3C;
}

/* func_L05_003D1AB8 is in L05_003D1AB8-g8.c. */



/* func_L05_003D2048 is in L05_003D2048-g8.c. */

/* func_L05_003D2618 is in L05_003D2618-g8.c. */

