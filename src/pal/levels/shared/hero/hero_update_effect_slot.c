#include "common.h"
#include "pal_units.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/moby.h"
#include "game/ui.h"
#include "game/render.h"
#include "structs/pad.h"

extern char g_hero[];
extern void hero_l22_update_speed_targets(void);
extern void ref_L22_002B70F8_00(void);
extern void ref_L22_002B70F8_01(void);
extern void ref_L22_002B70F8_02(void);

/* hero_update_effect_slot_pal, the PAL copy of hero_update_effect_slot: the same C, where the fade rates
   0.07f and 0.13f become 0.08400001f and 0.156f, the timer 5 becomes 4, and the three call
   arguments 7, 8 and 9 become 6, 7 and 7. fast_dec_word_timer is declared int, as at its other call
   sites: the ignored result keeps $v0 from the base load after the call. */
extern int player_slot_has_object(void *);
/* the two calls whose targets differ between levels 22 and 23 */
extern void ref_L22_002AA678_00(void *, void *, int);
extern void ref_L22_002AA678_01(void *, void *, int, int, int);

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
} Counts;

typedef struct {
    char pad0[5];
    unsigned char flags;
    char pad6[2];
    float fade;
    char padC[0x21 - 0xC];
    unsigned char state;
    char pad22[0x28 - 0x22];
    float unk28;
} Effect;

typedef struct {
    char pad0[0x1E0];
    short unk1E0;
    char pad1E2[0x1870 - 0x1E2];
    Effect *effect; /* 0x1870 */
    char pad1874[0x187C - 0x1874];
    int active;              /* 0x187C */
    int fading;              /* 0x1880 */
    int timer;               /* 0x1884 */
    Counts *counts; /* 0x1888 */
    char pad188C[0x2290 - 0x188C];
    void *unk2290;
    int unk2294;
} Hero;

/* Every access names the resident block through a struct cast, so the address's
   %hi stays in one saved register and each frame of the body re-materialises
   its own %lo base. */

/* Per-frame update of the hero's effect slot (0x1870): spends the counted charges
   on the two level-specific actions, fades the effect out (releasing it at zero)
   or in, and creates it when it is allowed and absent. */
void hero_update_effect_slot_pal(void) {
    float point[4];
    int available;
    int i;

    if (((Hero *)g_hero)->unk1E0)
        return;
    if (((Hero *)g_hero)->unk2294 == 1 && PadPressedWithin(PAD_TRIANGLE, 6, 0) && !player_slot_has_object(((Hero *)g_hero)->unk2290) &&
        ((Hero *)g_hero)->counts->unkC) {
        hero_build_relative_point(point, 1, 2.0f, -2.1f, 8.7f);
        ref_L22_002AA678_00(((Hero *)g_hero)->unk2290, point, 1);
        ((Hero *)g_hero)->counts->unkC--;
    }
    available = 1;
    if (!((Hero *)g_hero)->counts->unk8 || player_slot_has_object(((Hero *)g_hero)->unk2290))
        available = 0;
    if ((unsigned)(((Hero *)g_hero)->unk2294 - 0x5D) <= 1)
        available = 0;
    if (((Hero *)g_hero)->active) {
        if (!((Hero *)g_hero)->counts->unk8) {
            if (((Hero *)g_hero)->effect) {
                if (((Hero *)g_hero)->effect->flags & 2)
                    ((Hero *)g_hero)->fading = 1;
                if (((Hero *)g_hero)->fading) {
                    if (((Hero *)g_hero)->effect->fade == 0) {
                        release_moby_animation_slot(((Hero *)g_hero)->unk2290, &((Hero *)g_hero)->effect);
                        ((Hero *)g_hero)->active = 0;
                        return;
                    }
                    ApproachValue(&((Hero *)g_hero)->effect->fade, 0, PAL_SPEED(0.07f));
                }
            } else
                ((Hero *)g_hero)->active = 0;
        }
    }
    if (((Hero *)g_hero)->active) {
        if (!(g_pad_state.held & PAD_CIRCLE) || !available) {
            if (((Hero *)g_hero)->effect) {
                if (((Hero *)g_hero)->effect->flags & 2)
                    ((Hero *)g_hero)->fading = 1;
                if (((Hero *)g_hero)->fading) {
                    if (((Hero *)g_hero)->effect->fade == 0) {
                        release_moby_animation_slot(((Hero *)g_hero)->unk2290, &((Hero *)g_hero)->effect);
                        ((Hero *)g_hero)->active = 0;
                        return;
                    }
                    ApproachValue(&((Hero *)g_hero)->effect->fade, 0, PAL_SPEED(0.07f));
                }
            } else
                ((Hero *)g_hero)->active = 0;
        } else if (((Hero *)g_hero)->counts->unk8)
            ((Hero *)g_hero)->fading = 0;
    }
    if (!((Hero *)g_hero)->active && available && PadPressedWithin(PAD_CIRCLE, 7, 0)) {
        Effect *effect_slot = allocate_moby_animation_slot(((Hero *)g_hero)->unk2290, 2);
        ((Hero *)g_hero)->fading = 0;
        ((Hero *)g_hero)->effect = effect_slot;
        if (effect_slot) {
            ((Hero *)g_hero)->active = 1;
            initialize_moby_animation_blend(((Hero *)g_hero)->unk2290, effect_slot, 13, 0, 7, 1);
        }
    }
    if (!((Hero *)g_hero)->active || !((Hero *)g_hero)->effect || ((Hero *)g_hero)->fading)
        return;
    ApproachValue(&((Hero *)g_hero)->effect->fade, 1, 0.156f);
    ((Hero *)g_hero)->effect->unk28 = 2;
    AdvanceAndDecodeAnimationFrames(((Hero *)g_hero)->unk2290, ((Hero *)g_hero)->effect);
    fast_dec_word_timer(&((Hero *)g_hero)->timer);
    if (((Hero *)g_hero)->effect->state == 4 && !((Hero *)g_hero)->timer) {
        ((Hero *)g_hero)->timer = 4;
        for (i = 0; i < 2; i++) {
            moby_transform_joint_to_world(((Hero *)g_hero)->unk2290, i + 3, point);
            vec_add_transformed_point(((Hero *)g_hero)->unk2290, point, 1.4f, 0, 0);
            if (((Hero *)g_hero)->counts->unk8) {
                ref_L22_002AA678_01(((Hero *)g_hero)->unk2290, point, 0, 0, ((Hero *)g_hero)->counts->unk0 != 0);
                ((Hero *)g_hero)->counts->unk8--;
            }
        }
    }
}


/* Restarts the run: resets the racer's state block, plays the two subsystem
   start-ups, then arms the racer for the mode the caller asked for.
   The state block is reached through three block-scoped copies of its address,
   so each frame of the body re-materialises the base instead of keeping it
   live across the calls; the three table entries are the routines the tuning
   table points at, whose places differ from level to level. */
void hero_restart_in_mode_pal(int mode, int entry_id, void *moby_arg) {
    char *hero = g_hero;

    cancel_hero_item_animation();
    hero[0x22B6] = 1;
    UpdateHeroSlotCallbacks();
    *(int *)(hero + 0x2290) = *(int *)(hero + 0xC18);
    moby_trail_end(hero + 0x18E0);
    moby_trail_end(hero + 0x1A30);
    *(int *)(*(int *)(hero + 0x2290) + 0x9C) = -1;
    if (mode != 4 || *(u8 *)(hero + 0x22B4) != mode)
        hero_set_objects_flag_bit();
    hero_clear_tracked_slots();
    attachment_reset_all();
    {
        char *hero_2 = g_hero;

        *(u8 *)(hero_2 + 0x22B4) = (u8)mode;
        *(int *)(hero_2 + 0xC14) = (int)moby_arg;
        *(int *)(hero_2 + 0x2290) = (int)moby_arg;
    }
    if ((mode & 0xFF) == 1) {
        if (g_pad_state.held & PAD_TRIANGLE) {
            hud_set_slot_contents(0x23, 0, &ref_L22_002B70F8_00, &ref_L22_002B70F8_01,
                          &ref_L22_002B70F8_02, 0, 0);
            level_run_slot_callback(3);
        }
    }
    hero_l22_update_speed_targets();
    {
        char *hero_3 = g_hero;

        *(f32 *)(hero_3 + 0x250) = *(f32 *)(hero_3 + 0x258);
        *(f32 *)(hero_3 + 0x254) = *(f32 *)(hero_3 + 0x25C);
        *(u16 *)(*(int *)(hero_3 + 0x2290) + 0x34) |= 6;
        *(f32 *)(hero_3 + 0xC20) = 1.0f;
        *(f32 *)(hero_3 + 0xC24) = 1.0f;
        hero_clear_queued_anim();
        light_moby_from_zones(*(int *)(hero_3 + 0x2290));
        *(u16 *)(hero_3 + 0x24F2) = (u16)entry_id;
        switch (mode) {
        case 1:
            *(u16 *)(hero_3 + 0x24D4) = *(u16 *)(hero_3 + 0x24CC);
            *(int *)(hero_3 + 0x24CC) = *(int *)(hero_3 + 0x24D0);
            if (*(int *)(hero_3 + 0x24D0) >= 5)
                *(int *)(hero_3 + 0x24CC) = 4;
            break;
        case 2:
            *(int *)(hero_3 + 0x1874) = 0x4B0;
            break;
        }
    }
    hero_l22_set_move_state(entry_id, 2);
}
