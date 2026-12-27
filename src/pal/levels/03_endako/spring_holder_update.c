#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "structs/pad.h"
#include "pvars/spring_holder.h"
#include "structs/moby.h"
#include "pal_frames.h"

extern f32 g_spring_holder_params[];
extern f32 g_spring_holder_offset __attribute__((sda));
extern f32 g_spring_holder_decay_rate __attribute__((sda));
extern f32 g_spring_holder_length_limits[3] __attribute__((sda));
extern f32 g_spring_holder_min_height;
extern CollisionHit g_collision_hit_l03;
extern void moby_start_fall_state(char *, char *);
extern void laser_bot_set_state_copy_vector(char *, char *);
extern void held_platform_move_by_input_pal(char *);
extern void object_store_mode_release(char *, Moby *);
extern void robot_set_speed_state(char *, char *);

/* Updates the held object, vertical spring motion and three track scales. */
void spring_holder_update_pal(Moby *moby)
{
    Vec4 hook __attribute__((aligned(16)));
    Vec4 rest __attribute__((aligned(16)));
    f32 speed;
    SpringHolderVars *vars = moby->pvars;

    s32 i, landed;
    f32 height, distance, length;

    if (vars->contact) {
        vars->contact->collision = 0;
    }
    FastDecTimer(&vars->timer);
    switch (moby->state) {
    case 0:
        g_spring_holder_params[0] = -1.0f;
        moby->ray_collision = 1;
        moby->flags = (moby->flags | MOBY_NO_BOUNDS) & ~0x400;
        vars->has_sound = 0;
        vars->slot = -1;
        vec_clear_128((char *)vars + 0xE0);
        vars->base_z = moby->position[2];
        qcopy(&hook, moby->position);
        hook.f[2] += 20.0f;
        qcopy(&rest, moby->position);
        rest.f[2] += 1.0f;
        if (!CollLine(&rest, &hook, 0, moby, 0)) {
            DeleteMoby(moby);
            return;
        }
        vars->hang_z = g_collision_hit_l03.point.f[2];
        for (i = 0; i < 3; i++) {
            AttachManipulator(moby, i, (char *)vars + 0x20 + i * 0x40);
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
    case 2: {
        if (moby->state == 2) {
            if (g_pad_state.pressed & (PAD_CIRCLE | PAD_CROSS | PAD_SQUARE)) {
                if (vars->contact) {
                    switch (vars->contact->oclass) {
                    case MOBY_CLASS_EXPLOSIVE_CRATE_3:
                    case MOBY_CLASS_EXPLOSIVE_CRATE_4:
                        moby_start_fall_state(vars->contact, (char *)vars + 0xE0);
                        break;
                    case MOBY_CLASS_MEGACORP_LASER_BOT:
                        laser_bot_set_state_copy_vector(vars->contact, (char *)vars + 0xE0);
                        break;
                    }
                    vars->contact->collision =
                        vars->contact->pclass->collision;
                    vars->timer = PAL_FRAMES(30);
                    vars->contact = 0;
                    vars->velocity = 0;
                } else if (!vars->timer && vars->length >= -1.5f) {
                    moby_set_state(moby, 3, -1);
                    break;
                }
            } else if (vars->was_released) {
                vars->was_released = 0;
                moby->flags &= ~MOBY_HAS_SHADOW;
                moby_set_state(moby, 1, -1);
            }
        }
        math_approach_target_with_braking(&vars->velocity,
            vars->hang_z + g_spring_holder_offset - moby->position[2],
            PAL_ACCEL(PER_SEC_SQ(10)), PAL_ACCEL(PER_SEC_SQ(10)), PAL_SPEED(PER_SEC(10)));
        math_step_value_toward_target(&vars->length, &vars->stretch_speed,
            PAL_SPEED(0.0f), PAL_ACCEL(PER_SEC_SQ(10)), PAL_ACCEL(PER_SEC_SQ(10)), PAL_SPEED(PER_SEC(20)));
        held_platform_move_by_input_pal(moby);
        break;
    }
    case 3: {
        Moby *contact;

        vars->stretch_speed -= g_spring_holder_decay_rate * PAL_ACCEL(PER_SEC_SQ(1));
        vars->length += vars->stretch_speed;
        if (!vars->has_sound) {
            PlayMobySound(1, 0, moby);
            vars->has_sound = 1;
        }
        held_platform_move_by_input_pal(moby);
        moby_transform_joint_to_world(moby, 2, &hook);
        if (coll_test_point(&hook, 0, moby, 1.0f) || vars->length < g_spring_holder_min_height) {
            contact = g_collision_hit_l03.moby;
            landed = 1;
            if (contact) {
                switch (contact->oclass) {
                case MOBY_CLASS_EXPLOSIVE_CRATE_3:
                    height = contact->position[2] + 2.7f;
                    if (height < hook.f[2]) {
                        landed = 0;
                    } else {
                        vars->length += height - hook.f[2];
                        vars->contact = contact;
                    }
                    break;
                case MOBY_CLASS_EXPLOSIVE_CRATE_4: {
                    f32 height = contact->position[2] + 2.7f;

                    if (height < hook.f[2]) {
                        landed = 0;
                    } else {
                        vars->length += height - hook.f[2];
                        if (contact->state < 2) {
                            vars->contact = contact;
                        }
                    }
                    break;
                }
                case MOBY_CLASS_MEGACORP_LASER_BOT:
                    height = contact->position[2] + 2.0f;
                    if (height < hook.f[2]) {
                        landed = 0;
                    } else {
                        vars->length += height - hook.f[2];
                        moby_set_flag_bit(contact, 1);
                        vars->contact = contact;
                    }
                    break;
                }
            }
            if (landed) {
                if (vars->contact) {
                    moby_set_state(moby, 4, -1);
                } else {
                    moby_set_state(moby, 2, -1);
                }
                vars->stretch_speed = 0;
                vars->has_sound = 0;
            }
        }
        break;
    }
    case 4: {
        f32 height, y;
        Moby *held = vars->contact;

        qcopy(&hook, held->position);
        switch (held->oclass) {
        case MOBY_CLASS_EXPLOSIVE_CRATE_3:
            hook.f[2] += 2.2f;
            break;
        case MOBY_CLASS_EXPLOSIVE_CRATE_4:
            height = 2.2f;
            y = hook.f[2];
            goto add_height;
        case MOBY_CLASS_MEGACORP_LASER_BOT:
        default:
            y = hook.f[2];
            height = 2.0f;
        add_height:
            hook.f[2] = y + height;
            break;
        }
        moby_transform_joint_to_world(moby, 2, &rest);
        speed = FastVecLength((char *)vars + 0xE0);
        distance = vec_distance_xy(&rest, &hook);
        math_approach_target_with_braking(&vars->stretch_speed, hook.f[2] - rest.f[2],
            PAL_ACCEL(PER_SEC_SQ(20)), PAL_ACCEL(PER_SEC_SQ(20)), PAL_SPEED(PER_SEC(10)));
        vars->length += vars->stretch_speed;
        math_approach_target_with_braking(&speed, distance, PAL_ACCEL(PER_SEC_SQ(20)), PAL_ACCEL(PER_SEC_SQ(20)), PAL_SPEED(PER_SEC(10)));
        FastVecSub((char *)vars + 0xE0, &hook, &rest);
        vars->velocity = 0;
        vec_clamp_length((char *)vars + 0xE0, speed);
        FastVecAdd(moby->position, moby->position, (char *)vars + 0xE0);
        path_push_point_away(vars->wall_path, moby->position, moby->position, 1.25f);
        if (fast_vec_dist(&rest, &hook) < 0.01f) {
            moby_set_state(moby, 2, -1);
            vars->velocity = 0;
            vars->stretch_speed = 0;
            switch (vars->contact->oclass) {
            case MOBY_CLASS_EXPLOSIVE_CRATE_3:
            case MOBY_CLASS_EXPLOSIVE_CRATE_4:
                PlayMobySound(2, 0, moby);
                object_store_mode_release(vars->contact, moby);
                break;
            case MOBY_CLASS_MEGACORP_LASER_BOT:
                PlayMobySound(2, 0, moby);
                robot_set_speed_state(vars->contact, moby);
                break;
            }
        }
        break;
    }
    }
    if (vars->contact) {
        vars->contact->collision = vars->contact->pclass->collision;
    }
    {
        s32 j;

        for (j = 0; j < 3; j++) {
            length = vars->length;
            if (length < g_spring_holder_length_limits[j]) {
                length = g_spring_holder_length_limits[j];
            }
            *(f32 *)((char *)vars + 0x58 + j * 0x40) = length * 1024.0f / moby->scale;
        }
    }
    refresh_moby_spatial_bounds(moby);
    moby->bsphere[3] *= 4.0f;
}
