#include "common.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/collision.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/camera.h"
/* target_pad_update_us2, the USA v2.00 copy of target_pad_update: the same C, where rename hero_l13_set_move_state becomes hero_l13_set_move_state_us2. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* This unit is built with -G8: every body here reaches a global through $gp. */


extern u8 *part_l17_spawn_fading(f32, s32, s32, s32);

extern f32 g_effect_spawner_seconds __attribute__((sda));


extern char *SpawnExplosion(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);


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


/* The 0x30-byte record MoveCtl_Init fills with its defaults. */

/* The object's state record, as far as grulch_init_state_check_hits uses it. Its stores are struct
   members, so the sda float g_grulch_frame_scalar (a fixed scalar) is read ahead of them. */

extern float g_grulch_frame_scalar __attribute__((sda));
extern u8 g_grulch_init_bytes[4] __attribute__((sda));
extern u8 g_tether_origin_pos[];
extern char g_str_returned_null[]; /* "returned null\n" */
extern void MoveCtl_Init(void *);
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

extern s32 hero_l13_set_move_state_us2(s32, s32);

/* target_pad_update_us2's state record. */
typedef struct {
    s32 group;                  /* 0x0: handed to cam_lock_entry once, then -1 */
    f32 phase;                  /* 0x4: colour pulse angle */
    s32 cuboid;                 /* 0x8: IsPointInCuboid index, negative for none */
    s32 linked;                 /* 0xC: 0x100-byte record at g_moby_l17_pool, -1 for none */
    f32 speed;                  /* 0x10: given to the player block when nonzero */
} L17PadVars;

/* Pulses the object's colour. While the player block's target is this object it shows
   the lit colour and sets the player's status and speed; the first time (group set, id
   not collected, save nibble still zero) it also hands its group to cam_lock_entry,
   counts the id in its save nibble and passes the linked record to moby_set_flag_bit.
   With the player inside its cuboid in mode 0x82 it calls hero_l13_set_move_state_us2(6, 1). */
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
    if (vars->cuboid >= 0 && IsPointInCuboid((g_hero.motion.pos), vars->cuboid)
        && g_hero.state.current == HERO_STATE_LEVITATOR)
        hero_l13_set_move_state_us2(HERO_STATE_FALL, 1);
}

/* switch_l17_update's state record. */


/* Starts at a random phase and goes straight to the active state when its level flag
   (g_moby_group_flags, bit 0x80) is set; otherwise it pulses its grey until the player block
   targets it in state 0 or, with the trigger set, the flag becomes set. Activating sets
   the lit colour, plays sound 0 (from state 1 only) and clears the w of every point of
   its path that equals the marker. */
void switch_l17_update(u8 *obj);
