/* func_0028DF80: the two globals are sda words, read with the lw macro as retail does.
 * The frame number and the result are one variable (retail keeps both in $s0), and the
 * ping-pong reflection and the re-arm time keep their sums in separate statements, so
 * fold does not reassociate them: retail adds the 2 and the 10 first. */
#include "include_asm.h"
#include "names.h"
#include "names.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;

typedef struct HudElementEntry {
    u16 f0;
    u16 frame_count;
    u16 first_frame;
    u8 pad6;
    u8 frame_duration;
} HudElementEntry;

typedef struct HudElementAnim {
    short element_index;
    u8 mode;
    s32 current_frame;
    char pad8[4];
    s32 start_time;
} HudElementAnim;

extern HudElementEntry *g_hud_element_table __attribute__((sda));
extern s32 g_game_time __attribute__((sda));
extern s32 math_random_int_below(s32);

/* Picks the frame of an animation record: clamp, loop, ping-pong or one-shot. */
s32 hud_pick_anim_frame(HudElementAnim *anim) {
    s32 frame = 0;
    HudElementEntry *element = g_hud_element_table + anim->element_index;

    if (element->f0 != 0xFFFF) {
        switch (anim->mode) {
        case 0:
            frame = element->first_frame;
            break;
        case 1:
            frame = element->first_frame + (g_game_time - anim->start_time) / element->frame_duration % element->frame_count;
            break;
        case 2:
            frame = (g_game_time - anim->start_time) / element->frame_duration % (element->frame_count * 2 - 2);
            if (frame >= element->frame_count) {
                s32 sum = frame + 2;
                frame = element->frame_count * 2 - sum;
            }
            frame += element->first_frame;
            break;
        case 3:
            if (anim->start_time < g_game_time) {
                frame = (g_game_time - anim->start_time) / element->frame_duration;
                if (frame < element->frame_count * 2 - 2) {
                    if (frame >= element->frame_count) {
                        s32 sum = frame + 2;
                        frame = element->frame_count * 2 - sum;
                    }
                    frame += element->first_frame;
                } else {
                    frame = element->first_frame;
                    {
                        s32 sum = math_random_int_below(30) + 10;
                        anim->start_time = element->frame_count * 2 + sum;
                    }
                }
            } else {
                frame = anim->current_frame;
            }
            break;
        }
    }
    anim->current_frame = frame;
    return frame;
}
