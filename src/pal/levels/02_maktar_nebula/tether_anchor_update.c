#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern void *part_spawn_object_following_effect(void *, char *, int, float, int, int, float, int, int, int);
typedef struct { unsigned short value; } FlagA180;
extern FlagA180 g_tether_flag_state NOT_SDA;
extern float g_tether_anchor_max_position __attribute__((sda));
extern float g_tether_anchor_force __attribute__((sda));
extern float g_tether_anchor_spring __attribute__((sda));
extern float g_tether_anchor_damping __attribute__((sda));
typedef struct { float origin[4]; float position, velocity, angle; } StateA180;

/* Updates a tether anchor. It pulses its colour, spawns a glow while its class 0xA61 partner is active, and springs out along its facing when the anchor is pulled (PAL). */
void tether_anchor_update_pal(Moby *actor) {
    StateA180 *vars = actor->pvars;
    VecQuad offset;
    int brightness;
    float direction;

    switch (actor->state) {
    case 0:
        vars->angle = math_random_angle();
        qcopy(vars, actor->position);
        moby_set_state(actor, 1, -1);
        break;
    case 1:
        offset = 0;
        ((float *)&offset)[1] = -1.25f;
        ((float *)&offset)[2] = -2.0f;
        vars->angle = FastAddRotations(vars->angle, PAL_SPEED(PER_SEC(DEG(180))));
        brightness = FloatToInt((FastSin(vars->angle) * 4.0f - 3.0f) * 208.0f);
        if (brightness > 208) brightness = 208;
        else if (brightness < 80) brightness = 80;
        if (g_hero.ground_moby != 0 && g_hero.ground_moby->oclass == MOBY_CLASS_PROGRESS_PICKUP && brightness >= 101) {
            part_spawn_object_following_effect(&offset, actor, 0x20000012, 315000.0f, -1, 0, 0.0f, 12, 0, -1);
            part_spawn_object_following_effect(&offset, actor, 0x20000012, 315000.0f, -1, 1, 0.0f, 12, 0, -1);
        }
        ((Moby *)actor)->glow_color = brightness | 0x800C0C00;
        if (flag_is_third_pending_set(actor)) {
            PlayMobySound(0, 0, actor);
            moby_set_state(actor, 2, -1);
        }
        break;
    case 2: {
        float force, spring;
        ((Moby *)actor)->glow_color = 0xFF0CFF0C;
        force = g_tether_anchor_force * PAL_ACCEL(PER_SEC_SQ(1));
        spring = vars->position * PAL_ACCEL(PER_SEC_SQ(1)) * g_tether_anchor_spring;
        force += spring;
        vars->velocity += force;
        vars->position += vars->velocity;
        g_tether_flag_state.value = -1;
        if (vars->position > g_tether_anchor_max_position) {
            vars->position = g_tether_anchor_max_position;
            if (vars->velocity > PAL_SPEED(PER_SEC(1))) {
                vars->velocity *= g_tether_anchor_damping;
            } else {
                vars->velocity = 0;
                moby_set_state(actor, 3, -1);
            }
        }
        direction = -1.0f;
        if (actor->oclass == MOBY_CLASS_TETHER_ANCHOR) direction = 1.0f;
        vec_scale_to_length(actor->position, actor->rot_rows, direction * vars->position);
        FastVecAdd(actor->position, actor->position, vars);
        break;
    }
    }
    return;
}
