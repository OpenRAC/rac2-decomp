#include "common.h"
#include "pvars/timed_ground_actor.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"

extern float g_stick_length;
extern float g_stick_length_sda __attribute__((sda));
extern int g_vehicle_steer_active_flag;
extern float g_vehicle_steer_damping;
extern float g_vehicle_max_speed __attribute__((sda));
extern void SweepMobyArcProbe_pal(void *);
extern void vehicle_settle_on_ground_pal(void *);

/* Steers and moves the ridden vehicle by the stick: updates its speed, moves it along its forward
   direction, and runs the ground probe and settle steps (PAL: 50 Hz rates). */
void vehicle_update_speed_and_move_pal(Moby *object)
{
    TimedGroundActorVars *data = object->pvars;
    float value;
    int flag;
    char buffer[16];

    if (g_stick_length != 0.0f && g_vehicle_steer_active_flag != 0) {
        value = data->radius_58 + g_stick_length * (0.010000001f);
        data->radius_58 = value;
        if (math_fabs(value) > g_vehicle_max_speed * (0.020000001f))
            data->radius_58 = g_vehicle_max_speed * g_stick_length_sda * (0.020000001f);
    } else {
        data->radius_58 = data->radius_58 * 0.85f;
    }

    flag = g_vehicle_steer_active_flag;
    value = data->radius_58 * 25.0f;
    object->anim_speed = value;
    if (flag == 0)
        object->anim_speed = value + (g_vehicle_steer_damping + g_vehicle_steer_damping);

    vec_scale_to_length(buffer, object->rot_rows, data->radius_58);
    FastVecAdd(object->position, object->position, buffer);
    BuildObjectBasisVectors(object);
    SweepMobyArcProbe_pal(object);
    vehicle_settle_on_ground_pal(object);
}
