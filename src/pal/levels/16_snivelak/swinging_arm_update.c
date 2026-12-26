#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/audio.h"

typedef struct { char *child; float velocity; } ChildMotion;

void swinging_l16_arm_update_pal(Moby *object)
{
    ChildMotion *vars = object->pvars;
    union { VecQuad q; float f[4]; } offset;
    if (vars == 0) {
        moby_init_child_from_parent(CreateMoby(0xe7f), object);
        DeleteMoby(object);
        return;
    }
    switch (object->state) {
    case 0: {
        float size;
        object->rot[0] = fast_subtract_rotations(object->rot[2], DEG(90));
        moby_init_child_from_parent((vars->child = CreateMoby(MOBY_CLASS_BLUE_SWINGSHOT_TARGET)), object);
        size = *(float *)(*(char **)(vars->child + 0x24) + 0x24);
        *(float *)(vars->child + 0x2c) = size + size;
        moby_set_state(object, 1, -1);
        break;
    }
    case 1:
        if (flag_is_third_pending_set((u8 *)vars->child)) {
            PlayMobySound(0, 0, object);
            moby_set_state(object, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending((u8 *)object)) PlayMobySound(0, 0, object);
        math_step_value_toward_target(object->rot, &vars->velocity, 0.0f, 0.000767945f, 251.32744f, 349.06592f);
        if (object->rot[0] <= 0.0f) {
            *&vars->velocity = 0.0f;
            PlayMobySound(1, 0, object);
            moby_set_state(object, 7, -1);
        }
        break;
    case 3:
        if (flag_set_first_pending((u8 *)object)) PlayMobySound(1, 0, object);
        math_step_value_toward_target(object->rot, &vars->velocity, DEG(25), PAL_ACCEL(DEG(1)), PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_SPEED(DEG_PER_SEC(3000)));
        if (DEG(25) <= object->rot[0]) {
            *&vars->velocity = 0.0f;
            moby_set_state(object, 4, -1);
        }
        break;
    case 4:
        math_step_value_toward_target(object->rot, &vars->velocity, 0.0f, PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_ACCEL(DEG(10)), PAL_SPEED(PER_SEC(DEG(10000))));
        if (object->rot[0] <= 0.0f) {
            *&vars->velocity = 0.0f;
            PlayMobySound(1, 0, object);
            moby_set_state(object, 5, -1);
        }
        break;
    case 5:
        if (flag_set_first_pending((u8 *)object)) PlayMobySound(1, 0, object);
        math_step_value_toward_target(object->rot, &vars->velocity, DEG_PER_SEC(900), PAL_ACCEL(DEG(1)), PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_SPEED(DEG_PER_SEC(3000)));
        if (DEG_PER_SEC(900) <= object->rot[0]) {
            *&vars->velocity = 0.0f;
            moby_set_state(object, 6, -1);
        }
        break;
    case 6:
        math_step_value_toward_target(object->rot, &vars->velocity, 0.0f, PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_ACCEL(DEG(10)), PAL_SPEED(PER_SEC(DEG(10000))));
        if (object->rot[0] <= 0.0f) {
            *&vars->velocity = 0.0f;
            PlayMobySound(1, 0, object);
            moby_set_state(object, 7, -1);
        }
        break;
    case 7:
        if (flag_set_first_pending((u8 *)object)) PlayMobySound(1, 0, object);
        math_step_value_toward_target(object->rot, &vars->velocity, DEG(5), PAL_ACCEL(DEG(1)), PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_SPEED(DEG_PER_SEC(3000)));
        if (DEG(5) <= object->rot[0]) {
            *&vars->velocity = 0.0f;
            moby_set_state(object, 8, -1);
        }
        break;
    case 8:
        math_step_value_toward_target(object->rot, &vars->velocity, 0.0f, PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_ACCEL(DEG(10)), PAL_SPEED(PER_SEC(DEG(10000))));
        if (object->rot[0] <= 0.0f) {
            *&vars->velocity = 0.0f;
            PlayMobySound(1, 0, object);
            moby_set_state(object, 9, -1);
        }
        break;
    case 9:
        if (flag_set_first_pending((u8 *)object)) PlayMobySound(1, 0, object);
        math_step_value_toward_target(object->rot, &vars->velocity, DEG(2), PAL_ACCEL(DEG(1)), PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_SPEED(DEG_PER_SEC(3000)));
        if (DEG(2) <= object->rot[0]) {
            *&vars->velocity = 0.0f;
            moby_set_state(object, 10, -1);
        }
        break;
    case 10:
        math_step_value_toward_target(object->rot, &vars->velocity, 0.0f, PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_ACCEL(DEG(10)), PAL_SPEED(PER_SEC(DEG(10000))));
        break;
    }
    vec_copy(vars->child + 0x10, object->position);
    offset.q = 0;
    offset.f[1] = 8.0f;
    offset.f[2] = -0.5f;
    matrix_mul_vec3(&offset, &offset, object->rot_rows);
    FastVecAdd(vars->child + 0x10, vars->child + 0x10, &offset);
}
