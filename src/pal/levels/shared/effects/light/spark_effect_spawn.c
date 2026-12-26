#include "common.h"
#include "pal_units.h"
#include "game/collision.h"
#include "vector_math.h"
#include "structs/camera.h"

#include "structs/moby.h"
#include "structs/vector.h"
extern CameraSystem g_camera_l00_state;
typedef struct AttachedSpawnState {
    int life;
    int kind;
    char *parent;
} AttachedSpawnState;
extern VecQuad g_hero_l00_position;

/* Creates a spark effect object (moby class 5022) that can be attached to a parent. */
char *spark_effect_spawn_pal(VecQuad *position, int kind, char *parent)
{
    VecQuad direction[1], up[1];
    Moby *object = CreateMoby(0x139E /* moby class 5022 */);
    if (object != 0) {
        Moby *self = (Moby *)object;
        AttachedSpawnState *state = (AttachedSpawnState *)self->pvars;
        char *first = object->position;
        char *second;
        char *third;
        object->update_dist = 0xff;
        object->draw_dist = 0xff;
        object->state = 0;
        qcopy(first, position);
        object->position[3] = 1.0f;
        second = object->rot_rows;
        FastVecSub(direction, (char *)&g_camera_l00_state + 0x140, first);
        vec_scale_to_length(direction, direction, 1.0f);
        gravity_get_up_direction(first, (char *)up, 1);
        qcopy(second, direction);
        third = object->rot_rows[1];
        FastVecCross(third, second, up);
        vec_scale_to_length(third, third, 1.0f);
        FastVecCross(object->rot_rows[2], third, second);
        self->rot_rows[0][3] = self->rot_rows[1][3] = self->rot_rows[2][3] = 0.0f;
        state->life = 50;
        state->kind = kind;
        state->parent = parent;
    }
    return object;
}

extern unsigned char *part_l00_spawn_spinning_pal(void *, void *, int);
extern char g_default_vector[] __attribute__((sda));
extern void part_spawn_drifting_particles(char *);

/* Spawns 25 particles around the object, each drifting away from the camera at a random angle. */
void part_spawn_drifting_particles_pal(Moby *object)
{
    float spawn[8];
    float heading, angle, speed;
    float spread = 0.0f;
    int i;

    for (i = 24; i >= 0; i--) {
        heading = fast_arc_tan(g_camera_l00_state.pos[0] - object->position[0],
                                g_camera_l00_state.pos[1] - object->position[1]);
        speed = math_random_signed_float_range(1.0f, 2.0f);
        FloatToInt(speed);
        spawn[0] = object->position[0] + math_random_signed_float_range(-0.25f, 0.25f);
        spawn[1] = object->position[1] + math_random_signed_float_range(-0.25f, 0.25f);
        spawn[2] = object->position[2] + math_random_signed_float_range(-0.25f, 0.25f);
        spread = 0.0f;
        angle = FastAddRotations(heading, math_random_signed_float_range(spread, -DEG(90)));
        speed = 4.0f;
        spawn[4] = FastCos(angle) * PAL_SPEED(PER_SEC(1)) * speed;
        spawn[5] = FastSin(angle) * PAL_SPEED(PER_SEC(1)) * speed;
        spawn[6] = PAL_SPEED(0.075f);
        part_l00_spawn_spinning_pal(spawn, g_default_vector, 250);
    }
}
