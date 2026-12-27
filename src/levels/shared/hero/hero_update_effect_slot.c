#include "common.h"
#include "units.h"
#include "structs/pad.h"
#include "enums/hero_state.h"
#include "structs/weapon_row.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/moby.h"
#include "game/ui.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/hero.h"
extern Hero g_hero;

/* Loads the level's tuning constants and starts the two subsystems. */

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
} OwnHero;

/* Every access names the resident block through a struct cast, so the address's
   %hi stays in one saved register and each frame of the body re-materialises
   its own %lo base. */
#define HERO ((OwnHero *)(u8 *)&g_hero)

/* Per-frame update of the hero's effect slot (0x1870): spends the counted charges
   on the two level-specific actions, fades the effect out (releasing it at zero)
   or in, and creates it when it is allowed and absent. */
void hero_update_effect_slot(void) {
    float v[4];
    int available;
    int i;

    if (HERO->unk1E0)
        return;
    if (HERO->unk2294 == 1 && PadPressedWithin(PAD_TRIANGLE, 7, 0) && !player_slot_has_object(HERO->unk2290) &&
        HERO->counts->unkC) {
        hero_build_relative_point(v, 1, 2.0f, -2.1f, 8.7f);
        ref_L22_002AA678_00(HERO->unk2290, v, 1);
        HERO->counts->unkC--;
    }
    available = 1;
    if (!HERO->counts->unk8 || player_slot_has_object(HERO->unk2290))
        available = 0;
    if ((unsigned)(HERO->unk2294 - 0x5D) <= 1)
        available = 0;
    if (HERO->active) {
        if (!HERO->counts->unk8) {
            if (HERO->effect) {
                if (HERO->effect->flags & 2)
                    HERO->fading = 1;
                if (HERO->fading) {
                    if (HERO->effect->fade == 0) {
                        release_moby_animation_slot(HERO->unk2290, &HERO->effect);
                        HERO->active = 0;
                        return;
                    }
                    ApproachValue(&HERO->effect->fade, 0, 0.07f);
                }
            } else
                HERO->active = 0;
        }
    }
    if (HERO->active) {
        if (!(g_pad_state.held & PAD_CIRCLE) || !available) {
            if (HERO->effect) {
                if (HERO->effect->flags & 2)
                    HERO->fading = 1;
                if (HERO->fading) {
                    if (HERO->effect->fade == 0) {
                        release_moby_animation_slot(HERO->unk2290, &HERO->effect);
                        HERO->active = 0;
                        return;
                    }
                    ApproachValue(&HERO->effect->fade, 0, 0.07f);
                }
            } else
                HERO->active = 0;
        } else if (HERO->counts->unk8)
            HERO->fading = 0;
    }
    if (!HERO->active && available && PadPressedWithin(PAD_CIRCLE, 8, 0)) {
        Effect *p = allocate_moby_animation_slot(HERO->unk2290, 2);
        HERO->fading = 0;
        HERO->effect = p;
        if (p) {
            HERO->active = 1;
            initialize_moby_animation_blend(HERO->unk2290, p, 13, 0, 9, 1);
        }
    }
    if (!HERO->active || !HERO->effect || HERO->fading)
        return;
    ApproachValue(&HERO->effect->fade, 1, 0.13f);
    HERO->effect->unk28 = 2;
    AdvanceAndDecodeAnimationFrames(HERO->unk2290, HERO->effect);
    fast_dec_word_timer(&HERO->timer);
    if (HERO->effect->state == 4 && !HERO->timer) {
        HERO->timer = 5;
        for (i = 0; i < 2; i++) {
            moby_transform_joint_to_world(HERO->unk2290, i + 3, v);
            vec_add_transformed_point(HERO->unk2290, v, 1.4f, 0, 0);
            if (HERO->counts->unk8) {
                ref_L22_002AA678_01(HERO->unk2290, v, 0, 0, HERO->counts->unk0 != 0);
                HERO->counts->unk8--;
            }
        }
    }
}

#undef HERO

extern void hero_l22_update_speed_targets(void);

/* the three routines the tuning table points at; their places differ per level */
extern void ref_L22_002B70F8_00(void);

extern void ref_L22_002B70F8_01(void);

extern void ref_L22_002B70F8_02(void);

/* Restarts the run: resets the racer's state block, plays the two subsystem
   start-ups, then arms the racer for the mode the caller asked for.
   The state block is reached through three block-scoped copies of its address,
   so each frame of the body re-materialises the base instead of keeping it
   live across the calls; the three table entries are the routines the tuning
   table points at, whose places differ from level to level. */
void hero_restart_in_mode(int mode, int entryId, void *mobyArg) {
    Hero *hero = &g_hero;

    cancel_hero_item_animation();
    hero->force_wrench = 1;
    UpdateHeroSlotCallbacks();
    *(int *)&hero->moby = (int)hero->own_moby;
    moby_trail_end(hero->trail.pos[0]);
    moby_trail_end(hero->wrench_trail.pos[0]);
    *(int *)((int)hero->moby + 0x9C) = -1;
    if (mode != 4 || hero->vehicle_mode != mode)
        hero_set_objects_flag_bit();
    hero_clear_tracked_slots();
    attachment_reset_all();
    {
        Hero *heroAfter = &g_hero;

        heroAfter->vehicle_mode = (u8)mode;
        *(int *)&heroAfter->vehicle_moby = (int)mobyArg;
        *(int *)&heroAfter->moby = (int)mobyArg;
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
        Hero *heroInit = &g_hero;

        heroInit->capsule_top = heroInit->capsule_top_target;
        heroInit->capsule_bottom = heroInit->capsule_bottom_target;
        *(u16 *)((int)heroInit->moby + 0x34) |= 6;
        heroInit->anim_speed = 1.0f;
        heroInit->anim_frame_rate = 1.0f;
        hero_clear_queued_anim();
        light_moby_from_zones((int)heroInit->moby);
        heroInit->condition_anim = (u16)entryId;
        switch (mode) {
        case 1:
            heroInit->health.saved_hp = *(u16 *)&heroInit->health.hp;
            heroInit->health.hp = heroInit->health.vehicle_mode_hp;
            if (heroInit->health.vehicle_mode_hp >= 5)
                heroInit->health.hp = 4;
            break;
        case 2:
            heroInit->vehicle_hud_time = 0x4B0;
            break;
        }
    }
    hero_l22_set_move_state(entryId, 2);
}

/* Sets the hero's movement speed targets for the current mode and eases the current speeds toward them. */
void hero_l22_update_speed_targets(void) {
    Hero *g = &g_hero;
    switch (g->vehicle_mode) {
    case 0:
        g->capsule_top_target = 0.8f;
        g->capsule_bottom_target = 0.7f;
        g->capsule_radius_target = 0.45f;
        break;
    case 1:
        g->capsule_top_target = 0.59999996f;
        g->capsule_bottom_target = 0.45000002f;
        g->capsule_radius_target = 0.3f;
        break;
    case 2:
        g->capsule_top_target = 5.25f;
        g->capsule_bottom_target = 4.45f;
        g->capsule_radius_target = 3.75f;
        break;
    }
    {
        Hero *g = &g_hero;
        if (g->state.control_mode == 4) {
            if (g->takeoff_frame < g->state_timer && !g->past_jump_apex)
                g->capsule_bottom_target = g->jump_capsule_bottom;
        } else if (g->state.current == 6) {
            g->capsule_bottom_target = 0.5f;
        } else if (g->state.current == 4) {
            g->capsule_top_target = 0.35000002f;
        } else if ((unsigned)(g->state.control_mode - 17) < 2) {
            g->capsule_top_target = 0;
            g->capsule_bottom_target = 0;
        } else if (g->on_ice_ground && g->grounded_frames) {
            g->capsule_top_target = 0.8f;
            g->capsule_bottom_target = 0.9f;
        } else {
            Hero *g = &g_hero;
            if (g->state.current == 0x7C)
                g->capsule_radius_target = 0.8f;
        }
    }
    {
        Hero *g = &g_hero;
        if (g->wall_hit && g->state.prev_control_mode != 18 && g->state.prev2_control_mode != 18 &&
            (g->vehicle_mode != 0 || !(g->capsule_bottom < 0.53f)) &&
            g->state.control_mode != 17 && !g->in_water &&
            !(vec_distance_xy(g->wall_contact_point, g->motion.pos) > g->capsule_radius * 0.5f))
            return;
    }
    {
        float *speeds = (float *)((u8 *)&g_hero + 0x250);
        char *g = (char *)speeds - 0x250;
        ApproachValue(speeds, *(float *)(g + 0x258), 0.02f);
        ApproachValue(speeds + 1, *(float *)(g + 0x25C), 0.02f);
        math_spring_float_to_goal(speeds + 5, speeds + 6, *(float *)(g + 0x260), 0.02f, 0.3f, PER_SEC(4));
    }
}

extern unsigned char g_screen_mode_flag;

/* plays one of three resident messages, picked by the type byte; the second argument
   is 1 or 2 depending on the caller's flag */
void text_play_mode_message(int slow) {
    unsigned char type = g_screen_mode_flag;
    int mode = 1;

    if (slow != 0)
        mode = 2;
    switch (type) {
    case 0:
        hero_l22_set_move_state(HERO_STATE_IDLE, mode);
        break;
    case 1:
        hero_l22_set_move_state(HERO_STATE_CLANK_IDLE, mode);
        break;
    case 2:
        hero_l22_set_move_state(HERO_STATE_GIANT_CLANK_IDLE, mode);
        break;
    }
}
