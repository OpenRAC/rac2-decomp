#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"

/* moby_bob_along_sine_wave_pal, the PAL copy of moby_bob_along_sine_wave: the same C, where rename snivelak_emit_fire_burst becomes snivelak_emit_fire_burst_pal. */
#include "pvars/snivelak.h"
#include "structs/music.h"
#include "structs/moby.h"

extern void snd_play_unplayed_voice_line(u8 *, s32, s32);
extern void RequestVoiceLine(u8 *, s32);

/* Steers the object toward the next point of its path (the state's table and cursor at
   0x294/0x2A4); advances the cursor once within half a unit, and returns 1 when the path is done. */
extern s32 g_frame_l16_counter MACRO_ADDR;
extern void snivelak_emit_fire_burst_pal(u8 *);
extern void group_wake_members(u8 *);
/* Object update: on the first frame (+0x20 still zero) sets the state's defaults and
   rates; then, with +0x31 set and the object within 32 units of g_camera_l16_position, runs
   moby_update_ground_check and sets +0x6F to 30; marks the group when moby_apply_damage_to_object reports, and
   runs weapon_select_aim_target on the state's two slots, keeping the object's +0x18 across them. */
/* `sda` on an array of unknown size: cc1 emits the one-instruction load, which the assembler
   expands absolute (`lui $r` / `lw $r,%lo($r)`), as retail has it in this -G0 unit. */
/* Sets a flag word in the state record (+0x68) of every entity of the object's group, stopping
   at the first id with no entity: +0x244 for class 0xF35, +0x24C for class 0xEA3. */
void group_wake_members(u8 *arg0);

/* Copies the measured 32-bit field pair of the handle reached at 0x68 onto the second
   pair after the helper has prepared the object's second half. */
/* Picks the row of the level's table that is closest to the handle, then, from a random
   start, the first other usable row, and copies it into the state's slot at 0x200. */
/* Moves the object up and down along a sine wave around its target height, then emits the fire burst. */
void moby_bob_along_sine_wave_pal(Moby *moby)
{
    Moby *self;
    SnivelakVars *state;
    float bob_height;
    float period = 100.0f;

    self = moby;
    state = moby->pvars;
    bob_height = 10.0f;
    if (self->state == 0xD || self->state == 0xF || self->state == 0xE || self->state == 0x11)
        bob_height = 25.0f;
    bob_height = bob_height + FastSin((float)(g_frame_l16_counter % FloatToInt(100.0f)) / period * (2 * PI) - PI);
    math_step_value_toward_target(&self->position[2], &state->rise_speed, state->initial_height + bob_height,
                  0.012f, PAL_ACCEL(PER_SEC_SQ(10)), PAL_SPEED(PER_SEC(10)));
    snivelak_emit_fire_burst_pal(self);
}

/* Routes one transition request to the handle itself or to its first child, depending on
   the state word and on which of the two animation slots is current. */
/* Asks the engine to load voice line idx, from the first table below 20 and the second from 20 up,
   unless a load is active or pending or that line is already the current one. The arms are written
   out: cross-jump merges their stores after allocation, which leaves them before the shared tail. */
void RequestVoiceLine(u8 *moby, s32 idx);

/* Walks a rotating candidate index over the measured byte table until a free slot
   is found, arms it, and clears the whole window when none is. */
void snd_play_unplayed_voice_line(u8 *moby, s32 start, s32 end);

/* Finishes the pending entry (its two saved vectors are copied back), then resets the
   level's handles. */
/* Level teardown: releases the handles the level state holds. */
/* State 0: moves by the state's velocity and frees itself when the state's timer (+0x30)
   runs out, unless +0x31 is set. State 2: moves, lowers the velocity's third component by
   +0x34, turns its basis by the state's rotation and ages; on a collision record, or past
   90 frames when coll_test_point reports, it runs its impact effects toward g_camera_l16_position,
   spawns six particles and frees itself. */
/* Prepares a 16-byte record from the handle and reports one when the queried value
   does not exceed zero. */
