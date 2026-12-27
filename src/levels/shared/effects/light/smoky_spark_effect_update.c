#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/smoky_spark.h"
#include "game/render.h"

extern void DrawOrientedQuadsAtPoints(void *, void *, int, unsigned int, unsigned int, float, float, float, int);

/* Each frame, makes smoky sparks around the object and, once enough has built up, shoots a few larger puffs. */
void smoky_spark_effect_update(Moby *arg) {
    float v[4];
    SmokySparkVars *vars = arg->pvars;
    float scroll;
    float speed;

    *(VecQuad *)v = 0;
    v[3] = 1.0f;
    scroll = vars->scroll - 0.1f;
    vars->scroll = scroll;
    if (scroll <= -8.0f) {
        vars->scroll = scroll + 8.0f;
    }
    speed = FastVecLength(vars);
    vars->speed = vars->speed + speed;
    gfx_draw_billboard_quad(arg->position, 0x31, 0x40801010, 1, 0.2f, 0.0f, math_random_angle());
    gfx_draw_billboard_quad(arg->position, 0x31, 0x707F7F7F, 1, 0.1f, 0.0f, math_random_angle());
    gfx_draw_billboard_quad(arg->position, 0x2F, 0x407F7F7F, 1, 0.05f, 0.0f, math_random_angle());
    if (vars->speed > 1.0f) {
        DrawOrientedQuadsAtPoints(arg, v, 1, 0x7F804040, 0x00804040, 0.03f, 1.2f, vars->scroll, 0x17);
        DrawOrientedQuadsAtPoints(arg, v, 1, 0x7F801010, 0x00801010, 0.1f, 1.2f, vars->scroll, 0x17);
        DrawOrientedQuadsAtPoints(arg, v, 1, 0x7F801010, 0x00801010, 0.1f, 1.2f, vars->scroll, 0x17);
    }
}
