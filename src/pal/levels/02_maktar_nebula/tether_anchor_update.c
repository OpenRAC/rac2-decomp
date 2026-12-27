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
void tether_anchor_update_pal(Moby *moby) {
    StateA180 *anchor = moby->pvars;
    VecQuad vector;
    int color;
    float direction;

    switch (moby->state) {
    case 0:
        anchor->angle = math_random_angle();
        qcopy(anchor, moby->position);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        vector = 0;
        ((float *)&vector)[1] = -1.25f;
        ((float *)&vector)[2] = -2.0f;
        anchor->angle = FastAddRotations(anchor->angle, PAL_SPEED(PER_SEC(DEG(180))));
        color = FloatToInt((FastSin(anchor->angle) * 4.0f - 3.0f) * 208.0f);
        if (color > 208) color = 208;
        else if (color < 80) color = 80;
        if (g_hero.ground_moby != 0 && g_hero.ground_moby->oclass == MOBY_CLASS_PROGRESS_PICKUP && color >= 101) {
            part_spawn_object_following_effect(&vector, moby, 0x20000012, 315000.0f, -1, 0, 0.0f, 12, 0, -1);
            part_spawn_object_following_effect(&vector, moby, 0x20000012, 315000.0f, -1, 1, 0.0f, 12, 0, -1);
        }
        ((Moby *)moby)->glow_color = color | 0x800C0C00;
        if (flag_is_third_pending_set(moby)) {
            PlayMobySound(0, 0, moby);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2: {
        float force, spring;
        ((Moby *)moby)->glow_color = 0xFF0CFF0C;
        force = g_tether_anchor_force * PAL_ACCEL(PER_SEC_SQ(1));
        spring = anchor->position * PAL_ACCEL(PER_SEC_SQ(1)) * g_tether_anchor_spring;
        force += spring;
        anchor->velocity += force;
        anchor->position += anchor->velocity;
        g_tether_flag_state.value = -1;
        if (anchor->position > g_tether_anchor_max_position) {
            anchor->position = g_tether_anchor_max_position;
            if (anchor->velocity > PAL_SPEED(PER_SEC(1))) {
                anchor->velocity *= g_tether_anchor_damping;
            } else {
                anchor->velocity = 0;
                moby_set_state(moby, 3, -1);
            }
        }
        direction = -1.0f;
        if (moby->oclass == MOBY_CLASS_TETHER_ANCHOR) direction = 1.0f;
        vec_scale_to_length(moby->position, moby->rot_rows, direction * anchor->position);
        FastVecAdd(moby->position, moby->position, anchor);
        break;
    }
    }
    return;
}
