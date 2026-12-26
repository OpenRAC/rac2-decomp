#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BikeVars {
    /* 0x00 */ u8 pad_00[0x1FC];
    /* 0x1FC */ f32 unk_1FC;
} BikeVars;

/* The private data of the object, as far as this file uses it. */
typedef struct DebrisPiece2Vars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 angles[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ s16 timer;
    /* 0x32 */ u16 unk_32;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ f32 unk_38;
} DebrisPiece2Vars;

/* The private data of the object, as far as this file uses it. */
typedef struct RacerResetVars {
    /* 0x00 */ u8 pad_00[0x1DC];
    /* 0x1DC */ s32 unk_1DC;
    /* 0x1E0 */ u8 pad_1E0[0x94];
    /* 0x274 */ s16 unk_274;
    /* 0x276 */ u8 pad_276[0x2];
    /* 0x278 */ s32 unk_278;
    /* 0x27C */ s32 unk_27C;
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ u8 pad_284[0x4];
    /* 0x288 */ s32 unk_288;
    /* 0x28C */ f32 unk_28C;
    /* 0x290 */ u8 pad_290[0x28];
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ u8 pad_2BC[0x44];
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ s32 unk_304;
    /* 0x308 */ s32 unk_308;
    /* 0x30C */ s32 unk_30C;
    /* 0x310 */ s32 unk_310;
    /* 0x314 */ s32 unk_314;
    /* 0x318 */ s32 unk_318;
    /* 0x31C */ u8 pad_31C[0x8];
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ s32 unk_328;
    /* 0x32C */ s32 unk_32C;
    /* 0x330 */ s32 unk_330;
    /* 0x334 */ s32 unk_334;
    /* 0x338 */ s32 unk_338;
    /* 0x33C */ s32 unk_33C;
    /* 0x340 */ u8 pad_340[0xA];
    /* 0x34A */ s16 unk_34A;
    /* 0x34C */ s32 unk_34C;
    /* 0x350 */ u8 pad_350[0x4];
    /* 0x354 */ s32 unk_354;
    /* 0x358 */ s32 unk_358;
    /* 0x35C */ u8 pad_35C[0x4];
    /* 0x360 */ s32 unk_360;
    /* 0x364 */ s32 unk_364;
    /* 0x368 */ s32 unk_368;
    /* 0x36C */ s32 unk_36C;
    /* 0x370 */ u8 pad_370[0x18];
    /* 0x388 */ s32 unk_388;
    /* 0x38C */ s32 unk_38C;
    /* 0x390 */ s32 unk_390;
    /* 0x394 */ u8 pad_394[0x10];
    /* 0x3A4 */ s32 unk_3A4;
    /* 0x3A8 */ s32 unk_3A8;
    /* 0x3AC */ s32 unk_3AC;
    /* 0x3B0 */ s32 unk_3B0;
    /* 0x3B4 */ s32 unk_3B4;
    /* 0x3B8 */ s32 unk_3B8;
    /* 0x3BC */ s32 unk_3BC;
    /* 0x3C0 */ u8 pad_3C0[0x104];
    /* 0x4C4 */ s32 unk_4C4;
    /* 0x4C8 */ u8 pad_4C8[0x10];
    /* 0x4D8 */ s32 unk_4D8;
    /* 0x4DC */ s32 unk_4DC;
    /* 0x4E0 */ u8 pad_4E0[0x16C];
    /* 0x64C */ s32 unk_64C;
    /* 0x650 */ u8 pad_650[0xBC];
    /* 0x70C */ s32 unk_70C;
    /* 0x710 */ u8 pad_710[0x4];
    /* 0x714 */ s32 unk_714;
    /* 0x718 */ s32 unk_718;
    /* 0x71C */ u8 pad_71C[0x8];
    /* 0x724 */ s32 unk_724;
    /* 0x728 */ u8 pad_728[0x10];
    /* 0x738 */ s32 unk_738;
    /* 0x73C */ u8 pad_73C[0x14];
    /* 0x750 */ s32 unk_750;
    /* 0x754 */ u8 pad_754[0x18];
    /* 0x76C */ s32 unk_76C;
} RacerResetVars;

/* The private data of the object, as far as this file uses it. */
typedef struct RacerDrawVars {
    /* 0x00 */ u8 pad_00[0x4D8];
    /* 0x4D8 */ u32 unk_4D8;
    /* 0x4DC */ u8 pad_4DC[0x288];
    /* 0x764 */ u32 alpha;
    /* 0x768 */ u32 unk_768;
} RacerDrawVars;

/* The private data of the object, as far as this file uses it. */
typedef struct RacerVars {
    /* 0x00 */ u8 pad_00[0x254];
    /* 0x254 */ s32 group_254;
    /* 0x258 */ u8 pad_258[0x4];
    /* 0x25C */ s32 group_25C;
    /* 0x260 */ u8 pad_260[0x18];
    /* 0x278 */ s32 timer_278;
    /* 0x27C */ f32 unk_27C;
    /* 0x280 */ u8 pad_280[0xC];
    /* 0x28C */ f32 view_angle;
    /* 0x290 */ f32 unk_290[4];
    /* 0x2A0 */ u8 pad_2A0[0x98];
    /* 0x338 */ s32 timer_338;
    /* 0x33C */ s32 unk_33C;
    /* 0x340 */ u8 pad_340[0x184];
    /* 0x4C4 */ void *unk_4C4;
    /* 0x4C8 */ u8 pad_4C8[0x178];
    /* 0x640 */ s32 unk_640;
    /* 0x644 */ u8 pad_644[0xC];
    /* 0x650 */ s32 unk_650;
    /* 0x654 */ u8 pad_654[0xC0];
    /* 0x714 */ s32 sound;
} RacerVars;

extern void anim_start_immediate(void *, int, int);
extern unsigned char *g_racer_moby_list __attribute__((sda));

extern signed char *g_moby_l04_pool __attribute__((sda));
extern void racer_release_sound_handles(int, unsigned char *);
extern float func_0033BBE0(void);
extern float func_0033BB78(float, float);
extern void vec_build_spherical_offset(void *, float, float, float);
extern void add_vectors(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
/* Integer and float arguments keep their order within each EE register bank. */
extern void *part_spawn_ground_effect(void *, int, unsigned int, int, int, void *, float, float, float, int);

extern void FastVecSub(void *, void *, void *);
extern float func_L00_002EE290(void *);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern unsigned char *g_route_path_table[];
extern float fast_vec_dist(void *, void *);
extern int g_game_tick_counter[] __attribute__((sda));
extern int g_pad_pressed_flags;
extern float g_projection_scale_float;
extern float FastSin(float);
extern float FastCos(float);
extern float ApproachValue(void *, float, float);
extern int fast_dec_word_timer(void *);
extern int fast_dec_byte_timer(void *);
extern void moby_update_transform_history_followers(void *, int);
extern void level_init_pending_slot(void *, void *);
extern void level_append_record_to_table(void *, float, int, int);
extern void level_release_slot_list(void *);
extern int snd_play_from_class_bank(int, int, void *, int);
extern int snd_is_voice_playing_for_owner(void *, int);
extern int PlayMobySound(int, int, void *);
extern int snd_set_slot_field(int, int);
extern void UpdateViewContext(void);
extern int GetFirstMobyInGroup(void *, int, int, int);
extern int GetNextMobyInGroup(void *, void *, int, int);
extern void set_identity_matrix(void *);
extern void matrix_from_basis_rows(void *, void *);
extern void transform_vector(void *, void *, void *);
typedef struct {
    unsigned char pad[0x1a8];
    int primary;
    int branches[4];
    int links[4];
    int parents[4];
} L04PathState;


/* Frozen Batch A A04-table-select-76; acknowledged claim 8c4d82cfbf43e138ed35e757fdaeee3e7c4651fa684549ba9d5e8ac22c56d111. */
typedef unsigned char BatchA_A04_u8;

typedef unsigned int BatchA_A04_u32;

extern BatchA_A04_u32 g_current_map_index[] __attribute__((sda));

extern BatchA_A04_u8 g_game_flag_table[];

extern void DrawOrientedQuadsAtPoints(void *a0, void *a1, int a2, unsigned int a3,
                              float f12, float f13, float f14, int t0, int t1);

/* Steps the record's phase at +0x1FC down by 0.1 (wrapping up by 8 once it reaches -8) and
   draws the effect with it. */
void bike_animate_boost_flame_streak(Moby *moby) {
    BikeVars *vars = moby->pvars;

    vars->unk_1FC -= 0.1f;
    if (vars->unk_1FC <= -8.0f)
        vars->unk_1FC += 8.0f;
    DrawOrientedQuadsAtPoints(moby, (char *)vars + 0x200, 3, 0x60005AFF, 0.08f, 0.45f, vars->unk_1FC, 0xFF,
                      0x17);
}

typedef unsigned int B781AimQuad __attribute__((mode(TI)));
extern float math_fabs(float);
extern float math_approach_with_velocity(void *, void *, float, float, float, float, int);
extern void anim_start_blended(void *, int, int, int);
extern void func_002A05A8(void *);
extern void func_002A0F48(void *);
extern void *moby_spawn_at_parent_pose(void *, int, float);
extern int vec_apply_scaled_value(void *, float);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);
extern void bike_animate_boost_flame_streak(Moby *);
extern void *part_spawn_object_following_effect(void *, void *, unsigned int, float, int, int, float, int, int, int);
extern void FastVecSub(void *, void *, void *);
extern float func_L00_002EE290(void *);
extern void EmitTrailEffects(void *, void *, void *, float);
/* Animates the racer bike each frame: leans it into turns, keeps its child effect object in place and starts the spark effects when it is close to its target. */
void racer_update_bike_lean(Moby *moby, unsigned char *vars)
{
    float offset[4];
    float position[4];
    float speed = *(float *)(vars + 0x138) + *(float *)(vars + 0x13c);
    float steer_term, speed_factor, steer_blend, target_roll, rate_scale;
    if (speed < 0.083333336f) speed = 0.083333336f;
    steer_term = *(float *)(vars + 0x130) * 13.750985f;
    speed_factor = speed * 2.7088037f;
    steer_blend = *(float *)(vars + 0x130) * 28.647884f;
    steer_term = steer_term * math_fabs(steer_term);
    steer_blend = 1.0f - (1.0f - steer_blend) * (1.0f - steer_blend);
    if (speed_factor > 1.0f) speed_factor = 1.0f;
    if (*(float *)(vars + 0x1f4) != 0.0f) {
        if (math_fabs(moby->rot[0] - *(float *)(vars + 0x1f4)) < 0.003f) *(float *)(vars + 0x1f4) = 0.0f;
        rate_scale = *(float *)(vars + 0x1f8);
        target_roll = *(float *)(vars + 0x1f4);
    } else {
        rate_scale = 1.0f;
        target_roll = (rate_scale - speed_factor) * steer_term + speed_factor * steer_blend;
        if (target_roll > rate_scale) target_roll = rate_scale;
        if (target_roll < -1.0f) target_roll = -1.0f;
        target_roll *= -0.52359885f;
    }
    math_approach_with_velocity(moby->rot, vars + 0x128, target_roll, rate_scale * 0.035f, 0.45f, rate_scale * 0.027634384f, 0);
    if (*(unsigned char **)(vars + 0x8c)) {
        unsigned char *child = *(unsigned char **)(vars + 0x8c);
        if ((child[0x60] & 2) && child[0x42]) anim_start_blended(child, 0, 0, 3);
        *(short *)(*(unsigned char **)(vars + 0x8c) + 0x32) = 30;
        (*(unsigned char **)(vars + 0x8c))[0x31] = 1;
        *(B781AimQuad *)(*(unsigned char **)(vars + 0x8c) + 0x10) = *(B781AimQuad *)moby->position;
        *(B781AimQuad *)(*(unsigned char **)(vars + 0x8c) + 0xf0) = *(B781AimQuad *)moby->rot;
        (*(unsigned char **)(vars + 0x8c))[0x30] = 0;
        func_002A05A8(*(void **)(vars + 0x8c));
        func_002A0F48(*(void **)(vars + 0x8c));
        *(unsigned short *)(*(unsigned char **)(vars + 0x8c) + 0x34) |= 6;
    } else *(void **)(vars + 0x8c) = moby_spawn_at_parent_pose(moby, MOBY_CLASS_ENEMY_HOVERBIKE_RACER, 0.25f);
    if ((*(unsigned char **)(vars + 0x164))[0xbc] == 5) {
        if (vec_apply_scaled_value(moby, 20.0f) != -1) {
            gfx_add_draw_callback_third(bike_animate_boost_flame_streak, moby);
            part_spawn_object_following_effect(vars + 0x200, moby, 0x3096ffff, 94500.0f, -1, 0, 0.01f, 2, 0, -1);
            part_spawn_object_following_effect(vars + 0x210, moby, 0x3096ffff, 94500.0f, -1, 0, 0.01f, 2, 0, -1);
            part_spawn_object_following_effect(vars + 0x220, moby, 0x3096ffff, 94500.0f, -1, 0, 0.01f, 2, 0, -1);
        }
    }
    if (*(int *)(vars + 0x244)) {
        FastVecSub(offset, *(unsigned char **)(vars + 0x164) + 0x10, moby->position);
        if (func_L00_002EE290(offset) < 100.0f) {
            *(B781AimQuad *)(offset) = *(B781AimQuad *)moby->position;
            offset[2] -= 0.25f;
            *(B781AimQuad *)(position) = *(B781AimQuad *)moby->position;
            EmitTrailEffects(moby, position, vars + 0xd0, *(float *)(vars + 0x138) + *(float *)(vars + 0x13c));
        }
    }
}


/* func_L04_004045E0 is in L04_00402D90-follower.c. */

/* func_L04_00407078 is in L04_00402D90-debris.c. */

/* func_L04_004073E8 is in L04_00402D90-trail.c. */

extern int FastDecTimer(void *);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void reflect_vector(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern float FastVecLength(void *);
extern int FloatToInt(float);
extern void euler_rotation_basis(void *, void *);
extern void part_l00_spawn_explosion_burst(void *, void *, float, float, int);
extern char *SpawnExplosion(void *, float, float, int, int, int, int, int, int, int, int, int, int, int);
extern void DeleteMoby(void *);
extern int coll_test_point(void *, int, float, void *);
extern void math_build_axis_angle_quat(void *, void *, float);
extern void quaternion_to_matrix(void *, void *);
extern void mat_get_euler_angles(void *, void *);
extern float g_scratch_direction_quad[];
extern void racer_draw_trail(void *);

/* Moves a flying debris piece, bounces it off the ground and removes it when its timer runs out. */
void debris_l04_piece_update(Moby *moby)
{
    float oldpoint[4];
    float rot[12];
    float point[4];
    float delta[4];
    float probe[4];
    float matrix[16];
    float bounce[4];
    float axis[4];
    DebrisPiece2Vars *vars = moby->pvars;
    float speed, dot;
    float radius;
    vars->unk_32 += 1;
    switch (moby->state) {
    case 1:
        if (FastDecTimer(&vars->timer)) {
            moby->state = (vars->unk_34 & 1) ? 3 : 2;
            vars->timer = FloatToInt(10.0f);
            return;
        }
        if (vars->unk_34 & 4) gfx_add_draw_callback_third(racer_draw_trail, moby);
        break;
    case 2:
        matrix_mul_vec3(oldpoint, vars->unk_20, moby->rot_rows);
        FastVecAdd(oldpoint, oldpoint, moby->position);
        if (vars->unk_34 & 2) part_l00_spawn_explosion_burst(moby, oldpoint, 0.3f, 10.0f, -1);
        else SpawnExplosion(moby->position, 0.5f, 0.0f, 0, 25, 20, 20, 20, 45, 0, 0, 0, 0, 0);
        goto destroy;
    case 3:
        if (FastDecTimer(&vars->timer)) {
        case 0:
        destroy:
            DeleteMoby(moby);
            return;
        }
        moby->alpha = FloatToInt((float)vars->timer * 12.8f);
        break;
    }
    euler_rotation_basis(rot, vars->angles);
    matrix_mul_vec3(oldpoint, vars->unk_20, moby->rot_rows);
    multiply_matrix3x3(moby->rot_rows, rot, moby->rot_rows);
    matrix_mul_vec3(point, vars->unk_20, moby->rot_rows);
    FastVecSub(delta, point, oldpoint);
    FastVecSub(moby->position, moby->position, delta);
    FastVecAdd(moby->position, moby->position, vars);
    vars->unk_08 -= vars->unk_38;
    radius = vars->unk_20[3];
    matrix_mul_vec3(probe, vars->unk_20, moby->rot_rows);
    FastVecAdd(probe, probe, moby->position);
    if (coll_test_point(probe, 0, radius, moby)) {
        vec_scale_to_length(g_scratch_direction_quad, g_scratch_direction_quad, 1.0f);
        speed = FastVecLength(vars);
        dot = FastVecDot(vars, g_scratch_direction_quad);
        if (dot < 0.0f) {
            reflect_vector(vars, vars, g_scratch_direction_quad);
            vec_scale_to_length(bounce, g_scratch_direction_quad, dot * 0.5f);
            FastVecAdd(vars, vars, bounce);
            vec_scale_to_length(vars, vars, speed);
            FastVecCross(axis, g_scratch_direction_quad, vars);
            vec_scale_to_length(axis, axis, 1.0f);
            math_build_axis_angle_quat(axis, axis, FastVecLength(vars->angles));
            quaternion_to_matrix(axis, matrix);
            mat_get_euler_angles(matrix, vars->angles);
            if ((short)vars->unk_32 >= 16) vars->timer = 0;
        }
    }
}




/* A04-table-select-76 freshly exact-verified under family reservation */
/* Gets how many times the player has won the current course (the table depends on the level). */
BatchA_A04_u32 race_get_course_win_count(BatchA_A04_u8 *course_index) {
    BatchA_A04_u32 level = g_current_map_index[0];
    BatchA_A04_u32 count = 0;
    if (level == 4) count = g_game_flag_table[(BatchA_A04_u32)course_index + 0x4D];
    else if (level == 0xB) count = g_game_flag_table[(BatchA_A04_u32)course_index + 0x57];
    return count;
}

/* A04-table-select family, incrementing form: bumps the state-selected byte */
/* Adds one to the number of wins stored for this course. */
void race_increment_course_win_count(BatchA_A04_u8 *course_index)
{
    BatchA_A04_u32 level = g_current_map_index[0];

    if (level == 4) g_game_flag_table[(BatchA_A04_u32)course_index + 0x4D]++;
    else if (level == 0xB) g_game_flag_table[(BatchA_A04_u32)course_index + 0x57]++;
}

/* shared native body of family A04-table-select: reads the state-selected byte */
/* Gets how many times the player finished this course without winning. */
unsigned int race_get_course_finish_count(unsigned char *course_index)
{
    unsigned int level = g_current_map_index[0];
    unsigned int count = 0;

    if (level == 4) count = g_game_flag_table[(unsigned int)course_index + 0x52];
    else if (level == 0xB) count = g_game_flag_table[(unsigned int)course_index + 0x5C];
    return count;
}

/* A04-table-select family, incrementing form (second slot pair) */
/* Adds one to the number of non-winning finishes stored for this course. */
void race_increment_course_finish_count(BatchA_A04_u8 *course_index)
{
    BatchA_A04_u32 level = g_current_map_index[0];

    if (level == 4) g_game_flag_table[(BatchA_A04_u32)course_index + 0x52]++;
    else if (level == 0xB) g_game_flag_table[(BatchA_A04_u32)course_index + 0x5C]++;
}

extern BatchA_A04_u8 *g_particle_record_pool __attribute__((sda));

extern void part_kill(void *);

/* Sweeps the 0x800 packed 64-byte records, redrawing the four live kinds */
/* Goes through all the effect records and refreshes the ones of four active kinds. */
void part_refresh_active_records(void)
{
    int i;

    for (i = 0; i < 0x800; i++) {
        BatchA_A04_u8 kind = *(BatchA_A04_u8 *)((i << 6) + (BatchA_A04_u32)g_particle_record_pool);

        if (kind == 0x4A || kind == 8 || kind == 0xB || kind == 0xF) {
            part_kill(g_particle_record_pool + (i << 6));
        }
    }
}

/* Resets a racer to its starting state and removes leftover effect objects. When keep is set, the race progress is kept. */
void racer_reset_state(Moby *moby, int keep)
{
    RacerResetVars *vars = moby->pvars;
    unsigned char *other_moby;
    unsigned char *linked_racer;
    qzero((unsigned char *)vars + 0x2b0);
    vars->unk_2B8 = 1.0f;
    qzero((unsigned char *)vars + 0x290);
    qzero((unsigned char *)vars + 0x2a0);
    qzero((unsigned char *)vars + 0x2c0);
    qzero((unsigned char *)vars + 0x6c0);
    *(B781AimQuad *)moby->position = *(B781AimQuad *)&g_hero.motion;
    vars->unk_76C = 0;
    vars->unk_718 = 0;
    vars->unk_274 = 0;
    ((unsigned char *)vars)[0x349] = 0;
    vars->unk_34C = 0;
    vars->unk_354 = 0;
    vars->unk_358 = 0;
    vars->unk_278 = 0;
    vars->unk_27C = 0;
    vars->unk_300 = 0;
    vars->unk_304 = 0;
    vars->unk_308 = 0;
    vars->unk_30C = 0;
    vars->unk_280 = 0;
    vars->unk_288 = 0;
    vars->unk_750 = 0;
    vars->unk_738 = 0;
    vars->unk_724 = 0;
    vars->unk_28C = 90.0f;
    racer_release_sound_handles((int)moby, vars);
    linked_racer = (unsigned char *)g_moby_l04_pool + (vars->unk_1DC << 8);
    vars->unk_3A8 = 10;
    vars->unk_328 = -1;
    vars->unk_330 = -1;
    vars->unk_334 = -1;
    vars->unk_3BC = -1;
    vars->unk_714 = -1;
    vars->unk_324 = 0;
    vars->unk_32C = 0;
    vars->unk_33C = 0;
    vars->unk_338 = 0;
    vars->unk_38C = 0;
    vars->unk_390 = 0;
    vars->unk_4C4 = 0;
    vars->unk_3B0 = 0;
    vars->unk_3AC = 0;
    vars->unk_3B4 = 0;
    vars->unk_360 = 0;
    vars->unk_364 = 0;
    vars->unk_368 = 0;
    vars->unk_4D8 = 0;
    vars->unk_4DC = 0;
    if (linked_racer) anim_start_immediate(linked_racer, 0, 0);
    vars->unk_34A = -1;
    vars->unk_36C = 0;
    /* This cleared vector has no scalar consumers in the surrounding resets. */
    qzero_nc((unsigned char *)vars + 0x2f0);
    vars->unk_64C = 0;
    vars->unk_70C = 0;
    if (!keep) {
        vars->unk_3A4 = 0;
        vars->unk_314 = -1;
        vars->unk_3B8 = 0;
        vars->unk_310 = 0;
        vars->unk_318 = 0;
    }
    for (other_moby = g_racer_moby_list; other_moby; other_moby = *(unsigned char **)(other_moby + 0x28)) {
        unsigned short type = *(unsigned short *)(other_moby + 0xaa);
        if ((unsigned int)(type - 0xb3d /* moby classes 2877-2880 */) < 4 || (short)type == 0x27f /* moby class 639 */ ||
            (short)type == 0x70 /* moby class 112 */ || (short)type == 0x7a /* moby class 122 */) {
            DeleteMoby(other_moby);
        }
    }
    vars->unk_388 = 0;
}



/* func_L04_0040A628 is in L04_00402D90-racers-g8.c. */

/* func_L04_0040A958 is in L04_00402D90-reset-g8.c. */

extern signed char *g_moby_l04_pool __attribute__((sda));

extern void func_40E248(char *a0, char *a1);

/* Retail reaches its record base off $gp (a small-data symbol), and the three
   state words at 0x48 of the record and of the indexed record. */
/* Lets go of the racer sound handles and clears a state word on the racer and on the racer it is linked to. */
void racer_release_link_state(char *moby, char *vars)
{
    char *moby_copy = moby;
    char *vars_copy = vars;

    func_40E248(moby_copy, vars_copy);
    *(int *)(moby_copy + 0x48) = 0;
    if (*(int *)(vars_copy + 0x1DC) != -1) {
        *(int *)((*(int *)(vars_copy + 0x1DC) << 8) + (int)g_moby_l04_pool + 0x48) = 0;
    }
}

/* func_L04_0040AC98 reaches its global off $gp, so its body lives in
   L04_00402D90-g8.c. */

/* func_L04_0040ACA8 reaches one of its globals absolutely and another off $gp,
   so its body lives in L04_00402D90-g8.c. */


/* func_L04_0040AD28 is defined in L04_00402D90-results-g8.c. */

/* func_L04_0040BA68 reaches its small globals off $gp, so its body lives in
   L04_00402D90-select-g8.c. */

typedef unsigned int L04Quad __attribute__((mode(TI)));
extern int func_0030FF98(float);
extern int func_0033BA80(int);
extern float func_0033BB18(float, float);
extern void func_L04_003C4AF8(void *, float);
/* The EE assigns the point, parameter and mode to a0-a2, and the two
 * float arguments to f12-f13, independently of their C interleaving. */
extern void func_0035BF30(void *, float, float, void *, int);
/* Spawns a puff of smoke and a few small sparks at a position. Stronger hits make more of them. */
void part_spawn_impact_smoke_and_sparks(L04Quad *position, int count, float value, float intensity)
{
    float origin[4];
    float point[4];
    float parameter;
    float *base = origin;
    *(L04Quad *)origin = *position;
    parameter = value;
    if (intensity >= 0.12f) {
        if (!func_0033BA80(func_0030FF98(1.0f / intensity) + 1))
            func_L04_003C4AF8(origin, func_0033BB18(0.5f, 1.25f) * intensity * 9.0f);
    }
    if (intensity >= 0.1f) {
        if (count > 0) do {
            point[0] = base[0] + func_0033BB18(-0.3f, 0.3f);
            count--;
            point[1] = base[1] + func_0033BB18(-0.3f, 0.3f);
            point[2] = base[2];
            func_0035BF30(point, func_0033BB18(0.3f, 0.6f), 5250.0f, &parameter, -1);
        } while (count != 0);
    }
}




/* Throws a burst of small coloured particles from a point, flying roughly along a direction. */
void part_l04_spawn_burst(L04Quad *position, L04Quad *direction, int count, int mode)
{
    float velocity[4], point[4], scaled[4], result[4];
    float size, angle, pitch;
    int sign, i;
    for (i = 0; i < count; i++) {
        size = func_0033BB18(0.025f, 0.5f);
        sign = func_0033BA80(2);
        if (!sign) sign--;
        angle = func_0033BBE0();
        pitch = func_0033BB18(0.6981318f, 1.5358899f);
        vec_build_spherical_offset(velocity, func_0033BB18(0.012500001f, 0.025000002f), angle, pitch);
        *(L04Quad *)scaled = *direction;
        FastVecScale(scaled, direction, func_0033BB18(0.75f, 0.95f));
        if (mode) {
            velocity[0] *= 5.0f;
            velocity[1] *= 5.0f;
            size *= 3.0f;
        }
        add_vectors(result, velocity, scaled);
        qcopy(point, position);
        point[0] += func_0033BB78(0.0f, 0.0375f);
        point[1] += func_0033BB78(0.0f, 0.0375f);
        point[2] += func_0033BB78(0.0f, 0.0375f);
        part_spawn_ground_effect(point, 30, 0x7f207f7f, 0, sign, velocity, size * 0.1f, size, 0.003f, 0);
        part_spawn_ground_effect(point, 30, 0x7f7f7f7f, 1, -sign, velocity, size * 0.07f, size * 0.7f, 0.003f, 0);
    }
}

extern void DrawPulsingGlowSphere();

extern void racer_emit_exhaust_particles();

/* Draws the glow around a racer: the pulsing sphere when it has a shield, otherwise the normal flame effect. */
void racer_draw_glow_effects(Moby *moby)
{
    RacerDrawVars *vars = moby->pvars;

    if (vars->unk_4D8 != 0) {
        DrawPulsingGlowSphere(moby, -1);
    } else if (vars->unk_768 != 0) {
        DrawPulsingGlowSphere(moby, vars->alpha);
    } else if (moby->unk_BC != 6) {
        racer_emit_exhaust_particles(moby);
    }
}


extern void FastVecScale(void *, void *, float);

extern void FastVecAdd(void *, void *, void *);

extern float IntToFloat(int);

/* The five floats come first and the two ints last: the floats then go to
   f12-f16 and the ints to a1 and a2, and the int argument is set up after
   the float ones, as the retail code has it. */
extern void gfx_draw_flash_quad(void *, float, float, float, float, float, int, int);

/* The emitter table the object points at: the slot id at 0x644, then the
   four rows of four heights from 0x660 on. */
typedef struct {
    char pad_000[0x644];
    int slot;
    char pad_648[0x18];
    float row660[4];
    float row670[4];
    float row680[4];
    float row690[4];
} ObjectView;

/* Walks the four rows of the emitter table: every row's height is lowered by
   the shared floor, the three threshold vectors are nudged by the row's share
   and handed to the particle scheduler, and a row that sinks too far is lifted
   back to the floor. */
void racer_emit_exhaust_particles(Moby *moby)
{
    ObjectView *emitters = moby->pvars;
    float vec3[4];
    float vec4[4];
    float vec2[4];
    float tmp[4];
    char *dir = moby->rot_rows;
    int i;

    for (i = 0; i < 4; i++) {
        float row_fraction;
        float rise;
        float size;

        moby_transform_joint_to_world(moby, 2, vec2);
        moby_transform_joint_to_world(moby, 3, vec3);
        moby_transform_joint_to_world(moby, 4, vec4);

        emitters->row670[i] = emitters->row670[i] - emitters->row660[i];
        FastVecScale(tmp, dir, emitters->row670[i]);
        FastVecAdd(vec3, vec3, tmp);

        row_fraction = IntToFloat(i) * 0.25f;
        rise = row_fraction * 0.1f;
        vec3[2] = vec3[2] + rise;
        size = row_fraction * -0.025f + 0.05f;
        gfx_draw_flash_quad(vec3, size, 0.0f, 0.0f, 0.0f, 0.0025f, emitters->slot, 1);
        if (emitters->row670[i] < -0.2f) {
            emitters->row670[i] = -0.05f;
        }

        emitters->row680[i] = emitters->row680[i] - emitters->row660[i];
        FastVecScale(tmp, dir, emitters->row680[i]);
        FastVecAdd(vec2, vec2, tmp);
        vec2[2] = vec2[2] + rise;
        gfx_draw_flash_quad(vec2, size, 0.0f, 0.0f, 0.0f, 0.0025f, emitters->slot, 1);
        if (emitters->row680[i] < -0.2f) {
            emitters->row680[i] = -0.05f;
        }

        emitters->row690[i] = emitters->row690[i] - emitters->row660[i];
        FastVecScale(tmp, dir, emitters->row690[i]);
        FastVecAdd(vec4, vec4, tmp);
        vec4[2] = vec4[2] + rise;
        gfx_draw_flash_quad(vec4, row_fraction * -0.050000004f + 0.075f, 0.0f, 0.0f, 0.0f, 0.0025f, emitters->slot, 1);
        if (emitters->row690[i] < -0.19f) {
            emitters->row690[i] = -0.05f;
        }
    }
}

/* func_L04_0040DCA8 is defined in L04_0040DCA8-quad.c. */


extern BatchA_A04_u8 g_sound_state[];

extern void snd_stop_voice(int handle);

/* Releases the callback records this moby still holds: every handle slot that is set
   names a record of the callback table, and the one that belongs to this moby is
   handed to the release helper. Each slot is cleared afterwards. */
/* Stops the sounds this racer has started and clears the handles it kept for them. */
void racer_release_sound_handles(int moby_address, BatchA_A04_u8 *vars_arg)
{
    int id = moby_address;
    BatchA_A04_u8 *vars = vars_arg;
    int handle_index;
    BatchA_A04_u8 *record;

    handle_index = *(int *)(vars + 0x748);
    if (handle_index != -1) {
        record = g_sound_state + handle_index * 0x70;
        if (*(int *)(record + 0x88) == id && record[0x74] != 0) {
            snd_stop_voice(handle_index);
        }
    }
    *(int *)(vars + 0x748) = -1;

    handle_index = *(int *)(vars + 0x74C);
    if (handle_index != -1) {
        record = g_sound_state + handle_index * 0x70;
        if (*(int *)(record + 0x88) == id && record[0x74] != 0) {
            snd_stop_voice(handle_index);
        }
    }
    *(int *)(vars + 0x74C) = -1;

    handle_index = *(int *)(vars + 0x714);
    if (handle_index != -1) {
        record = g_sound_state + handle_index * 0x70;
        if (*(int *)(record + 0x88) == id && record[0x74] != 0) {
            snd_stop_voice(handle_index);
        }
    }
    *(int *)(vars + 0x714) = -1;

    handle_index = *(int *)(vars + 0x3BC);
    if (handle_index != -1) {
        record = g_sound_state + handle_index * 0x70;
        if (*(int *)(record + 0x88) == id && record[0x74] != 0) {
            snd_stop_voice(handle_index);
        }
    }
    *(int *)(vars + 0x3BC) = -1;

    handle_index = *(int *)(vars + 0x328);
    if (handle_index != -1) {
        record = g_sound_state + handle_index * 0x70;
        if (*(int *)(record + 0x88) == id && record[0x74] != 0) {
            snd_stop_voice(handle_index);
        }
    }
    *(int *)(vars + 0x328) = -1;

    handle_index = *(int *)(vars + 0x330);
    if (handle_index != -1) {
        record = g_sound_state + handle_index * 0x70;
        if (*(int *)(record + 0x88) == id && record[0x74] != 0) {
            snd_stop_voice(handle_index);
        }
    }
    *(int *)(vars + 0x330) = -1;

    handle_index = *(int *)(vars + 0x334);
    if (handle_index != -1) {
        record = g_sound_state + handle_index * 0x70;
        if (*(int *)(record + 0x88) == id && record[0x74] != 0) {
            snd_stop_voice(handle_index);
        }
    }
    *(int *)(vars + 0x32C) = 0;
    *(int *)(vars + 0x334) = -1;
    *(int *)(vars + 0x324) = 0;
}

/* Inlining puts the literal rate straight into $f12, so each call loads it again. */
static inline void CallL00_00322AC0(void *state, float rate, int level, int slot)
{
    level_append_record_to_table(state, rate, level, slot);
}

/* Updates the racer boost each frame: collects nearby boost pickups, charges the boost, and keeps the boost flame, sound and camera zoom going. */
void racer_update_boost(Moby *moby)
{
    float delta[4], rotation[16];
    Moby *pickup_moby;
    Moby *boost_moby;
    int red, green, blue;
    int period = 50;
    int alpha = 128;
    RacerVars *vars = moby->pvars;
    unsigned char *state;
    int *data;
    float wave, active, angle, sine, radius;
    unsigned int color;
    angle = IntToFloat(period);
    red = g_game_tick_counter[0] % period;
    {
        float phase = (float)red;
        wave = FastSin(((phase / angle) * 2.0f) * 3.1415927f + -3.1415927f);
    }
    red = FloatToInt(wave * 48.0f) + 104;
    green = FloatToInt(wave * 64.0f) + 208;
    blue = FloatToInt(wave * 24.0f) + 60;
    if (green > 255) green = 255;
    if (vars->timer_278) {
        ApproachValue(&vars->unk_27C, 0.16666669f, 0.00555555569008f);
        ApproachValue(&vars->view_angle, 97.0f, 0.5666667f);
        if (vars->timer_278) fast_dec_word_timer(&vars->timer_278);
        moby_update_transform_history_followers((unsigned char *)vars + 0x4e0, 1);
        state = (unsigned char *)vars + 0x4e0;
    } else {
        if ((moby->state == 3 || (g_pad_pressed_flags & 10)) && vars->timer_338 < 30 && vars->unk_33C > 0) {
            vars->timer_338 = 240;
            --vars->unk_33C;
            if (moby->state != 3) snd_play_from_class_bank(0, 0, moby, 0x474);
            if (!snd_is_voice_playing_for_owner(moby, vars->sound)) {
                if (moby->state != 3) vars->sound = PlayMobySound(15, 4, moby);
                else {
                    vars->sound = PlayMobySound(24, 5, moby);
                    snd_set_slot_field(vars->sound, 0x400);
                }
            }
            if (vars->unk_4C4) {
                Moby *child = vars->unk_4C4;
                unsigned char *childState = child->pvars;
                if (vars->unk_27C <= 0.016666668f) *(int *)(childState + 0x1c0) = 0;
            }
            if (!vars->unk_640) {
                level_init_pending_slot(moby, (unsigned char *)vars + 0x4e0);
                CallL00_00322AC0((unsigned char *)vars + 0x4e0, -0.7f, 64, 1);
                CallL00_00322AC0((unsigned char *)vars + 0x4e0, -0.7f, 48, 2);
                CallL00_00322AC0((unsigned char *)vars + 0x4e0, -0.7f, 32, 3);
                CallL00_00322AC0((unsigned char *)vars + 0x4e0, -0.7f, 16, 4);
                vars->unk_640 = 1;
            }
        }
        state = (unsigned char *)vars + 0x4e0;
        if (fast_dec_word_timer(&vars->timer_338)) {
            active = 0.0f;
            level_release_slot_list(state);
            vars->unk_640 = 0;
        } else {
            active = 1.0f;
            moby_update_transform_history_followers(state, 1);
        }
        ApproachValue(&vars->unk_27C, active * 0.10000001f, 0.00138888892252f);
        if (vars->unk_27C < 0.0f) vars->unk_27C = 0.0f;
        if (active > 0.5f) ApproachValue(&vars->view_angle, 97.0f, 0.5666667f);
        else ApproachValue(&vars->view_angle, 80.0f, 0.14166668f);
    }
    if (moby->state != 3) {
        float viewAngle = vars->view_angle;
        viewAngle *= 0.008726647f;
        sine = FastSin(viewAngle);
        sine /= FastCos(viewAngle);
        g_projection_scale_float = sine;
        UpdateViewContext();
    }
    if (vars->group_25C != -1) {
        GetFirstMobyInGroup(&pickup_moby, vars->group_25C, 0, 0);
        if (pickup_moby) do {
            if (pickup_moby->oclass == 0xa99 /* moby class 2713 */) {
                data = pickup_moby->pvars;
                FastVecSub(delta, pickup_moby->position, moby->position);
                if (*data == 0 && vars->unk_33C < 3 && func_L00_002EE290(delta) < 1.0f) {
                    ++vars->unk_33C;
                    if (moby->state != 3) snd_play_from_class_bank(0, 0, moby, 0xa99);
                    part_l04_spawn_burst((L04Quad *)pickup_moby->position, (L04Quad *)vars->unk_290, 8, 0);
                    *data = 300;
                }
            }
            GetNextMobyInGroup(&pickup_moby, pickup_moby, 0, 0);
        } while (pickup_moby);
    }
    if (vars->group_254 != -1) {
        GetFirstMobyInGroup(&boost_moby, vars->group_254, 0, 0);
        if (boost_moby) {
            /* One four-term OR would be rebalanced by fold, so the terms join in steps. */
            unsigned int high = (alpha << 24) | (blue << 16);
            high |= green << 8;
            color = high | red;
            do {
                if (boost_moby->oclass == 0x474 /* moby class 1140 */) radius = 1.25f;
                else if (boost_moby->oclass == 0xcef /* moby class 3311 */) radius = 3.75f;
                else goto next;
                boost_moby->flags |= MOBY_GLOWS;
                boost_moby->glow_color = color;
                if (!fast_dec_byte_timer(&boost_moby->unk_BC)) goto next;
                FastVecSub(delta, boost_moby->position, g_hero.motion.pos);
                if (FastVecDot(delta, delta) > 20.0f) goto next;
                set_identity_matrix(rotation);
                matrix_from_basis_rows(rotation, boost_moby->rot_rows);
                transform_vector(delta, delta, rotation);
                if (!(math_fabs(delta[0]) < 2.8f) || !(math_fabs(delta[1]) < radius) || !(math_fabs(delta[2]) < 1.5f)) goto next;
                data = boost_moby->pvars;
                vars->timer_278 += *data;
                if (!snd_is_voice_playing_for_owner(moby, vars->sound)) {
                    if (moby->state != 3) vars->sound = PlayMobySound(15, 4, moby);
                    else {
                        vars->sound = PlayMobySound(24, 5, moby);
                        snd_set_slot_field(vars->sound, 0x400);
                    }
                }
                if (moby->state != 3) PlayMobySound(12, 0, moby);
                vars->unk_650 = *data;
                boost_moby->unk_BC = 60;
                if (vars->unk_4C4) {
                    Moby *child = vars->unk_4C4;
                    unsigned char *childState = child->pvars;
                    if (vars->unk_27C <= 0.016666668f) *(int *)(childState + 0x1c0) = 0;
                }
                if (!vars->unk_640) {
                    level_init_pending_slot(moby, (unsigned char *)vars + 0x4e0);
                    CallL00_00322AC0((unsigned char *)vars + 0x4e0, -0.7f, 64, 1);
                    CallL00_00322AC0((unsigned char *)vars + 0x4e0, -0.7f, 48, 2);
                    CallL00_00322AC0((unsigned char *)vars + 0x4e0, -0.7f, 32, 3);
                    CallL00_00322AC0((unsigned char *)vars + 0x4e0, -0.7f, 16, 4);
                    vars->unk_640 = 1;
                }
next:
                GetNextMobyInGroup(&boost_moby, boost_moby, 0, 0);
            } while (boost_moby);
        }
    }
}

/* func_L04_0040EC80 is in L04_00402D90-aim.c. */

/* func_L04_0040EF50 is in L04_00402D90-g8.c. */

/* Measures the main route and its branch routes and works out where each branch joins and leaves the others. */
void race_recompute_branch_route_links(Moby *moby)
{
    float delta[4];
    L04PathState *vars = moby->pvars;
    unsigned char *base, *path, *other;
    int i, j;
    float closest, index, distance;
    if (vars->primary == -1) return;
    base = g_route_path_table[vars->primary];
    if (*(int *)base < 3) {
        vars->primary = -1;
        return;
    }
    *(float *)(base + 0x1c) = fast_vec_dist(base + 0x10, base + 0x20);
    for (i = 0; i < 4; i++) {
        if (vars->branches[i] == -1) continue;
        path = g_route_path_table[vars->branches[i]];
        if (*(int *)path >= 4) {
            *(float *)(path + 0x1c) = fast_vec_dist(path + 0x10, path + 0x20);
            index = 0.0f;
            closest = 999999.0f;
            if (vars->parents[i] != -1) other = g_route_path_table[vars->branches[vars->parents[i]]];
            else other = base;
            for (j = 0; j < *(int *)other - 1; j++) {
                FastVecSub(delta, other + 0x10 + j * 16, path + 0x10);
                distance = func_L00_002EE290(delta);
                if (distance < closest) {
                    index = IntToFloat(j);
                    closest = distance;
                }
            }
            *(float *)(path + 0x2c) = index;
            *(float *)(path + 0x4c) = fast_vec_dist(other + 0x10 + FloatToInt(index) * 16, path + 0x10) + *(float *)(path + 0x2c) * *(float *)(other + 0x1c);
            index = 0.0f;
            closest = 999999.0f;
            if (vars->links[i] != -1) other = g_route_path_table[vars->branches[vars->links[i]]];
            else other = base;
            for (j = 0; j < *(int *)other - 1; j++) {
                FastVecSub(delta, other + 0x10 + j * 16, path + *(int *)path * 16);
                distance = func_L00_002EE290(delta);
                if (distance < closest) {
                    index = IntToFloat(j);
                    closest = distance;
                }
            }
            *(float *)(path + 0x3c) = index;
            *(float *)(path + 0x5c) = fast_vec_dist(other + 0x10 + FloatToInt(index) * 16, path + *(int *)path * 16) + *(float *)(path + 0x3c) * *(float *)(other + 0x1c);
        } else vars->branches[i] = -1;
    }
}
