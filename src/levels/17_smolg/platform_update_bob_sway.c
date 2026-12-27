#include "common.h"
#include "units.h"
#include "pvars/flashing.h"
#include "pvars/ride_platform.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"

/* This unit is built with -G8: every body here reaches a global through $gp. */

extern float g_platform_bob_amplitude __attribute__((sda));

extern float g_platform_bob_period __attribute__((sda));

extern float g_platform_sway_amplitude __attribute__((sda));

extern float g_platform_sway_period __attribute__((sda));

extern float g_platform_tilt_period __attribute__((sda));

extern float g_platform_footprint_half_size __attribute__((sda));


/* Re-aims one record's two angle pairs from the level's shared angle words: the 0x118/0x11C
   pair takes DEG_PER_SEC(1) (arcseconds to radians) times the shared 0x1B0330 word, with the
   record's own 0x12C float as the third argument in the type-3 arm and -1.0f otherwise; the
   0x120/0x124 pair then takes the other two scaled words. */
void platform_update_bob_sway(Moby *moby)
{
    RidePlatformVars *state = moby->pvars;

    if (moby->state == RIDE_PLATFORM_WAITS) {
        moby_bob(moby, &state->bob_phase, &state->bob_offset, g_platform_bob_amplitude,
                      g_platform_bob_period * DEG_PER_SEC(1),
                      state->base_height);
    } else {
        moby_bob(moby, &state->bob_phase, &state->bob_offset, g_platform_bob_amplitude,
                      g_platform_bob_period * DEG_PER_SEC(1), -1.0f);
    }
    moby_wobble(moby, &state->wobble_phase, &state->wobble_turn, g_platform_sway_amplitude,
                  g_platform_sway_period * DEG_PER_SEC(1),
                  g_platform_tilt_period * DEG_PER_SEC(1));
}

/* Transforms the level's fixed point through the object's own matrix, then through the
   object's second matrix, and keeps the result when both coordinates stay inside the
   shared bound and the object's own height is within two of the fixed point's. */
int platform_is_player_inside_footprint(Moby *moby)
{
    float local_point[4];
    float matrix[12];

    FastVecSub(local_point, g_hero.motion.pos, moby->position);
    invert_rotation_matrix(matrix, moby->rot_rows);
    matrix_mul_vec3(local_point, local_point, matrix);
    if (!(math_fabs(local_point[0]) <= g_platform_footprint_half_size))
        return 0;
    if (!(math_fabs(local_point[1]) <= g_platform_footprint_half_size))
        return 0;
    if (math_fabs(g_hero.motion.pos[2] - moby->position[2]) < 2.0f)
        return 1;
    return 0;
}

extern s32 g_level_frame_count_alt3;

/* Scales the level's shared word by the object's own signed halfword, takes it modulo
   sixty and paints the object with 0x80FFFFFF when the remainder is under fifteen and
   with 0x80404040 otherwise; then it sets the sub-object's two flag words. */
void flashing_update(Moby *moby)
{
    s32 frame = g_level_frame_count_alt3;
    s32 period = 60;
    s32 value = moby->uid;
    s32 dim_color = 0x80404040;
    s32 bright_color = 0x80FFFFFF;
    s32 color;
    FlashingVars *vars;

    frame = frame + value;
    value = frame % period;
    if (value >= 15)
        color = dim_color;
    else
        color = bright_color;
    moby->glow_color = color;
    vars = (s32)moby->pvars;
    vars->unk_8C |= 1;
    vars->info.unk_1E |= 8;
    moby->update_dist = 0;
}
