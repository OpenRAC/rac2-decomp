#include "common.h"
#include "structs/moby.h"
#include "pal_units.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/moby.h"
#include "globals/item_matrix_buffers.h"
#include "structs/held_animation_slot.h"

typedef struct {
    char reserved00[0x80];
    float position[4];
    Vec4 rotation;
    char reservedA0[0x64C - 0xA0];
    float railYaw, railPitch;
    char reserved654[0x6A0 - 0x654];
    float railLean;
    char reserved6A4[4];
    float *lookTarget;              /* a moby; its position is at word 4 */
    char reserved6AC[0x730 - 0x6AC];
    Vec4 basis[3];
    Vec4 facing;
    Vec4 pose;
    char reserved780[0xE98 - 0x780];
    HeldAnimationSlot *slots[2];
    char reservedEA0[4];
    int cancel;
    char reservedEA8[0x11A0 - 0xEA8];
    int idleTimer;
    char reserved11A4[0x2290 - 0x11A4];
    unsigned char *moby;
    char reserved2294[8];
    int controlMode;
    char reserved22A0[0x18];
    unsigned char active, reserved22B9, flags, dual;
    char reserved22BC[7];
    unsigned char transformed;
    char reserved22C4[0x24B0 - 0x22C4];
    int animation, item;
    char reserved24B8[0x34];
    short suppressed;
} HeldAnimationHero;

extern Hero g_hero_state_target_view;

/* guards a fixed data block on an enable byte, takes one of two early exits (setting a pending word and a flag, or skipping), calls two leaves with a scaled value when a byte field matches a threshold word, then clears a byte pair of the block */
void cancel_hero_item_animation_pal(void)
{
    if (g_hero_state_target_view.item_anim_active == 0)
        return;
    if (g_hero_state_target_view.held_item_anim_blend[0] != 0) {
        g_hero_state_target_view.item_anim_fade = 1;
    } else if (g_hero_state_target_view.state.current == 0) {
        if (g_hero_state_target_view.moby->next_seq == g_hero_state_target_view.item_hold_anim) {
            set_hero_animation(hero_get_idle_anim(0), 0, -2.0f);
        }
    }
    g_hero_state_target_view.item_anim_active = 0;
    g_hero_state_target_view.item_anim_held = 0;
}

extern ItemMatrixBuffers g_item_matrix_buffers[];

/* advances the held-item slots (following the item's held animation, fading the weight in, or out
 * after a cancel and releasing the slot at zero), then rebuilds the hero's held-pose basis: from
 * the rail angles or look target in control mode 15, otherwise from the moby's matrix */
void update_hero_held_items_and_orientation_pal(void)
{
    Hero *owner = &g_hero;
    int i;

    if (owner->item_anim_active != 0 && owner->item_anim_held != 0) {
        if (get_ammo(-1) == 0)
            cancel_hero_item_animation_pal();
    }
    for (i = 0; i < 2; i++) {
        Hero *slotOwner = &g_hero;
        HeldAnimationSlot **slot = (HeldAnimationSlot * *)&slotOwner->held_item_anim_blend[i];
        HeldAnimationSlot **current;
        int item, animation;

        if (*slot == 0)
            continue;
        (*slot)->firstMatrices = g_item_matrix_buffers[i].first;
        (*slot)->secondMatrices = g_item_matrix_buffers[i].second;
        item = hero_slot_item_id(0);
        if (item == slotOwner->item_anim_item_id) {
            WeaponRow *definition = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[item]].is_weapon;
            animation = definition->fire_anim_arms;
            if (slotOwner->state.control_mode == 12)
                animation = definition->fire_anim_arms_crouch;
            if (animation != -1 && (*slot)->animation != animation) {
                slotOwner->item_hold_anim = animation;
                initialize_moby_animation_blend((unsigned char *)slotOwner->moby, *slot, slotOwner->item_hold_anim, 0, 7, 1);
            }
        }
        current = (HeldAnimationSlot * *)&slotOwner->held_item_anim_blend[i];
        AdvanceAndDecodeAnimationFrames(g_hero.moby, *current);
        if (g_hero.item_anim_fade != 0) {
            if (g_hero.item_anim_fade == 2)
                ApproachValue(&(*current)->weight, PAL_SPEED(0.0f), PAL_SPEED(0.25f));
            else
                ApproachValue(&(*current)->weight, PAL_SPEED(0.0f), PAL_SPEED(0.07f));
            owner = &g_hero;
            if ((*slot)->weight != 0.0f)
                continue;
            release_moby_animation_slot((unsigned char *)owner->moby, slot);
            return;
        } else {
            ApproachValue(&(*current)->weight, 1.0f, PAL_SPEED(0.2f));
            if (((*current)->state & 2) == 0)
                continue;
            if (g_hero.item_anim_held == 0) {
                g_hero.item_anim_fade = 1;
                (*current)->loopCount = 0;
                g_hero.item_anim_active = 0;
                return;
            }
        }
    }
    if (g_hero.state.control_mode == HERO_MODE_GRIND) {
        Moby *target = g_hero.grind_look_moby;
        if ((float *)target != 0) {
            ((HeldAnimationHero *)&g_hero)->pose.q = (VecQuad)((HeldAnimationHero *)&g_hero)->rotation.q;
            g_hero.held_pose_rot[2] = fast_arc_tan(target->position[0] - g_hero.motion.pos[0],
                                                 target->position[1] - g_hero.motion.pos[1]);
            g_hero.held_pose_rot[1] = -g_hero.rail_pitch;
        } else {
            ((HeldAnimationHero *)&g_hero)->pose.q = (VecQuad)((HeldAnimationHero *)&g_hero)->rotation.q;
            g_hero.held_pose_rot[2] = FastAddRotations(g_hero.rail_dir_yaw, g_hero.rail_lean);
            g_hero.held_pose_rot[1] = -g_hero.rail_pitch;
        }
        {
            char *basis = (char *)g_hero.basis[0];
            euler_rotation_basis(basis, basis + 0x40);
            vec_clear_128(basis + 0x30);
            *(float *)(basis + 0x30) = 1.0f;
            matrix_mul_vec3(basis + 0x30, basis + 0x30, basis);
        }
    } else {
        Moby *moby = g_hero.moby;
        Vec4 *basis = g_hero.basis[0];
        float *offset = g_hero.facing;
        basis[0].q = *(VecQuad *)moby->rot_rows[0];
        basis[1].q = *(VecQuad *)moby->rot_rows[1];
        basis[2].q = *(VecQuad *)moby->rot_rows[2];
        vec_clear_128(offset);
        g_hero.facing[0] = 1.0f;
        matrix_mul_vec3(offset, offset, basis);
        ((HeldAnimationHero *)&g_hero)->pose.q = (VecQuad)((HeldAnimationHero *)&g_hero)->rotation.q;
        if (g_hero.gravity_mode == 0)
            g_hero.held_pose_rot[2] = FastAddRotations(g_hero.held_pose_rot[2], 0.0f);
    }
}
