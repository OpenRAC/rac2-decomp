#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef int Quadword __attribute__((mode(TI)));
typedef struct {
    unsigned char pad_000[128];
    float position[4];
    unsigned char pad_090[8];
    float heading;
    unsigned char pad_09C[284];
    int frame;
    unsigned char pad_1BC[36];
    short attack_cooldown;
    unsigned char pad_1E2[36];
    short control_lock;
    unsigned char pad_208[8];
    u64 motion_flags;
    unsigned char pad_218[260];
    float movement;
    unsigned char pad_320[32];
    int action_ready;
    unsigned char pad_344[4];
    short special_ready;
    unsigned char pad_34A[4];
    short extended_range;
    unsigned char pad_350[332];
    unsigned char grounded;
    unsigned char pad_49D[1];
    unsigned char fast_attack;
    unsigned char pad_49F[53];
    int attack_mode;
    unsigned char pad_4D8[84];
    unsigned char alternate_ready;
    unsigned char pad_52D[103];
    int attack_pending;
    unsigned char pad_598[40];
    char *aim_target;
    float target_angle;
    unsigned char pad_5C8[292];
    int attack_blocked;
    unsigned char pad_6F0[952];
    int nearby_ready;
    unsigned char pad_AAC[24];
    float nearby_distance;
    unsigned char pad_AC8[16];
    float alternate_distance;
    unsigned char pad_ADC[2];
    short alternate_target_ready;
    unsigned char pad_AE0[52];
    int second_target_ready;
    unsigned char pad_B18[228];
    short animation_index;
    unsigned char pad_BFE[46];
    int attack_delay;
    unsigned char pad_C30[8];
    float animation_frame;
    unsigned char pad_C3C[1508];
    char *object;
    unsigned char pad_1224[12];
    u32 buttons;
    unsigned char pad_1234[6];
    unsigned char input_locked;
    unsigned char pad_123B[5];
    int input_window;
    int control_mode;
    int action;
    unsigned char pad_124C[590];
    unsigned char action_locked;
    unsigned char pad_149B[3573];
    char *owner;
    int mode;
    unsigned char pad_2298[4];
    u32 state;
    unsigned char pad_22A0[20];
    unsigned char disabled;
    unsigned char pad_22B5[3];
    unsigned char changing_weapon;
    unsigned char pad_22B9[3];
    unsigned char special_control;
    unsigned char pad_22BD[39];
    int pending_action;
    unsigned char pad_22E8[464];
    float transition_progress;
} HeroActionState;
typedef union {
    struct { u32 held, pressed; } word;
    u64 both;
} ButtonPair;
typedef struct {
    unsigned char prefix[0x1A0];
    ButtonPair buttons;
} InputState;
extern InputState g_pad_state;
extern unsigned char g_item_slot_to_record[];
extern u8 g_status_flag_b[0x40] __attribute__((sda));
extern unsigned int g_frame_counter[] __attribute__((sda));
extern int g_button_hold_timer __attribute__((sda));
typedef struct { char pad[12]; int first_frame, trigger_frame; char rest[24]; } AnimationRange;
extern AnimationRange g_hero_l00_action_table[];
typedef struct { char pad[20]; int sound; char rest[200]; } EffectDefinition;
extern EffectDefinition g_weapon_l00_table[];
extern int PadPressedWithin(u32, int, int *);
extern int moby_is_class_71(unsigned char *);
extern void hero_setup_attached_object_transform(void);
extern int FloatToInt(float);
extern s32 hero_l00_set_move_state_us2(int, int);
extern int get_ammo(int);
extern int snd_play_from_class_bank(int, int, char *, int);
extern char *SelectBestEligibleTarget(void *, int, int, float, float, float, float);
extern int CollLine(void *, void *, int, void *, void *);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern void hero_find_swingshot_node_in_front(void);
extern int hero_find_active_swingshot_node(void);
extern int hero_find_blue_swingshot_target(void);
extern void start_equipped_item_animation(void);
extern int PlayMobySound(int, int, char *);
extern int fast_dec_word_timer(int *);

/* Selects context-sensitive hero actions from buffered input and nearby targets.
 * RAC1's process_hero_equipped_item_input is the counterpart. */
int hero_select_context_action_us2(void)
{
    struct {
        Quadword point;
        int input_age, action_age, detach_age;
    } scratch;
    int previous_frame, state;
    u32 mask;


    if (g_hero.item_use_locked) {
        if (g_hero.items[0].item_id != 10)
            return 0;
        if (g_hero.magnet_mode != 1)
            return 0;
    }
    if (g_hero.vehicle_mode) return 0;
    if (!g_hero.items[0].moby) return 0;
    if (g_hero.items[0].thrown) return 0;
    if (g_hero.items[0].state != HERO_ITEM_READY) return 0;

    previous_frame = g_hero.state_timer;
    mask = g_hero.items[0].button_mask;
    state = g_hero.items[0].item_id;
    switch (state) {
    case 10: {
    int action, difference;
    int buffered_window;
    char *object;
    AnimationRange *range;
    float threshold, movement;
    if (g_hero.on_slip_ground) break;
    if (g_hero.move_lock_timer == 0 && (((HeroActionState *)&g_hero)->state < 2 || (g_hero.state.control_mode == HERO_MODE_JUMP && g_hero.frames_since_landing))) {
        if (PadPressedWithin(mask, 10, &scratch.input_age)) {
            object = g_hero.items[0].moby;
            if (!object) goto clear_action;
            if (!moby_is_class_71((unsigned char *)object) || *(unsigned char *)(object + 0x20))
                goto clear_action;
            if ((g_pad_state.buttons.word.held & 8) ||
                ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) && g_hero.state_timer >= 21)) {
                if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) && g_hero.state_timer >= 21)
                    hero_setup_attached_object_transform();
                else
                    hero_l00_set_move_state_us2(HERO_STATE_WRENCH_THROW, 1);
            } else {
                hero_l00_set_move_state_us2(HERO_STATE_WRENCH_COMBO, 1);
            }
            goto clear_action;
        }
        goto clear_action;
    }
    if (g_hero.state.current == HERO_STATE_JUMP || g_hero.state.current == HERO_STATE_RUN_JUMP || g_hero.state.current == HERO_STATE_JUMP_137 ||
        g_hero.state.current == HERO_STATE_PACK_GLIDE || g_hero.state.current == HERO_STATE_FALL ||
        (g_hero.state.current == HERO_STATE_DOUBLE_JUMP && g_hero.anim_frame > 32.0f))
        goto buffered_attack;
    if ((g_hero.state.current == HERO_STATE_HIGH_JUMP && g_hero.high_jump_dir != 3 && g_hero.anim_frame > 18.0f) ||
        (g_hero.state.current == HERO_STATE_HIGH_JUMP && g_hero.high_jump_dir == 3 && g_hero.anim_frame > 20.0f))
        goto buffered_attack;
    if (g_hero.state.current == HERO_STATE_GRAPPLE_SWING_FALL || g_hero.state.current == HERO_STATE_WALL_JUMP)
        goto buffered_attack;
    goto ranged_attack;

buffered_attack:
    if (g_hero.state_timer < 11) goto ranged_attack;
    buffered_window = 14;
    if (g_hero.state.current == HERO_STATE_HIGH_JUMP || g_hero.state.current == HERO_STATE_DOUBLE_JUMP)
        buffered_window = 18;
    if (!PadPressedWithin(mask, buffered_window, 0)) goto clear_action;
    if ((!g_hero.past_jump_apex && g_hero.ground_distance > 0.1f) ||
        (g_hero.past_jump_apex && g_hero.ground_distance > 0.57f) ||
        (g_hero.state.current == HERO_STATE_PACK_GLIDE && g_hero.ground_distance > 0.57f)) {
        if (g_hero.grab_rail_found || g_hero.unk_594) goto clear_action;
        hero_l00_set_move_state_us2(HERO_STATE_WRENCH_SLAM, 1);
    } else {
        hero_l00_set_move_state_us2(HERO_STATE_WRENCH_COMBO, 1);
    }
    goto clear_action;

ranged_attack:
    if (g_hero.state.control_mode == HERO_MODE_ATTACK) {
        range = &g_hero_l00_action_table[g_hero.attack_record];
        if (g_hero.state.current == HERO_STATE_WRENCH_THROW && g_hero.state_timer >= 31) {
            if (g_hero.items[0].thrown) goto check_attack_delay;
            if (g_hero.anim_changing) goto clear_action;
            if ((float)range->trigger_frame <= g_hero.anim_frame && (g_pad_state.buttons.word.held & 8) &&
                PadPressedWithin(mask, 15, 0)) {
                hero_l00_set_move_state_us2(HERO_STATE_WRENCH_THROW, 1);
                break;
            }
        }
check_attack_delay:
        if (!g_hero.anim_changing) {
            if (!g_hero.items[0].thrown) {
                float frame = g_hero.anim_frame;
                if (!((float)range->trigger_frame <= frame)) goto clear_action;
                difference = (FloatToInt(frame) - range->first_frame) * 2;
                action = difference > 0 ? difference : 1;
                action = action < 16 ? action : 15;
                if (PadPressedWithin(mask, action, 0)) {
                    if (g_pad_state.buttons.word.held & 8) {
                        hero_l00_set_move_state_us2(HERO_STATE_WRENCH_THROW, 1);
                        goto clear_action;
                    }
                    hero_l00_set_move_state_us2(HERO_STATE_WRENCH_COMBO, 1);
                }
            }
        }
    }
clear_action:
    g_hero.unk_594 = 0;
    break;

    }
    case 22:
    case 65:
    if (g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) break;
    if (!(((HeroActionState *)&g_hero)->state < 2 || g_hero.state.control_mode == HERO_MODE_CROUCH ||
          (g_hero.state.control_mode == HERO_MODE_JUMP && g_hero.frames_since_landing))) break;
    if (g_hero.selected_item[0] && g_hero.selected_item[0] != 22 && g_hero.selected_item[0] != 65)
        break;
    if (!(g_pad_state.buttons.word.held & 32) || g_hero.items[0].ready_frames < 23) break;
    if (get_ammo(state)) {
        hero_l00_set_move_state_us2(HERO_STATE_AIMED_ATTACK, 1);
        break;
    }
    if (g_pad_state.buttons.word.pressed & 32) {
        EffectDefinition *effect = &g_weapon_l00_table[g_item_slot_to_record[state]];
        snd_play_from_class_bank(0, 0, g_hero.moby, effect->sound);
    }
    break;

    case 46: {
    char *target;
    float direction;
    if (!(g_pad_state.buttons.word.pressed & mask)) break;
    if (g_hero.lock_moby) {
        g_hero.lock_moby = 0;
        break;
    }
    target = SelectBestEligibleTarget(((HeroActionState *)&g_hero), 21, 0, 20.0f, g_hero.motion.rot[2],
                              0.5235988497734069824f, 0.6981317996978759766f);
    g_hero.lock_moby = target;
    if (target) {
        qcopy(&scratch.point, target + 16);
        ((float *)&scratch.point)[2] += 0.5f;
        if (CollLine(&scratch.point, g_hero.motion.body_center, 2, target, 0))
            g_hero.lock_moby = 0;
        else {
            char *aim_target = g_hero.lock_moby;
            direction = fast_arc_tan(g_hero.motion.pos[0] - *(float *)(aim_target + 16),
                                     g_hero.motion.pos[1] - *(float *)(aim_target + 20));
            g_hero.lock_moby_yaw = fast_subtract_rotations(g_hero.lock_moby->rot[2], direction);
        }
    }
    break;

    }
    case 13: {
    int action;
    hero_find_swingshot_node_in_front();
    hero_find_active_swingshot_node();
    hero_find_blue_swingshot_target();
    action = g_hero.air_frames ? 8 : 5;
    if (g_hero.state.current == HERO_STATE_GRIND_JUMP) action = 11;
    if (g_hero.state.current == HERO_STATE_GRIND && (g_hero.swing_target_in_sight || g_hero.grapple_target_in_sight)) {
        if (PadPressedWithin(mask, action, 0) ||
            ((g_pad_state.buttons.word.held & mask) && g_hero.items[0].ready_frames >= 16)) {
            hero_l00_set_move_state_us2(HERO_STATE_GRIND_JUMP, 1);
            break;
        }
    }
    if (!(((HeroActionState *)&g_hero)->state < 2 || g_hero.state.control_mode == HERO_MODE_CROUCH || g_hero.state.control_mode == HERO_MODE_JUMP ||
          g_hero.state.control_mode == HERO_MODE_FALL || g_hero.state.control_mode == HERO_MODE_LEVITATOR || g_hero.state.control_mode == HERO_MODE_GLIDE ||
          (g_hero.state.current == HERO_STATE_GRIND_JUMP && g_hero.state_timer >= 6) || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON))
        break;
    if (!PadPressedWithin(mask, action, 0) &&
        (!(g_pad_state.buttons.word.held & mask) || g_hero.items[0].ready_frames < 16)) break;
    if (g_hero.swing_target_in_sight) {
        if (g_hero.grapple_target_in_sight) {
            if (g_hero.swing_target_dist < g_hero.grapple_target_dist) g_hero.grapple_target_in_sight = 0;
            else g_hero.swing_target_in_sight = 0;
        }
        if (g_hero.swing_target_in_sight && !g_hero.grapple_lockout_timer && g_hero.state.current != HERO_STATE_GRAPPLE_SWING) {
            hero_l00_set_move_state_us2(HERO_STATE_GRAPPLE_SWING, 1);
            break;
        }
    }
    if (g_hero.grapple_target_in_sight && !g_hero.grapple_lockout_timer) {
        hero_l00_set_move_state_us2(HERO_STATE_GRAPPLE_SHOOT, 1);
        break;
    }
    if (g_hero.pull_target_in_sight) {
        hero_l00_set_move_state_us2(HERO_STATE_PULL_SHOOT, 1);
        break;
    }
    break;

    }
    case 12:
    case 15:
    case 17:
    case 31: {
    int action, frame_window;
    if (!((g_hero.state.control_mode == HERO_MODE_IDLE && g_hero.state.current != HERO_STATE_LOOK_WITH_WEAPON) || g_hero.state.control_mode == HERO_MODE_RUN ||
          g_hero.state.control_mode == HERO_MODE_CROUCH || g_hero.state.control_mode == HERO_MODE_GLIDE || g_hero.state.control_mode == HERO_MODE_GRIND ||
          (g_hero.state.control_mode == HERO_MODE_JUMP && g_hero.jump_allows_items) ||
          (g_hero.state.current == HERO_STATE_GLOVE_THROW && g_hero.anim_frame > 55.0f))) break;
    if (g_hero.item_anim_active) break;
    if (g_hero.move_lock_timer) break;
    frame_window = g_hero.items[0].ready_frames;
    action = 7;
    if (frame_window < action) action = frame_window;
    if (!PadPressedWithin(mask, action, &scratch.action_age) && !(g_pad_state.buttons.word.held & 32)) break;
    if (frame_window < 23) break;
    if (get_ammo(-1)) {
        if (g_hero.state.control_mode == HERO_MODE_CROUCH || g_hero.state.control_mode == HERO_MODE_IDLE || g_hero.state.current == HERO_STATE_STOP ||
            (g_hero.state.control_mode == HERO_MODE_RUN && g_hero.stick_magnitude < 0.7f)) {
            hero_l00_set_move_state_us2(HERO_STATE_GLOVE_THROW, 1);
            break;
        }
        start_equipped_item_animation();
    } else if (g_hero.items[0].moby && (g_pad_state.buttons.word.pressed & 32))
        PlayMobySound(0, 0, g_hero.items[0].moby);
    break;

    }
    case 53: {
    int action, frame_window;
    if (g_hero.move_lock_timer) break;
    if (!(((HeroActionState *)&g_hero)->state < 2 || (g_hero.state.control_mode == HERO_MODE_JUMP && g_hero.frames_since_landing)))
        break;
    if (g_hero.state.current != HERO_STATE_LOOK) {
        frame_window = g_hero.items[0].ready_frames;
        action = 9;
        action = action < frame_window ? 10 : frame_window;
        if (!PadPressedWithin(mask, action, &scratch.detach_age)) break;
        if (g_hero.items[0].moby) {
            hero_l00_set_move_state_us2(HERO_STATE_WALLOPER_ATTACK, 1);
            if (g_hero.items[0].moby) PlayMobySound(0, 0, g_hero.items[0].moby);
        }
    }
    break;
    }
    }

    if (g_hero.state_timer == previous_frame && g_status_flag_b[0x26] && g_frame_counter[3] == 54 &&
        g_hero.state.current != HERO_STATE_LOOK_WITH_WEAPON && g_hero.state.current != HERO_STATE_LOOK &&
        (*(u64 *)&g_hero.ledge_ahead_timer & 0xffffffff00000000ULL) == 0) {
        fast_dec_word_timer(&g_button_hold_timer);
        if (g_button_hold_timer &&
            (((HeroActionState *)&g_hero)->state < 2 || g_hero.state.control_mode == HERO_MODE_CROUCH ||
             ((g_hero.state.control_mode == HERO_MODE_FALL || g_hero.state.control_mode == HERO_MODE_JUMP) && g_hero.grounded_frames)) &&
            (g_pad_state.buttons.both & 0x800000008ULL) == 0x800000008ULL)
            hero_l00_set_move_state_us2(HERO_STATE_CHARGE_BOOTS, 1);
        if (g_pad_state.buttons.word.pressed & 8) g_button_hold_timer = 30;
    }
    return g_hero.state_timer < previous_frame;
}
