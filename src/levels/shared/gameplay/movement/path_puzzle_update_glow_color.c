#include "common.h"
#include "units.h"
#include "pvars/timed_path_puzzle.h"
#include "structs/moby.h"
#include "vector_math.h"

extern u32 g_path_puzzle_glow_color_a __attribute__((sda));

extern u32 g_path_puzzle_glow_color_b NOT_SDA;

extern u32 g_path_puzzle_glow_color_c NOT_SDA;

extern u32 g_path_puzzle_glow_color_d NOT_SDA;

extern u32 g_path_puzzle_glow_color_e NOT_SDA;

extern u32 g_path_puzzle_glow_color_f NOT_SDA;

extern f32 g_path_puzzle_glow_ease_rate_a __attribute__((sda));

extern f32 g_path_puzzle_glow_ease_rate_b NOT_SDA;


/* The shared lookup the record's state selects: its target sits at another
   address in every program, so it is named by its own place. */
extern int ref_L01_0031BC68_00(int, int, f32);

/* Eases the record's own rate by the shared factor and hands the state the
   shared lookup asks for. */
/* Updates the glow colour of the puzzle ball. */
void path_puzzle_update_glow_color(Moby *moby) {
    TimedPathPuzzleVars *vars = moby->pvars;
    u32 colors[2];
    f32 ease_step;
    f32 blend;

    if (moby->state == 5 || vars->is_locked == 0) {
        colors[0] = g_path_puzzle_glow_color_a;
        colors[1] = g_path_puzzle_glow_color_b;
        ease_step = g_path_puzzle_glow_ease_rate_a * DEG_PER_SEC(1);
    } else if (vars->is_solved != 0) {
        colors[0] = g_path_puzzle_glow_color_c;
        colors[1] = g_path_puzzle_glow_color_d;
        ease_step = g_path_puzzle_glow_ease_rate_b * DEG_PER_SEC(1);
    } else {
        colors[0] = g_path_puzzle_glow_color_e;
        colors[1] = g_path_puzzle_glow_color_f;
        ease_step = g_path_puzzle_glow_ease_rate_b * DEG_PER_SEC(1);
    }
    blend = FastAddRotations(vars->blend, ease_step);
    vars->blend = blend;
    moby->glow_color = ref_L01_0031BC68_00(colors[0], colors[1], blend);
}
