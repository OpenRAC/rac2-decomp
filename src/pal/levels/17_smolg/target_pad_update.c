#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/checkpoint.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/collision.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/camera.h"

extern CheckpointState g_level_checkpoint_l17;

/* This unit is built with -G8: every body here reaches a global through $gp. */

extern Moby *g_moby_pool_start_l17 __attribute__((sda));

/* The 0x30-byte record MoveCtl_Init fills with its defaults. */

/* The object's state record, as far as grulch_init_state_check_hits uses it. Its stores are struct
   members, so the sda float g_grulch_frame_scalar (a fixed scalar) is read ahead of them. */

/* The current level, read with the lw macro: absolute in ordinary flow, $gp in a
   delay slot. */
extern s32 g_current_map_index MACRO_ADDR;
/* Per-level save nibbles, 0x400 bytes a level, two object ids a byte. */
extern u8 g_moby_nibble_table[];
/* Per-level object flags, 16 bytes a level. */

/* Paths: a count, then 16-byte points from 0x10. */

extern s32 hero_set_move_state_l13_pal(s32, s32);

/* target_pad_update_pal's state record. */
typedef struct {
    s32 group;                  /* 0x0: handed to cam_lock_entry once, then -1 */
    f32 phase;                  /* 0x4: colour pulse angle */
    s32 cuboid;                 /* 0x8: IsPointInCuboid index, negative for none */
    s32 linked;                 /* 0xC: 0x100-byte record at g_moby_pool_start_l17, -1 for none */
    f32 speed;                  /* 0x10: given to the player block when nonzero */
} L17PadVars;

/* Pulses the object's colour. While the player block's target is this object it shows
   the lit colour and sets the player's status and speed; the first time (group set, id
   not collected, save nibble still zero) it also hands its group to cam_lock_entry,
   counts the id in its save nibble and passes the linked record to moby_set_flag_bit.
   With the player inside its cuboid in mode 0x82 it calls hero_set_move_state_l13_pal(6, 1). */
void target_pad_update_pal(Moby *obj)
{
    L17PadVars *pad_vars = obj->pvars;
    s32 shade, nibble;
    u16 id;
    u8 *counter;

    pad_vars->phase = FastAddRotations(pad_vars->phase, PAL_SPEED(PER_SEC(DEG(360))));
    shade = FloatToInt(FastSin(pad_vars->phase) * 128.0f);
    if (shade > 128)
        shade = 128;
    else if (shade < 32)
        shade = 32;
    switch (obj->state) {
    case 0:
        if (flag_set_first_pending(obj))
            obj->flags |= MOBY_GLOWS;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        flag_set_first_pending(obj);
        if (g_hero.ground_moby == obj) {
            if (pad_vars->group != -1) {
                id = (u16)obj->uid;
                if (!g_level_checkpoint_l17.mobys.gone[(s16)id]) {
                    nibble = g_moby_nibble_table[((s16)id >> 1) + (g_current_map_index << 10)];
                    nibble = ((id & 1) ? nibble >> 4 : nibble) & 7;
                    if (!nibble) {
                        u16 slot;

                        cam_lock_entry(pad_vars->group);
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
                        if (pad_vars->linked != -1)
                            moby_set_flag_bit(&g_moby_pool_start_l17[pad_vars->linked], 1);
                        pad_vars->group = -1;
                    }
                }
            }
            ForceClaimNotice(12, 0x1349, 1);
            obj->glow_color = (0x80 << 24) | (shade << 8);
            g_hero.levitator_timer = 2;
            if (pad_vars->speed != 0)
                g_hero.levitator_next_power = pad_vars->speed;
        } else
            obj->glow_color = (0x80 << 24) | shade;
        break;
    }
    if (pad_vars->cuboid >= 0 && IsPointInCuboid(g_hero.motion.pos, pad_vars->cuboid)
        && g_hero.state.current == HERO_STATE_LEVITATOR)
        hero_set_move_state_l13_pal(HERO_STATE_FALL, 1);
}

/* switch_update_l17's state record. */
