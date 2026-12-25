#include "structs/moby.h"
#include "vector_math.h"

/* What this file reads of the moby's own data. */
typedef struct {
    /* 0x00 */ u8 unk_00[0x90];
    /* 0x90 */ f32 impact_position[4];
} ImpactTrailVars;

extern float g_unit_dir_vec[]; /* which way the ship flies (assumed) */
extern int g_ship_trail_texture SDATA(D_L05_001B1C24);
extern int g_ship_trail_blend SDATA(D_L05_001B1C28); /* the colour */
extern float g_ship_trail_start_size SDATA(D_L05_001B1C2C);
extern float g_ship_trail_end_size SDATA(D_L05_001B1C30);
extern float g_ship_trail_random_offset SDATA(D_L05_001B1C34);
extern float g_ship_trail_step_scale SDATA(D_L05_001B1C38);
extern int g_ship_trail_step_count SDATA(D_L05_001B1C3C);

extern void gfx_draw_billboard_quad(void *position, int texture, int color, int kind, float scale, float offset,
                                    float angle);

/* Draws a row of sprites from the place where the ship was hit, back along its direction; their size changes evenly
   along the row. */
void part_spawn_impact_trail(Moby *moby)
{
    ImpactTrailVars *vars = moby->pvars;
    float step[4], position[4], sprite_position[4];
    float fraction, size, angle, per_step;
    int i;

    FastVecScale(step, g_unit_dir_vec, -g_ship_trail_step_scale);
    qcopy(position, vars->impact_position);
    per_step = 1.0f / IntToFloat(g_ship_trail_step_count);
    for (i = 0; i < g_ship_trail_step_count; i++) {
        fraction = IntToFloat(i) * per_step;
        size = g_ship_trail_start_size;
        size += (g_ship_trail_end_size - size) * fraction;
        angle = math_random_angle();
        qcopy(sprite_position, position);
        vec_add_random_offset(sprite_position, g_ship_trail_random_offset);
        gfx_draw_billboard_quad(sprite_position, g_ship_trail_texture, g_ship_trail_blend, 1, size, 0.0f, angle);
        FastVecAdd(position, position, step);
    }
}
