#include "common.h"
#include "structs/hero.h"
#include "game/hero.h"
#include "game/math.h"
#include "globals/hero_state_fields.h"

extern HeroStateFields g_hero_state_fields;

/* Reads a resident mode word and the kind byte of a pointer field, then for kind 3, 4 or 20 tests two float thresholds through a predicate and triggers a four-argument action with selector zero or one. */
void hero_check_targeting_triggers_pal(void)
{
    int selector;

    if (g_hero_state_fields.unk_2294 == 2) {
        if (g_hero_state_fields.f1_b8 < 12)
            return;
    }

    selector = g_hero_state_fields.b149_d;

    if (g_hero_state_fields.unk_2294 == 2) {
        if (g_hero_state_fields.f1_b8 == 18)
            hero_play_footstep_sound_dust(selector, 0, 1, 30);
    }

    switch (g_hero_state_fields.unk_2290[67]) {
    case 3:
        if (g_hero_state_fields.f_c2_c != 0)
            return;
        if (math_is_below_plane_within_depth(49.5f) != 0)
            hero_play_footstep_sound_dust(selector, 0, 1, 30);
        if (math_is_below_plane_within_depth(17.0f) != 0)
            hero_play_footstep_sound_dust(selector, 1, 1, 30);
        return;
    case 4:
        if (g_hero_state_fields.f_c2_c != 0)
            return;
        if (math_is_below_plane_within_depth(12.5f) != 0)
            hero_play_footstep_sound_dust(selector, 0, 1, 30);
        if (math_is_below_plane_within_depth(1.0f) != 0)
            hero_play_footstep_sound_dust(selector, 1, 1, 30);
        return;
    case 20:
        if (g_hero_state_fields.f_c2_c != 0)
            return;
        if (math_is_below_plane_within_depth(8.0f) != 0)
            hero_play_footstep_sound_dust(selector, 0, 1, 30);
        if (math_is_below_plane_within_depth(21.0f) != 0)
            hero_play_footstep_sound_dust(selector, 1, 1, 30);
        return;
    }
}
