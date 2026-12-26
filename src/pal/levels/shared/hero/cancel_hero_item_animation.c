#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"





extern int hero_get_weapon_or_form_id(void *p);
extern void set_hero_animation(void *a, void *b, float f);
extern unsigned char g_hero_state_target_view[];

/* guards a fixed data block on an enable byte, takes one of two early exits (setting a pending word and a flag, or skipping), calls two leaves with a scaled value when a byte field matches a threshold word, then clears a byte pair of the block */
void cancel_hero_item_animation_pal(void)
{
    if (g_hero_state_target_view[8888] == 0)
        return;
    if (*(int *)(g_hero_state_target_view + 3736) != 0) {
        *(int *)(g_hero_state_target_view + 3748) = 1;
    } else if (*(int *)(g_hero_state_target_view + 8852) == 0) {
        if (*(unsigned char *)(*(int *)(g_hero_state_target_view + 8848) + 67) == *(int *)(g_hero_state_target_view + 9392)) {
            set_hero_animation(hero_get_weapon_or_form_id(0), 0, -2.0f);
        }
    }
    g_hero_state_target_view[8888] = 0;
    g_hero_state_target_view[8890] = 0;
}

typedef int HeldQuad __attribute__((mode(TI)));
typedef union {
    HeldQuad q;
    float f[4];
} HeldVector;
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
typedef struct {
    char reserved00[0x1C];
    int category;
    char reserved20[8];
    int primaryAnimation, heldAnimation, alternateAnimation, flags;
    char reserved38[0xA8];
} HeldAnimationItem;
typedef struct {
    unsigned char first[0x600];
    unsigned char second[0x600];
} HeldMatrixBuffers;
extern unsigned char g_item_slot_to_record[];
extern HeldAnimationItem g_weapon_l00_table[];
extern HeldMatrixBuffers g_item_matrix_buffers[];
extern int hero_slot_item_id(int);
extern int get_ammo(int);
extern float ApproachValue(float *, float, float);
extern float fast_arc_tan(float, float);
extern float FastAddRotations(float, float);
extern void euler_rotation_basis(void *, void *);
extern void vec_clear_128(void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void release_moby_animation_slot(void *, HeldAnimationSlot **);
extern HeldAnimationSlot *allocate_moby_animation_slot(void *, int);
extern void AdvanceAndDecodeAnimationFrames(void *, HeldAnimationSlot *);
extern void initialize_moby_animation_blend(void *, HeldAnimationSlot *, int, int, int, int);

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
            HeldAnimationItem *definition = &g_weapon_l00_table[g_item_slot_to_record[item]];
            animation = definition->heldAnimation;
            if (slotOwner->state.control_mode == HERO_MODE_CROUCH)
                animation = definition->alternateAnimation;
            if (animation != -1 && (*slot)->animation != animation) {
                slotOwner->item_hold_anim = animation;
                initialize_moby_animation_blend(slotOwner->moby, *slot, slotOwner->item_hold_anim, 0, 7, 1);
            }
        }
        current = ((HeldAnimationSlot **)slotOwner->held_item_anim_blend) + i;
        {
            Hero *poseOwner = &g_hero;
            AdvanceAndDecodeAnimationFrames(poseOwner->moby, *current);
            if (poseOwner->item_anim_fade != 0) {
                if (poseOwner->item_anim_fade == 2)
                    ApproachValue(&(*current)->weight, 0.0f, 0.3f);
                else
                    ApproachValue(&(*current)->weight, 0.0f, 0.08400001f);
                owner = &g_hero;
                if ((*slot)->weight != 0.0f)
                    continue;
                release_moby_animation_slot(owner->moby, slot);
                return;
            } else {
                ApproachValue(&(*current)->weight, 1.0f, 0.24000001f);
                if (((*current)->state & 2) == 0)
                    continue;
                if (poseOwner->item_anim_held == 0) {
                    poseOwner->item_anim_fade = 1;
                    (*current)->loopCount = 0;
                    poseOwner->item_anim_active = 0;
                    return;
                }
            }
        }
    }
    {
        Hero *poseOwner = &g_hero;
        if (poseOwner->state.control_mode == HERO_MODE_GRIND) {
            float *target = poseOwner->grind_look_moby;
            if (target != 0) {
                *(HeldQuad *)poseOwner->held_pose_rot = *(HeldQuad *)poseOwner->motion.rot;
                poseOwner->held_pose_rot[2] = fast_arc_tan(target[4] - poseOwner->motion.pos[0],
                                                     target[5] - poseOwner->motion.pos[1]);
                poseOwner->held_pose_rot[1] = -poseOwner->rail_pitch;
            } else {
                *(HeldQuad *)poseOwner->held_pose_rot = *(HeldQuad *)poseOwner->motion.rot;
                poseOwner->held_pose_rot[2] = FastAddRotations(poseOwner->rail_dir_yaw, poseOwner->rail_lean);
                poseOwner->held_pose_rot[1] = -poseOwner->rail_pitch;
            }
            {
                char *basis = (char *)((HeldVector *)g_hero.basis);
                euler_rotation_basis(basis, basis + 0x40);
                vec_clear_128(basis + 0x30);
                *(float *)(basis + 0x30) = 1.0f;
                matrix_mul_vec3(basis + 0x30, basis + 0x30, basis);
            }
        } else {
            unsigned char *moby = poseOwner->moby;
            HeldVector *basis = ((HeldVector *)poseOwner->basis);
            float *offset = (poseOwner->facing);
            basis[0].q = *(HeldQuad *)(moby + 0xC0);
            basis[1].q = *(HeldQuad *)(moby + 0xD0);
            basis[2].q = *(HeldQuad *)(moby + 0xE0);
            vec_clear_128(offset);
            poseOwner->facing[0] = 1.0f;
            matrix_mul_vec3(offset, offset, basis);
            *(HeldQuad *)poseOwner->held_pose_rot = *(HeldQuad *)poseOwner->motion.rot;
            if (poseOwner->gravity_mode == HERO_GRAVITY_WORLD_DOWN)
                poseOwner->held_pose_rot[2] = FastAddRotations(poseOwner->held_pose_rot[2], 0.0f);
        }
    }
}

