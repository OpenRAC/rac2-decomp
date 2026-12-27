#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/audio.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/gameplay/gate_move_along_path.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0xC];
    /* 0x14 */ s32 unk_14;
} GateMoveAlongPathController;

extern Moby *g_moby_pool_start_l02;

/* Moves a gate along its path points toward the next point. Returns 0 while moving, 1 or 2 when
   it reaches the last point, and 3 when its controller is already finished. */
int gate_move_along_path_pal(Moby *object) {
    float delta[4];
    Gate2Vars *state = object->pvars;
    GateMoveAlongPathController *controller = state->controller;
    Moby *other = &g_moby_pool_start_l02[*(int *)state];
    if (controller->unk_04 == 0) {
        if (state->path_node == *((int *)state->path) - 1) {
            if (controller->unk_14) {
                controller->unk_04 = 1;
                *(int *)((state->controller) + 8) = 20;
                object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                other->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                {
                    char *linked = *(char **)((state->controller) + 0x1C);
                    qcopy(linked + 0xF0, other->rot);
                    euler_rotation_basis(linked + 0xC0, linked + 0xF0);
                }
                {
                    char *linked2 = *(char **)((state->controller) + 0x1C);
                    ((Moby *)linked2)->flags &= 0xFFBE;
                }
                snd_play_from_class_bank(3, 0, object, 0x896);
                return 2;
            }
            snd_play_from_class_bank(2, 0, object, 0x896);
            return 1;
        }
        if (state->unk_0C < 480.0f)
            state->speed += (0.03333f / state->speed) * PAL_SPEED(0.00016666666f);
        else
            state->speed += (0.03333f / state->speed) * PAL_SPEED(0.00008333333f);

        FastVecSub(delta, (float *)((state->path) + ((state->path_node << 4) + 0x20)), object->position);
        vec_scale_to_length(delta, delta, state->speed);
        FastVecAdd(object->position, object->position, delta);
        if (vec_distance_xy(object->position, (state->path) + ((state->path_node << 4) + 0x20)) <= state->speed * 0.88f)
            ++state->path_node;
    } else return 3;
    return 0;
}
