#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SpringHolderVars {
    /* 0x00 */ u8 pad_00[0xE8];
    /* 0xE8 */ s32 unk_E8;
    /* 0xEC */ u8 pad_EC[0x4];
    /* 0xF0 */ void *contact;
    /* 0xF4 */ f32 unk_F4;
    /* 0xF8 */ f32 unk_F8;
    /* 0xFC */ f32 length;
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ s16 timer;
    /* 0x106 */ s16 unk_106;
    /* 0x108 */ s32 unk_108;
    /* 0x10C */ s32 unk_10C;
} SpringHolderVars;

extern void moby_set_state(char *, s32, s32);
extern void DeleteMoby(char *);
extern s32 PlayMobySound(s32, s32, char *);
extern void FastVecSub(char *, char *, char *);
extern f32 FastVecLength(char *);
extern void math_approach_target_with_braking(f32 *, f32, f32, f32, f32);
extern void FastVecAdd(char *, char *, char *);
extern s32 path_push_point_away(s32, char *, char *, f32);
extern void vec_clear_128(char *);
extern s32 FastDecTimer(void *);
extern s32 coll_test_point(char *, s32, char *, f32);

extern f32 g_spring_holder_params[];
extern f32 g_collision_hit_height[];
extern s32 g_pad_held_flags[];
extern f32 g_spring_holder_offset __attribute__((sda));
extern f32 g_spring_holder_decay_rate __attribute__((sda));
extern f32 g_spring_holder_length_limits[3] __attribute__((sda));
extern f32 g_spring_holder_min_height;
extern char *g_collision_hit_result[];
extern s32 CollLine(char *, char *, s32, char *, s32);
extern void AttachManipulator(char *, s32, char *);
extern void moby_start_fall_state(char *, char *);
extern void laser_bot_set_state_copy_vector(char *, char *);
extern float math_step_value_toward_target(f32 *, f32 *, f32, f32, f32, f32);
extern void held_platform_move_by_input(char *);
extern void moby_set_flag_bit(char *, s32);
extern f32 vec_distance_xy(char *, char *);
extern void vec_clamp_length(char *, f32);
extern f32 fast_vec_dist(char *, char *);
extern void object_store_mode_release(char *, s32);
extern void robot_set_speed_state(char *, char *);
extern void func_002A0F48(char *);

/* Updates the held object, vertical spring motion and three track scales. */
/* Per-frame update of moby class 2378: a platform that holds an object, bobs up and down on a spring and lowers it onto the ground or another moby. */
void spring_holder_update(Moby *moby)
{
    char buf[0x30] __attribute__((aligned(16)));
    SpringHolderVars *vars = moby->pvars;

    s32 i, landed;
    f32 height, distance, length;

    if (vars->contact) {
        *(s32 *)(((char *)vars->contact) + 0x98) = 0;
    }
    FastDecTimer(&vars->timer);
    switch (moby->state) {
    case 0:
        g_spring_holder_params[0] = -1.0f;
        moby->ray_collision = 1;
        moby->flags = (moby->flags | MOBY_NO_BOUNDS) & ~0x400;
        vars->unk_10C = 0;
        vars->unk_108 = -1;
        vec_clear_128((char *)vars + 0xE0);
        vars->unk_F8 = moby->position[2];
        qcopy(buf, moby->position);
        *(f32 *)(buf + 8) += 20.0f;
        qcopy(buf + 0x10, moby->position);
        *(f32 *)(buf + 0x18) += 1.0f;
        if (!CollLine(buf + 0x10, buf, 0, moby, 0)) {
            DeleteMoby(moby);
            return;
        }
        vars->unk_F4 = g_collision_hit_height[0];
        for (i = 0; i < 3; i++) {
            AttachManipulator(moby, i, (char *)vars + 0x20 + i * 0x40);
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
    case 2: {
        if (moby->state == 2) {
            if (g_pad_held_flags[0] & 0xE0) {
                if (vars->contact) {
                    switch (*(s16 *)((vars->contact) + 0xAA)) {
                    case 0xB85 /* moby class 2949 */:
                    case 0xCFC /* moby class 3324 */:
                        moby_start_fall_state(vars->contact, (char *)vars + 0xE0);
                        break;
                    case MOBY_CLASS_MEGACORP_LASER_BOT:
                        laser_bot_set_state_copy_vector(vars->contact, (char *)vars + 0xE0);
                        break;
                    }
                    *(s32 *)(((char *)vars->contact) + 0x98) =
                        *(s32 *)(*(char **)(((char *)vars->contact) + 0x24) + 0x10);
                    vars->timer = 30;
                    *(s32 *)&vars->contact = 0;
                    vars->unk_E8 = 0;
                } else if (!vars->timer && vars->length >= -1.5f) {
                    moby_set_state(moby, 3, -1);
                    break;
                }
            } else if (vars->unk_106) {
                vars->unk_106 = 0;
                moby->flags &= ~MOBY_HAS_SHADOW;
                moby_set_state(moby, 1, -1);
            }
        }
        math_approach_target_with_braking(&vars->unk_E8,
            vars->unk_F4 + g_spring_holder_offset - moby->position[2],
            0.0027777778f, 0.0027777778f, 0.16666667f);
        math_step_value_toward_target(&vars->length, &vars->unk_100,
            0.0f, 0.0027777778f, 0.0027777778f, 0.33333334f);
        held_platform_move_by_input(moby);
        break;
    }
    case 3: {
        Moby *contact;

        vars->unk_100 -= g_spring_holder_decay_rate * 0.00027777778f;
        vars->length += vars->unk_100;
        if (!vars->unk_10C) {
            PlayMobySound(1, 0, moby);
            vars->unk_10C = 1;
        }
        held_platform_move_by_input(moby);
        moby_transform_joint_to_world(moby, 2, buf);
        if (coll_test_point(buf, 0, moby, 1.0f) || vars->length < g_spring_holder_min_height) {
            contact = g_collision_hit_result[0];
            landed = 1;
            if (contact) {
                switch (contact->oclass) {
                case 0xB85 /* moby class 2949 */:
                    height = contact->position[2] + 2.7f;
                    if (height < *(f32 *)(buf + 8)) {
                        landed = 0;
                    } else {
                        vars->length += height - *(f32 *)(buf + 8);
                        vars->contact = contact;
                    }
                    break;
                case 0xCFC /* moby class 3324 */: {
                    f32 height = contact->position[2] + 2.7f;

                    if (height < *(f32 *)(buf + 8)) {
                        landed = 0;
                    } else {
                        vars->length += height - *(f32 *)(buf + 8);
                        if (contact->state < 2) {
                            vars->contact = contact;
                        }
                    }
                    break;
                }
                case MOBY_CLASS_MEGACORP_LASER_BOT:
                    height = contact->position[2] + 2.0f;
                    if (height < *(f32 *)(buf + 8)) {
                        landed = 0;
                    } else {
                        vars->length += height - *(f32 *)(buf + 8);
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
                vars->unk_100 = 0;
                vars->unk_10C = 0;
            }
        }
        break;
    }
    case 4: {
        f32 height, y;
        char *held = vars->contact;

        qcopy(buf, held + 0x10);
        switch (*(s16 *)(held + 0xAA)) {
        case 0xB85 /* moby class 2949 */:
            *(f32 *)(buf + 8) += 2.2f;
            break;
        case 0xCFC /* moby class 3324 */:
            height = 2.2f;
            y = *(f32 *)(buf + 8);
            goto add_height;
        case MOBY_CLASS_MEGACORP_LASER_BOT:
        default:
            y = *(f32 *)(buf + 8);
            height = 2.0f;
        add_height:
            *(f32 *)(buf + 8) = y + height;
            break;
        }
        moby_transform_joint_to_world(moby, 2, buf + 0x10);
        *(f32 *)(buf + 0x20) = FastVecLength((char *)vars + 0xE0);
        distance = vec_distance_xy(buf + 0x10, buf);
        math_approach_target_with_braking(&vars->unk_100, *(f32 *)(buf + 8) - *(f32 *)(buf + 0x18),
            0.0055555557f, 0.0055555557f, 0.16666667f);
        vars->length += vars->unk_100;
        math_approach_target_with_braking((f32 *)(buf + 0x20), distance, 0.0055555557f, 0.0055555557f, 0.16666667f);
        FastVecSub((char *)vars + 0xE0, buf, buf + 0x10);
        vars->unk_E8 = 0;
        vec_clamp_length((char *)vars + 0xE0, *(f32 *)(buf + 0x20));
        FastVecAdd(moby->position, moby->position, (char *)vars + 0xE0);
        path_push_point_away(*(s32 *)vars, moby->position, moby->position, 1.25f);
        if (fast_vec_dist(buf + 0x10, buf) < 0.01f) {
            moby_set_state(moby, 2, -1);
            vars->unk_E8 = 0;
            vars->unk_100 = 0;
            switch (*(s16 *)(((char *)vars->contact) + 0xAA)) {
            case 0xB85 /* moby class 2949 */:
            case 0xCFC /* moby class 3324 */:
                PlayMobySound(2, 0, moby);
                object_store_mode_release(vars->contact, (s32)moby);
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
        *(s32 *)(((char *)vars->contact) + 0x98) = *(s32 *)(*(char **)(((char *)vars->contact) + 0x24) + 0x10);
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
    func_002A0F48(moby);
    moby->bsphere[3] *= 4.0f;
}
