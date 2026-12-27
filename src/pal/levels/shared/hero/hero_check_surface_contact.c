#include "common.h"
#include "enums/hero_state.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "game/math.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"

extern float g_disturb_grid_params_l04 MACRO_ADDR, g_surface_box_origin_y_l04 MACRO_ADDR;
extern int g_current_game_mode_alt[] __attribute__((sda));
extern unsigned char g_multiplier_kills MACRO_ADDR;
extern unsigned char g_bolt_multiplier MACRO_ADDR;
extern char g_impact_queue_l04[];
extern float fade_reduce_value_pal(float);
extern s32 hero_set_move_state_l04_pal(int,int);
extern void AdjustPlayerHealth_pal(int);
extern f32 g_particle_speeds[];
extern f32 g_particle_sizes[];
extern f32 g_particle_uv_offsets[];
extern f32 g_particle_life_rates[];
extern u8 g_particle_sprite_flags[];
extern u16 g_particle_fade_in_timers[];
extern u16 g_particle_fade_out_timers[];
extern u16 g_particle_delay_timers[];
#define MACRO_ADDR __attribute__((section(".sdata")))
extern s32 g_particle_life_step MACRO_ADDR;
extern u16 g_particle_life_reload MACRO_ADDR;
extern f32 g_particle_speeds[];
extern f32 g_particle_sizes[];
extern f32 g_particle_uv_offsets[];
extern f32 g_particle_life_rates[];
extern u8 g_particle_sprite_flags[];
extern u16 g_particle_fade_in_timers[];
extern u16 g_particle_fade_out_timers[];
extern u16 g_particle_delay_timers[];
extern s32 g_particle_life_step;
extern u16 g_particle_life_reload;

/* Check the hero's surface contact and optionally apply its movement impulse. */
int hero_check_surface_contact_pal(int update) {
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
        surface_entry->damage = fade_reduce_value_pal(surface_entry->damage);
        if (surface_entry->damage == 0.0f) return 0;
    }
    g_hero.damage_source_moby = surface_entry->source;
    if (!update) return 1;
    hero_clear_tracked_slots();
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
            hero_set_move_state_l04_pal(HERO_STATE_ELECTRIC_DEATH, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK ||
             g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode) &&
            !(surface_entry->flags & 8)) {
            Impact *surface_moby = moby_get_hit(g_hero.moby, 1, 0);
            if (surface_moby) AdjustPlayerHealth_pal(FloatToInt(surface_moby->damage));
            if (!g_hero.health.hp) hero_set_move_state_l04_pal(HERO_STATE_HURT, 1);
            g_hero.invulnerable_frames = 0x40;
            if (!g_hero.glow_quads_timer) g_hero.glow_quads_timer = 0xF;
            hero_play_sound(20, 0);
            return 0;
        }
        if (g_hero.state.control_mode == 0x12) hero_set_move_state_l04_pal(HERO_STATE_WATER_SURFACE_HURT, 1);
        else if (g_hero.state.control_mode == 0x11) hero_set_move_state_l04_pal(HERO_STATE_SWIM_HURT, 1);
        else if (surface_entry->flags & 8) hero_set_move_state_l04_pal(HERO_STATE_SURFACE_HURT, 1);
        else hero_set_move_state_l04_pal(HERO_STATE_HURT, 1);
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(&delta);
        } else {
            impulse_amount = PAL_SPEED(PER_SEC(3.3f));
            if (g_hero.on_magnet_ground) impulse_amount = 0.0f;
            hero_flatten_push_vector(&delta, is_special, impulse_amount, 0.034f);
            if (is_special && surface_entry->kind == 4)
                cam_scale_view_space_height(&delta, &delta, 2.0f);
        }
    }
    FastVecAdd(((unsigned char *)g_hero.rot_matrix) + 0xF0, ((unsigned char *)g_hero.rot_matrix) + 0xF0, &delta);
    FastVecAdd(((unsigned char *)g_hero.rot_matrix) + 0x110, ((unsigned char *)g_hero.rot_matrix) + 0x110, &delta);
    return 1;
}
