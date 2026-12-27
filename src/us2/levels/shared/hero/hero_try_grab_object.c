#include "common.h"
#include "units.h"
#include "game/hero.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/camera.h"

#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/hit_info.h"
#include "game/render.h"
extern char g_impact_queue_l00[];
extern int g_current_game_mode_l00 __attribute__((sda));
extern unsigned char g_contact_hit_flag __attribute__((sda));
extern unsigned char g_bolt_multiplier __attribute__((sda));
extern void AdjustPlayerHealth_us2(int);

/* Checks whether the hero can grab the object it is next to and, if asked, starts the grab and pushes the hero toward it. Returns 1 when a grab is possible. */
int hero_try_grab_object_us2(int apply)
{
    float v[4] __attribute__((aligned(16)));
    Moby *obj;
    char *slot;
    Moby *p;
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
        g_contact_hit_flag = 0;
        g_bolt_multiplier = 1;
    }
    if (fade_get_value() != 0.0f && !g_hero.vehicle_mode) {
        *(float *)(slot + 0x2c) = fade_reduce_value(*(float *)(slot + 0x2c));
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
        if (p && (p->oclass == MOBY_CLASS_ELECTRIC_ARC_LIGHT || p->oclass == MOBY_CLASS_FLEET_TURRET_SHOT)) {
            stub_empty_8(125, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode) &&
            !(*(int *)(slot + 0x24) & 8)) {
            p = moby_get_hit(g_hero.moby, 1, 0);
            if (p)
                AdjustPlayerHealth_us2(FloatToInt(p->scale));
            if (!g_hero.health.hp)
                stub_empty_8(22, 1);
            g_hero.invulnerable_frames = 77;
            if (!g_hero.glow_quads_timer)
                g_hero.glow_quads_timer = 18;
            hero_play_sound(20, 0);
            return 0;
        }
        if (g_hero.state.control_mode == HERO_MODE_WATER_SURFACE)
            stub_empty_8(114, 1);
        else if (g_hero.state.control_mode == HERO_MODE_SWIM)
            stub_empty_8(115, 1);
        else if (*(int *)(slot + 0x24) & 8)
            stub_empty_8(140, 1);
        else
            stub_empty_8(22, 1);
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(v);
        } else {
            scale = PER_SEC(3.3f);
            if (g_hero.on_magnet_ground)
                scale = 0.0f;
            hero_flatten_push_vector(v, special, scale, 0.028333336f);
            if (special && (unsigned char)slot[0x28] == 4)
                cam_scale_view_space_height(v, v, 2.0f);
        }
        break;
    }
    case HERO_AS_CLANK: {
        stub_empty_8(66, 1);
        hero_flatten_push_vector(v, special, PER_SEC(5), PER_SEC(3));
        break;
    }
    }
    FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, v);
    FastVecAdd(g_hero.motion.displacement, g_hero.motion.displacement, v);
    return 1;
}
