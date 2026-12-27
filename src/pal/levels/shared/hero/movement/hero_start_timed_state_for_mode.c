#include "common.h"
#include "structs/pad.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/render.h"

extern u8 g_hero_state_byte_view[];

/* Dispatches on the argument through the level's table: the five listed cases write
 * 0x46 at +0x1FC and 3 at +0x24F4 of the resident block, the other twenty-six and every
 * argument out of the range only return. */
void hero_start_timed_state_for_mode_pal(int mode)
{

    switch (mode) {
    case 14:
    case 26:
    case 27:
    case 43:
    case 44:
        g_hero.condition_item = 3;
        g_hero.condition_anim_timer = 0x3A;
    default:
        return;
    }
}

extern void anim_start_blended_pal(void *, int, int, int);
extern int g_play_frame_count_l00[] __attribute__((sda)), g_level_frame_count_l00[] __attribute__((sda));
extern void ApplyHeroEquipmentRequest_pal(int);
extern int g_play_frame_count_l00[] __attribute__((sda));

/* Per-frame pass over the seven 80-byte slots at +0x1220: an empty slot is released; in
 * state 2 a slot counts a tick, is released and, for a flagged entry whose animation set
 * allows it, starts animation 1; in state 3 it counts a byte tick and slots 0 and 1 (or a
 * flagged entry) are reinstalled with the shared value plus 2.  The entry's update
 * callback then runs, except for slot 6, a 253/254 sentinel entry, or slot 0 while the
 * block's word at +0x1500 is set and its mode at +0x1248 is not 10. */
void UpdateHeroSlotCallbacks_pal(void)
{
    int i;

    for (i = 0; i < 7; i++) {
        u8 *base = g_hero_state_byte_view;
        u8 *slot = base + i * 80;
        Moby *entry = *(u8 **)(slot + 0x1220);
        void (*callback)(char *);

        if (entry != 0) {
            switch (*(int *)(slot + 0x1244)) {
            case 2:
                ++*(int *)(slot + 0x1240);
                ApplyHeroEquipmentRequest_pal(i);
                if ((entry->anim_flags & MOBY_ANIM_ENDED) && entry->next_seq == 0
                    && ((u8 *)entry->pclass)[0xC] >= 2)
                    anim_start_blended_pal(entry, 1, 0, 2);
                break;
            case 3:
                ++slot[0x123B];
                if ((entry->anim_flags & MOBY_ANIM_ENDED) || i == 1 || i == 0)
                    hero_release_item_slot(i, g_play_frame_count_l00[0] + 2);
                break;
            }
            {
                u8 *block = g_hero_state_byte_view;

                if (*(int *)(block + 0x1500) != 0 && i == 0
                    && *(int *)(block + 0x1248) != 10)
                    continue;
            }
            if (entry != 0 && entry->state != MOBY_FREE && entry->state != MOBY_DELETED && i != 6) {
                callback = entry->update;
                if (callback != 0)
                    callback((char *)entry);
            }
        } else {
            ApplyHeroEquipmentRequest_pal(i);
        }
    }
}

extern void cancel_hero_item_animation_pal(void);
extern void UpdateHeroSlotCallbacks_pal(void);
extern void hero_update_collision_capsule_pal(void);
extern int hero_set_move_state_l00_pal(int, int);
extern char g_str_timed_state_text_a[];
extern char g_str_timed_state_text_b[];
extern char g_str_timed_state_text_c[];

/* Reset the hero update state, install the requested mode and object, and update the mode-one counters. */
void SetHeroMode_pal(int mode, int value, char *object)
{
    Hero *hero;
    char *currentMoby;
    int newHealth;

    cancel_hero_item_animation_pal();
    hero = (Hero *)g_hero_state_byte_view;
    hero->force_wrench = 1;
    UpdateHeroSlotCallbacks_pal();
    hero->moby = hero->own_moby;
    moby_trail_end(((char *)hero + 6368));
    moby_trail_end(((char *)hero + 6704));
    currentMoby = hero->moby;
    *(int *)(currentMoby + 0x9C) = -1;
    if (mode != 4 || (unsigned char)hero->vehicle_mode != mode)
        hero_set_objects_flag_bit();
    hero_clear_tracked_slots();
    attachment_reset_all();
    {
        Hero *heroAlias = (Hero *)g_hero_state_byte_view;

        heroAlias->vehicle_mode = (char)mode;
        heroAlias->vehicle_moby = (int)object;
        heroAlias->moby = (int)object;
        if ((unsigned char)mode == 1 && (g_pad_state.held & PAD_TRIANGLE) != 0) {
            hud_set_slot_contents(0x23, 0, g_str_timed_state_text_a,
                             g_str_timed_state_text_b, g_str_timed_state_text_c, 0, 0);
            hud_init_element(3);
        }
        {
            char *heroBlock = g_hero_state_byte_view;

            hero_update_collision_capsule_pal();
            *(float *)(heroBlock + 0x250) = *(float *)(heroBlock + 0x258);
            *(float *)(heroBlock + 0x254) = *(float *)(heroBlock + 0x25C);
            *(unsigned short *)(*(char **)(heroBlock + 0x2290) + 0x34) |= 6;
            *(float *)(heroBlock + 0xC24) = *(float *)(heroBlock + 0xC20) = 1.0f;
            hero_clear_queued_anim();
            light_moby_from_zones(*(char **)(heroBlock + 0x2290));
            *(short *)(heroBlock + 0x24F2) = (short)value;
            if (mode == 1) {
                *(short *)(heroBlock + 0x24D4) = *(short *)(heroBlock + 0x24CC);
                newHealth = *(int *)(heroBlock + 0x24D0);
                *(int *)(heroBlock + 0x24CC) = newHealth;
                if (newHealth >= 5)
                    *(int *)(heroBlock + 0x24CC) = 4;
            }
            hero_set_move_state_l00_pal(value, 2);
        }
    }
}
