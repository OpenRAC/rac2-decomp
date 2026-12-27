/* ProcessHeroItemActionInput_us2, the USA v2.00 copy of ProcessHeroItemActionInput: the same C, with three new tests of the
 * short at 0x1E0 that block the item actions (cases 10, the 12/15/17/31 group, and 53). */
#include "common.h"
#include "units.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/collision.h"
#include "structs/pad.h"
#include "structs/hero_attack.h"
#include "structs/levels/process_hero_item_action_input.h"

typedef struct ActionView {
    unsigned char gap0[0x80];
    float position[4];
    unsigned char gap90[0x8];
    float facing;
    unsigned char gap9C[0x44];
    float origin[4];
    unsigned char gapF0[0xC8];
    int transitionTimer;
    unsigned char gap1BC[0x54];
    unsigned long flags;
    unsigned char gap218[0x104];
    float height;
    unsigned char gap320[0x20];
    int platformMode;
    unsigned char gap344[0x4];
    short stance;
    unsigned char gap34A[0x152];
    unsigned char canAttack;
    unsigned char gap49D[0x1];
    unsigned char highAttack;
    unsigned char gap49F[0x35];
    int airStyle;
    unsigned char gap4D8[0x54];
    unsigned char allowAction;
    unsigned char gap52D[0x67];
    int pendingAttack;
    unsigned char gap598[0x28];
    char * target;
    float targetAngle;
    unsigned char gap5C8[0x124];
    int attackBlock;
    unsigned char gap6F0[0x50C];
    short animationIndex;
    unsigned char gapBFE[0x2E];
    int animationLock;
    unsigned char gapC30[0x8];
    float animationFrame;
    unsigned char gapC3C[0x5E4];
    char * actionObject;
    unsigned char gap1224[0xC];
    unsigned int actionMask;
    unsigned char gap1234[0x6];
    unsigned char actionLock;
    unsigned char gap123B[0x5];
    int actionAge;
    int actionMode;
    int request;
    unsigned char gap124C[0x24E];
    unsigned char attackDisabled;
    unsigned char gap149B[0xDF5];
    char * object;
    int action;
    unsigned char gap2298[0x4];
    unsigned int motion;
    unsigned char gap22A0[0x14];
    unsigned char mode;
    unsigned char gap22B5[0x3];
    unsigned char busy;
    unsigned char gap22B9[0x3];
    unsigned char override;
    unsigned char gap22BD[0x27];
    int queuedAction;
    unsigned char gap22E8[0x1D0];
    float blend;
} ActionView;

/* A measured resident view, not a claim about the full allocation size. */
extern unsigned char g_has_charge_boots;
/* Four per-slot item ids (also read in src/game/particles/part_update_falling_drift.c); 0x001A739C is element 1. */
extern int g_chosen_items[] __attribute__((sda));
extern int g_hero_action_timer __attribute__((sda));
extern char g_hero_state_params_l01[][44];
extern WeaponRow g_weapon_table_l01[];
extern int SetHeroMoveState_us2(int, int);

/* Field views retain the measured resident layout without asserting its extent. */

/* Equipped-item input for the current hero state, as in RAC1's
 * process_hero_item_action_input: starts the matching move and returns 1 when
 * the state timer was reset. */
int ProcessHeroItemActionInput_us2(void)
{
    int request;
    int previous_timer;
    unsigned int mask;
    struct {
        VecQuad position;
        int attack_buffered;
        int action_buffered;
        int wrench_buffered;
    } scratch;
    Moby *object;
    HeroAttack *timing;
    int window;
    float angle;

    if (g_hero.item_use_locked && (g_hero.items[0].item_id != ITEM_WRENCH || g_hero.magnet_mode != 1)) return 0;
    if (g_hero.vehicle_mode) return 0;
    if (!g_hero.items[0].moby) return 0;
    if (g_hero.items[0].thrown) return 0;
    if (g_hero.items[0].state != HERO_ITEM_READY) return 0;
    request = g_hero.items[0].item_id;
    mask = g_hero.items[0].button_mask;
    previous_timer = g_hero.state_timer;

    switch (request) {
    case ITEM_WRENCH:
        if (g_hero.on_slip_ground) break;
        if (!g_hero.move_lock_timer && (((ActionView *)&g_hero)->motion < 2 || (g_hero.state.control_mode == HERO_MODE_JUMP && g_hero.frames_since_landing))) {
            if (PadPressedWithin(mask, 10, &scratch.attack_buffered)) {
                object = g_hero.items[0].moby;
                if (object && moby_is_wrench((unsigned char *)object) && !object->state) {
                    if ((g_pad_state.held & PAD_R1) ||
                        ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) && g_hero.state_timer > 20)) {
                        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) && g_hero.state_timer > 20) {
                            hero_setup_attached_object_transform();
                        } else {
                            SetHeroMoveState_us2(0x15, 1);
                        }
                    } else {
                        SetHeroMoveState_us2(0x13, 1);
                    }
                }
            }
        } else {
            if (g_hero.state.current == HERO_STATE_JUMP || g_hero.state.current == HERO_STATE_RUN_JUMP || g_hero.state.current == HERO_STATE_JUMP_137 || g_hero.state.current == HERO_STATE_PACK_GLIDE || g_hero.state.current == HERO_STATE_FALL ||
                (g_hero.state.current == HERO_STATE_DOUBLE_JUMP && g_hero.anim_frame > 32.0f) ||
                (g_hero.state.current == HERO_STATE_HIGH_JUMP && g_hero.high_jump_dir != 3 && g_hero.anim_frame > 18.0f) ||
                (g_hero.state.current == HERO_STATE_HIGH_JUMP && g_hero.high_jump_dir == 3 && g_hero.anim_frame > 20.0f) ||
                g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL || g_hero.state.current == HERO_STATE_WALL_JUMP) {
                if (g_hero.state_timer > 10) {
                    int air_window = 0xE;
                    if (g_hero.state.current == HERO_STATE_HIGH_JUMP || g_hero.state.current == HERO_STATE_DOUBLE_JUMP) air_window = 0x12;
                    if (!PadPressedWithin(mask, air_window, 0)) goto clear_pending;
                    if ((!g_hero.past_jump_apex && g_hero.ground_distance > 0.1f) ||
                        (g_hero.past_jump_apex && g_hero.ground_distance > 0.57f) ||
                        (g_hero.state.current == HERO_STATE_PACK_GLIDE && g_hero.ground_distance > 0.57f)) {
                        if (!g_hero.grab_rail_found && !g_hero.jump_blocks_grab)
                            SetHeroMoveState_us2(0x14, 1);
                    } else {
                        SetHeroMoveState_us2(0x13, 1);
                    }
                    goto clear_pending;
                }
            }
            if (g_hero.state.control_mode == HERO_MODE_ATTACK) {
                timing = &g_hero_state_params_l01[g_hero.attack_record];
                if (g_hero.state.current == HERO_STATE_WRENCH_THROW && g_hero.state_timer > 30) {
                    if (!g_hero.items[0].thrown) {
                        if (g_hero.anim_changing) goto clear_pending;
                        if ((float)timing->next_frame <= g_hero.anim_frame &&
                            (g_pad_state.held & PAD_R1) && PadPressedWithin(mask, 15, 0)) {
                            SetHeroMoveState_us2(0x15, 1);
                            break;
                        }
                    }
                }
                if (!g_hero.anim_changing) {
                    if (!g_hero.items[0].thrown) {
                        float frame = g_hero.anim_frame;
                        if ((float)timing->next_frame <= frame) {
                            window = (FloatToInt(frame) - timing->buffer_frame) * 2;
                            window = window > 0 ? window : 1;
                            if (PadPressedWithin(mask, window < 16 ? window : 15, 0)) {
                                if (g_pad_state.held & PAD_R1)
                                    SetHeroMoveState_us2(0x15, 1);
                                else
                                    SetHeroMoveState_us2(0x13, 1);
                            }
                        }
                    }
                }
            }
        }
clear_pending:
        g_hero.jump_blocks_grab = 0;
        break;

    case ITEM_CHOPPER: case 65:
        if (g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON ||
            (((ActionView *)&g_hero)->motion > 1 && g_hero.state.control_mode != HERO_MODE_CROUCH && (g_hero.state.control_mode != HERO_MODE_JUMP || !g_hero.frames_since_landing)) ||
            (g_hero.selected_item[0] && g_hero.selected_item[0] != ITEM_CHOPPER && g_hero.selected_item[0] != 65)) break;
        if (!(g_pad_state.held & PAD_CIRCLE) || g_hero.items[0].ready_frames < 23) break;
        if (get_ammo(request)) {
            SetHeroMoveState_us2(0x83, 1);
            break;
        }
        if (g_pad_state.pressed & PAD_CIRCLE)
            snd_play_from_class_bank(0, 0, g_hero.moby,
                         (&g_weapon_table_l01[g_item_slot_to_record[request]])->moby_class[0]);
        break;

    case ITEM_TRACTOR_BEAM: {
        char *target;
        if (g_pad_state.pressed & mask) {
            if (g_hero.lock_moby) {
                g_hero.lock_moby = 0;
                break;
            }
            target = SelectBestEligibleTarget(&g_hero, 21, 0, 20.0f, g_hero.motion.rot[2],
                                      DEG(30), DEG(40));
            g_hero.lock_moby = target;
            if (target) {
                qcopy(&scratch.position, target + 0x10);
                ((float *)&scratch.position)[2] += 0.5f;
                if (CollLine(&scratch.position, g_hero.motion.body_center, 2, target, 0)) {
                    g_hero.lock_moby = 0;
                } else {
                    Moby *aimTarget = g_hero.lock_moby;
                    angle = fast_arc_tan(g_hero.motion.pos[0] - aimTarget->position[0],
                                          g_hero.motion.pos[1] - aimTarget->position[1]);
                    g_hero.lock_moby_yaw = fast_subtract_rotations(g_hero.lock_moby->rot[2], angle);
                }
            }
        }
        break;
    }

    case ITEM_BOMB_GLOVE: case 15: case ITEM_DECOY_GLOVE: case ITEM_SYNTHENOID: {
        int action_age;
        int action_window;
        if (((g_hero.state.control_mode != HERO_MODE_IDLE || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) && g_hero.state.control_mode != HERO_MODE_RUN && g_hero.state.control_mode != HERO_MODE_CROUCH &&
             g_hero.state.control_mode != HERO_MODE_GLIDE && g_hero.state.control_mode != HERO_MODE_GRIND && (g_hero.state.control_mode != HERO_MODE_JUMP || !g_hero.jump_allows_items) &&
             (g_hero.state.current != HERO_STATE_GLOVE_THROW || !(g_hero.anim_frame > 55.0f))) || g_hero.item_anim_active ||
            g_hero.move_lock_timer) break;
        action_age = g_hero.items[0].ready_frames;
        action_window = action_age;
        if (action_age >= 7) action_window = 7;
        if (!PadPressedWithin(mask, action_window, &scratch.action_buffered) && !(g_pad_state.held & PAD_CIRCLE)) break;
        if (action_age < 23) break;
        if (get_ammo(-1)) {
            if (g_hero.state.control_mode == HERO_MODE_CROUCH || g_hero.state.control_mode == HERO_MODE_IDLE || g_hero.state.current == HERO_STATE_STOP ||
                (g_hero.state.control_mode == HERO_MODE_RUN && g_hero.stick_magnitude < 0.7f)) {
                SetHeroMoveState_us2(0x22, 1);
                break;
            }
            start_equipped_item_animation();
        } else if (g_hero.items[0].moby && (g_pad_state.pressed & PAD_CIRCLE)) {
            PlayMobySound(0, 0, g_hero.items[0].moby);
        }
        break;
    }

    case ITEM_WALLOPER: {
        int wrench_age;
        int wrench_window;
        if (g_hero.move_lock_timer) break;
        if (((ActionView *)&g_hero)->motion > 1 && (g_hero.state.control_mode != HERO_MODE_JUMP || !g_hero.frames_since_landing)) break;
        if (g_hero.state.current != HERO_STATE_LOOK) {
            wrench_age = g_hero.items[0].ready_frames;
            wrench_window = 10;
            if (wrench_age < 10) wrench_window = wrench_age;
            if (PadPressedWithin(mask, wrench_window, &scratch.wrench_buffered) && g_hero.items[0].moby) {
                SetHeroMoveState_us2(31, 1);
                if (g_hero.items[0].moby) PlayMobySound(0, 0, g_hero.items[0].moby);
            }
        }
        break;
    }
    }

    if (g_hero.state_timer == previous_timer) {
        if (g_has_charge_boots && g_chosen_items[1] == ITEM_CHARGE_BOOTS &&
            g_hero.state.current != HERO_STATE_LOOK_WITH_WEAPON && g_hero.state.current != HERO_STATE_LOOK &&
            !(*(unsigned long *)&g_hero.ledge_ahead_timer & 0xFFFFFFFF00000000UL)) {
            fast_dec_word_timer(&g_hero_action_timer);
            if (g_hero_action_timer &&
                (((ActionView *)&g_hero)->motion < 2 || g_hero.state.control_mode == HERO_MODE_CROUCH || ((g_hero.state.control_mode == HERO_MODE_FALL || g_hero.state.control_mode == HERO_MODE_JUMP) && g_hero.grounded_frames)) &&
                (((InputView *)&g_pad_state)->buttons.both & 0x800000008UL) == 0x800000008UL)
                SetHeroMoveState_us2(0x7B, 1);
            if (g_pad_state.pressed & PAD_R1) g_hero_action_timer = 30;
        }
    }
    return g_hero.state_timer < previous_timer;
}
