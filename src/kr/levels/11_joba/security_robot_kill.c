#include "common.h"
#include "structs/moby_blocks.h"
#include "units.h"
#include "pvars/security_robot.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/particles.h"

extern void arena_give_back_attack_turn_l11(Moby *a0, int a1);
extern void security_robot_destroy_held_item(char *self, VecQuad *pos);
extern void security_robot_deactivate(char *a0);
extern void part_spawn_masked_debris(char *a0, int a1, void *a2, float f12, float f13, float f14,
                        float f15, int a3);

/* Kills the security robot, then either resets it right away or schedules the reset. */
void security_robot_kill_kr(Moby *object, int skip_fade, int reset_now)
{
    SecurityRobotVars *state = object->pvars;
    Manipulator *rig;
    VecQuad burst_dir;
    float tiny;

    state->info.health = 0;
    if (state->fight_kind == 1)
        arena_give_back_attack_turn_l11(object->parent, 0xD98);
    state->fight_kind = 0;
    state->partner = 0;
    if (state->child != 0) {
        burst_dir = *(VecQuad *)((char *)(long)state->child + 0x10);
        security_robot_destroy_held_item(object, &burst_dir);
    }
    if (state->part_2B0.attached == 0) {
        rig = &state->part_2B0;
        FastMemSet(rig, 0, 0x40);
        AttachManipulator(object, 3, rig);
        tiny = 1.0e-4f;
        state->part_2B0.scale_on = 1;
        state->part_2B0.scale.f[2] = tiny;
        state->part_2B0.scale.f[1] = tiny;
        state->part_2B0.scale.f[0] = tiny;
        vec_random_direction((char *)&burst_dir, 1.0f / 60.0f, PER_SEC(3));
        part_spawn_masked_debris(object, 0x20, &burst_dir, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    object->collision = 0;
    object->flags &= ~MOBY_IS_TARGET;
    if (skip_fade == 0)
        moby_set_anim_type_three(object, 0, -1);
    if (reset_now == 0)
        part_queue_moby_for_glow(object, 0, security_robot_deactivate);
    else
        security_robot_deactivate(object);
}
