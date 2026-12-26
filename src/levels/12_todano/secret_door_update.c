#include "common.h"
#include "pvars/secret_door.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"


extern u8 *g_moby_list_start MACRO_ADDR;
extern void moby_set_state(void *, int, int);
extern s32 PlayMobySound(s32, s32, s32);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern int IsPointInCuboid(void *, int);

extern char g_hero_prev_position[];
extern float vec_distance_xy(void *, void *);
extern int fast_dec_word_timer(void *);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void FastVecScale(float, void *, void *);

/* Slides the door open while the hero or buddy is near its switch, and closes it again a moment after they leave. */
void secret_door_update(Moby *self)
{
    SecretDoorVars *vars = self->pvars;
    int state = self->state;
    f32 vec[4];

    switch (state) {
    case 0:
        qcopy(vars->closed_position, self->position);
        moby_set_state(self, 1, -1);
        self->update_dist = 0x7F;
        break;
    case 1:
        if (vec_distance_xy(self->position, g_moby_list_start + (vars->linked_moby << 8) + 0x10) < 5.0f) {
            vars->closes_behind = state;
            vars->open_delay = 0x3C;
        } else if ((IsPointInCuboid(&g_hero.motion, vars->cuboid_index) && vars->closes_behind != 0) ||
                   (IsPointInCuboid(g_hero_prev_position, vars->cuboid_index) && vars->closes_behind != 0)) {
            vars->open_delay = 0x3C;
        }
        if (fast_dec_word_timer(&vars->open_delay))
            math_step_value_toward_target(&vars->open_amount, &vars->open_speed, 0.0f, 0.00055555557f, 0.00055555557f, 0.06666667f);
        else
            math_step_value_toward_target(&vars->open_amount, &vars->open_speed, 1.0f, 0.00055555557f, 0.00055555557f, 0.06666667f);
        if (vars->open_speed != 0.0f) {
            *(VecQuad *)vec = 0;
            vec[0] = 1.0f;
            vec[2] = 3.0f;
            matrix_mul_vec3(vec, vec, self->rot_rows);
            FastVecScale(vars->open_amount, vec, vec);
            FastVecAdd(self->position, vars->closed_position, vec);
            if (vars->frames % 120 == 0)
                PlayMobySound(0, 0, (s32)self);
            vars->frames++;
        } else {
            vars->frames = 0;
        }
        break;
    }
}
