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
/* switch_l17_update_pal, the PAL copy of switch_l17_update: the same C. */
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

extern s32 hero_l13_set_move_state(s32, s32);

/* target_pad_update's state record. */

/* Pulses the object's colour. While the player block's target is this object it shows
   the lit colour and sets the player's status and speed; the first time (group set, id
   not collected, save nibble still zero) it also hands its group to cam_lock_entry,
   counts the id in its save nibble and passes the linked record to moby_set_flag_bit.
   With the player inside its cuboid in mode 0x82 it calls hero_l13_set_move_state(6, 1). */
void target_pad_update(u8 *obj);

/* switch_l17_update_pal's state record. */
typedef struct {
    s32 path;                   /* 0x0: index into g_path_l17_table, -1 for none */
    f32 marker;                 /* 0x4: point w values equal to it are cleared */
    s32 trigger;                /* 0x8: nonzero activates the object as well */
    f32 phase;                  /* 0xC: colour pulse angle */
} L17SwitchVars;

/* A path seen from its i-th point, i * 16 bytes in: the points follow a 16-byte header. */
typedef struct { u8 header[0x10]; f32 x, y, z, w; } L17PathPoint;

/* Starts at a random phase and goes straight to the active state when its level flag
   (g_moby_group_flags, bit 0x80) is set; otherwise it pulses its grey until the player block
   targets it in state 0 or, with the trigger set, the flag becomes set. Activating sets
   the lit colour, plays sound 0 (from state 1 only) and clears the w of every point of
   its path that equals the marker. */
void switch_l17_update_pal(Moby *obj)
{
    L17SwitchVars *vars = obj->pvars;
    s32 shade;

    switch (obj->state) {
    case 0: {
        s32 level;

        vars->phase = math_random_angle();
        level = g_current_map_index;
        obj->position[2] -= 0.35f;
        if (g_moby_group_flags[obj->mission + level * 16] & 0x80) {
            obj->command = 2;
            obj->glow_color = 0x80208020;
            obj->state = 2;
            if (vars->path != -1) {
                s32 i;

                for (i = 0; i < *(s32 *)g_path_l17_table[vars->path]; i++) {
                    if (((L17PathPoint *)(g_path_l17_table[vars->path] + (i << 4)))->w == vars->marker)
                        ((L17PathPoint *)(g_path_l17_table[vars->path] + (i << 4)))->w = 0;
                }
            }
        } else
            obj->state = 1;
        break;
    }
    case 1:
        vars->phase = FastAddRotations(vars->phase, 0.12566373f);
        shade = FloatToInt((FastSin(vars->phase) * 4.0f - 3.0f) * 128.0f);
        if (shade > 128)
            shade = 128;
        else if (shade < 32)
            shade = 32;
        {
            u32 green = (shade << 8) | (0x80 << 24);

            obj->glow_color = ((shade << 16) | green) | shade;
        }
        if ((g_hero.ground_moby == obj && !g_hero.air_frames)
            || (vars->trigger && (g_moby_group_flags[obj->mission + g_current_map_index * 16] & 0x80))) {
            obj->state = 2;
            obj->command = 1;
            obj->glow_color = 0x80208020;
            PlayMobySound(0, 0, obj);
            if (vars->path != -1) {
                s32 i;

                for (i = 0; i < *(s32 *)g_path_l17_table[vars->path]; i++) {
                    if (((L17PathPoint *)(g_path_l17_table[vars->path] + (i << 4)))->w == vars->marker)
                        ((L17PathPoint *)(g_path_l17_table[vars->path] + (i << 4)))->w = 0;
                }
            }
        }
        break;
    }
}
