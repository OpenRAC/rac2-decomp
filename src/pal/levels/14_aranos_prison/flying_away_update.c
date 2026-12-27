#include "common.h"
#include "pal_units.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/render.h"
#include "vector_math.h"

#include "pvars/flying_away.h"
#include "structs/moby.h"

extern void moby_forward_transform_to_handler();
extern void gfx_draw_flipbook_billboard();
extern float g_flying_away_speed __attribute__((sda));
extern float g_flying_away_rate __attribute__((sda));
extern float g_flying_away_scale __attribute__((sda));

/* Moves and spins an object that flies off and is removed once it has gone far enough. (PAL) */
void flying_away_update_pal(Moby *moby) {
    FlyingAwayVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        if (vars->link != -1) {
            moby_forward_transform_to_handler(moby, 0);
        }
        break;
    case 1:
        if (flag_is_third_pending_set(moby) != 0) {
            if (vars->link != -1) {
                moby_forward_transform_to_handler(moby, 1);
            }
            moby_set_state(moby, 2, -1);
            {
                float s = g_flying_away_speed * PAL_SPEED(PER_SEC(1));

                vars->speed = s;
                if (vars->is_leaving != 0) {
                    vars->speed = -s;
                }
            }
            vars->climb_speed = 0;
        }
        break;
    case 2:
        {
            float step[4];
            float direction[4];

            if (flag_set_first_pending(moby) != 0) {
                PlayMobySound(0, 0, moby);
            }
            set_vector_unit_z(direction);
            FastVecCross(step, moby->rot_rows, direction);
            vec_scale_to_length(step, step, vars->speed);
            FastVecAdd(moby->position, moby->position, step);
            {
                float current_speed = vars->speed;
                float new_speed;

                vars->climb_speed = vars->climb_speed + current_speed;
                if (vars->is_leaving != 0) {
                    new_speed = current_speed - g_flying_away_rate * PAL_ACCEL(PER_SEC_SQ(1));
                } else {
                    new_speed = current_speed + g_flying_away_rate * PAL_ACCEL(PER_SEC_SQ(1));
                }
                {
                    float spin_step = new_speed * g_flying_away_scale;

                    vars->speed = new_speed;
                    moby->rot[0] = FastAddRotations(moby->rot[0], spin_step);
                }
            }
            if (math_fabs(vars->climb_speed) > 4.0f) {
                DeleteMoby(moby);
                return;
            }
        }
        break;
    }
    if (moby->in_view != 0 && vars->group_list != -1) {
        gfx_add_draw_callback_first(gfx_draw_flipbook_billboard, moby);
    }
}
