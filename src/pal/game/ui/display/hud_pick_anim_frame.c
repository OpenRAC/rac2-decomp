#include "common.h"
#include "structs/hud.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/weapons.h"

extern HudIcon *g_hud_icons __attribute__((sda));
extern s32 g_level_frame_count __attribute__((sda));

/* Picks the frame of an animation record: clamp, loop, ping-pong or one-shot. */
s32 hud_pick_anim_frame_pal(HudIconAnim *anim) {
    s32 frame = 0;
    HudIcon *icon = &g_hud_icons[anim->icon];

    if (icon->id != HUD_NO_ICON) {
        switch (anim->mode) {
        case 0:
            frame = icon->first_frame;
            break;
        case 1:
            frame = icon->first_frame + (g_level_frame_count - anim->start) / icon->frame_ticks % icon->count;
            break;
        case 2:
            frame = (g_level_frame_count - anim->start) / icon->frame_ticks % (icon->count * 2 - 2);
            if (frame >= icon->count) {
                s32 sum = frame + 2;
                frame = icon->count * 2 - sum;
            }
            frame += icon->first_frame;
            break;
        case 3:
            if (anim->start < g_level_frame_count) {
                frame = (g_level_frame_count - anim->start) / icon->frame_ticks;
                if (frame < icon->count * 2 - 2) {
                    if (frame >= icon->count) {
                        s32 sum = frame + 2;
                        frame = icon->count * 2 - sum;
                    }
                    frame += icon->first_frame;
                } else {
                    frame = icon->first_frame;
                    {
                        s32 sum = math_random_int_below(25) + 8;
                        anim->start = icon->count * 2 + sum;
                    }
                }
            } else {
                frame = anim->frame;
            }
            break;
        }
    }
    anim->frame = frame;
    return frame;
}

extern HudElement g_hud_elements[];
extern int g_hud_keep_all_visible __attribute__((sda));

/* Walks the records, caps their timers, moves their positions on, and lets a
   record run its own handler. */
int hud_update_record_timers_pal(int runHandlers)
{
    HudElement *element;
    HudElement *end;
    int count = 0;

    weapon_menu_update_entry();
    element = g_hud_elements;
    end = &g_hud_elements[HUD_ELEMENT_COUNT];
    do {
        int timer;

        if ((element->flags & HUD_KEEP_VISIBLE) || g_hud_keep_all_visible) {
            timer = element->timer;
            if (timer < 8) {
                element->timer = 8;
            }
            timer = element->timer;
        } else {
            timer = element->timer;
        }

        if (timer > 0) {
            timer = timer - 1;
            element->timer = timer;
            if (timer > 0) {
                count++;
                if (element->slide < HUD_SLIDE_MAX) {
                    element->slide = element->slide + 1;
                }
            } else if (element->slide > HUD_SLIDE_HIDDEN) {
                element->slide = element->slide - 1;
            }
        } else if (element->slide > HUD_SLIDE_HIDDEN) {
            element->slide = element->slide - 1;
        }

        if (element->pending != 0) {
            if (element->slide == HUD_SLIDE_HIDDEN) {
                hud_finish_element_setup(element);
            }
        }

        if (runHandlers != 0) {
            HudElementFunc handler = element->update;
            if (handler) {
                handler(element);
            }
        }
        element++;
    } while ((int)element < (int)end);
    return count;
}
