#include "common.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SnivelakPathFollowVars {
    /* 0x00 */ u8 pad_00[0x294];
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ u8 pad_298[0xC];
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ u8 pad_2A8[0x4];
    /* 0x2AC */ s32 unk_2AC;
} SnivelakPathFollowVars;

/* The private data of the object, as far as this file uses it. */
typedef struct SmallEnemyVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x2A];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 pad_64[0x18];
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ u8 pad_84[0x4];
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u8 pad_8C[0xE4];
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 pad_178[0x4];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ u8 pad_180[0x8];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 pad_18C[0xA4];
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ f32 unk_234;
    /* 0x238 */ u8 pad_238[0x8];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ u8 pad_244[0x10C];
    /* 0x350 */ s32 unk_350;
    /* 0x354 */ s32 unk_354;
    /* 0x358 */ f32 unk_358;
} SmallEnemyVars;

/* The private data of the object, as far as this file uses it. */
typedef struct PositionPairVars {
    /* 0x00 */ u8 pad_00[0x1F4];
    /* 0x1F4 */ s32 unk_1F4;
    /* 0x1F8 */ s32 unk_1F8;
    /* 0x1FC */ u8 pad_1FC[0x24];
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ s32 unk_224;
} PositionPairVars;

/* The private data of the object, as far as this file uses it. */
typedef struct SnivelakPathPickVars {
    /* 0x00 */ u8 pad_00[0x170];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 pad_174[0x8C];
    /* 0x200 */ f32 point[4];
    /* 0x210 */ u8 pad_210[0x3C];
    /* 0x24C */ void *unk_24C;
} SnivelakPathPickVars;

/* The private data of the object, as far as this file uses it. */
typedef struct SnivelakMobyBobVars {
    /* 0x00 */ u8 pad_00[0x264];
    /* 0x264 */ f32 unk_264;
} SnivelakMobyBobVars;

/* The private data of the object, as far as this file uses it. */
typedef struct SnivelakAnimPlayVars {
    /* 0x00 */ u8 pad_00[0x1F0];
    /* 0x1F0 */ void *unk_1F0;
    /* 0x1F4 */ u8 pad_1F4[0x78];
    /* 0x26C */ s32 unk_26C;
} SnivelakAnimPlayVars;

/* The private data of the object, as far as this file uses it. */
typedef struct SnivelakBossIntroVars {
    /* 0x00 */ u8 pad_00[0x190];
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ u8 pad_194[0x4];
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ u8 pad_19C[0x8];
    /* 0x1A4 */ s32 request_key;
    /* 0x1A8 */ u8 pad_1A8[0x4];
    /* 0x1AC */ s32 request;
    /* 0x1B0 */ s32 unk_1B0;
    /* 0x1B4 */ s32 unk_1B4;
    /* 0x1B8 */ s32 slot;
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ u8 pad_1C0[0x190];
    /* 0x350 */ s32 unk_350;
    /* 0x354 */ s32 unk_354;
} SnivelakBossIntroVars;

/* The private data of the object, as far as this file uses it. */
typedef struct CleanUpVars {
    /* 0x00 */ u8 pad_00[0x188];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ s32 unk_18C;
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ u8 pad_194[0xC];
    /* 0x1A0 */ s32 request_key;
    /* 0x1A4 */ u8 pad_1A4[0x4C];
    /* 0x1F0 */ s32 unk_1F0;
    /* 0x1F4 */ u8 pad_1F4[0x44];
    /* 0x238 */ s32 unk_238;
    /* 0x23C */ s32 unk_23C;
} CleanUpVars;

/* The private data of the object, as far as this file uses it. */
typedef struct SnivelakDebrisPieceVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x28];
    /* 0x34 */ f32 unk_34;
} SnivelakDebrisPieceVars;


extern void snivelak_find_closest_path_point(u8 *, u8 *);

extern void func_2E74B8(void *, void *, void *);

extern float func_2E7590(void *, void *);

extern s32 func_313EA0(s32);

extern void func_30AD48(void *, s32, void *);

extern float func_313F38(float, float);

extern void func_41F1F0(void *, void *, void *, s32, float, float);

extern void FastVecCross(void *, void *, void *);

extern void vec_set_direction_with_complement(void *, void *, float);

extern void moby_set_state(void *, s32, s32);


extern void moby_transform_joint_point(void *, s32, void *);

extern void func_002A0F48(void *);

extern void copy_matrix3x4(void *, void *);

extern void anim_start_blended(void *, s32, s32, s32);

extern void FastVecSub(void *, void *, void *);

extern void vec_scale_to_length(void *, void *, float);

extern float fast_vec_dist(void *, void *);

extern float vec_distance_xy(void *, void *);

extern int hero_set_control_motion_and_step(void *, void *);

extern void part_start_record_effect_by_index(s32, s32);

extern void script_queue_keyed_request(s32, s32);
extern u8 *g_beam_definition_table[] __attribute__((sda));
extern u8 g_snivelak_boss_state;

extern void moby_set_flag_bit(void *, s32);

extern void level_capture_checkpoint_state(void *, void *);

extern void DeleteMoby(void *);

extern int MemcardSave(s32, s32);

extern void snd_play_unplayed_voice_line(Moby *, s32, s32);
extern void RequestVoiceLine(Moby *, s32);

extern void snivelak_clean_up_arena_mobys(u8 *);

extern void SetMobyAndGroupsEnabled(u8 *, s32);

extern void moby_spin_group_entities(void *, float);

extern void moby_mark_flag_and_append_to_list(s32);

extern s32 fast_dec_word_timer(void *);

extern void snivelak_sync_child(u8 *);

extern void AttachManipulator(u8 *, s32, void *);

extern void build_axis_rotation_quaternion(void *, s32, float);

extern float fast_subtract_rotations(float, float);

extern void make_hit_descriptor(void *, u8 *, s32, void *, float);

extern void FastVecAdd(void *, void *, void *);

extern float math_fabs(float);

extern void QueueMobyImpact(s32, void *);

/* func_L16_00403900 is in L16_00403900-update-g8.c. */

/* func_L16_00404A60 is in the sibling file L16_00403900-g8.c: its body
   reaches the level's small-data floats through $gp. */

extern u8 *g_path_l16_table[];

/* Steers the object toward the next point of its path (the state's table and cursor at
   0x294/0x2A4); advances the cursor once within half a unit, and returns 1 when the path is done. */
/* Steers the object towards the next point of its path and returns 1 when the path is finished. */
s32 path_follow_points(Moby *moby)
{
    float point[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    SnivelakPathFollowVars *state = moby->pvars;
    u8 *path = g_path_l16_table[state->unk_294];

    if (state->unk_2A4 >= *(s32 *)path)
        return 1;
    qcopy(point, path + 16 + state->unk_2A4 * 16);
    FastVecSub(step, point, moby->position);
    vec_scale_to_length(step, step, 0.20000002f);
    hero_set_control_motion_and_step(moby, step);
    if (state->unk_2AC != 0) {
        if (fast_vec_dist(moby->position, point) < 0.5f)
            (state->unk_2A4)++;
    } else {
        if (vec_distance_xy(moby->position, point) < 0.5f)
            (state->unk_2A4)++;
    }
    return 0;
}

/* func_L16_00404F50 is defined in L16_00404F50.c. */

/* func_L16_004050D8 is defined in L16_004050D8-helpers.c. */

/* func_L16_00405488 is in L16_00405488-g8.c. */


/* func_L16_0040C840 is in L16_0040C840-g8.c. */

extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern s32 FloatToInt(float);
extern s32 g_frame_l16_counter MACRO_ADDR;
extern float FastSin(float);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void snivelak_emit_fire_burst(u8 *);
extern void moby_update_ground_check(void *);
extern s32 moby_apply_damage_to_object(void *, void *, s32);
extern void group_wake_members(Moby *);
extern s32 weapon_select_aim_target(void *, s32, float, float, s32, s32);
extern float g_camera_l16_position[];

/* Object update: on the first frame (+0x20 still zero) sets the state's defaults and
   rates; then, with +0x31 set and the object within 32 units of D_L16_001B9B00, runs
   func_002A93B0 and sets +0x6F to 30; marks the group when func_002B0ED8 reports, and
   runs func_002B3BA8 on the state's two slots, keeping the object's +0x18 across them. */
/* Updates a small enemy part each frame: sets it up on the first frame and wakes the group when hurt. */
void small_enemy_part_update(Moby *moby)
{
    SmallEnemyVars *state;

    state = moby->pvars;
    if (moby->state == 0) {
        state->unk_54 = 0;
        state->unk_7C = 0;
        ((u8 *)state)[0x150] = 5;
        state->unk_188 = 3;
        state->unk_17C = 0.15f;
        state->unk_50 = 1.868f;
        state->unk_170 = 0.5f;
        state->unk_174 = 0.5f;
        state->unk_58 = 0.5f;
        state->unk_5C = 0.5f;
        state->unk_60 = 3.141593f;
        state->unk_80 = 0.52359885f;
        moby_set_controller_speed_limits(moby, 0.0022222223f, 0.06666667f, 0.00043633237f, 0.034906592f);
        state->unk_88 |= 2;
        if (state->unk_24 == 0) {
            state->unk_24 = 1;
            state->unk_20 = 1.0f;
        }
        moby_set_state(moby, 1, 0);
        if (moby->next_seq)
            anim_start_blended(moby, 0, 0, 0);
        ((u8 *)state)[0x48] = FloatToInt(18.0f);
        ((u8 *)state)[0x4A] = FloatToInt(16.0f);
        state->unk_358 = moby->position[2];
    }
    if (moby->in_view && fast_vec_dist(moby->position, g_camera_l16_position) < 32.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 30;
    }
    if (moby_apply_damage_to_object(moby, (u8 *)state + 0x140, 0))
        group_wake_members(moby);
    state->unk_240 = weapon_select_aim_target(moby, state->unk_230, state->unk_234, 0.0f, 0, 0);
    state->unk_354 = weapon_select_aim_target(moby, state->unk_350, 0.0f, 0.0f, 0, 0);
    moby->position[2] = state->unk_358;
}

/* func_L16_0040CF98 is defined in L16_00403900-g8.c. */

extern u16 *g_group_l16_id_lists[];

/* `sda` on an array of unknown size: cc1 emits the one-instruction load, which the assembler
   expands absolute (`lui $r` / `lw $r,%lo($r)`), as retail has it in this -G0 unit. */
extern u8 *g_moby_instance_table[] __attribute__((sda));
extern s32 g_group_id_limit[] __attribute__((sda));

/* Sets a flag word in the state record (+0x68) of every entity of the object's group, stopping
   at the first id with no entity: +0x244 for class 0xF35, +0x24C for class 0xEA3. */
/* Tells the other objects in the same group that one of them has been woken. */
void group_wake_members(Moby *moby)
{
    u16 *group_ids;
    Moby *other;

    if (moby->group == MOBY_NO_GROUP)
        return;
    group_ids = g_group_l16_id_lists[moby->group];
    while (moby->group != MOBY_NO_GROUP && moby->group <= g_group_id_limit[0] && group_ids != 0 &&
           ((group_ids != 0 && (s16)group_ids[-1] >= 0) || group_ids == g_group_l16_id_lists[moby->group])) {
        other = g_moby_instance_table[0] + ((*group_ids & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (other->oclass == 0xF35)
            *(s32 *)(other->pvars + 0x244) = 1;
        else if (other->oclass == 0xEA3)
            *(s32 *)(other->pvars + 0x24C) = 1;
        group_ids++;
    }
}


/* func_L16_0040D4E8 is compiled from L16_0040D4E8-g16.c. */



/* func_L16_00410618 is in L16_00410618-g8.c. */

/* func_L16_00410B88 is defined in L16_00403900-g8.c (this unit has no $gp access for it). */

/* Copies the measured 32-bit field pair of the handle reached at 0x68 onto the second
   pair after the helper has prepared the object's second half. */
/* Copies the position pair of the object once its second half is ready. */
void snivelak_copy_position_pair_after_setup(Moby *moby)
{
    PositionPairVars *vars;

    vars = moby->pvars;
    snivelak_find_closest_path_point(moby, moby->position);
    vars->unk_220 = vars->unk_1F4;
    vars->unk_224 = vars->unk_1F8;
}

/* func_L16_00410CC0 is defined in L16_00410CC0.c. */

extern s32 turret_get_model_index(void *);
extern s32 IsPointInCuboid(void *, s32);
extern s32 math_random_int_below(s32);

/* Picks the row of the level's table that is closest to the handle, then, from a random
   start, the first other usable row, and copies it into the state's slot at 0x200. */
/* Picks a new place on the path near the object, different from the closest one, and moves its marker there. */
void path_pick_new_slot(Moby *moby)
{
    u8 **base;
    SnivelakPathPickVars *state;
    u8 *table;
    u8 *slot;
    s32 target;
    u8 *p;
    s32 i;
    s32 best;
    s32 found;
    s32 start;
    s32 rem;
    s32 result;
    f32 bestf;
    f32 f;

    base = g_path_l16_table;
    i = 0;
    best = -1;
    state = moby->pvars;
    bestf = 1024.0f;
    table = base[state->unk_170];
    target = turret_get_model_index(state->unk_24C);
    p = table + 0x10;
    do {
        f = vec_distance_xy(moby->position, p);
        if (f < bestf) {
            bestf = f;
            best = i;
        }
        i++;
        p += 0x10;
    } while (i < 8);
    found = -1;
    start = math_random_int_below(8);
    i = 0;
    while (i < 8) {
        /* Never read: the invariant also computed after the loop is what makes gcse insert
           it on the loop's entry path, which keeps loop.c off this loop (phony). */
        slot = state->point;
        rem = (i + start) % 8;
        result = IsPointInCuboid(table + (rem * 16 + 0x10), target);
        if (result == 0) {
            i++;
            continue;
        }
        if (rem != best) {
            found = rem;
            break;
        }
        i++;
    }
    qcopy(state->point, table + (found * 16 + 0x10));
    snivelak_find_closest_path_point(moby, state->point);
}

/* func_L16_00410FA8 is in L16_00410CC0.c. */

/* func_L16_004110D0 is compiled from L16_004110D0-g8.c. */

/* Moves the object up and down along a sine wave around its target height. */
void moby_bob_along_sine_wave(Moby *moby)
{
    u8 *moby2;
    SnivelakMobyBobVars *vars;
    float wave;
    float period = 120.0f;

    moby2 = moby;
    vars = moby->pvars;
    wave = 10.0f;
    if (moby2[0x20] == 0xD || moby2[0x20] == 0xF || moby2[0x20] == 0xE || moby2[0x20] == 0x11)
        wave = 25.0f;
    wave = wave + FastSin((float)(g_frame_l16_counter % FloatToInt(120.0f)) / period * 6.2831855f - 3.1415927f);
    math_step_value_toward_target(moby2 + 0x18, (u8 *)vars + 0x268, vars->unk_264 + wave,
                  0.0083333338f, 0.0027777778f, 0.16666667f);
    snivelak_emit_fire_burst(moby2);
}

/* func_L16_00411480 is defined in L16_00403900-g8.c. */

/* func_L16_00411600 is in L16_00411600-qcopy.c. */

/* Routes one transition request to the handle itself or to its first child, depending on
   the state word and on which of the two animation slots is current. */
/* Plays an animation on the object, or on its child when the object is in the other mode. */
void anim_play_on_self_or_child(Moby *moby, s32 animation, s32 duration, float frame)
{
    SnivelakAnimPlayVars *vars;

    vars = moby->pvars;
    if (vars->unk_26C == 0) {
        if (moby->next_seq != animation)
            anim_start_blended(moby, animation, (s32)frame, duration);
    } else {
        if (moby->next_seq != 0x16)
            anim_start_blended(moby, 0x16, (s32)frame, duration);
        if (animation == 0xA)
            animation = 0x16;
    }
    if (animation < 0x11)
        anim_start_blended(vars->unk_1F0, animation, (s32)frame, duration);
    else
        anim_start_blended(vars->unk_1F0, 0, (s32)frame, duration);
}

/* func_L16_004117A8 is defined in L16_004117A8.c. */

/* func_L16_00411900 is defined in L16_00411900-g8.c. */

/* func_L16_00411B40 is defined in L16_00411B40-g16.c. */

/* func_L16_00411D00 is defined in L16_00411D00-g8.c. */

/* func_L16_00411F80 is defined in L16_00411F80.c. */

/* func_L16_00412560 is defined in L16_00412560-g32.c. */

/* func_L16_00412AF0 is defined in L16_00403900-g8.c (this unit has no $gp access for it). */

/* The voice-load state the level shares with the engine (see L03VoiceState in L03_003F09C0.c). */
typedef struct {
    u8 pad[0x24];
    s32 key;
    s32 selection;
    u8 pad2[0x3C];
    s32 active;
} L16VoiceState;

extern MusicStreamState g_music_state;
extern int g_snivelak_anim_params[];
extern void func_002A6170(void *);

/* Asks the engine to load voice line idx, from the first table below 20 and the second from 20 up,
   unless a load is active or pending or that line is already the current one. The arms are written
   out: cross-jump merges their stores after allocation, which leaves them before the shared tail. */
/* Asks to play voice line number idx unless one is already playing or loading. */
void RequestVoiceLine(Moby *moby, s32 idx)
{
    MusicStreamState *voice = &g_music_state;
    SnivelakBossIntroVars *vars;

    vars = moby->pvars;
    if (voice->secondary.handle == 0) {
        if (voice->queued_secondary_track == -1 && idx != vars->unk_354) {
            if (idx < 20) {
                s32 line_key = *(s32 *)((u8 *)vars + (idx << 2) + 0x280);
                voice->queued_volume = 0;
                voice->queued_secondary_track = (line_key & 0x3FFF) + 0x7D0;
            } else {
                s32 line_key = *(s32 *)((u8 *)vars + ((idx - 20) << 2) + 0x2D0);
                voice->queued_volume = 0;
                voice->queued_secondary_track = (line_key & 0x3FFF) + 0x7D0;
            }
            func_002A6170(g_snivelak_anim_params);
            *(u8 *)((u8 *)vars + idx + 0x310) = 1;
            vars->unk_350 = 0x384;
            vars->unk_354 = idx;
        }
    }
}

/* Walks a rotating candidate index over the measured byte table until a free slot
   is found, arms it, and clears the whole window when none is. */
/* Picks a voice line in a range that was not played yet, and resets the range when all were played. */
void snd_play_unplayed_voice_line(Moby *moby, s32 start, s32 end)
{
    SnivelakBossIntroVars *vars;
    s32 span;
    s32 i;
    s32 pick;

    vars = moby->pvars;
    if (end < start)
        return;
    span = end - start + 1;
    pick = func_313EA0(span);
    for (i = 0; i < span; i++) {
        u8 *played = (u8 *)vars + 0x310;

        if (played[start + pick] == 0) {
            RequestVoiceLine(moby, start + pick);
            return;
        }
        pick = (pick + 1) % span;
    }
    for (i = 0; i < span; i++)
        ((u8 *)vars)[0x310 + start + i] = 0;
    RequestVoiceLine(moby, start + pick);
}

/* Finishes the pending entry (its two saved vectors are copied back), then resets the
   level's handles. */
/* Finishes the cutscene state of the boss, restores positions and goes to state 2. */
void snivelak_finish_boss_intro_state(Moby *moby)
{
    SnivelakBossIntroVars *vars;
    s32 slot;
    u8 *table;

    vars = moby->pvars;
    if (vars->unk_1BC != 0) {
        s32 h = vars->unk_1B0;
        s32 m = vars->unk_1B4;

        vars->unk_1BC = 0;
        part_start_record_effect_by_index(h, m);
        slot = vars->slot << 7;
        table = g_beam_definition_table[0];
        qcopy(moby->position, table + 0x30 + slot);
        qcopy(moby->rot, table + 0x70 + slot);
        script_queue_keyed_request(vars->request_key, -1);
    } else {
        script_queue_keyed_request(vars->request_key, vars->request);
    }
    g_snivelak_boss_state = 1;
    snivelak_clean_up_arena_mobys(moby);
    SetMobyAndGroupsEnabled(moby, 1);
    moby_set_flag_bit(g_moby_instance_table[0] + (vars->unk_190 << 8), 1);
    level_capture_checkpoint_state(g_beam_definition_table[0] + (vars->unk_198 << 7) + 0x30,
                  g_beam_definition_table[0] + (vars->unk_198 << 7) + 0x70);
    snd_play_unplayed_voice_line(moby, 0, 2);
    MemcardSave(0, -1);
    moby_set_state(moby, 2, 1);
}

/* Level teardown: releases the handles the level state holds. */

/* Cleans up the boss and its parts when the fight ends, then frees the object. */
void snivelak_clean_up_boss_and_free(Moby *moby) {
    CleanUpVars *vars = moby->pvars;

    g_snivelak_boss_state = 2;
    moby_spin_group_entities(g_moby_instance_table[0] + (vars->unk_190 << 8), 0.0f);
    part_start_record_effect_by_index(vars->unk_188, vars->unk_18C);
    level_capture_checkpoint_state(&g_hero.motion, ((char *)&g_hero + 0x80) + 0x10);
    moby_mark_flag_and_append_to_list(0x11);
    if (vars->unk_1F0 != 0)
        DeleteMoby((void *)vars->unk_1F0);
    if (vars->unk_238 != 0)
        DeleteMoby((void *)vars->unk_238);
    if (vars->unk_23C != 0)
        DeleteMoby((void *)vars->unk_23C);
    script_queue_keyed_request(vars->request_key, -1);
    MemcardSave(0, -1);
    DeleteMoby(moby);
}


/* func_L16_00412F48 is in L16_00412F48-g8.c. */

/* func_L16_004130B0 is in L16_004130B0-qcopy.c. */

extern void quaternion_to_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void *moby_get_hit(void *, s32, s32);
extern s32 coll_test_point(void *, s32, void *, float);
extern char *part_spawn_blast_effect_moby(void *, void *, void *, float);
extern int coll_sweep_from_object(void *, void *, s32, s32, s32, s32, float, float, float);
extern void mat_get_euler_angles(void *, void *);
extern void vec_random_direction(void *, float, float);
extern float math_random_float_range(float, float);
extern char *cam_moby_create(void *, s32, s32, s32, void *, void *, void *, s32, float, float);

/* State 0: moves by the state's velocity and frees itself when the state's timer (+0x30)
   runs out, unless +0x31 is set. State 2: moves, lowers the velocity's third component by
   +0x34, turns its basis by the state's rotation and ages; on a collision record, or past
   90 frames when func_00277258 reports, it runs its impact effects toward D_L16_001B9B00,
   spawns six particles and frees itself. */
/* Moves a flying debris piece and makes it explode with particles when it hits something. */
void debris_l16_piece_update(Moby *moby)
{
    float spin[12];
    float toward[4];
    float velocity[4];
    SnivelakDebrisPieceVars *state;
    u8 *basis;
    u8 *angles;
    s32 hit;
    u32 old;
    u32 age;
    s32 i;
    s32 kind;
    float speed;
    float life;

    state = moby->pvars;
    switch (moby->state) {
    case 0:
        FastVecAdd(moby->position, moby->position, state);
        if (fast_dec_word_timer((u8 *)state + 0x30) && !moby->in_view)
            DeleteMoby(moby);
        break;
    case 2:
        FastVecAdd(moby->position, moby->position, state);
        basis = moby->rot_rows;
        state->unk_08 -= state->unk_34;
        quaternion_to_rotation_basis((u8 *)state + 0x20, spin);
        multiply_matrix3x3(basis, spin, basis);
        hit = 0;
        if (moby_get_hit(moby, 0x10000, 0))
            hit = 1;
        age = moby->state_time;
        old = age++;
        moby->state_time = age;
        if (old > 90 && coll_test_point(moby->position, 0, moby, 1.0f))
            hit = 1;
        if (hit) {
            FastVecSub(toward, g_camera_l16_position, moby->position);
            angles = moby->rot;
            vec_scale_to_length(toward, toward, 1.0f);
            part_spawn_blast_effect_moby(moby, moby->position, toward, 0.0f);
            coll_sweep_from_object(moby, moby->position, 0x10001, 0, 1, 0, 4.0f, 20.0f, 2.0f);
            mat_get_euler_angles(basis, angles);
            for (i = 0; i < 6; i++) {
                vec_random_direction(velocity, 0.0f, 0.33333334f);
                FastVecAdd(velocity, velocity, state);
                kind = moby->oclass;
                speed = math_random_float_range(180.0f, 720.0f);
                life = math_random_float_range(5.0f, 15.0f);
                cam_moby_create(moby, 2, kind, i, moby->position, moby->rot, velocity, 255, speed, life);
            }
            DeleteMoby(moby);
        }
        break;
    }
}

/* Prepares a 16-byte record from the handle and reports one when the queried value
   does not exceed zero. */
/* Returns 1 when the object is behind the surface in front of it. */
s32 coll_is_behind_surface(Moby *moby)
{
    s32 buf[4];
    u8 *vars;

    vars = moby->pvars;
    func_2E74B8(buf, vars + 0x10, moby->position);
    if (func_2E7590(vars, buf) <= 0.0f)
        return 1;
    return 0;
}

/* func_L16_00413700 is in L16_00413700-qcopy.c. */

/* func_L16_00413D10 is in L16_00413D10-g8.c. */
