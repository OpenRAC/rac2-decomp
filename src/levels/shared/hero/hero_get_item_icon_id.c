#include "include_asm.h"
#include "names.h"

typedef int s32;

extern int hero_get_weapon_or_form_id(void *p);

extern void set_hero_animation(void *a, void *b, float f);

extern unsigned char g_hero_state_target_view[];

/* Hero held-item animation state (func_L00_002AF568, func_L00_002AF860). Adapted from RAC1's
 * start_equipped_item_animation and update_hero_held_items_and_orientation
 * (OpenRAC/rac1-decomp src/overlays/shared/hero_animation_slots.c at 9bf26d62, GPL-3.0; the
 * first credits Lombyte's ui_help_0020c758.c, FUN_L00_0020e4c8). The RAC2 offsets, item rules,
 * timings and matrix buffers are measured from the retail code. */
typedef int HeldQuad __attribute__((mode(TI)));
typedef union {
    HeldQuad q;
    float f[4];
} HeldVector;
/* One of the hero's two held-item animation slots. */
typedef struct {
    char reserved00[5];
    unsigned char state;            /* bit 1 is tested by func_L00_002AF860 */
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
    float *lookTarget;              /* a moby; its position is at word 4 */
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
/* An item definition (224 bytes), reached through the D_00139568 item map. */
typedef struct {
    char reserved00[0x1C];
    int category;
    char reserved20[8];
    int primaryAnimation, heldAnimation, alternateAnimation, flags;
    char reserved38[0xA8];
} HeldAnimationItem;
/* Each slot's pair of matrix workspaces. */
typedef struct {
    unsigned char first[0x600];
    unsigned char second[0x600];
} HeldMatrixBuffers;
extern HeldAnimationHero g_hero_state;
extern unsigned char g_item_slot_to_record[];
extern HeldAnimationItem g_weapon_l00_table[];
extern HeldMatrixBuffers g_item_matrix_buffers[];
/* What func_L00_00310BC8 allocates for each of the two slots, addressed $gp-relative. */
extern int D_L00_001A7D00[2] __asm__("D_L00_001A7D00__gp") __attribute__((section(".sdata")));
extern int hero_slot_item_id(int);
extern void hero_clear_slot_records(void);
extern int get_ammo(int);
extern int math_random_int_range(int, int);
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

/* func_L00_002AE388 is defined in a sibling unit. */

/* func_L00_002AE5F0 is defined in L00_002AE388-score.c. */

/* func_L00_002AE888 is defined in a sibling unit. */

/* maps values one, two and three to identifiers 0x72, 0x70 and 0x6e */
s32 hero_get_item_icon_id(s32 value) {
 switch(value) {case 1:return 0x72;case 2:return 0x70;case 3:return 0x6e;default:return 0;}
}

/* func_L00_002AEB18 is defined in a sibling unit. */

/* func_L00_002AED68 is defined in a sibling unit. */

/* func_L00_002AF3D8 is defined in a sibling unit. */

/* starts the equipped item's animation: the hero's own animation in the default control mode,
 * otherwise a held animation in one slot (two for a dual item) with its matrix workspaces */
void start_equipped_item_animation(void)
{
    int duration, item, primary, held, blendDuration, i;
    HeldAnimationSlot *slot;
    HeldAnimationItem *definition;

    item = hero_slot_item_id(0);
    if (item == -1 || item == 0)
        return;
    g_hero_state.item = item;
    definition = &g_weapon_l00_table[g_item_slot_to_record[item]];
    primary = definition->primaryAnimation;
    held = definition->heldAnimation;
    if (g_hero_state.controlMode == 12)
        held = definition->alternateAnimation;
    g_hero_state.active = 1;
    { int flags = definition->flags; g_hero_state.flags = flags; }
    duration = -1;
    if (g_weapon_l00_table[g_item_slot_to_record[item]].category == 0)
        duration = 11;
    else if (primary == 0x36)
        duration = 2;
    else if (item == 0x24 || item == 0x1A)
        duration = 2;
    else if (item == 0x1E || item == 0x19 || item == 0x46)
        duration = 5;
    blendDuration = duration;
    if (blendDuration < 0)
        blendDuration = 11;
    hero_clear_slot_records();
    g_hero_state.idleTimer = math_random_int_range(90, 120);
    if (g_hero_state.controlMode == 0 && g_hero_state.suppressed == 0) {
        g_hero_state.animation = primary;
        set_hero_animation((void *)primary, 0, (float)duration);
        return;
    }
    if (held == -1)
        return;
    for (i = 0; i < 2 && (i != 1 || g_hero_state.dual == 2); i++) {
        if (g_hero_state.slots[i])
            release_moby_animation_slot(g_hero_state.moby, &g_hero_state.slots[i]);
        slot = allocate_moby_animation_slot(g_hero_state.moby, g_hero_item_anim_ids[i]);
        g_hero_state.slots[i] = slot;
        if (slot) {
            g_hero_state.animation = held;
            g_hero_state.cancel = 0;
            slot->weight = 1.0f;
            slot->firstMatrices = g_item_matrix_buffers[i].first;
            slot->secondMatrices = g_item_matrix_buffers[i].second;
            initialize_moby_animation_blend(g_hero_state.moby, slot, g_hero_state.animation, 0, blendDuration, 1);
        }
    }
}

/* guards a fixed data block on an enable byte, takes one of two early exits (setting a pending word and a flag, or skipping), calls two leaves with a scaled value when a byte field matches a threshold word, then clears a byte pair of the block */
/* Stops the current held item action and resets the flags that go with it. */
void cancel_hero_item_animation(void)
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

/* advances the held-item slots (following the item's held animation, fading the weight in, or out
 * after a cancel and releasing the slot at zero), then rebuilds the hero's held-pose basis: from
 * the rail angles or look target in control mode 15, otherwise from the moby's matrix */
void update_hero_held_items_and_orientation(void)
{
    HeldAnimationHero *owner = &g_hero_state;
    int i;

    if (owner->active != 0 && owner->flags != 0) {
        if (get_ammo(-1) == 0)
            cancel_hero_item_animation();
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
                initialize_moby_animation_blend(slotOwner->moby, *slot, slotOwner->animation, 0, 8, 1);
            }
        }
        current = slotOwner->slots + i;
        {
            HeldAnimationHero *poseOwner = &g_hero_state;
            AdvanceAndDecodeAnimationFrames(poseOwner->moby, *current);
            if (poseOwner->cancel != 0) {
                if (poseOwner->cancel == 2)
                    ApproachValue(&(*current)->weight, 0.0f, 0.25f);
                else
                    ApproachValue(&(*current)->weight, 0.0f, 0.07f);
                owner = &g_hero_state;
                if ((*slot)->weight != 0.0f)
                    continue;
                release_moby_animation_slot(owner->moby, slot);
                return;
            } else {
                ApproachValue(&(*current)->weight, 1.0f, 0.2f);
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
