#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern u8 g_hero_option_flag __attribute__((sda));
extern s32 nearest_rail_point(void *, void *, void *, void *, void *, void *, void *, s32, s32);

/* Finds a nearby grind rail and records its contact point and rail parameters. */
void FindGrindRail(void)
{
    struct { float contact[4]; float position[4]; s32 rail; s32 segment; float parameter; s32 kind; } probe __attribute__((aligned(16)));
    Hero *hero_base;
    s32 mode_value;
    float gap;

    if (g_hero_option_flag != 0) {
        g_hero.grind_rail = 0;
        if (g_hero.rail_grab_lockout == 0) {
            mode_value = g_hero.state.control_mode;
            if (!(mode_value == 2 || mode_value == 0 || mode_value == 1 || mode_value == 6)) {
                mode_value = g_hero.state.current;
                if (!(mode_value == 1 || ((unsigned)(mode_value - 0x28) < 2 && (g_hero.rail_off_frames != 0 || g_hero.rail_gap_jump != 0)))) {
                    if (g_hero.state.control_mode != HERO_MODE_JUMP || (g_hero.past_jump_apex == 0 && g_hero.rail_catch_grace == 0)) {
                        return;
                    }
                }
            }
            *(VecQuad *)probe.position = *(VecQuad *)&g_hero.motion;
            if (nearest_rail_point(probe.position, &probe.rail, probe.contact, &probe.segment, &probe.parameter, &probe.kind, 0, 0, 0) != 0) {
                hero_base = &g_hero;
                if (hero_base->state.current == HERO_STATE_GRIND_JUMP && hero_base->rail_gap_jump != 0 && probe.rail == ((s32)hero_base->rail_spline))
                    return;
                gap = g_hero.motion.pos[2] - probe.contact[2];
                if (gap > -0.5f && (gap < 0.57f || g_hero.rail_catch_grace != 0)) {
                    qcopy(g_hero.rail_point, probe.contact);
                    g_hero.rail_spline = probe.rail;
                    g_hero.rail_segment = probe.segment;
                    g_hero.rail_seg_frac = probe.parameter;
                    g_hero.rail_spline_loops = probe.kind;
                    g_hero.grind_rail = 1;
                }
            }
        }
    }
}
