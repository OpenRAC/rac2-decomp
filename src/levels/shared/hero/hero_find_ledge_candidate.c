#include "include_asm.h"
#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"


/* the hero and the pad words, through byte views */
typedef union { u8 b[0x400]; } Pad;

extern PadState g_pad_state;

#define HERO(o, t) (*(t *)&hero->b[(o)])

extern void hero_get_offset_vector(void *);

/* the ledge probe, a different routine in level 11 */
extern s32 ref_L00_002ADD30_00(void *, void *, void *, void *, void *, void *, void *, s32, s32);

/* Looks for a ledge in front of the hero while he jumps, climbs or swings; one within the
   reach band (lower with the pad's bit 7) is latched with its position and the probe's
   results. */
/* While the hero is in the air or climbing, looks for a ledge nearby and remembers it if it is in reach. */
void hero_find_ledge_candidate(void)
{
    f32 probe_origin[4];
    f32 ledge_position[4];
    f32 *ledge;
    s32 a;
    s32 b;
    f32 c;
    s32 d;
    s32 state;
    f32 height_above_ledge;
    f32 lowest_allowed;
    HeroWords *hero = (HeroWords *)((u8 *)&g_hero);

    HERO(0x6EC, s32) = 0;
    if (HERO(0x204, s16) != 0)
        return;
    hero_get_offset_vector(probe_origin);
    state = HERO(0x229C, s32);
    if ((state == 4 && HERO(0x49E, u8) == 0) || state == 2 || state == 0xF) {
        ledge = ledge_position;
        if (ref_L00_002ADD30_00(probe_origin, &a, ledge, &b, &c, &d, 0, 0, 0) != 0) {
            height_above_ledge = probe_origin[2] - ledge_position[2];
            lowest_allowed = -0.7f;
            if (g_pad_state.pressed & PAD_SQUARE)
                lowest_allowed = -1.2f;
            if (lowest_allowed < height_above_ledge && height_above_ledge < 0.4f) {
                Hero *latched_hero;

                qcopy(&(*(VecQuad *)g_hero.grab_rail_point), ledge);
                latched_hero = &g_hero;
                *(s32 *)&latched_hero->zipline_spline = a;
                latched_hero->zipline_segment = b;
                latched_hero->zipline_seg_frac = c;
                latched_hero->zipline_loops = d;
                latched_hero->grab_rail_found = 1;
            }
        }
    }
}
