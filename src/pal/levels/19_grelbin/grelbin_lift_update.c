#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
extern float g_lift_travel_height __attribute__((sda));
extern float g_lift_rise_frames __attribute__((sda));
extern float g_lift_lower_frames __attribute__((sda));
extern float g_lift_trigger_distance __attribute__((sda));
typedef struct { u8 *other; float angle, height, time; } LiftState;
/* grelbin_lift_update_pal, the PAL copy of grelbin_lift_update: the same C, where each timer's rate
   is scaled for 50 Hz. Lowers and rotates the lift, waits for the linked object to leave, then resets it. */
void grelbin_lift_update_pal(Moby *moby)
{
    LiftState *vars = moby->pvars;
    switch (moby->state) {
    case 0: {
        float angle, height;
        vars->other = 0;
        vars->angle = moby->rot[2];
        vars->height = moby->position[2];
        angle = FastAddRotations(moby->rot[2], PI);
        height = moby->position[2] - g_lift_travel_height;
        moby->rot[2] = angle;
        moby->position[2] = height;
        moby_set_state(moby, 1, -1);
        break;
    }
    case 1:
        if (vars->other && vars->other[0x20] != 0xFE && vars->other[0x20] != 0xFD) {
            vars->time = 0;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) PlayMobySound(0, 0, moby);
        vars->time += 1.0f / ((g_lift_rise_frames * 5.0f + 2.0f) * 0.16666667f);
        if (vars->time > 1.0f) {
            vars->time = 0;
            moby->position[2] = vars->height;
            moby->command = 1;
            moby_set_state(moby, 3, -1);
        } else {
            float ease = (FastCos(vars->time * PI) + 1.0f) * 0.5f;
            if (ease > 1.0f) ease = 1.0f;
            else if (ease < 0.0f) ease = 0.0f;
            moby->position[2] = vars->height - ease * g_lift_travel_height;
        }
        break;
    case 3:
        vars->time += 1.0f / ((g_lift_lower_frames * 5.0f + 2.0f) * 0.16666667f);
        if (vars->time > 1.0f) {
            vars->time = 0;
            moby->rot[2] = vars->angle;
            moby->command = 2;
            moby_set_state(moby, 4, -1);
        } else {
            float ease = (FastCos(vars->time * PI) + 1.0f) * 0.5f;
            moby->rot[2] = FastAddRotations(vars->angle, ease * PI);
        }
        break;
    case 4:
        if (!vars->other || vars->other[0x20] == 0xFE || vars->other[0x20] == 0xFD ||
            vec_distance_xy(moby->position, vars->other + 0x10) > g_lift_trigger_distance) {
            moby->command = 3;
            vars->other = 0;
            vars->time = 1.0f;
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5:
        if (flag_set_first_pending(moby)) PlayMobySound(1, 0, moby);
        vars->time -= 1.0f / ((g_lift_lower_frames * 5.0f + 2.0f) * 0.16666667f);
        if (vars->time <= 0.0f) {
            vars->time = 1.0f;
            moby->rot[2] = FastAddRotations(vars->angle, PI);
            moby_set_state(moby, 6, -1);
        } else {
            float ease = (FastCos(vars->time * PI) + 1.0f) * 0.5f;
            moby->rot[2] = FastAddRotations(vars->angle, ease * PI);
        }
        break;
    case 6:
        vars->time -= 1.0f / ((g_lift_rise_frames * 5.0f + 2.0f) * 0.16666667f);
        if (vars->time <= 0.0f) {
            float height = vars->height - g_lift_travel_height;
            vars->time = 0;
            moby->command = 0;
            moby->position[2] = height;
            moby_set_state(moby, 1, -1);
        } else {
            float ease = (FastCos(vars->time * PI) + 1.0f) * 0.5f;
            if (ease > 1.0f) ease = 1.0f;
            else if (ease < 0.0f) ease = 0.0f;
            moby->position[2] = vars->height - ease * g_lift_travel_height;
        }
        break;
    }
}
