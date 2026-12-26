#include "common.h"
#include "structs/hero.h"
typedef int s128 __attribute__((mode(TI)));

extern u8 g_hero_option_flag __attribute__((sda));
extern s32 nearest_rail_point(void *, void *, void *, void *, void *, void *, void *, s32, s32);

/* Finds a nearby grind rail and records its contact point and rail parameters. */
void FindGrindRail(void)
{
    struct { float contact[4]; float position[4]; s32 rail; s32 segment; float parameter; s32 kind; } probe __attribute__((aligned(16)));
    Hero *hero;
    char *hero_base;
    Hero *hero_refreshed;
    s32 mode_value;
    float gap;

    if (g_hero_option_flag != 0) {
        hero = &g_hero;
        *(s32 *)((char *)(u8 *)hero + 0x63C) = 0;
        if (hero->rail_grab_lockout == 0) {
            mode_value = hero->state.control_mode;
            if (mode_value == 2 || mode_value == 0 || mode_value == 1 || mode_value == 6)
                goto call;
            mode_value = hero->state.current;
            if (mode_value == 1)
                goto call;
            if ((unsigned)(mode_value - 0x28) < 2 && (hero->rail_off_frames != 0 || hero->rail_gap_jump != 0))
                goto call;
            if (hero->state.control_mode == HERO_MODE_JUMP && (hero->past_jump_apex != 0 || hero->rail_catch_grace != 0))
                goto call;
            return;
call:
            *(s128 *)probe.position = *(s128 *)&g_hero.motion;
            if (nearest_rail_point(probe.position, &probe.rail, probe.contact, &probe.segment, &probe.parameter, &probe.kind, 0, 0, 0) != 0) {
                hero_base = ((char *)&g_hero + 0x80) - 0x80;
                if (*(s32 *)(hero_base + 0x2294) == 0x28 && *(s32 *)(hero_base + 0x694) != 0 && probe.rail == *(s32 *)(hero_base + 0x630))
                    return;
                hero_refreshed = &g_hero;
                gap = hero_refreshed->motion.pos[2] - probe.contact[2];
                if (gap > -0.5f && (gap < 0.57f || hero_refreshed->rail_catch_grace != 0)) {
                    qcopy(hero_refreshed->rail_point, probe.contact);
                    *(s32 *)&hero_refreshed->rail_spline = probe.rail;
                    hero_refreshed->rail_segment = probe.segment;
                    hero_refreshed->rail_seg_frac = probe.parameter;
                    hero_refreshed->rail_spline_loops = probe.kind;
                    *(s32 *)((char *)(u8 *)hero_refreshed + 0x63C) = 1;
                }
            }
        }
    }
}
