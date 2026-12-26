#include "names.h"
/* func_PAL_L04_00364B90, the PAL copy of func_L04_00362768: the same C, where scale a2. */
#include "common.h"
extern void FastVecCross(void *, void *, void *);

extern void FastVecScale(void *, void *, float);
extern float g_water_tile_half_x MACRO_ADDR, g_water_tile_half_y MACRO_ADDR;
extern void transform_vector(void *, void *, void *);
extern unsigned char g_contact_hit_flag MACRO_ADDR;
extern unsigned char g_bolt_multiplier MACRO_ADDR;
extern void FastVecSub(f32 *,f32 *,f32 *);
extern float math_random_float_range(float, float);
extern int math_random_int_below(int);
extern u32 FastDecTimer(u8 *);
extern void part_kill(void *);
extern void FastVecAdd(void *, void *, void *);
extern float FastVecLength(void *);
extern float IntToFloat(int);
extern int FloatToInt(float);

extern void vec_scale_to_length(float *, float *, float);
extern float FastVecDot(void *, void *);
extern int CollLine(void *, void *, int, void *, void *);
extern int g_hero_height_zone_active MACRO_ADDR;
extern float g_hero_airborne_speed_limit MACRO_ADDR;
extern unsigned char g_camera_l04_state[];
typedef union {
    int q __attribute__((mode(TI)));
    float f[4];
} HopVector;
typedef struct {
    unsigned char pad0[0x20];
    HopVector unk_20;
    unsigned char pad30[0x68];
    float yaw;
    unsigned char pad9C[0x54];
    HopVector velocity;
    unsigned char pad100[0x60];
    HopVector momentum;
    unsigned char pad170[0x4];
    float flat_speed;
    unsigned char pad178[0x18];
    HopVector move_dir;
    float move_yaw;
    float yaw_rate;
    float yaw_error;
    unsigned char pad1AC[0x4];
    float target_speed;
    float ground_speed;
    int state_timer;
    unsigned char pad1BC[0x164];
    float unk_320;
    unsigned char pad324[0x24];
    short unk_348;
    short unk_34A;
    unsigned char pad34C[0x108];
    float unk_454;
    unsigned char pad458[0x18];
    HopVector unk_470;
    HopVector unk_480;
    unsigned char pad490[0x4];
    float unk_494;
    unsigned char pad498[0x6];
    unsigned char unk_49E;
    unsigned char pad49F[0xF];
    short unk_4AE;
    unsigned char pad4B0[0xC];
    float ledge_jump_speed;
    float high_jump_drift_yaw;
    float takeoff_yaw;
    unsigned char pad4C8[0xC];
    int unk_4D4;
    float air_target_speed;
    float high_jump_drift_speed;
    unsigned char pad4E0[0x10];
    HopVector unk_4F0;
    unsigned char pad500[0x20];
    float jump_gravity;
    short unk_524;
    unsigned char pad526[0x2];
    short unk_528;
    unsigned char pad52A[0x3];
    unsigned char unk_52D;
    unsigned char pad52E[0x532];
    HopVector move_impulse;
    unsigned char padA70[0x14];
    float unk_A84;
    unsigned char padA88[0x1B0];
    float anim_frame;
    unsigned char padC3C[0x804];
    HopVector unk_1440;
    unsigned char pad1450[0x4];
    short unk_1454;
    unsigned char pad1456[0x2];
    float unk_1458;
    unsigned char pad145C[0x36];
    unsigned char unk_1492;
    unsigned char pad1493[0xE01];
    int state;
    unsigned char pad2298[0x4];
    int control_mode;
    unsigned char pad22A0[0x23];
    unsigned char unk_22C3;
    unsigned char pad22C4[0x1F4];
    float stick_magnitude;
} HopPlayer;
typedef struct {
    unsigned char pad0[0x158];
    float yaw;
    unsigned char pad15C[0x370 - 0x15C];
    HopVector direction;
} HopSavedState;
#define HOP_SAVED (*(HopSavedState *)D_L04_001B9540)
#define HOP_PLAYER (*(HopPlayer *)&D_00189E20)

typedef struct {
    u8 pad00[0x7A8];
    f32 unk_7A8;
    f32 unk_7AC;
    f32 unk_7B0;
    f32 unk_7B4;
    u8 pad7B8[0x2290 - 0x7B8];
    u32 unk_2290;
    u32 unk_2294;
} D00189E20;
extern D00189E20 g_hero_state;
/* Check the hero's surface contact and optionally apply its movement impulse. */
/* func_L04_002DB970 is defined in L04_002CC748-collision-g8.c. */

/* func_L04_002DBE70 is defined in L04_002CC748-movement.c. */

/* Per-state airborne steering; shares the hop-velocity state cases with
   rac1-decomp's hero_update_hop_velocity. */
#undef HOP_PLAYER
#undef HOP_SAVED

#define NOT_SDA __attribute__((section(".data")))

extern int r1_D_0012FCF0 NOT_SDA;

/* rac1-decomp src/core/00118A40.c: func_00118EC0 */
typedef int L04Quad __attribute__((mode(TI)));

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
    L04Quad unk_10;
    L04Quad unk_20;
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
extern void *part_alloc(s32 kind);
extern s32 FloatToInt(f32 value);
extern s32 math_random_int_below(s32 limit);
extern void vec_scale_to_length(f32 *dst, f32 *a, f32 len);
extern void FastVecSub(f32 *dst, f32 *a, f32 *b);

/* the level's pointer to the byte the record carries in its second flag byte */
extern u32 g_part_tex_sparkle;
/* func_L04_0030C4C0 is matched in L04_0030C4C0.c (built with -frac2-qcopy and -g). */

/* Draws a camera-facing ribbon along a polyline, one quad per segment; each point's fourth
   float is its half width.  The first segment uses first_texture, the last one last_texture
   and the others middle_texture. */
typedef struct {
    u8 pad00[0x44];
    s16 count;
    u8 pad46[0x18C - 0x46];
    u32 mobs[1];          /* the array the count field bounds */
} MobListStruct;

/* the list of mobs: level 04 has it at 0x001BD380, every level at its own address */
extern MobListStruct g_level_update_mob_list;

/* shared callee, named by its catalogue row (04:0031D3C8) */
/* Walks the list of mobs: the ones of type 0xE29 get the 0x800 flag, the ones of type
   0xD54 are handed to func_002E64A0, and the ones of type 0xFA0 with a 0x68 pointer
   get that pointer's block (from +0xC) to func_L00_00326048. */
/* sched1 hoists the last statement of */
/* func_L04_0033CC00 is defined in L04_002CC748-movement.c. */

/* func_L04_0033D0C0 is defined in L04_0033D0C0.c. */

/* func_L04_00344568 is in L04_002CC748-axis.c. */

extern f32 FastVecDot(void *a, void *b);
extern void FastVecCross(void *dst, void *a, void *b);
extern void transform_vector(void *a, void *b, void *c);
/* Copies the caller's matrix into a local one, takes the two aim angles off
   the target vector, springs one of them, and turns the copy by the three
   angles before handing its axes to the caller. */
typedef struct {
    u8 pad00[0x18E];
    s16 head;
    s32 count;
    u8 pad194[0x13C];
    f32 history[30];
} PadHistory;

extern PadHistory g_pad_state;

/* Returns the float steps entries back from the head of a 30-entry history ring (steps capped
   at the ring's count); RAC1's read_pad_float_history. */
/* the level's pointer to the byte the record carries in its second flag byte */
/* the block at +0x20 of the record of kind 0x1A: what func_002BE7E8 reads to keep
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
   D_L04_001B9680 when JOINT is not -1. */
L04Effect1A *SpawnJointFollowParticle(void *target, s32 color, u32 duration, u32 joint, f32 value);

extern s32 FloatToInt(f32);
extern f32 math_random_float_range(f32, f32);
extern s32 math_random_int_below(s32);
/* func_L04_0035F3E0 is defined in L04_0035F3E0-qcopy.c. */

/* Spawns a sparkle particle (record kind 0x5E) with a random start phase (PAL: frame count scaled to 50 Hz). */
void *part_spawn_sparkle_pal(void *position, void *target, u32 duration, f32 size) {
    L04Record *particle = (L04Record *)(u32)part_alloc(0x5E);
    L04RecordTail *tail;
    L04Quad quad;

    if ((u32)particle != 0) {
        particle->unk_10 = *(L04Quad *)position;
        tail = (L04RecordTail *)((u8 *)particle + 0x20);
        particle->unk_09 = (u8)(FloatToInt(2.0f) + 0x40);
        particle->unk_03 = 0x48;
        particle->unk_01 = 0;
        particle->unk_02 = *(u8 *)g_part_tex_sparkle;
        particle->unk_0C = size * 105000.0f;
        particle->unk_08 = (u8)math_random_int_below(0xFF);
        particle->unk_0A = (u16)(((int)(duration) * 5 + 2) / 6);
        quad = *(L04Quad *)target;
        particle->unk_20 = quad;
        tail->unk_0C = 0;
        tail->unk_10 = 0.5f;
        tail->unk_14 = size;
        tail->unk_18 = (u16)(math_random_int_below(2) - 1);
    }
    return (u32)particle;
}

extern void part_kill(void *);
extern void FastVecAdd(void *, void *, void *);
extern float FastVecLength(void *);
extern float IntToFloat(int);
/* Same body as func_002C7620, with this function's own callees. */
/* func_L04_00363690 is defined in L04_00363690-qcopy.c. */

/* func_L04_00363CA0 is matched in L04_00363CA0.c (built with -frac2-qcopy). */

/* func_L04_00365300 is defined in L04_00365300.c. */

/* func_L04_00378838 is defined in L04_00378838-g8.c (it reads its list through $gp). */

/* func_L04_003A0FC8 is in L04_003A0FC8-g8.c. */

/* the header of one 0x1190-byte ripple patch */
/* clears the three grids of every ripple patch and sets the patch's header fields */
/* func_L04_0039FEA8 is matched in L04_0039FEA8.c (built with -g). */

/* func_L04_0039FEF0 is matched in L04_0039FEF0-g8.c (built with -G8). */

/* Cull a water grid tile against the near and far clip volumes, then submit it.
 * Adapted from RAC1 cull_and_submit_water_grid_tile (GPL-3.0), itself adapted
 * from Lombyte src/overlays/shared/gameplay/entities/002b8c08.c. */
/* Build the eight cardinal and diagonal neighbor indices for each water tile. */
/* Record the neighboring cells of the 16-unit grid. */
/* Sets the 6-bit tag (bits 24-29) of every word in the state block's sub-array. */
/* returns the packed header's signed rounded sixteen-byte block count in word units */
/* func_L04_003A15C0 is in L04_002CC748-water-header.c. */

/* func_L04_003A1868 is in L04_002CC748-lighting-g8.c. */

/* Toggle the water controller, animate its height, and disturb its ripple tiles. */
extern u32 FastDecTimer(u8 *ptr);
/* func_L04_003A1FE0 is matched in L04_002CC748-g8.c (built with -G8). */

/* func_L04_003A21F8 is matched in L04_002CC748-water-g8.c (built with -G8). */

typedef struct {
    u32 value;
    float factor;
    u32 pad[2];
} TblEntry;
typedef struct {
    TblEntry entries[64];
    u32 count;
} Tbl;
extern Tbl g_water_splash_table;
extern void FastVecScale(void *, void *, float);
typedef unsigned int B352Quad __attribute__((mode(TI)));
typedef union { B352Quad q; float f[4]; } Vec;
typedef struct { char pad[0x18]; char *hit; int count; Vec point; char gap[0x10]; Vec normal; } Collision;
typedef struct { char pad[0x70]; float material; char tail[0x6C]; } Material;
extern char *g_hero_moby NOT_SDA;
extern Collision g_probe_hit;
extern Material g_item_l04_record_table[];
extern int CollLine(void *, void *, int, void *, void *);
/* func_L04_003C3BA0 is matched in L04-particle-emitter-g8.c. */

/* Initialises particle i of this emitter: a random unit-cube direction, a random
   speed, size and lifetime from the emitter's three ranges, a zero age, the current
   colour, cleared flags and a start delay staggered by the particle's index. */
/* A sixteen-byte record per spawn slot: three floats the level fills in. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} L04SpawnRecord;

extern L04SpawnRecord g_particle_positions[];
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
extern f32 math_random_signed_float_range(f32 a0, f32 a1);
extern f32 math_random_float_range(f32 a0, f32 a1);

/* A sixteen-byte record per spawn slot (L04SpawnRecord, above). */

extern L04SpawnRecord g_particle_positions[];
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

extern f32 math_random_signed_float_range(f32 a0, f32 a1);
extern f32 math_random_float_range(f32 a0, f32 a1);

/* adds VALUE to the running total and returns the total as it was before */
