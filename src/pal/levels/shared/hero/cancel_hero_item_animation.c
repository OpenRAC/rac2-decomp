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
    char reserved00[0x80];
    float position[4];
    HeldVector rotation;
    char reservedA0[0x64C - 0xA0];
    float railYaw, railPitch;
    char reserved654[0x6A0 - 0x654];
    float railLean;
    char reserved6A4[4];
    float *lookTarget;               
    char reserved6AC[0x730 - 0x6AC];
    HeldVector basis[3];
    HeldVector facing;
    HeldVector pose;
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
extern HeldAnimationHero g_hero_state;
extern unsigned char g_item_slot_to_record[];
extern HeldAnimationItem g_weapon_l00_table[];
extern HeldMatrixBuffers g_item_matrix_buffers[];
extern int hero_slot_item_id(int);
extern int get_ammo(int);
extern float ApproachValue(float *, float, float);
extern float mat_fast_helper_a(float, float);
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
    HeldAnimationHero *owner = &g_hero_state;
    int i;

    if (owner->active != 0 && owner->flags != 0) {
        if (get_ammo(-1) == 0)
            cancel_hero_item_animation_pal();
    }
    for (i = 0; i < 2; i++) {
        HeldAnimationHero *slotOwner = &g_hero_state;
        HeldAnimationSlot **slot = slotOwner->slots + i;
        HeldAnimationSlot **current;
        int item, animation;

        if (*slot == 0)
            continue;
        (*slot)->firstMatrices = g_item_matrix_buffers[i].first;
        (*slot)->secondMatrices = g_item_matrix_buffers[i].second;
        item = hero_slot_item_id(0);
        if (item == slotOwner->item) {
            HeldAnimationItem *definition = &g_weapon_l00_table[g_item_slot_to_record[item]];
            animation = definition->heldAnimation;
            if (slotOwner->controlMode == 12)
                animation = definition->alternateAnimation;
            if (animation != -1 && (*slot)->animation != animation) {
                slotOwner->animation = animation;
                initialize_moby_animation_blend(slotOwner->moby, *slot, slotOwner->animation, 0, 7, 1);
            }
        }
        current = slotOwner->slots + i;
        {
            HeldAnimationHero *poseOwner = &g_hero_state;
            AdvanceAndDecodeAnimationFrames(poseOwner->moby, *current);
            if (poseOwner->cancel != 0) {
                if (poseOwner->cancel == 2)
                    ApproachValue(&(*current)->weight, 0.0f, 0.3f);
                else
                    ApproachValue(&(*current)->weight, 0.0f, 0.08400001f);
                owner = &g_hero_state;
                if ((*slot)->weight != 0.0f)
                    continue;
                release_moby_animation_slot(owner->moby, slot);
                return;
            } else {
                ApproachValue(&(*current)->weight, 1.0f, 0.24000001f);
                if (((*current)->state & 2) == 0)
                    continue;
                if (poseOwner->flags == 0) {
                    poseOwner->cancel = 1;
                    (*current)->loopCount = 0;
                    poseOwner->active = 0;
                    return;
                }
            }
        }
    }
    {
        HeldAnimationHero *poseOwner = &g_hero_state;
        if (poseOwner->controlMode == 15) {
            float *target = poseOwner->lookTarget;
            if (target != 0) {
                poseOwner->pose.q = poseOwner->rotation.q;
                poseOwner->pose.f[2] = mat_fast_helper_a(target[4] - poseOwner->position[0],
                                                     target[5] - poseOwner->position[1]);
                poseOwner->pose.f[1] = -poseOwner->railPitch;
            } else {
                poseOwner->pose.q = poseOwner->rotation.q;
                poseOwner->pose.f[2] = FastAddRotations(poseOwner->railYaw, poseOwner->railLean);
                poseOwner->pose.f[1] = -poseOwner->railPitch;
            }
            {
                char *basis = (char *)g_hero_state.basis;
                euler_rotation_basis(basis, basis + 0x40);
                vec_clear_128(basis + 0x30);
                *(float *)(basis + 0x30) = 1.0f;
                matrix_mul_vec3(basis + 0x30, basis + 0x30, basis);
            }
        } else {
            unsigned char *moby = poseOwner->moby;
            HeldVector *basis = poseOwner->basis;
            float *offset = poseOwner->facing.f;
            basis[0].q = *(HeldQuad *)(moby + 0xC0);
            basis[1].q = *(HeldQuad *)(moby + 0xD0);
            basis[2].q = *(HeldQuad *)(moby + 0xE0);
            vec_clear_128(offset);
            poseOwner->facing.f[0] = 1.0f;
            matrix_mul_vec3(offset, offset, basis);
            poseOwner->pose.q = poseOwner->rotation.q;
            if (poseOwner->transformed == 0)
                poseOwner->pose.f[2] = FastAddRotations(poseOwner->pose.f[2], 0.0f);
        }
    }
}

