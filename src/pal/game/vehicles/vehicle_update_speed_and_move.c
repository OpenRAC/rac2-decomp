#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct VehicleUpdateSpeedAndMoveVars {
    /* 0x00 */ u8 pad_00[0x58];
    /* 0x58 */ f32 speed;
} VehicleUpdateSpeedAndMoveVars;

extern float g_stick_length;
extern float g_stick_length_sda __attribute__((sda));
extern int g_vehicle_steer_active_flag;
extern float g_vehicle_steer_damping;
extern float g_vehicle_max_speed __attribute__((sda));
extern float math_fabs(float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void BuildObjectBasisVectors(void *);
extern void SweepMobyArcProbe_pal(void *);
extern void vehicle_settle_on_ground_pal(void *);

/* Steers and moves the ridden vehicle by the stick: updates its speed, moves it along its forward
   direction, and runs the ground probe and settle steps (PAL: 50 Hz rates). */
void vehicle_update_speed_and_move_pal(Moby *object)
{
    VehicleUpdateSpeedAndMoveVars *vars = object->pvars;
    float speed;
    int steering;
    char step[16];

    if (g_stick_length != 0.0f && g_vehicle_steer_active_flag != 0) {
        speed = vars->speed + g_stick_length * (0.010000001f);
        vars->speed = speed;
        if (math_fabs(speed) > g_vehicle_max_speed * (0.020000001f))
            vars->speed = g_vehicle_max_speed * g_stick_length_sda * (0.020000001f);
    } else {
        vars->speed = vars->speed * 0.85f;
    }

    steering = g_vehicle_steer_active_flag;
    speed = vars->speed * 25.0f;
    object->anim_speed = speed;
    if (steering == 0)
        object->anim_speed = speed + (g_vehicle_steer_damping + g_vehicle_steer_damping);

    vec_scale_to_length(step, object->rot_rows, vars->speed);
    FastVecAdd(object->position, object->position, step);
    BuildObjectBasisVectors(object);
    SweepMobyArcProbe_pal(object);
    vehicle_settle_on_ground_pal(object);
}
