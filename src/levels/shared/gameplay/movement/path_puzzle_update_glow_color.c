#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PathPuzzle5Vars {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ s16 unk_68;
    /* 0x6A */ s16 unk_6A;
    /* 0x6C */ u8 pad_6C[0xC];
    /* 0x78 */ f32 blend;
} PathPuzzle5Vars;

extern u32 g_path_puzzle_glow_color_a __attribute__((sda));

extern u32 g_path_puzzle_glow_color_b NOT_SDA;

extern u32 g_path_puzzle_glow_color_c NOT_SDA;

extern u32 g_path_puzzle_glow_color_d NOT_SDA;

extern u32 g_path_puzzle_glow_color_e NOT_SDA;

extern u32 g_path_puzzle_glow_color_f NOT_SDA;

extern f32 g_path_puzzle_glow_ease_rate_a __attribute__((sda));

extern f32 g_path_puzzle_glow_ease_rate_b NOT_SDA;

extern f32 FastAddRotations(f32, f32);

/* The shared lookup the record's state selects: its target sits at another
   address in every program, so it is named by its own place. */
extern int ref_L01_0031BC68_00(int, int, f32);

/* Eases the record's own rate by the shared factor and hands the state the
   shared lookup asks for. */
/* Updates the glow colour of the puzzle ball. */
void path_puzzle_update_glow_color(Moby *moby) {
    PathPuzzle5Vars *vars = moby->pvars;
    u32 colors[2];
    f32 ease_step;
    f32 blend;

    if (moby->state == 5 || vars->unk_6A == 0) {
        colors[0] = g_path_puzzle_glow_color_a;
        colors[1] = g_path_puzzle_glow_color_b;
        ease_step = g_path_puzzle_glow_ease_rate_a * 0.00029088825f;
    } else if (vars->unk_68 != 0) {
        colors[0] = g_path_puzzle_glow_color_c;
        colors[1] = g_path_puzzle_glow_color_d;
        ease_step = g_path_puzzle_glow_ease_rate_b * 0.00029088825f;
    } else {
        colors[0] = g_path_puzzle_glow_color_e;
        colors[1] = g_path_puzzle_glow_color_f;
        ease_step = g_path_puzzle_glow_ease_rate_b * 0.00029088825f;
    }
    blend = FastAddRotations(vars->blend, ease_step);
    vars->blend = blend;
    moby->glow_color = ref_L01_0031BC68_00(colors[0], colors[1], blend);
}
