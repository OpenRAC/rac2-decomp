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
extern s32 g_level_frame_count_l16 MACRO_ADDR;
extern void snivelak_emit_fire_burst_pal(u8 *);
extern void group_wake_members(u8 *);
/* `sda` on an array of unknown size: cc1 emits the one-instruction load, which the assembler
   expands absolute (`lui $r` / `lw $r,%lo($r)`), as retail has it in this -G0 unit. */
/* Sets a flag word in the state record (+0x68) of every entity of the object's group, stopping
   at the first id with no entity: +0x244 for class 0xF35, +0x24C for class 0xEA3. */
void group_wake_members(u8 *arg0);

/* Moves the object up and down along a sine wave around its target height, then emits the fire burst. */
void moby_bob_along_sine_wave_pal(Moby *moby)
{
    Moby *moby2;
    SnivelakVars *vars;
    float wave;
    float period = 100.0f;

    moby2 = moby;
    vars = moby->pvars;
    wave = 10.0f;
    if (moby2->state == 0xD || moby2->state == 0xF || moby2->state == 0xE || moby2->state == 0x11)
        wave = 25.0f;
    wave = wave + FastSin((float)(g_level_frame_count_l16 % FloatToInt(100.0f)) / period * (2 * PI) - PI);
    math_step_value_toward_target(&moby2->position[2], &vars->rise_speed, vars->initial_height + wave,
                  0.012f, PAL_ACCEL(PER_SEC_SQ(10)), PAL_SPEED(PER_SEC(10)));
    snivelak_emit_fire_burst_pal(moby2);
}

/* Asks the engine to load voice line idx, from the first table below 20 and the second from 20 up,
   unless a load is active or pending or that line is already the current one. The arms are written
   out: cross-jump merges their stores after allocation, which leaves them before the shared tail. */
void RequestVoiceLine(u8 *moby, s32 idx);

/* Walks a rotating candidate index over the measured byte table until a free slot
   is found, arms it, and clears the whole window when none is. */
void snd_play_unplayed_voice_line(u8 *moby, s32 start, s32 end);
