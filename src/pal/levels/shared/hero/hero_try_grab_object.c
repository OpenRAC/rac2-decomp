#include "common.h"
#include "moby_classes.h"
#include "pal_units.h"
#include "game/hero.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/camera.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/hit_info.h"
#include "pal_frames.h"

extern char g_impact_queue_l00[];
extern int g_current_game_mode_l00 __attribute__((sda));
extern unsigned char g_multiplier_kills __attribute__((sda));
extern unsigned char g_bolt_multiplier __attribute__((sda));
extern float fade_reduce_value_pal(float);
extern int hero_set_move_state_l00_pal(int, int);
extern void AdjustPlayerHealth_pal(int);

/* Checks whether the hero can grab the object it is next to and, if asked, starts the grab and pushes the hero toward it. Returns 1 when a grab is possible. */
int hero_try_grab_object_pal(int apply)
{
    float v[4] __attribute__((aligned(16)));
    Moby *obj;
    char *slot, *p;
    int special;
    float scale;

    if (g_hero.state.control_mode == HERO_MODE_DYING)
        return 0;
    if (g_hero.state.control_mode == HERO_MODE_HURT)
        return 0;
    if (g_hero.state.current == HERO_STATE_RIDE)
        return 0;
    if (g_hero.invulnerable_frames)
        return 0;
    if (g_current_game_mode_l00)
        return 0;
    g_hero.damage_source_moby = 0;
    obj = g_hero.moby;
    if ((unsigned char)(s8)obj->hit_slot == MOBY_NO_HIT)
        return 0;
    slot = g_impact_queue_l00 + (unsigned char)(s8)obj->hit_slot * 64;
    if (*(char **)(slot + 0x38) != obj || !(*(int *)(slot + 0x24) & 9))
        return 0;
    if (*(float *)(slot + 0x2c) != 0.0f) {
        g_multiplier_kills = 0;
        g_bolt_multiplier = 1;
    }
    if (fade_get_value() != 0.0f && !g_hero.vehicle_mode) {
        *(float *)(slot + 0x2c) = fade_reduce_value_pal(*(float *)(slot + 0x2c));
        if (*(float *)(slot + 0x2c) == 0.0f)
            return 0;
    }
    g_hero.damage_source_moby = *(int *)(slot + 0x20);
    if (g_hero.state.control_mode == HERO_MODE_GRIND) {
        g_hero.last_impact = slot;
        g_hero.grind_hit = 1;
        return 0;
    }
    if (!apply)
        return 1;
    hero_clear_tracked_slots();
    special = 0;
    if (*(int *)(slot + 0x30) & 1) {
        qcopy(v, slot + 0x10);
        if (*(float *)(slot + 0x1c) == HIT_PUSH_MARK)
            special = 1;
    } else if (*(int *)(slot + 0x20)) {
        FastVecSub(v, g_hero.motion.pos,
                     *(char **)(slot + 0x20) + 0x10);
    } else {
        hero_build_relative_point(v, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET: {
        p = g_hero.damage_source_moby;
        if (p && (*(short *)(p + 0xaa) == MOBY_CLASS_ELECTRIC_ARC_LIGHT || *(short *)(p + 0xaa) == MOBY_CLASS_FLEET_TURRET_SHOT)) {
            hero_set_move_state_l00_pal(125, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode) &&
            !(*(int *)(slot + 0x24) & 8)) {
            p = moby_get_hit(g_hero.moby, 1, 0);
            if (p)
                AdjustPlayerHealth_pal(FloatToInt(*(float *)(p + 0x2c)));
            if (!g_hero.health.hp)
                hero_set_move_state_l00_pal(22, 1);
            g_hero.invulnerable_frames = 64;
            if (!g_hero.glow_quads_timer)
                g_hero.glow_quads_timer = PAL_FRAMES(18);
            hero_play_sound(20, 0);
            return 0;
        }
        if (g_hero.state.control_mode == HERO_MODE_WATER_SURFACE)
            hero_set_move_state_l00_pal(114, 1);
        else if (g_hero.state.control_mode == HERO_MODE_SWIM)
            hero_set_move_state_l00_pal(115, 1);
        else if (*(int *)(slot + 0x24) & 8)
            hero_set_move_state_l00_pal(140, 1);
        else
            hero_set_move_state_l00_pal(22, 1);
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(v);
        } else {
            scale = PAL_SPEED(PER_SEC(3.3f));
            if (g_hero.on_magnet_ground)
                scale = 0.0f;
            hero_flatten_push_vector(v, special, scale, 0.034f);
            if (special && (unsigned char)slot[0x28] == 4)
                cam_scale_view_space_height(v, v, 2.0f);
        }
        break;
    }
    case HERO_AS_CLANK: {
        hero_set_move_state_l00_pal(66, 1);
        hero_flatten_push_vector(v, special, PAL_SPEED(PER_SEC(5)), 0.060000002f);
        break;
    }
    }
    FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, v);
    FastVecAdd(g_hero.motion.displacement, g_hero.motion.displacement, v);
    return 1;
}
