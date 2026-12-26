#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TodanoPathFindVars {
    /* 0x00 */ u8 pad_00[0x298];
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ u8 pad_29C[0x14];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ s32 unk_2B4;
} TodanoPathFindVars;

/* The private data of the object, as far as this file uses it. */
typedef struct TodanoPartSpawnVars {
    /* 0x00 */ u8 pad_00[0x7C];
    /* 0x7C */ f32 unk_7C;
} TodanoPartSpawnVars;

/* func_L12_0041E3E8 is defined in L12_0041E3E8-update-g8.c. */

/* Tells if the given moby has reached its final state. */
s32 linked_moby_is_finished(Moby *self) {
    return self->state == 3;
}
extern int g_current_map_index __attribute__((sda));
extern char g_moby_nibble_table[];
extern void FastVecSub(f32 *, const f32 *, const f32 *);
extern void vec_transform_and_set_height(char *, char *, char *, char *, f32);
extern void vec_scale_to_length(f32 *, f32 *, f32);
extern void part_spawn_masked_debris(void *, s32, void *, f32, f32, f32, f32, s32);

/* Sets off the moby: spawns a small burst, adds one to the saved progress counter and plays a sound. */
void linked_moby_trigger_burst(u8 *moby) {
    Moby *self = moby;
    f32 vec[4];
    u16 raw_id;

    FastVecSub(vec, self->position, g_hero.motion.pos);
    vec_transform_and_set_height((char *)self, (char *)vec, (char *)vec, 0, 0.0f);
    vec_scale_to_length(vec, vec, 0.10000000894069672f);
    part_spawn_masked_debris(self, 31, vec, 6.0f, 12.0f, 6.0f, 12.0f, 255);

    raw_id = (u16)self->uid;
    if (raw_id & 1) {
        u8 *counter = (u8 *)(((s16)raw_id >> 1) + (g_current_map_index << 10)) + (int)g_moby_nibble_table;
        u8 packed = *counter;

        if (((packed >> 4) & 7) != 7)
            *counter = packed + 0x10;
    } else {
        u8 *counter = (u8 *)(((s16)raw_id >> 1) + (g_current_map_index << 10)) + (int)g_moby_nibble_table;
        u8 packed = *counter;

        if ((packed & 7) != 7)
            *counter = packed + 1;
    }
    PlayMobySound(1, 0, self);
}

/* func_L12_0041EA18 is defined in L12_0041EA18-g8.c. */

/* func_L12_0041EDB8 is defined in L12_0041E3E8-split-g8.c (this unit keeps split addresses). */

/* func_L12_00420660 is defined in L12_0041E3E8-g8.c. */

/* func_L12_00420838 is defined in L12_00420838-flags-g8.c. */

/* func_L12_00420950 is defined in L12_00420950-g8.c. */

/* func_L12_00420B78 is defined in L12_00420950-g8.c. */

/* func_L12_00421110 is defined in L12_0041E3E8-g8.c. */

/* func_L12_004212C0 is defined in L12_004212C0-g8.c. */

/* func_L12_00424370 is defined in L12_00424370-g8.c. */

extern s32 *g_path_zone_table[];
typedef int L12_25070Quad __attribute__((mode(TI)));

extern s32 *g_path_zone_table[];
extern s32 CollLine(void *from, void *to, s32 mode, void *self, s32 flags);

/* Picks the first point of the object's list (D_L12_001FEAC0, chosen by the state's +0x298)
   other than the current one (+0x2B0) that it can see: both ends are raised by 0.5, and a
   zero result from the sight test means clear. Returns that point's index, or the current
   one when none is clear. */
s32 path_find_visible_point(Moby *object)
{
    f32 from[4] __attribute__((aligned(16)));
    f32 to[4] __attribute__((aligned(16)));
    TodanoPathFindVars *state = object->pvars;
    s32 *list = g_path_zone_table[state->unk_298];
    s32 i;

    qcopy(from, object->position);
    from[2] += 0.5f;
    for (i = 0; i < list[0]; i++) {
        if (i == state->unk_2B0)
            continue;
        qcopy(to, (L12_25070Quad *)list + i + 1);
        to[2] += 0.5f;
        if (CollLine(from, to, 2, object, 0) == 0)
            return i;
    }
    return state->unk_2B0;
}

/* func_L12_00425178 is defined in L12_00425178-g8.c. */

extern s32 *g_path_zone_table[];
extern f32 math_fabs(f32);
extern f32 vec_distance_xy(void *, void *);

/* Looks along the path for a point at the hero's height that the hero is close to, and remembers it as the target point. */
void path_find_nearby_point_at_hero_height(Moby *self) {
    TodanoPathFindVars *state = self->pvars;
    s32 i = state->unk_2B4 + 1;
    u32 *entry = g_path_zone_table[state->unk_298];

    while (i < *(s32 *)entry) {
        if (math_fabs(*(f32 *)((u8 *)entry + (i * 16 + 0x18)) - *(f32 *)((u8 *)entry + 0x18)) < 2.0f) {
            if (vec_distance_xy(g_hero.motion.pos, (u8 *)entry + (i * 16 + 0x10)) < 6.0f)
                state->unk_2B4 = i;
        }
        i++;
    }
}

extern int fast_dec_word_timer(void *);
extern s32 math_random_int_range(s32, s32);
extern s32 PlayMobySound(s32, s32, void *);
extern s32 g_spark_timer_min __attribute__((sda));

extern u8 g_zone_event_flag;
extern int IsPointInCuboid(void *, int);
extern void func_L12_0031E1D0(u8 *, s32, s32);

/* Waits for the hero to enter its zone, then marks the level event and moves on. */
void zone_event_trigger_update(u8 *moby) {
    Moby *self = moby;
    s32 *vars;

    if (self->state == 0) {
        vars = self->pvars;
        if (*vars != -1) {
            if (IsPointInCuboid(&g_hero.motion, *vars) != 0) {
                g_zone_event_flag = 1;
                func_L12_0031E1D0(self, 1, -1);
            }
        }
    }
}

/* func_L12_004285A8 is defined in L12_004285A8-g32.c. */

extern s32 math_random_int_below(s32);
extern s32 FloatToInt(f32);
extern void math_random_planar_offset(f32 *, f32);
extern u8 *SpawnSpinningSparkParticle(void *, f32, f32, f32, s32, void *, f32, u32, s32);

/* Retail tests the first allocation again after its second and third calls;
 * preserve that behavior instead of changing the test to the newer pointer. */
/* Sprays three small spark particles upward from the object. */
void part_spawn_three_sparks(Moby *self)
{
    TodanoPartSpawnVars *state = self->pvars;
    f32 pos[4];
    f32 velocity[4];
    u8 *spark1;
    u8 *spark2;

    qcopy(pos, self->position);
    pos[2] = state->unk_7C;
    math_random_planar_offset(velocity, 0.5f);
    velocity[2] = 0.083333336f;
    spark1 = SpawnSpinningSparkParticle(pos, 0.1f, 1.0f, 0.9f, math_random_int_below(16), velocity, 420000.0f, 0xDF202020, 0);
    if (spark1) {
        u8 *payload = spark1 + 0x20;
        *(u16 *)(spark1 + 10) = 10;
        spark1[9] = FloatToInt(4.0f) + 0x70;
        *(s32 *)(payload + 4) = 2;
        payload[10] = 0xDF;
        payload[11] = spark1[10];
        spark1[3] = 0x44;
    }
    math_random_planar_offset(velocity, 0.5f);
    velocity[2] = 0.083333336f;
    spark2 = SpawnSpinningSparkParticle(pos, 0.1f, 1.0f, 0.9f, math_random_int_below(16), velocity, 420000.0f, 0xDF208080, 0);
    if (spark1) {
        u8 *payload = spark2 + 0x20;
        *(u16 *)(spark2 + 10) = 10;
        spark2[9] = FloatToInt(4.0f) + 0x70;
        *(s32 *)(payload + 4) = 2;
        payload[10] = 0xDF;
        payload[11] = spark2[10];
        spark2[3] = 0x48;
    }
    math_random_planar_offset(velocity, 0.33333334f);
    velocity[2] = 0.083333336f;
    spark2 = SpawnSpinningSparkParticle(pos, 0.1f, 1.0f, 0.9f, math_random_int_below(16), velocity, 420000.0f, 0xDF808080, 0);
    if (spark1) {
        u8 *payload = spark2 + 0x20;
        *(u16 *)(spark2 + 10) = 10;
        spark2[9] = FloatToInt(4.0f) + 0x70;
        *(s32 *)(payload + 4) = 2;
        payload[10] = 0xDF;
        payload[11] = spark2[10];
        spark2[3] = 0x44;
    }
}

/* func_L12_00429610 is in L12_00429610.c. */

/* func_L12_00429868 is defined in L12_0041E3E8-g8.c. */
