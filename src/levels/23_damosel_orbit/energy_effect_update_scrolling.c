#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EnergyEffectVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 phase;
    /* 0x18 */ f32 unk_18;
} EnergyEffectVars;

/* func_L23_00422798 is a unit of its own: retail clears its local direction as plain C, with the
   zero materialised (`por $v0,$zero,$zero` ... `sq $v0,0($sp)`), which -frac2-zero-ti-por keeps
   (config/cflags.txt). */




typedef int TI128 __attribute__((mode(TI)));

extern float g_energy_effect_base_size __attribute__((sda));

extern float g_energy_effect_length_scale __attribute__((sda));

extern float g_energy_effect_scroll_limit __attribute__((sda));

extern u32 g_energy_effect_tex_a __attribute__((sda));

extern u32 g_energy_effect_tex_b __attribute__((sda));

extern u32 g_energy_effect_tex_c __attribute__((sda));

extern u32 g_energy_effect_quad_a_color __attribute__((sda));

extern s32 g_energy_effect_quad_a_texture __attribute__((sda));

extern u32 g_energy_effect_quad_b_color __attribute__((sda));

extern s32 g_energy_effect_quad_b_texture __attribute__((sda));

extern u32 g_energy_effect_quad_c_color __attribute__((sda));

extern s32 g_energy_effect_quad_c_texture __attribute__((sda));

extern float FastVecLength(void *);

extern float math_random_angle(void);

extern void gfx_draw_billboard_quad(void *, s32, u32, s32, float, float, float);

extern void DrawOrientedQuadsAtPoints(void *, void *, s32, u32, s32, s32, float, float, float);

/* scrolls the effect's phase, spawns three particles around it, and once the phase passes the
   limit emits three more through the shared emitter with the local direction {0, 0, 0, 1} */
/* Per-frame update of a scrolling energy effect. It spawns a few glowing particles and,
   once the effect has built up, shoots out three more. */
void energy_effect_update_scrolling(Moby *obj) {
    float direction[4];
    EnergyEffectVars *vars = obj->pvars;
    float phase;
    float scrollStep;
    float size;

    *(TI128 *)direction = 0;
    direction[3] = 1.0f;
    phase = vars->phase - 0.1f;
    vars->phase = phase;
    if (phase <= -8.0f) {
        vars->phase = phase + 8.0f;
    }
    scrollStep = FastVecLength(vars);
    size = g_energy_effect_base_size * 0.2f;
    vars->unk_18 = vars->unk_18 + scrollStep;
    gfx_draw_billboard_quad(obj->position, 0x31, g_energy_effect_tex_a, 1, size, 0.0f, math_random_angle());
    gfx_draw_billboard_quad(obj->position, 0x31, g_energy_effect_tex_b, 1, g_energy_effect_base_size * 0.1f, 0.0f, math_random_angle());
    gfx_draw_billboard_quad(obj->position, 0x2F, g_energy_effect_tex_c, 1, g_energy_effect_base_size * 0.05f, 0.0f, math_random_angle());
    if (vars->unk_18 > g_energy_effect_scroll_limit) {
        DrawOrientedQuadsAtPoints(obj, direction, 1, g_energy_effect_quad_a_color, g_energy_effect_quad_a_texture, 0x17, g_energy_effect_base_size * 0.02f,
                          g_energy_effect_length_scale * g_energy_effect_base_size, vars->phase);
        DrawOrientedQuadsAtPoints(obj, direction, 1, g_energy_effect_quad_b_color, g_energy_effect_quad_b_texture, 0x17, g_energy_effect_base_size * 0.07f,
                          g_energy_effect_length_scale * g_energy_effect_base_size, vars->phase);
        DrawOrientedQuadsAtPoints(obj, direction, 1, g_energy_effect_quad_c_color, g_energy_effect_quad_c_texture, 0x17, g_energy_effect_base_size * 0.07f,
                          g_energy_effect_length_scale * g_energy_effect_base_size, vars->phase);
    }
}
