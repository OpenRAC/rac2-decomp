#include "names.h"
/* func_PAL_L17_004266C8, the PAL copy of func_L17_00420E08: the same C. */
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
extern s32 hero_l13_set_move_state(s32, s32);

/* func_L17_0041EAA8's state record. */

/* Pulses the object's colour. While the player block's target is this object it shows
   the lit colour and sets the player's status and speed; the first time (group set, id
   not collected, save nibble still zero) it also hands its group to func_L00_00429020,
   counts the id in its save nibble and passes the linked record to func_L00_003294F0.
   With the player inside its cuboid in mode 0x82 it calls func_L13_002CEF00(6, 1). */
void target_pad_update(u8 *obj);

/* func_PAL_L17_004266C8's state record. */
typedef struct {
    s32 path;                   /* 0x0: index into D_L17_001FE880, -1 for none */
    f32 marker;                 /* 0x4: point w values equal to it are cleared */
    s32 trigger;                /* 0x8: nonzero activates the object as well */
    f32 phase;                  /* 0xC: colour pulse angle */
} L17SwitchVars;

/* A path seen from its i-th point, i * 16 bytes in: the points follow a 16-byte header. */
typedef struct { u8 header[0x10]; f32 x, y, z, w; } L17PathPoint;

/* Starts at a random phase and goes straight to the active state when its level flag
   (D_0019B2E8, bit 0x80) is set; otherwise it pulses its grey until the player block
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
            obj->unk_BC = 2;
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
            obj->unk_BC = 1;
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
