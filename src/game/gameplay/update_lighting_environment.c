/* The -G16 sibling of gfx_run_filter_over_all_slots.c: UpdateLightingEnvironment reaches its sixteen-byte default
   ambient colour g_ambient_color through $gp, which needs -G16 and -Wa,-G16. */
#include "common.h"
#include "vector_math.h"
#include "game/render.h"

typedef struct {
    float color[3];
    float spread;
    float position[3];
    float radius;
} DynamicLight;

typedef struct {
    char pad00[0x10];
    int state;
    char pad14[0xC];
    float position[4];
} DynamicLightState;

/* Prefix of the lighting environment; the object continues past flags. */
typedef struct {
    char pad000[0x340];
    float ambient[4];
    float direction[3];
    int flags;
} LightEnvironment;

extern float g_ambient_color[4] __attribute__((sda));
extern float g_camera_yaw __attribute__((nosda));
extern LightEnvironment g_light_environment;
extern DynamicLight g_dynamic_lights[8];
extern DynamicLightState g_dynamic_light_states[8];
extern void gfx_refresh_light_parts(int);

/* Resets the ambient colour and the directional light, then resynchronises every
   active dynamic light whose position or radius moved by more than one unit. */
void UpdateLightingEnvironment(void)
{
    float angle;
    int i;
    DynamicLight *light;
    DynamicLightState *state;

    qcopy(g_light_environment.ambient, g_ambient_color);
    angle = FastAddRotations(g_camera_yaw, -0.8f);
    g_light_environment.direction[0] = FastCos(angle) * 0.866f;
    g_light_environment.direction[1] = FastSin(angle) * 0.866f;
    g_light_environment.direction[2] = -0.5f;
    g_light_environment.flags = 0;
    for (i = 0; i < 8; i++) {
        light = &g_dynamic_lights[i];
        state = &g_dynamic_light_states[i];
        if (state->state != 0) {
            if (fast_vec_dist(light->position, state->position) > 1.0f
                || math_fabs(light->radius - state->position[3]) > 1.0f) {
                qcopy(state->position, light->position);
                if (state->state == 1) {
                    CreatePointLight(i);
                    state->state = 2;
                } else if (state->state == 2) {
                    gfx_refresh_light_parts(i);
                }
            }
        }
    }
}
