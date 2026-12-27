#include "names.h"
/* hud_pick_anim_frame: the two globals are sda words, read with the lw macro as retail does.
 * The frame number and the result are one variable (retail keeps both in $s0), and the
 * ping-pong reflection and the re-arm time keep their sums in separate statements, so
 * fold does not reassociate them: retail adds the 2 and the 10 first. */
#include "common.h"
#include "structs/hud.h"
#include "vector_math.h"

extern HudIcon *g_hud_icons __attribute__((sda));
extern s32 g_level_frame_count __attribute__((sda));

/* Picks the frame of an animation record: clamp, loop, ping-pong or one-shot. */
s32 hud_pick_anim_frame(HudIconAnim *anim) {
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
                        s32 sum = math_random_int_below(30) + 10;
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
