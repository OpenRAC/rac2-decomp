#include "names.h"
/* func_US2_L17_00420138, the USA v2.00 copy of func_L17_0041EAA8: the same C, where rename func_L13_002CEF00 becomes func_US2_L13_002CF1F8. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* This unit is built with -G8: every body here reaches a global through $gp. */

extern int FloatToInt(f32);

extern u8 *part_l17_spawn_fading(f32, s32, s32, s32);

extern f32 g_effect_spawner_seconds __attribute__((sda));

extern void moby_set_state(void *, s32, s32);

extern void *moby_get_hit(void *, s32, s32);

extern void part_explode_object_into_pieces(void *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);

extern char *SpawnExplosion(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);

extern void DeleteMoby(void *);

extern s32 g_hit_burst_piece_param __attribute__((sda));

extern s32 g_hit_burst_piece_table_c __attribute__((sda));

extern s32 g_hit_burst_piece_table_b __attribute__((sda));

extern s32 g_hit_burst_piece_table_a __attribute__((sda));

/* Counts the record's own timer down once, then hands the sub-object's four packed
   colour bytes and the measured scale to the level's own setter. */
void effect_l17_spawner_update(s32 a0);

/* Sets the object's stage up: the first stage asks the level's own spawner for a child and
   gives up its handle, the second one only releases the handle. */
void hit_l17_burst_update(s32 a0);

extern char *g_moby_l17_pool __attribute__((sda));

typedef int Quad __attribute__((mode(TI)));
#define I(p,o) (*(int *)((u8 *)(p)+(o)))
#define H(p,o) (*(short *)((u8 *)(p)+(o)))
#define F(p,o) (*(float *)((u8 *)(p)+(o)))

/* The 0x30-byte record func_L04_0033CB88 fills with its defaults. */

/* The object's state record, as far as func_L17_003E41A8 uses it. Its stores are struct
   members, so the sda float D_L17_001B0CA8 (a fixed scalar) is read ahead of them. */

extern float g_grulch_frame_scalar __attribute__((sda));
extern u8 g_grulch_init_bytes[4] __attribute__((sda));
extern u8 g_tether_origin_pos[];
extern char g_str_returned_null[]; /* "returned null\n" */
extern float coll_probe_ground_height_below(void *, int, float);
extern void MoveCtl_Init(void *);
extern int math_random_int_range(int, int);
extern void hero_copy_field_to_moby(void *);
extern void anim_start_blended(void *, int, int, int);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern int moby_apply_damage_to_object(void *, void *, int);
extern void moby_l17_set_group_alert_flag(void *);
extern int weapon_select_aim_target(void *, int, int, int, float, float);
extern void STUB_printf(void *, ...);

/* Sets the state record up on the first update (the tuning block in field order), then
   handles damage and keeps a target, falling back to *(u8 * *)g_hero.moby when the record has none. */
void grulch_init_state_check_hits(u8 *obj);


/* The level's save record: one collected flag per object id from 0x464. */
typedef struct { u8 pad[0x464]; u8 collected[0]; } L17SaveState;
extern L17SaveState g_level_l17_save_state;

/* The current level, read with the lw macro: absolute in ordinary flow, $gp in a
   delay slot. */
extern s32 g_current_map_index MACRO_ADDR;
/* Per-level save nibbles, 0x400 bytes a level, two object ids a byte. */
extern u8 g_moby_nibble_table[];
/* Per-level object flags, 16 bytes a level. */
extern u8 g_moby_group_flags[];

/* Paths: a count, then 16-byte points from 0x10. */
extern u8 *g_path_l17_table[];

extern f32 FastAddRotations(f32, f32);
extern f32 FastSin(f32);
extern f32 math_random_angle(void);
extern s32 flag_set_first_pending(void *);
extern s32 IsPointInCuboid(void *, s32);
extern int ForceClaimNotice(s32, s32, s32);
extern s32 PlayMobySound(s32, s32, void *);
extern void moby_set_flag_bit(void *, s32);
extern void cam_lock_entry(s32);
extern s32 hero_l13_set_move_state_us2(s32, s32);

/* func_US2_L17_00420138's state record. */
typedef struct {
    s32 group;                  /* 0x0: handed to func_L00_00429020 once, then -1 */
    f32 phase;                  /* 0x4: colour pulse angle */
    s32 cuboid;                 /* 0x8: IsPointInCuboid index, negative for none */
    s32 linked;                 /* 0xC: 0x100-byte record at D_L17_001B2C1C, -1 for none */
    f32 speed;                  /* 0x10: given to the player block when nonzero */
} L17PadVars;

/* Pulses the object's colour. While the player block's target is this object it shows
   the lit colour and sets the player's status and speed; the first time (group set, id
   not collected, save nibble still zero) it also hands its group to func_L00_00429020,
   counts the id in its save nibble and passes the linked record to func_L00_003294F0.
   With the player inside its cuboid in mode 0x82 it calls func_US2_L13_002CF1F8(6, 1). */
void target_pad_update_us2(Moby *obj)
{
    L17PadVars *vars = obj->pvars;
    s32 shade, nibble;
    u16 id;
    u8 *counter;

    vars->phase = FastAddRotations(vars->phase, 0.10471977f);
    shade = FloatToInt(FastSin(vars->phase) * 128.0f);
    if (shade > 128)
        shade = 128;
    else if (shade < 32)
        shade = 32;
    switch (obj->state) {
    case 0:
        if (flag_set_first_pending(obj))
            obj->flags |= 0x10;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        flag_set_first_pending(obj);
        if (g_hero.ground_moby == obj) {
            if (vars->group != -1) {
                id = (u16)obj->uid;
                if (!g_level_l17_save_state.collected[(s16)id]) {
                    nibble = g_moby_nibble_table[((s16)id >> 1) + (g_current_map_index << 10)];
                    nibble = ((id & 1) ? nibble >> 4 : nibble) & 7;
                    if (!nibble) {
                        u16 slot;

                        cam_lock_entry(vars->group);
                        slot = (u16)obj->uid;
                        if (slot & 1) {
                            counter = g_moby_nibble_table + (((s16)slot >> 1) + (g_current_map_index << 10));
                            if (((*counter >> 4) & 7) != 7)
                                *counter += 16;
                        } else {
                            counter = g_moby_nibble_table + (((s16)slot >> 1) + (g_current_map_index << 10));
                            if ((*counter & 7) != 7)
                                *counter += 1;
                        }
                        if (vars->linked != -1)
                            moby_set_flag_bit(g_moby_l17_pool + (vars->linked << 8), 1);
                        vars->group = -1;
                    }
                }
            }
            ForceClaimNotice(12, 0x1349, 1);
            obj->glow_color = (0x80 << 24) | (shade << 8);
            g_hero.levitator_timer = 2;
            if (vars->speed != 0)
                g_hero.levitator_next_power = vars->speed;
        } else
            obj->glow_color = (0x80 << 24) | shade;
        break;
    }
    if (vars->cuboid >= 0 && IsPointInCuboid((&g_hero.motion), vars->cuboid)
        && g_hero.state.current == HERO_STATE_LEVITATOR)
        hero_l13_set_move_state_us2(HERO_STATE_FALL, 1);
}

/* func_L17_00420E08's state record. */


/* Starts at a random phase and goes straight to the active state when its level flag
   (D_0019B2E8, bit 0x80) is set; otherwise it pulses its grey until the player block
   targets it in state 0 or, with the trigger set, the flag becomes set. Activating sets
   the lit colour, plays sound 0 (from state 1 only) and clears the w of every point of
   its path that equals the marker. */
void switch_l17_update(u8 *obj);
