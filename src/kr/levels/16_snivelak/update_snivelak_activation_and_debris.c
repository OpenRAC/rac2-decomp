#include "common.h"
#include "moby_classes.h"
#include "structs/vector.h"
#include "units.h"
#include "pvars/snivelak_activation.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "structs/dispatch_context.h"

extern void SetDeathBits_kr(struct Moby *moby, int flags, int);
extern int moby_anim_passes_kr(struct Moby *moby, float mark);

/* Preserve the observed integer/FP argument banks and the dispatcher's 64-bit flags. */
extern void small_enemy_part_update(u8 *), turret_aim_at_hero_l16(u8 *), EmitSnivelakBoneParticles(u8 *);
extern char *part_spawn_flash_l13(void *, int, int, int, int, int, int, int, float, int, int);
extern u8 *snivelak_spawn_spark_projectile(void *, void *, void *, int, float);
extern Vec4 g_zero_vector_l16 __attribute__((sda));
/* Partial view of the shared effect controls: retail forms this base once. */
extern struct {
    u8 pad000[0x160];
    float strength;
    u8 pad164[4];
    int duration, timer;
    u8 pad170[0x10];
    float damping;
    u8 pad184[4];
    int lifetime;
} D_L16_001B99C0;

/* Updates the object's activation states, death debris and timed aiming sequence. */
void UpdateSnivelakActivationAndDebris_kr(Moby *moby)
{
    SnivelakActivationVars *state = moby->pvars;
    float velocity[4] __attribute__((aligned(16)));
    float aim[4] __attribute__((aligned(16)));
    u64 flags;
    Moby *child;
    int i;
    small_enemy_part_update(moby);
    switch (moby->behavior) {
    case 0:
        state->timer = math_random_int_below(30);
        if (state->sees_target == 1 && FastDecTimer((short *)&state->timer)) {
            if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 10);
            moby_set_state(moby, 3, 2);
            break;
        }
        if (state->was_hit) {
            moby_set_state(moby, 2, 1);
            state->was_hit = 0;
            if (state->call_delay < 300)
                state->call_delay = math_random_int_range(480, 600);
        }
        break;
    case 1:
        if (state->sees_target_2 != 1 && state->sees_target != 1)
            break;
        moby_set_state(moby, 3, 2);
        break;
    case 2:
        if (state->sees_target == 1) break;
        if (state->sees_target_2 == 1) break;
        moby_set_state(moby, 2, 1);
        state->call_delay = math_random_int_range(580, 600);
        break;
    case 3:
        flags = moby_update_hit_reaction(moby, (DispatchContext *)&state->reaction.fade.timer);
        if ((flags & 1UL) == 1UL) {
            for (i = 0; i < 4; i++) {
                vec_random_direction(velocity, PER_SEC(8), PER_SEC(12));
                velocity[2] = math_fabs(velocity[2]);
                velocity[2] *= 1.5f;
                FastVecAdd(velocity, velocity, &g_zero_vector_l16);
                child = cam_moby_create(moby, 1, moby->oclass, i,
                    moby->position, moby->rot, velocity, 255, 30.0f, 15.0f);
                child->update = moby_fade_out_update;
            }
            child = CreateMoby(MOBY_CLASS_SNIVELAK_REMAINS);
            moby_init_child_from_parent(child, moby);
            child->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
            moby_copy_hero_light(child);
            part_spawn_flash_l13(moby->position, 0, 45, 40, 40, 40, 45, 1, 1.0f, 1, 1);
            g_camera_l16.lifetime = 90;
            g_camera_l16.strength = 0.2f;
            g_camera_l16.duration = 60;
            g_camera_l16.damping = 0.1f;
            g_camera_l16.timer = 0;
            velocity[0] = math_random_signed_float_range(0.5f, 4.0f) * PER_SEC(1);
            velocity[1] = math_random_signed_float_range(0.0f, 4.0f) * PER_SEC(1);
            velocity[2] = math_random_float_range(7.0f, 9.0f) * PER_SEC(1);
            velocity[2] = math_fabs(velocity[2]);
            velocity[2] *= 3.0f;
            FastVecAdd(velocity, velocity, &g_zero_vector_l16);
            child = cam_moby_create(moby, 3, 0xecb, 0, moby->position,
                moby->rot, velocity, 255, 180.0f, 25.0f);
            moby_copy_hero_light(child);
            SetDeathBits_kr(moby, 0, 3);
            DeleteMoby(moby);
            return;
        }
        if ((flags & 2UL) == 2UL) {
            if (state->sees_target == 1 || state->sees_target_2 == 1) {
                if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 10);
                moby_set_state(moby, 3, 2);
            } else {
                moby_set_state(moby, 2, 1);
                state->call_delay = math_random_int_range(580, 600);
            }
        }
        break;
    }
    switch (moby->state) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        if (moby_anim_passes_kr(moby, 1.0f)) {
            moby_transform_joint_to_world(moby, 2, velocity);
            FastVecSub(aim, state->aim.position, velocity);
            vec_scale_to_length(aim, aim, PER_SEC(25));
            snivelak_spawn_spark_projectile(moby, aim, velocity, 0, 2.0f);
        }
        if (state->path != -1)
            path_check_entry_for_moby(moby, state->path);
        if (moby->state_time > 180) {
            if (moby->next_seq) anim_start_blended(moby, 0, 0, 10);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (state->path != -1)
            path_check_entry_for_moby(moby, state->path);
        if (moby->state_time > 180) {
            if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 10);
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    turret_aim_at_hero_l16(moby);
    EmitSnivelakBoneParticles(moby);
}
