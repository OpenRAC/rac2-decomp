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

extern unsigned char g_hero_state_target_view[];

/* guards a fixed data block on an enable byte, takes one of two early exits (setting a pending word and a flag, or skipping), calls two leaves with a scaled value when a byte field matches a threshold word, then clears a byte pair of the block */
void cancel_hero_item_animation_pal(void)
{
    if (g_hero_state_target_view[8888] == 0)
        return;
    if (*(int *)(g_hero_state_target_view + 0xE98) != 0) {
        *(int *)(g_hero_state_target_view + 0xEA4) = 1;
    } else if (*(int *)(g_hero_state_target_view + 0x2294) == 0) {
        if (*(unsigned char *)(*(int *)(g_hero_state_target_view + 0x2290) + 67) == *(int *)(g_hero_state_target_view + 0x24B0)) {
            set_hero_animation(hero_get_weapon_or_form_id(0), 0, -2.0f);
        }
    }
    g_hero_state_target_view[8888] = 0;
    g_hero_state_target_view[8890] = 0;
}

typedef struct {
    char reserved00[5];
    unsigned char state;             
    char reserved06[2];
    float weight;
    char reserved0C[0x17];
    unsigned char animation;
    int reserved24;
    int loopCount;
    char reserved2C[0xC];
    unsigned char *firstMatrices;
    unsigned char *secondMatrices;
} HeldAnimationSlot;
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
        HeldAnimationSlot **slot = ((HeldAnimationSlot **)slotOwner->held_item_anim_blend) + i;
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
            if (slotOwner->state.control_mode == HERO_MODE_CROUCH)
                animation = definition->fire_anim_arms_crouch;
            if (animation != -1 && (*slot)->animation != animation) {
                slotOwner->item_hold_anim = animation;
                initialize_moby_animation_blend(slotOwner->moby, *slot, slotOwner->item_hold_anim, 0, 7, 1);
            }
        }
        current = ((HeldAnimationSlot **)slotOwner->held_item_anim_blend) + i;
        AdvanceAndDecodeAnimationFrames(g_hero.moby, *current);
        if (g_hero.item_anim_fade != 0) {
            if (g_hero.item_anim_fade == 2)
                ApproachValue(&(*current)->weight, 0.0f, PAL_SPEED(0.25f));
            else
                ApproachValue(&(*current)->weight, 0.0f, PAL_SPEED(0.07f));
            owner = &g_hero;
            if ((*slot)->weight != 0.0f)
                continue;
            release_moby_animation_slot(owner->moby, slot);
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
            vec_copy(g_hero.held_pose_rot, g_hero.motion.rot);
            g_hero.held_pose_rot[2] = fast_arc_tan(target->position[0] - g_hero.motion.pos[0],
                                                 target->position[1] - g_hero.motion.pos[1]);
            g_hero.held_pose_rot[1] = -g_hero.rail_pitch;
        } else {
            vec_copy(g_hero.held_pose_rot, g_hero.motion.rot);
            g_hero.held_pose_rot[2] = FastAddRotations(g_hero.rail_dir_yaw, g_hero.rail_lean);
            g_hero.held_pose_rot[1] = -g_hero.rail_pitch;
        }
        {
            char *basis = (char *)g_hero.basis;
            euler_rotation_basis(basis, basis + 0x40);
            vec_clear_128(basis + 0x30);
            *(float *)(basis + 0x30) = 1.0f;
            matrix_mul_vec3(basis + 0x30, basis + 0x30, basis);
        }
    } else {
        Moby *moby = g_hero.moby;
        Vec4 *basis = g_hero.basis;
        float *offset = g_hero.facing;
        basis[0].q = *(VecQuad *)moby->rot_rows[0];
        basis[1].q = *(VecQuad *)moby->rot_rows[1];
        basis[2].q = *(VecQuad *)moby->rot_rows[2];
        vec_clear_128(offset);
        g_hero.facing[0] = 1.0f;
        matrix_mul_vec3(offset, offset, basis);
        vec_copy(g_hero.held_pose_rot, g_hero.motion.rot);
        if (g_hero.gravity_mode == HERO_GRAVITY_WORLD_DOWN)
            g_hero.held_pose_rot[2] = FastAddRotations(g_hero.held_pose_rot[2], 0.0f);
    }
}
