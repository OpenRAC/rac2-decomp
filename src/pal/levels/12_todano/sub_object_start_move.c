#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"

#include "structs/moby.h"
#include "structs/hero.h"
extern s32 g_tourist_wait_counter __attribute__((sda));
extern void anim_start_blended_pal(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void part_spawn_explosion_with_sparks_pal(void *arg0, void *arg1, s32 arg2, f32 x, f32 y);

/* Arms the measured sub-object on the first entry. */
void sub_object_start_move_pal(Moby *object, u8 *source_obj, u8 *target_rot, s32 first_entry) {
    f32 move_vec[4];
    u16 old_flags;

    if (object->next_seq != 0xA)
        anim_start_blended_pal(object, 0xA, 0, 5);
    if (object->command != 8)
        moby_set_state(object, 8, 1);
    FastVecSub(move_vec, source_obj, object->position);
    vec_clamp_length(move_vec, PAL_SPEED(PER_SEC(10)));
    FastVecAdd(object->position, object->position, move_vec);
    StepAngleTowardTarget(&object->rot[2], 0, ((Moby *)target_rot)->bsphere[2], PAL_SPEED(PER_SEC(DEG(720))));
    if (first_entry != 0) {
        old_flags = object->flags;
        g_tourist_wait_counter = g_tourist_wait_counter + 1;
        object->collision = 0;
        object->flags = (old_flags | 0x41) & 0xEFFF;
        part_spawn_explosion_with_sparks_pal(object, object->position, -1, 1.0f, 0.0f);
        moby_set_state(object, 1, 0);
    }
}
