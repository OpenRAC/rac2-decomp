/* func_US2_L01_002C1D90, the USA v2.00 copy of func_L01_002C1A70: the same C, with three new tests of the
 * short at 0x1E0 that block the item actions (cases 10, the 12/15/17/31 group, and 53). */
#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef int Quadword __attribute__((mode(TI)));
/* A measured resident view, not a claim about the full allocation size. */
typedef struct ActionView {
    unsigned char gap0[0x80];
    float position[4];
    unsigned char gap90[0x8];
    float facing;
    unsigned char gap9C[0x44];
    float origin[4];
    unsigned char gapF0[0xC8];
    int transition_timer;
    unsigned char gap1BC[0x24];
    short item_block;
    unsigned char gap1E2[0x2E];
    unsigned long flags;
    unsigned char gap218[0x104];
    float height;
    unsigned char gap320[0x20];
    int platformMode;
    unsigned char gap344[0x4];
    short stance;
    unsigned char gap34A[0x152];
    unsigned char can_attack;
    unsigned char gap49D[0x1];
    unsigned char high_attack;
    unsigned char gap49F[0x35];
    int air_style;
    unsigned char gap4D8[0x54];
    unsigned char allow_action;
    unsigned char gap52D[0x67];
    int pending_attack;
    unsigned char gap598[0x28];
    char * target;
    float targetAngle;
    unsigned char gap5C8[0x124];
    int attack_block;
    unsigned char gap6F0[0x50C];
    short animation_index;
    unsigned char gap_bfe[0x2E];
    int animation_lock;
    unsigned char gapC30[0x8];
    float animation_frame;
    unsigned char gapC3C[0x5E4];
    char * action_object;
    unsigned char gap1224[0xC];
    unsigned int action_mask;
    unsigned char gap1234[0x6];
    unsigned char action_lock;
    unsigned char gap123B[0x5];
    int action_age;
    int action_mode;
    int request;
    unsigned char gap124C[0x24E];
    unsigned char attack_disabled;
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
    int queued_action;
    unsigned char gap22E8[0x1D0];
    float blend;
} ActionView;
typedef union ButtonPair {
    struct { unsigned int buffered; unsigned int pressed; } word;
    unsigned long both;
} ButtonPair;
typedef struct InputView {
    unsigned char prefix[0x1A0];
    ButtonPair buttons;
} InputView;
extern InputView g_pad_state;
extern unsigned char g_item_slot_to_record[];
extern unsigned char g_action_flag;
/* Four per-slot item ids (also read in src/game/particles/part_update_falling_drift.c); 0x001A739C is element 1. */
extern int g_menu_choice_table[] __attribute__((sda));
extern int g_hero_action_timer __attribute__((sda));
extern char g_hero_anim_timing_table[][44];
typedef struct ActionTableEntry {
    unsigned char prefix[0x14];
    int id;
    unsigned char suffix[0xC8];
} ActionTableEntry;
extern ActionTableEntry g_action_table[];
extern unsigned int PadPressedWithin(unsigned int, int, int *);
extern int moby_is_class_71(unsigned char *);
extern void hero_setup_attached_object_transform(void);
extern int SetHeroMoveState_us2(int, int);
extern int get_ammo(int);
extern int snd_play_from_class_bank(int, int, char *, int);
extern int PlayMobySound(int, int, char *);
extern char *SelectBestEligibleTarget(char *, int, int, float, float, float, float);
extern int CollLine(void *, void *, int, char *, void *);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern int FloatToInt(float);
extern int fast_dec_word_timer(int *);
extern void start_equipped_item_animation(void);

/* Field views retain the measured resident layout without asserting its extent. */

/* Equipped-item input for the current hero state, as in RAC1's
 * process_hero_item_action_input: starts the matching move and returns 1 when
 * the state timer was reset. */
int hero_process_item_action_input_us2(void)
{
    int request;
    int previous_timer;
    unsigned int mask;
    struct {
        Quadword position;
        int attack_buffered;
        int action_buffered;
        int wrench_buffered;
    } scratch;
    char *object;
    char *timing;
    int window;
    float angle;

    if (g_hero.item_use_locked && (g_hero.items[0].item_id != 10 || g_hero.magnet_mode != 1)) return 0;
    if (g_hero.vehicle_mode) return 0;
    if (!g_hero.items[0].moby) return 0;
    if (g_hero.items[0].thrown) return 0;
    if (g_hero.items[0].state != HERO_ITEM_READY) return 0;
    request = g_hero.items[0].item_id;
    mask = g_hero.items[0].button_mask;
    previous_timer = g_hero.state_timer;

    switch (request) {
    case 10:
        if (g_hero.on_slip_ground) break;
        if (!g_hero.move_lock_timer && (((ActionView *)&g_hero)->motion < 2 || (g_hero.state.control_mode == HERO_MODE_JUMP && g_hero.frames_since_landing))) {
            if (PadPressedWithin(mask, 10, &scratch.attack_buffered)) {
                object = g_hero.items[0].moby;
                if (!object) goto clear_pending;
                if (!moby_is_class_71((unsigned char *)object) || *(unsigned char *)(object + 0x20))
                    goto clear_pending;
                if ((g_pad_state.buttons.word.buffered & 8) ||
                    ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) && g_hero.state_timer > 20)) {
                    if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) && g_hero.state_timer > 20) {
                        hero_setup_attached_object_transform();
                        goto clear_pending;
                    }
                    SetHeroMoveState_us2(0x15, 1);
                } else {
                    SetHeroMoveState_us2(0x13, 1);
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
                        if (!g_hero.grab_rail_found && !g_hero.unk_594)
                            SetHeroMoveState_us2(0x14, 1);
                    } else {
                        SetHeroMoveState_us2(0x13, 1);
                    }
                    goto clear_pending;
                }
            }
            if (g_hero.state.control_mode == HERO_MODE_ATTACK) {
                timing = g_hero_anim_timing_table[g_hero.attack_record];
                if (g_hero.state.current == HERO_STATE_WRENCH_THROW && g_hero.state_timer > 30) {
                    if (g_hero.items[0].thrown) goto check_animation_lock;
                    if (g_hero.anim_changing) goto clear_pending;
                    if ((float)*(int *)(timing + 0x10) <= g_hero.anim_frame &&
                        (g_pad_state.buttons.word.buffered & 8) && PadPressedWithin(mask, 15, 0)) {
                        SetHeroMoveState_us2(0x15, 1);
                        goto complete;
                    }
                }
check_animation_lock:
                if (!g_hero.anim_changing) {
                    if (!g_hero.items[0].thrown) {
                        float frame = g_hero.anim_frame;
                        if ((float)*(int *)(timing + 0x10) <= frame) {
                            window = (FloatToInt(frame) - *(int *)(timing + 0xC)) * 2;
                            window = window > 0 ? window : 1;
                            if (PadPressedWithin(mask, window < 16 ? window : 15, 0)) {
                                if (g_pad_state.buttons.word.buffered & 8)
                                    SetHeroMoveState_us2(0x15, 1);
                                else
                                    SetHeroMoveState_us2(0x13, 1);
                                goto clear_pending;
                            }
                        }
                    }
                    goto clear_pending;
                }
            }
        }
clear_pending:
        g_hero.unk_594 = 0;
        break;

    case 22: case 65:
        if (g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON ||
            (((ActionView *)&g_hero)->motion > 1 && g_hero.state.control_mode != HERO_MODE_CROUCH && (g_hero.state.control_mode != HERO_MODE_JUMP || !g_hero.frames_since_landing)) ||
            (g_hero.selected_item[0] && g_hero.selected_item[0] != 22 && g_hero.selected_item[0] != 65)) break;
        if (!(g_pad_state.buttons.word.buffered & 0x20) || g_hero.items[0].ready_frames < 23) break;
        if (get_ammo(request)) {
            SetHeroMoveState_us2(0x83, 1);
            goto complete;
        }
        if (g_pad_state.buttons.word.pressed & 0x20)
            snd_play_from_class_bank(0, 0, g_hero.moby,
                         (g_action_table + g_item_slot_to_record[request])->id);
        break;

    case 46: {
        char *target;
        if (g_pad_state.buttons.word.pressed & mask) {
            if (g_hero.lock_moby) {
                g_hero.lock_moby = 0;
                break;
            }
            target = SelectBestEligibleTarget(&g_hero, 21, 0, 20.0f, g_hero.motion.rot[2],
                                      0.52359885f, 0.6981318f);
            g_hero.lock_moby = target;
            if (target) {
                qcopy(&scratch.position, target + 0x10);
                ((float *)&scratch.position)[2] += 0.5f;
                if (CollLine(&scratch.position, (g_hero.motion.body_center), 2, target, 0)) {
                    g_hero.lock_moby = 0;
                } else {
                    char *aim_target = g_hero.lock_moby;
                    angle = fast_arc_tan(g_hero.motion.pos[0] - *(float *)(aim_target + 0x10),
                                          g_hero.motion.pos[1] - *(float *)(aim_target + 0x14));
                    g_hero.lock_moby_yaw = fast_subtract_rotations(g_hero.lock_moby->rot[2], angle);
                }
            }
        }
        break;
    }

    case 12: case 15: case 17: case 31: {
        int action_age;
        int action_window;
        if (((g_hero.state.control_mode != HERO_MODE_IDLE || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) && g_hero.state.control_mode != HERO_MODE_RUN && g_hero.state.control_mode != HERO_MODE_CROUCH &&
             g_hero.state.control_mode != HERO_MODE_GLIDE && g_hero.state.control_mode != HERO_MODE_GRIND && (g_hero.state.control_mode != HERO_MODE_JUMP || !g_hero.jump_allows_items) &&
             (g_hero.state.current != HERO_STATE_GLOVE_THROW || !(g_hero.anim_frame > 55.0f))) || g_hero.item_anim_active ||
            g_hero.move_lock_timer) break;
        action_age = g_hero.items[0].ready_frames;
        action_window = action_age;
        if (action_age >= 7) action_window = 7;
        if (!PadPressedWithin(mask, action_window, &scratch.action_buffered) && !(g_pad_state.buttons.word.buffered & 0x20)) break;
        if (action_age < 23) break;
        if (get_ammo(-1)) {
            if (g_hero.state.control_mode == HERO_MODE_CROUCH || g_hero.state.control_mode == HERO_MODE_IDLE || g_hero.state.current == HERO_STATE_STOP ||
                (g_hero.state.control_mode == HERO_MODE_RUN && g_hero.stick_magnitude < 0.7f)) {
                SetHeroMoveState_us2(0x22, 1);
                goto complete;
            }
            start_equipped_item_animation();
        } else if (g_hero.items[0].moby && (g_pad_state.buttons.word.pressed & 0x20)) {
            PlayMobySound(0, 0, g_hero.items[0].moby);
        }
        break;
    }

    case 53: {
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

complete:
    if (g_hero.state_timer == previous_timer) {
        if (g_action_flag && g_menu_choice_table[1] == 0x36 &&
            g_hero.state.current != HERO_STATE_LOOK_WITH_WEAPON && g_hero.state.current != HERO_STATE_LOOK &&
            !(*(unsigned long *)&g_hero.ledge_ahead_timer & 0xFFFFFFFF00000000UL)) {
            fast_dec_word_timer(&g_hero_action_timer);
            if (g_hero_action_timer &&
                (((ActionView *)&g_hero)->motion < 2 || g_hero.state.control_mode == HERO_MODE_CROUCH || ((g_hero.state.control_mode == HERO_MODE_FALL || g_hero.state.control_mode == HERO_MODE_JUMP) && g_hero.grounded_frames)) &&
                (g_pad_state.buttons.both & 0x800000008UL) == 0x800000008UL)
                SetHeroMoveState_us2(0x7B, 1);
            if (g_pad_state.buttons.word.pressed & 8) g_hero_action_timer = 30;
        }
    }
    return g_hero.state_timer < previous_timer;
}
