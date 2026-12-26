#include "common.h"
#include "units.h"
#include "pvars/flying_boss.h"
#include "pvars/todano_path_wandering.h"
#include "pvars/zone_event_trigger.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/collision.h"

/* Tells if the given moby has reached its final state. */
s32 linked_moby_is_finished(Moby *self) {
    return self->state == 3;
}
extern int g_current_map_index __attribute__((sda));
extern char g_moby_nibble_table[];
extern void part_spawn_masked_debris(void *, s32, void *, f32, f32, f32, f32, s32);

/* Sets off the moby: spawns a small burst, adds one to the saved progress counter and plays a sound. */
void linked_moby_trigger_burst(u8 *moby) {
    Moby *self = moby;
    f32 vec[4];
    u16 raw_id;

    FastVecSub(vec, self->position, g_hero.motion.pos);
    vec_transform_and_set_height((char *)self, (char *)vec, (char *)vec, 0, 0.0f);
    vec_scale_to_length(vec, vec, PER_SEC(6));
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

extern s32 *g_path_zone_table[];

extern s32 *g_path_zone_table[];

/* Picks the first point of the object's list (g_path_zone_table, chosen by the state's +0x298)
   other than the current one (+0x2B0) that it can see: both ends are raised by 0.5, and a
   zero result from the sight test means clear. Returns that point's index, or the current
   one when none is clear. */
s32 path_find_visible_point(Moby *object)
{
    f32 from[4] __attribute__((aligned(16)));
    f32 to[4] __attribute__((aligned(16)));
    TodanoPathWanderingVars *state = object->pvars;
    s32 *list = g_path_zone_table[state->zone];
    s32 i;

    qcopy(from, object->position);
    from[2] += 0.5f;
    for (i = 0; i < list[0]; i++) {
        if (i == state->number)
            continue;
        qcopy(to, (VecQuad *)list + i + 1);
        to[2] += 0.5f;
        if (CollLine(from, to, 2, object, 0) == 0)
            return i;
    }
    return state->number;
}

extern s32 *g_path_zone_table[];

/* Looks along the path for a point at the hero's height that the hero is close to, and remembers it as the target point. */
void path_find_nearby_point_at_hero_height(Moby *self) {
    TodanoPathWanderingVars *state = self->pvars;
    s32 i = state->target + 1;
    u32 *entry = g_path_zone_table[state->zone];

    while (i < *(s32 *)entry) {
        if (math_fabs(*(f32 *)((u8 *)entry + (i * 16 + 0x18)) - *(f32 *)((u8 *)entry + 0x18)) < 2.0f) {
            if (vec_distance_xy(g_hero.motion.pos, (u8 *)entry + (i * 16 + 0x10)) < 6.0f)
                state->target = i;
        }
        i++;
    }
}

extern s32 g_spark_timer_min __attribute__((sda));

extern u8 g_zone_event_flag;

/* Waits for the hero to enter its zone, then marks the level event and moves on. */
void zone_event_trigger_update(u8 *moby) {
    Moby *self = moby;
    ZoneEventTriggerVars *vars;

    if (self->state == 0) {
        vars = self->pvars;
        if (vars->cuboid_index != -1) {
            if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index) != 0) {
                g_zone_event_flag = 1;
                moby_set_state(self, 1, -1);
            }
        }
    }
}

extern u8 *SpawnSpinningSparkParticle(void *, f32, f32, f32, s32, void *, f32, u32, s32);

/* Retail tests the first allocation again after its second and third calls;
 * preserve that behavior instead of changing the test to the newer pointer. */
/* Sprays three small spark particles upward from the object. */
void part_spawn_three_sparks(Moby *self)
{
    FlyingBossVars *state = self->pvars;
    f32 pos[4];
    f32 velocity[4];
    u8 *spark1;
    u8 *spark2;

    qcopy(pos, self->position);
    pos[2] = state->floor_height;
    math_random_planar_offset(velocity, 0.5f);
    velocity[2] = PER_SEC(5);
    spark1 = SpawnSpinningSparkParticle(pos, 0.1f, 1.0f, 0.9f, math_random_int_below(16), velocity, 420000.0f, 0xDF202020, 0);
    if (spark1) {
        u8 *payload = spark1 + 0x20;
        *(u16 *)(spark1 + 0xA) = 10;
        spark1[9] = FloatToInt(4.0f) + 0x70;
        *(s32 *)(payload + 4) = 2;
        payload[10] = 0xDF;
        payload[11] = spark1[10];
        spark1[3] = 0x44;
    }
    math_random_planar_offset(velocity, 0.5f);
    velocity[2] = PER_SEC(5);
    spark2 = SpawnSpinningSparkParticle(pos, 0.1f, 1.0f, 0.9f, math_random_int_below(16), velocity, 420000.0f, 0xDF208080, 0);
    if (spark1) {
        u8 *payload = spark2 + 0x20;
        *(u16 *)(spark2 + 0xA) = 10;
        spark2[9] = FloatToInt(4.0f) + 0x70;
        *(s32 *)(payload + 4) = 2;
        payload[10] = 0xDF;
        payload[11] = spark2[10];
        spark2[3] = 0x48;
    }
    math_random_planar_offset(velocity, PER_SEC(20));
    velocity[2] = PER_SEC(5);
    spark2 = SpawnSpinningSparkParticle(pos, 0.1f, 1.0f, 0.9f, math_random_int_below(16), velocity, 420000.0f, 0xDF808080, 0);
    if (spark1) {
        u8 *payload = spark2 + 0x20;
        *(u16 *)(spark2 + 0xA) = 10;
        spark2[9] = FloatToInt(4.0f) + 0x70;
        *(s32 *)(payload + 4) = 2;
        payload[10] = 0xDF;
        payload[11] = spark2[10];
        spark2[3] = 0x44;
    }
}
