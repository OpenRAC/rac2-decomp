#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "structs/moby_blocks.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateCuboidTriggeredMobyVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ f32 start_position[4];
    /* 0x70 */ f32 start_rotation[4];
    /* 0x80 */ f32 half_move[4];
    /* 0x90 */ f32 turn_x;
    /* 0x94 */ f32 turn_y;
    /* 0x98 */ f32 turn_z;
    /* 0x9C */ u8 pad_9C[0x4];
    /* 0xA0 */ s32 cuboid_index;
    /* 0xA4 */ f32 move_frames;
    /* 0xA8 */ s32 stays_open;
    /* 0xAC */ f32 progress;
    /* 0xB0 */ s32 linked_moby;
    /* 0xB4 */ u8 pad_B4[0x4];
    /* 0xB8 */ s32 is_silent;
} UpdateCuboidTriggeredMobyVars;

extern Moby *g_moby_pool_start_alt __attribute__((sda));


/* Moves and rotates a moby between two poses while a cuboid trigger is occupied. */
void UpdateCuboidTriggeredMoby(Moby *moby)
{
    float oldPosition[4], oldRotation[4], offset[4], rotationMatrix[12];
    UpdateCuboidTriggeredMobyVars *vars = moby->pvars;

    qcopy_nc(oldPosition, moby->position);
    qcopy_nc(oldRotation, moby->rot);
    ++moby->state_time;
    switch (moby->state) {
    case 0:
        if ((unsigned short)((unsigned short)moby->oclass - 0xA6A) < 2 ||
            moby->oclass == MOBY_CLASS_CUBOID_TRIGGERED || moby->oclass == MOBY_CLASS_CUBOID_TRIGGERED_2)
            moby->flags |= 0x800;
        qcopy_nc(vars->start_position, moby->position);
        qcopy_nc(vars->start_rotation, moby->rot);
        vars->progress = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
            if (!vars->is_silent) PlayMobySound(0, 0, moby);
            moby_set_state(moby, 2, -1);
        }
        if (vars->linked_moby != -1) {
            Moby *other = &g_moby_pool_start_alt[vars->linked_moby];
            if (other && other->state != MOBY_FREE && other->state != MOBY_DELETED &&
                IsPointInCuboid(other->position, vars->cuboid_index)) {
                if (!vars->is_silent) PlayMobySound(0, 0, moby);
                moby_set_state(moby, 2, -1);
            }
        }

        break;
    case 2: {
        float t;

        vars->progress += 1.0f / vars->move_frames;
        if (vars->progress > 1.0f) vars->progress = 1.0f;
        else if (vars->progress < 0.0f) vars->progress = 0.0f;
        t = 1.0f - FastCos(vars->progress * PI);
        t *= 0.5f;
        FastVecScale(offset, vars->half_move, t);
        euler_rotation_basis(rotationMatrix, vars->start_rotation);
        matrix_mul_vec3(offset, offset, rotationMatrix);
        FastVecAdd(moby->position, vars->start_position, offset);
        moby->rot[2] = math_move_angle_toward_target(vars->start_rotation[2], FastAddRotations(vars->start_rotation[2], vars->turn_z), t);
        moby->rot[1] = math_move_angle_toward_target(vars->start_rotation[1], FastAddRotations(vars->start_rotation[1], vars->turn_y), t);
        moby->rot[0] = math_move_angle_toward_target(vars->start_rotation[0], FastAddRotations(vars->start_rotation[0], vars->turn_x), t);
        if (vars->progress >= 1.0f) moby_set_state(moby, 3, -1);

        break;
    }
    case 3:
        if (!vars->stays_open && !IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
            if (vars->linked_moby != -1) {
                Moby *other = &g_moby_pool_start_alt[vars->linked_moby];
                if (!other || other->state == MOBY_FREE || other->state == MOBY_DELETED ||
                    IsPointInCuboid(other->position, vars->cuboid_index))
                    break;
            }
            if (!vars->is_silent) PlayMobySound(0, 0, moby);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4: {
        float t;

        vars->progress -= 1.0f / vars->move_frames;
        if (vars->progress > 1.0f) vars->progress = 1.0f;
        else if (vars->progress < 0.0f) vars->progress = 0.0f;
        t = 1.0f - FastCos(vars->progress * PI);
        t *= 0.5f;
        FastVecScale(offset, vars->half_move, t);
        euler_rotation_basis(rotationMatrix, vars->start_rotation);
        matrix_mul_vec3(offset, offset, rotationMatrix);
        FastVecAdd(moby->position, vars->start_position, offset);
        moby->rot[2] = math_move_angle_toward_target(vars->start_rotation[2], FastAddRotations(vars->start_rotation[2], vars->turn_z), t);
        moby->rot[1] = math_move_angle_toward_target(vars->start_rotation[1], FastAddRotations(vars->start_rotation[1], vars->turn_y), t);
        moby->rot[0] = math_move_angle_toward_target(vars->start_rotation[0], FastAddRotations(vars->start_rotation[0], vars->turn_x), t);
        if (vars->progress >= 1.0f) moby_set_state(moby, 1, -1);

        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
            if (!vars->is_silent) PlayMobySound(0, 0, moby);
            moby_set_state(moby, 2, -1);
        }
        if (vars->linked_moby != -1) {
            Moby *other = &g_moby_pool_start_alt[vars->linked_moby];
            if (other && other->state != MOBY_FREE && other->state != MOBY_DELETED &&
                IsPointInCuboid(other->position, vars->cuboid_index)) {
                if (!vars->is_silent) PlayMobySound(0, 0, moby);
                moby_set_state(moby, 2, -1);
            }
        }

        break;
    }
    default:
        break;
    }
    moby->command = 0;
    if (vars->linked_moby != -1) {
        Moby *other = &g_moby_pool_start_alt[vars->linked_moby];
        if (!other || other->state == MOBY_FREE || other->state == MOBY_DELETED) vars->linked_moby = -1;
    }
    if (moby->state < 5) {
        FastVecSub(offset, moby->position, oldPosition);
        moby_ride_from_poses(&vars->ride, offset, oldRotation, moby->rot);
    }
}
