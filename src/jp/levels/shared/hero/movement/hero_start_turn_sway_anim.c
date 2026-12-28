#include "common.h"
#include "enums/hero_state.h"
#include "structs/path.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/mob_list.h"
#include "structs/collision.h"
#include "structs/impact.h"
#include "pvars/particle_emitter.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "structs/pad.h"
#include "vector_math.h"
#include "structs/camera.h"
#include "structs/moby_motion.h"
#include "structs/water_pool.h"
extern float fade_get_value(void);
extern f32 fade_reduce_value(float amount);
#include "game/render.h"
#include "game/particles.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/camera.h"
#include "pvars/bomb_glove_shot.h"

extern int g_current_game_mode_alt[] __attribute__((sda));
extern unsigned char g_multiplier_kills MACRO_ADDR;
extern unsigned char g_bolt_multiplier MACRO_ADDR;
extern char g_impact_queue_l04[];
extern void hero_stop_slot_sounds(void);
extern void hero_build_relative_point(void *,int,float,float,float);
extern s32 SetHeroMoveState_l04_jp(int,int);
extern Impact *moby_get_hit(void *,int,int);
extern void AdjustPlayerHealth_jp(int);
extern int hero_play_sound(int,int);
extern void hero_flatten_push_vector(void *,int,float,float);

/* Check the hero's surface contact and optionally apply its movement impulse. */
int hero_check_surface_contact_jp(int update) {
    Impact *surface_entry;
    Moby *surface_moby;
    Vec4 delta;
    int is_special;
    float impulse_amount;

    if (g_hero.state.control_mode == 20) return 0;
    if (g_hero.state.control_mode == 7) return 0;
    if (g_hero.state.current == HERO_STATE_RIDE) return 0;
    if (g_hero.invulnerable_frames) return 0;
    if (g_current_game_mode_alt[0]) return 0;
    g_hero.damage_source_moby = 0;
    surface_moby = g_hero.moby;
    if (surface_moby->hit_slot == 255) return 0;
    surface_entry = (Impact *)(g_impact_queue_l04 + surface_moby->hit_slot * 64);
    if (surface_entry->target != surface_moby) return 0;
    if (!(surface_entry->flags & 9)) return 0;
    if (surface_entry->damage != 0.0f) {
        g_multiplier_kills = 0;
        g_bolt_multiplier = 1;
    }
    if (fade_get_value() != 0.0f && !g_hero.vehicle_mode) {
        surface_entry->damage = fade_reduce_value(surface_entry->damage);
        if (surface_entry->damage == 0.0f) return 0;
    }
    g_hero.damage_source_moby = surface_entry->source;
    if (!update) return 1;
    hero_stop_slot_sounds();
    is_special = 0;
    if (surface_entry->has_push & 1) {
        qcopy(&delta, surface_entry->push);
        if (surface_entry->push[3] == HIT_PUSH_MARK) is_special = 1;
    } else if (surface_entry->source) {
        FastVecSub(delta.f, (float *)(((unsigned char *)g_hero.rot_matrix) + 0x80),
                     (float *)(*(char * *)&surface_entry->source + 0x10));
    } else {
        hero_build_relative_point(&delta, 0, -1.0f, 0.0f, 0.0f);
    }
    if (!g_hero.vehicle_mode) {
        Moby *surface_moby = g_hero.damage_source_moby;
        if (surface_moby && (surface_moby->oclass == MOBY_CLASS_ELECTRIC_ARC_LIGHT || surface_moby->oclass == MOBY_CLASS_FLEET_TURRET_SHOT)) {
            SetHeroMoveState_l04_jp(HERO_STATE_ELECTRIC_DEATH, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK ||
             g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode) &&
            !(surface_entry->flags & 8)) {
            Impact *surface_moby = moby_get_hit(g_hero.moby, 1, 0);
            if (surface_moby) AdjustPlayerHealth_jp(FloatToInt(surface_moby->damage));
            if (!g_hero.health.hp) SetHeroMoveState_l04_jp(HERO_STATE_HURT, 1);
            g_hero.invulnerable_frames = 0x4D;
            if (!g_hero.glow_quads_timer) g_hero.glow_quads_timer = 0x12;
            hero_play_sound(20, 0);
            return 0;
        }
        if (g_hero.state.control_mode == 0x12) SetHeroMoveState_l04_jp(HERO_STATE_WATER_SURFACE_HURT, 1);
        else if (g_hero.state.control_mode == 0x11) SetHeroMoveState_l04_jp(HERO_STATE_SWIM_HURT, 1);
        else if (surface_entry->flags & 8) SetHeroMoveState_l04_jp(HERO_STATE_SURFACE_HURT, 1);
        else SetHeroMoveState_l04_jp(HERO_STATE_HURT, 1);
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(&delta);
        } else {
            impulse_amount = PER_SEC(3.3f);
            if (g_hero.on_magnet_ground) impulse_amount = 0.0f;
            hero_flatten_push_vector(&delta, is_special, impulse_amount, 0.028333336f);
            if (is_special && surface_entry->kind == 4)
                cam_scale_view_space_height(&delta, &delta, 2.0f);
        }
    }
    FastVecAdd(((unsigned char *)g_hero.rot_matrix) + 0xF0, ((unsigned char *)g_hero.rot_matrix) + 0xF0, &delta);
    FastVecAdd(((unsigned char *)g_hero.rot_matrix) + 0x110, ((unsigned char *)g_hero.rot_matrix) + 0x110, &delta);
    return 1;
}

#ifndef MACRO_ADDR
#define MACRO_ADDR __attribute__((section(".sdata")))
#endif
