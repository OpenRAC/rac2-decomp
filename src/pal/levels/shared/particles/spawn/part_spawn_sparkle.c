#include "common.h"
#include "pal_frames.h"
#include "structs/mob_list.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/particles.h"
#include "globals/water_splash_table.h"
/* part_spawn_sparkle_pal, the PAL copy of part_spawn_sparkle: the same C, where scale a2. */
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "structs/camera.h"

extern float g_water_tile_half_x MACRO_ADDR, g_water_tile_half_y MACRO_ADDR;
extern unsigned char g_contact_hit_flag MACRO_ADDR;
extern unsigned char g_bolt_multiplier MACRO_ADDR;

extern int g_hero_height_zone_active MACRO_ADDR;
extern float g_hero_airborne_speed_limit MACRO_ADDR;
extern CameraSystem g_camera_l04_state;
typedef struct {
    unsigned char pad0[0x158];
    float yaw;
    unsigned char pad15C[0x370 - 0x15C];
    Vec4 direction;
} HopSavedState;
#define HOP_SAVED (*(HopSavedState *)&g_camera_l04_state)

/* Check the hero's surface contact and optionally apply its movement impulse. */
/* Per-state airborne steering; shares the hop-velocity state cases with
   rac1-decomp's hero_update_hop_velocity. */
#undef HOP_SAVED

#define NOT_SDA __attribute__((section(".data")))

extern int r1_D_0012FCF0 NOT_SDA;

/* rac1-decomp src/core/00118A40.c: func_00118EC0 */

/* the record the level's spawner builds: flag bytes, a halfword, a float,
   two sixteen-byte blocks and the fields that follow them */
typedef struct {
    u8  unk_00;
    u8  unk_01;
    u8  unk_02;
    u8  unk_03;
    u8  pad04[4];
    u8  unk_08;
    u8  unk_09;
    u16 unk_0A;
    f32 unk_0C;
    VecQuad unk_10;
    VecQuad unk_20;
    f32 unk_30;
    f32 unk_34;
    u16 unk_38;
} L04Record;

/* the second half of the record, at +0x20 */
typedef struct {
    u8  pad00[0xC];
    u32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    u16 unk_18;
} L04RecordTail;

/* the record the level's other spawner builds: the same flag bytes, a word
   and a colour, then a sixteen-byte block and the fields that follow it */
/* the block at +0x30: a sixteen-byte vector and the float inside its last word */

/* the level's pointer to the byte the record carries in its second flag byte */
extern u32 g_part_tex_sparkle;

/* the list of mobs: level 04 has it at 0x001BD380, every level at its own address */
extern MobList g_level_update_mob_list;

/* shared callee, named by its catalogue row (04:0031D3C8) */
/* Walks the list of mobs: the ones of type 0xE29 get the 0x800 flag, the ones of type
   0xD54 are handed to UpdateEquipmentPieces, and the ones of type 0xFA0 with a 0x68 pointer
   get that pointer's block (from +0xC) to math_store_angle_update_result. */
/* sched1 hoists the last statement of */

/* Returns the float steps entries back from the head of a 30-entry history ring (steps capped
   at the ring's count); RAC1's read_pad_float_history. */
/* the level's pointer to the byte the record carries in its second flag byte */
/* the block at +0x20 of the record of kind 0x1A: what part_update_target_following reads to keep
   the effect on its target or on one of the target's joints */
typedef struct {
    void *target;
    u16 timer;
    s16 joint;
    u32 duration;
    s32 alpha;
} L04Follow;

typedef struct {
    u8  unk_00;
    u8  unk_01;
    u8  unk_02;
    u8  unk_03;
    s32 color;
    u8  seed;
    u8  unk_09;
    u16 unk_0A;
    f32 unk_0C;
    s32 position[4];
    L04Follow follow;
} L04Effect1A;

/* Builds the record of kind 0x1A that follows TARGET for DURATION frames, with COLOR
   and its alpha byte: it starts at the target, or at its joint JOINT moved 0.4 toward
   g_camera_l04_position when JOINT is not -1. */
L04Effect1A *SpawnJointFollowParticle(void *target, s32 color, u32 duration, u32 joint, f32 value);

/* Spawns a sparkle particle (record kind 0x5E) with a random start phase (PAL: frame count scaled to 50 Hz). */
void *part_spawn_sparkle_pal(void *position, void *target, u32 duration, f32 size) {
    L04Record *particle = (L04Record *)(u32)part_alloc(0x5E);
    L04RecordTail *tail;
    VecQuad quad;

    if ((u32)particle != 0) {
        particle->unk_10 = *(VecQuad *)position;
        tail = (L04RecordTail *)((u8 *)particle + 0x20);
        particle->unk_09 = (u8)(FloatToInt(2.0f) + 0x40);
        particle->unk_03 = 0x48;
        particle->unk_01 = 0;
        particle->unk_02 = *(u8 *)g_part_tex_sparkle;
        particle->unk_0C = size * 105000.0f;
        particle->unk_08 = (u8)math_random_int_below(0xFF);
        particle->unk_0A = (u16)(PAL_FRAMES(duration));
        quad = *(VecQuad *)target;
        particle->unk_20 = quad;
        tail->unk_0C = 0;
        tail->unk_10 = 0.5f;
        tail->unk_14 = size;
        tail->unk_18 = (u16)(math_random_int_below(2) - 1);
    }
    return (u32)particle;
}

/* Same body as part_update_stretched_streak, with this function's own callees. */
/* the header of one 0x1190-byte ripple patch */
/* clears the three grids of every ripple patch and sets the patch's header fields */
/* Cull a water grid tile against the near and far clip volumes, then submit it.
 * Adapted from RAC1 cull_and_submit_water_grid_tile (GPL-3.0), itself adapted
 * from Lombyte src/overlays/shared/gameplay/entities/002b8c08.c. */
/* Build the eight cardinal and diagonal neighbor indices for each water tile. */
/* Record the neighboring cells of the 16-unit grid. */
/* Sets the 6-bit tag (bits 24-29) of every word in the state block's sub-array. */
/* returns the packed header's signed rounded sixteen-byte block count in word units */
/* Toggle the water controller, animate its height, and disturb its ripple tiles. */
typedef struct {
    u32 value;
    float factor;
    u32 pad[2];
} TblEntry;
extern WaterSplashTable g_water_splash_table;
extern CollisionHit g_probe_hit;
extern WeaponRow g_weapon_l04_table[];
/* Initialises particle i of this emitter: a random unit-cube direction, a random
   speed, size and lifetime from the emitter's three ranges, a zero age, the current
   colour, cleared flags and a start delay staggered by the particle's index. */
/* A sixteen-byte record per spawn slot: three floats the level fills in. */

extern Vec4f g_particle_positions[];
extern f32 g_particle_speeds[];
extern f32 g_particle_sizes[];
extern f32 g_particle_uv_offsets[];
extern f32 g_particle_life_rates[];
extern u8 g_particle_sprite_flags[];
extern u16 g_particle_fade_in_timers[];
extern u16 g_particle_fade_out_timers[];
extern u16 g_particle_delay_timers[];
#ifndef MACRO_ADDR
#define MACRO_ADDR __attribute__((section(".sdata")))
#endif
extern s32 g_particle_life_step MACRO_ADDR;
extern u16 g_particle_life_reload MACRO_ADDR;

/* A sixteen-byte record per spawn slot (L04SpawnRecord, above). */

extern Vec4f g_particle_positions[];
extern f32 g_particle_speeds[];
extern f32 g_particle_sizes[];
extern f32 g_particle_uv_offsets[];
extern f32 g_particle_life_rates[];
extern u8 g_particle_sprite_flags[];
extern u16 g_particle_fade_in_timers[];
extern u16 g_particle_fade_out_timers[];
extern u16 g_particle_delay_timers[];
extern s32 g_particle_life_step;
extern u16 g_particle_life_reload;

/* adds VALUE to the running total and returns the total as it was before */
