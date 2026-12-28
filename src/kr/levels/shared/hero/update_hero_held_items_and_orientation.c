#include "common.h"
#include "enums/item_id.h"
#include "enums/hero_state.h"
#include "structs/moby.h"
#include "structs/weapon_row.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/moby.h"
#include "globals/item_matrix_buffers.h"
#include "structs/hero.h"
#include "structs/held_animation_slot.h"
extern Hero g_hero;
extern HeroEase g_hero_joint_eases[];

/* Hero held-item animation state (start_equipped_item_animation, func_KR_L00_002B38D8). Adapted from RAC1's
 * start_equipped_item_animation and func_KR_L00_002B38D8
 * (OpenRAC/rac1-decomp src/overlays/shared/hero_animation_slots.c at 9bf26d62, GPL-3.0; the
 * first credits Lombyte's ui_help_0020c758.c, FUN_L00_0020e4c8). The RAC2 offsets, item rules,
 * timings and matrix buffers are measured from the retail code. */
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
extern ItemMatrixBuffers g_item_matrix_buffers[];
/* What allocate_moby_animation_slot allocates for each of the two slots, addressed $gp-relative. */
extern int g_hero_item_anim_ids[2] __asm__("D_L00_001A7D00__gp") __attribute__((section(".sdata")));

/* advances the held-item slots (following the item's held animation, fading the weight in, or out
 * after a cancel and releasing the slot at zero), then rebuilds the hero's held-pose basis: from
 * the rail angles or look target in control mode 15, otherwise from the moby's matrix */
void update_hero_held_items_and_orientation_kr(void)
{
    Hero *owner = &g_hero;
    int i;

    if (owner->item_anim_active != 0 && owner->item_anim_held != 0) {
        if (get_ammo(-1) == 0)
            cancel_hero_item_animation();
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
                initialize_moby_animation_blend((unsigned char *)slotOwner->moby, *slot, slotOwner->item_hold_anim, 0, 8, 1);
            }
        }
        current = (HeldAnimationSlot * *)&slotOwner->held_item_anim_blend[i];
        AdvanceAndDecodeAnimationFrames(g_hero.moby, *current);
        if (g_hero.item_anim_fade != 0) {
            if (g_hero.item_anim_fade == 2)
                ApproachValue(&(*current)->weight, 0.0f, 0.25f);
            else
                ApproachValue(&(*current)->weight, 0.0f, 0.07f);
            owner = &g_hero;
            if ((*slot)->weight != 0.0f)
                continue;
            release_moby_animation_slot((unsigned char *)owner->moby, slot);
            return;
        } else {
            ApproachValue(&(*current)->weight, 1.0f, 0.2f);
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
        float tilt = 0.0f;
        Vec4 tilt_basis[3];
        Vec4 tilt_rot;

        basis[0].q = *(VecQuad *)moby->rot_rows[0];
        basis[1].q = *(VecQuad *)moby->rot_rows[1];
        basis[2].q = *(VecQuad *)moby->rot_rows[2];
        if (g_hero.locked_on == 0)
            tilt = FastAddRotations(g_hero_joint_eases[HERO_JOINT_HEAD_BASE].rot.f[2], g_hero_joint_eases[HERO_JOINT_NECK].rot.f[2]);
        qzero_nc(&tilt_rot);
        tilt_rot.f[2] = tilt;
        euler_rotation_basis(tilt_basis, &tilt_rot);
        {
            Vec4 *turned = g_hero.basis[0];
            float *facing = turned[3].f;

            multiply_matrix3x3(turned, turned, tilt_basis);
            vec_clear_128(facing);
            g_hero.facing[0] = 1.0f;
            matrix_mul_vec3(facing, facing, turned);
        }
        ((HeldAnimationHero *)&g_hero)->pose.q = (VecQuad)((HeldAnimationHero *)&g_hero)->rotation.q;
        if (g_hero.gravity_mode == 0)
            g_hero.held_pose_rot[2] = FastAddRotations(g_hero.held_pose_rot[2], tilt);
    }
}
