#include "common.h"
#include "structs/moby_blocks.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/particles.h"

#include "pvars/security_robot.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void arena_add_waiting_fighter(s32 a0, int a1);
extern void security_robot_destroy_held_item_pal(char *self, VecQuad *pos);
extern void part_spawn_masked_debris_pal(char *a0, int a1, void *a2, float f12, float f13, float f14,
                              float f15, int a3);
extern void moby_set_anim_type_three_pal(char *a0, int a1, int a2);
void security_robot_deactivate(char *a0);

/* security_robot_kill_pal, the PAL copy of security_robot_kill: the same C, where 1/60 and 0.05 become
   0.02 and 0.06 and the object's flag bit 0x1000 (halfword +0x34) is also cleared.
   The moby's death path: clears the spawn flags, hands the last position to the scene
   manager, resets the 0x2B0 rig and leaves the object in its dead state. */
void security_robot_kill_pal(Moby *object, int skip_anim, int deactivate_now)
{
    SecurityRobotVars *state = object->pvars;
    Manipulator *rig;
    VecQuad vector;
    float rig_scale;

    state->info.health = 0;
    if (state->alert_kind == 1)
        arena_add_waiting_fighter((s32)object->parent, 0xD98);
    state->alert_kind = 0;
    state->partner = 0;
    if (state->child != 0) {
        vector = *(VecQuad *)((char *)(long)state->child + 0x10);
        security_robot_destroy_held_item_pal(object, &vector);
    }
    if (state->part_2B0.attached == 0) {
        rig = &state->part_2B0;
        FastMemSet(rig, 0, 0x40);
        AttachManipulator(object, 3, rig);
        rig_scale = 1.0e-4f;
        state->part_2B0.scale_on = 1;
        state->part_2B0.scale.f[2] = rig_scale;
        state->part_2B0.scale.f[1] = rig_scale;
        state->part_2B0.scale.f[0] = rig_scale;
        vec_random_direction((char *)&vector, 0.020000001f, 0.060000002f);
        part_spawn_masked_debris_pal(object, 0x20, &vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    object->flags &= ~MOBY_IS_TARGET;
    object->collision = 0;
    if (skip_anim == 0)
        moby_set_anim_type_three_pal(object, 0, -1);
    if (deactivate_now == 0)
        part_queue_moby_for_glow(object, 0, security_robot_deactivate);
    else
        security_robot_deactivate(object);
}
