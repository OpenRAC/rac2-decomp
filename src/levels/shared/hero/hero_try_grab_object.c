#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/hit_info.h"


extern char g_grab_slot_table[];
extern int g_game_l00_mode __attribute__((sda));
extern unsigned char g_contact_hit_flag __attribute__((sda));
extern unsigned char g_bolt_multiplier __attribute__((sda));
extern float fade_get_value(void);
extern float fade_reduce_value(float);
extern void hero_clear_tracked_slots(void);
extern void FastVecSub(void *, void *, void *);
extern void hero_build_relative_point(void *, int, float, float, float);
extern void ref_L00_002B2CC8_0(int, int);
extern void *moby_get_hit(void *, int, int);
extern int FloatToInt(float);
extern void AdjustPlayerHealth(int);
extern int hero_play_sound(int, int);
extern void hero_flatten_push_vector(void *, int, float, float);
extern void cam_scale_view_space_height(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);


/* Checks whether the hero can grab the object it is next to and, if asked, starts the grab and pushes the hero toward it. Returns 1 when a grab is possible. */
int hero_try_grab_object(int apply)
{
    float push_vec[4] __attribute__((aligned(16)));
    Moby *target_moby;
    char *slot;
    Moby *other;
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
    if (g_game_l00_mode)
        return 0;
    g_hero.damage_source_moby = 0;
    target_moby = g_hero.moby;
    if ((unsigned char)(char)target_moby->hit_slot == 255)
        return 0;
    slot = g_grab_slot_table + (unsigned char)(char)target_moby->hit_slot * 64;
    if (*(char **)(slot + 0x38) != target_moby || !(*(int *)(slot + 0x24) & 9))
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
        *(int *)&g_hero.unk_6C4 = (int)slot;
        g_hero.grind_hit = 1;
        return 0;
    }
    if (!apply)
        return 1;
    hero_clear_tracked_slots();
    special = 0;
    if (*(int *)(slot + 0x30) & 1) {
        qcopy(push_vec, slot + 0x10);
        if (*(float *)(slot + 0x1c) == HIT_PUSH_MARK)
            special = 1;
    } else if (*(int *)(slot + 0x20)) {
        FastVecSub(push_vec, g_hero.motion.pos,
                     *(char **)(slot + 0x20) + 0x10);
    } else {
        hero_build_relative_point(push_vec, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (g_hero.vehicle_mode) {
    case HERO_AS_RATCHET: {
        other = g_hero.damage_source_moby;
        if (other && (other->oclass == 1259 /* moby class 1259 */ || other->oclass == 1368 /* moby class 1368 */)) {
            ref_L00_002B2CC8_0(125, 1);
            return 1;
        }
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode) &&
            !(*(int *)(slot + 0x24) & 8)) {
            other = moby_get_hit(g_hero.moby, 1, 0);
            if (other)
                AdjustPlayerHealth(FloatToInt(other->scale));
            if (!g_hero.health.hp)
                ref_L00_002B2CC8_0(22, 1);
            g_hero.invulnerable_frames = 77;
            if (!g_hero.glow_quads_timer)
                g_hero.glow_quads_timer = 18;
            hero_play_sound(20, 0);
            return 0;
        }
        if (g_hero.state.control_mode == HERO_MODE_WATER_SURFACE)
            ref_L00_002B2CC8_0(114, 1);
        else if (g_hero.state.control_mode == HERO_MODE_SWIM)
            ref_L00_002B2CC8_0(115, 1);
        else if (*(int *)(slot + 0x24) & 8)
            ref_L00_002B2CC8_0(140, 1);
        else
            ref_L00_002B2CC8_0(22, 1);
        if (g_hero.state.current == HERO_STATE_SURFACE_HURT) {
            qzero(push_vec);
        } else {
            scale = 0.055000003f;
            if (g_hero.on_magnet_ground)
                scale = 0.0f;
            hero_flatten_push_vector(push_vec, special, scale, 0.028333336f);
            if (special && (unsigned char)slot[0x28] == 4)
                cam_scale_view_space_height(push_vec, push_vec, 2.0f);
        }
        break;
    }
    case HERO_AS_CLANK: {
        ref_L00_002B2CC8_0(66, 1);
        hero_flatten_push_vector(push_vec, special, 0.083333336f, 0.050000004f);
        break;
    }
    }
    FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, push_vec);
    FastVecAdd(g_hero.motion.displacement, g_hero.motion.displacement, push_vec);
    return 1;
}
