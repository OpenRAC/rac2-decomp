#include "common.h"
#include "structs/moby.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"

typedef struct {
    VecQuad velocity;
    VecQuad spin;
    u8 unknown20[4];
    int age;
    int life;
    int bounced;
    int shadow;
} DebrisState;
/* Partial object view; the gaps are unmeasured. */
typedef struct {
    u8 unknown00[0x10];
    VecQuad position;
    u8 mode;
    u8 unknown21[0xB];
    float scale;
    u8 intensity;
    u8 unknown31;
    u16 colour;
    u16 flags;
    u8 unknown36[0x32];
    DebrisState *state;
    u8 unknown6C[0x54];
    u8 rotation[0x10];
    u8 matrix[0x20];
    float angle[4];
} DebrisObject;

extern float g_bouncer_debris_scale_2_l00 __attribute__((sda));
extern float g_bouncer_debris_scale_l00 __attribute__((sda));

/* Spawns a piece of debris at the position with the given velocity, a random spin and a
   scale that depends on the flag. */
DebrisObject *bouncer_spawn_debris_object(VecQuad *position, VecQuad *velocity, int flag)
{
    Moby *object = CreateMoby(MOBY_CLASS_BOUNCING_SHOT);
    if (object != 0) {
        DebrisState *state;
        float spin;
        object->flags |= 0x100;
        object->state = 0;
        state = object->pvars;
        object->draw_dist = 255;
        object->update_dist = 255;
        qcopy(object->position, position);
        qcopy(&state->velocity, velocity);
        state->bounced = flag;
        state->age = 0;
        state->life = 15;
        object->rot[0] = math_random_angle();
        object->rot[1] = math_random_angle();
        object->rot[2] = math_random_angle();
        euler_rotation_basis(object->rot_rows[0], object->rot);
        spin = math_random_float_range(PER_SEC(DEG(180)), PER_SEC(DEG(360)));
        math_build_axis_angle_quat(&state->spin, object->rot_rows[1], spin);
        if (flag) object->scale *= g_bouncer_debris_scale_2_l00;
        else object->scale *= g_bouncer_debris_scale_l00;
        state->shadow = part_alloc_effect_slot(object, 0, 1.0f, 1.0f, 1.0f);
        refresh_moby_spatial_bounds(object);
    }
    return object;
}
