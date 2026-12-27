#include "common.h"
#include "pal_units.h"
#include "vector_math.h"

#include "pvars/timed_path_puzzle.h"
#include "structs/moby.h"
#include "game/hero.h"

extern u32 g_path_puzzle_glow_color_a __attribute__((sda));
extern u32 g_path_puzzle_glow_color_b NOT_SDA;
extern u32 g_path_puzzle_glow_color_c NOT_SDA;
extern u32 g_path_puzzle_glow_color_d NOT_SDA;
extern u32 g_path_puzzle_glow_color_e NOT_SDA;
extern u32 g_path_puzzle_glow_color_f NOT_SDA;
extern f32 g_path_puzzle_glow_ease_rate_a __attribute__((sda));
extern f32 g_path_puzzle_glow_ease_rate_b NOT_SDA;

/* Eases the record's own rate by the shared factor and hands the state the
   shared lookup asks for. */
void path_puzzle_update_glow_color_pal(Moby *moby) {
    TimedPathPuzzleVars *vars = moby->pvars;
    u32 colors[2];
    f32 ease_step;
    f32 angle;

    if (moby->state == 5 || vars->is_locked == 0) {
        colors[0] = g_path_puzzle_glow_color_a;
        colors[1] = g_path_puzzle_glow_color_b;
        ease_step = g_path_puzzle_glow_ease_rate_a * PAL_SPEED(DEG_PER_SEC(1));
    } else if (vars->is_solved != 0) {
        colors[0] = g_path_puzzle_glow_color_c;
        colors[1] = g_path_puzzle_glow_color_d;
        ease_step = g_path_puzzle_glow_ease_rate_b * PAL_SPEED(DEG_PER_SEC(1));
    } else {
        colors[0] = g_path_puzzle_glow_color_e;
        colors[1] = g_path_puzzle_glow_color_f;
        ease_step = g_path_puzzle_glow_ease_rate_b * PAL_SPEED(DEG_PER_SEC(1));
    }
    angle = FastAddRotations(vars->blend, ease_step);
    vars->blend = angle;
    moby->glow_color = PulseColor(colors[0], colors[1], angle);
}
