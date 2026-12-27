/* tesla_claw_update_pal, the PAL copy of weapon_update_dual_beam_targets: the same C, with its timers at 50 Hz, the
   acquisition limits and the g_frame_counter records scaled by PAL_FRAMES(x), and the length
   blend and light fade rescaled by 6/5 and 5/4. */
#include "common.h"
#include "structs/moby_blocks.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/point_light.h"
#include "structs/usage_stat.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/collision.h"
typedef struct {
    Vec4 start, end;
    char *target;
    float length;
    short target_age, secondary_age;
    int timer, light, fade;
    char *secondary;
    short ammo_timer, cooldown, target_ready, secondary_ready, target_timer, secondary_timer;
    int sound;
} DualBeamState;
extern float g_beam_scale_factor NOT_SDA;
extern u8 g_tesla_claw_weapon_index[];
extern PointLight g_point_lights[];
extern int g_tether_reset_flag __attribute__((sda)), g_tether_timer __attribute__((sda));
extern u32 g_frame_counter, g_current_map_index;
extern UsageStat g_statistics_table[], g_progress_statistics[];
extern int stub_empty_6(int);
extern int stub_empty_5(int, int);
extern void hud_add_moby_marker(void *, u32, void *, int, int, int, float, float, float);
extern s16 gfx_add_point_light(void *, int, float, float);
extern void initialize_electric_water_bolt_effect_pal(char *), lock_on_update_tether_chain_pal(char *), beam_draw_ribbons_pal(void *);

/* Maintains two beam targets, their acquisition delays, ammunition and the light/sound state. */
void tesla_claw_update_pal(Moby *actor) {
    Vec4 direction, offset;
    float local[4] __attribute__((aligned(16)));
    DualBeamState *beam;
    TargetInfo *entry;
    VoicePoolRow *sound;
    int stopping, active, permitted, ammo, limit;
    float fade;

    stopping = g_hero.items[0].state == HERO_ITEM_RELEASED;
    beam = actor->pvars;
    if ((g_pad_state.pressed & g_hero.items[0].button_mask) && !g_hero.item_use_locked) beam->length = 0.8f;
    g_beam_scale_factor = 0.9f;
    active = 0;
    permitted = 1;
    ammo = stub_empty_6(-1);
    if (g_hero.state.current == HERO_STATE_LOOK) {
        if (!fast_dec_word_timer(&g_hero.weapon_cooldown)) permitted = 0;
        else hud_add_moby_marker(actor, !stub_empty_6(-1) ? 0x600000FF : 0x600FFF0F, 0, 31, -1, 4, 1, 0, 90);
    } else g_hero.weapon_cooldown = 33;
    if ((g_pad_state.held & g_hero.items[0].button_mask) && (u8)(s8)actor->state != 4 && (u8)(s8)actor->state &&
        !g_hero.item_use_locked && g_hero.state.current != HERO_STATE_STAND_STILL && g_hero.items[0].ready_frames >= 19 && permitted) {
        if (!beam->timer) {
            if (ammo > 0) {
            if (FastDecTimer(&beam->ammo_timer)) {
                FastDecTimer(&beam->target_timer);
                FastDecTimer(&beam->secondary_timer);
                stub_empty_5(-1, 1);
                beam->ammo_timer = 8;
            }
            if (beam->light == -1) beam->light = gfx_add_point_light(actor->position, 0, 7.5f, 0);
            else if (beam->fade < 8) beam->fade++;
            active = 1;
            if (beam->target) {
                if (FastDiffRots(g_hero.motion.rot[2],
                                  fast_arc_tan(((Moby *)beam->target)->position[0] - g_hero.motion.pos[0],
                                                ((Moby *)beam->target)->position[1] - g_hero.motion.pos[1])) > 2.0943f ||
                    !((u8 *)beam->target)[0x31] || fast_vec_dist(beam->target + 0x10, g_hero.motion.pos) > 20) {
                    beam->target = 0;
                    beam->target_ready = 0;
                }
            }
            if (beam->secondary) {
                if (FastDiffRots(g_hero.motion.rot[2],
                                  fast_arc_tan(((Moby *)beam->secondary)->position[0] - g_hero.motion.pos[0],
                                                ((Moby *)beam->secondary)->position[1] - g_hero.motion.pos[1])) > 2.0943f ||
                    !((u8 *)beam->secondary)[0x31] || fast_vec_dist(beam->secondary + 0x10, g_hero.motion.pos) > 20) {
                    beam->secondary = 0;
                    beam->secondary_ready = 0;
                }
            }
            gravity_get_up_direction(beam, &direction, 1);
            qcopy(&beam->start, actor->position);
            FastVecScale(&offset, &direction, 0.7f);
            FastVecAdd(&beam->start, &beam->start, &offset);
            qcopy(&beam->end, &beam->start);
            if (beam->target && beam->target_ready) {
                limit = 50;
                beam->target_age++;
                entry = moby_get_target_info(beam->target);
                if (entry && entry->max_health == 1) limit = 5;
                if (beam->target_age >= PAL_FRAMES(limit)) {
                    beam->target = 0;
                    beam->target_ready = 0;
                }
            } else beam->target_age = 0;
            if (beam->secondary && beam->secondary_ready) {
                limit = 50;
                beam->secondary_age++;
                entry = moby_get_target_info(beam->secondary);
                if (entry && entry->max_health == 1) limit = 5;
                if (beam->secondary_age >= PAL_FRAMES(limit)) {
                    beam->secondary = 0;
                    beam->secondary_ready = 0;
                }
            } else beam->secondary_age = 0;
            beam->length += ((g_weapon_table[g_tesla_claw_weapon_index[0]].level ? 18.0f : 12.0f) - beam->length) * PAL_SPEED(0.07f);
            if (g_hero.item_near_wall == 1) {
                moby_transform_joint_to_world(actor, 0, &beam->start);
                local[0] = 0;
                local[1] = -beam->length;
                local[2] = 0;
                matrix_mul_vec3(local, local, actor->rot_rows);
                FastVecAdd(&beam->end, &beam->start, local);
            } else {
                moby_transform_joint_to_world(actor, 0, &beam->start);
                vec_scale_to_length(&beam->end, g_hero.basis, beam->length);
                FastVecAdd(&beam->end, &beam->start, &beam->end);
            }
            initialize_electric_water_bolt_effect_pal(actor);
            lock_on_update_tether_chain_pal(actor);
            gfx_register_overlay_draw_callback(beam_draw_ribbons_pal, actor);
            } else {
                beam->target = 0;
                beam->secondary = 0;
                beam->target_ready = 0;
                beam->secondary_ready = 0;
                beam->target_timer = 0;
                beam->secondary_timer = 0;
            }
        }
    } else {
        beam->target = 0;
        beam->secondary = 0;
        beam->target_ready = 0;
        beam->secondary_ready = 0;
    }
    if (!active) {
        g_tether_reset_flag = 1;
        if (beam->fade > 0) beam->fade--;
        if (beam->sound != -1) {
            sound = VOICE_ROW(beam->sound);
            if ((char *)sound->voice.moby == actor && sound->voice.state) snd_stop_voice(beam->sound);
        }
        beam->sound = -1;
    } else {
        if (!snd_is_voice_playing_for_owner(actor, beam->sound)) beam->sound = PlayMobySound(4, 4, actor);
    }
    if (!beam->target || (u8)beam->target[0x20] == 0xFE || (u8)beam->target[0x20] == 0xFD ||
        !(((Moby *)beam->target)->flags & MOBY_IS_TARGET))
        beam->target_ready = 1;
    if (!beam->secondary || (u8)beam->secondary[0x20] == 0xFE || (u8)beam->secondary[0x20] == 0xFD ||
        !(((Moby *)beam->secondary)->flags & MOBY_IS_TARGET))
        beam->secondary_ready = 1;
    switch ((u8)(s8)actor->state) {
    case 0:
        beam->timer = 13;
        beam->light = gfx_add_point_light(&beam->start, 0, 0, 0);
        g_tether_reset_flag = 1;
        actor->state = 1;
        beam->cooldown = 20;
        beam->sound = -1;
        beam->secondary = 0;
        beam->target = 0;
        beam->target_ready = 0;
        beam->secondary_ready = 0;
        beam->secondary_timer = 0;
        beam->target_timer = 0;
        g_tether_timer = 8;
        break;
    case 1:
        fast_dec_word_timer(&beam->timer);
        if (active) {
            stub_empty_10();
            actor->state = 3;
        }
        if ((g_pad_state.pressed & g_hero.items[0].button_mask) && !g_hero.item_use_locked) {
            if (active) {
                if (g_statistics_table[18].count < 0xFFFF) g_statistics_table[18].count++;
                if (g_statistics_table[18].last_time < PAL_FRAMES(g_frame_counter)) g_statistics_table[18].last_time = PAL_FRAMES(g_frame_counter);
                g_statistics_table[18].level_mask = (g_statistics_table[18].level_mask | (1 << g_current_map_index)) | 0x80000000;
                stub_empty_10();
                actor->state = 3;
            } else {
                beam->target = 0;
                beam->secondary = 0;
                beam->target_ready = 0;
                beam->secondary_ready = 0;
                actor->state = 1;
                PlayMobySound(0, 0, actor);
                stub_empty_11();
            }
        }
        break;
    case 3:
        if (!((u32)g_pad_state.released &g_hero.items[0].button_mask) && active && !g_hero.item_use_locked) break;
        if (g_hero.item_anim_frames > 58) {
            if (g_progress_statistics[26].count < 0xFFFF) g_progress_statistics[26].count++;
        }
        if (g_progress_statistics[26].last_time < PAL_FRAMES(g_frame_counter)) g_progress_statistics[26].last_time = PAL_FRAMES(g_frame_counter);
        g_progress_statistics[26].level_mask = (g_progress_statistics[26].level_mask | (1 << g_current_map_index)) | 0x80000000;
        if (g_hero.item_anim_frames < PAL_FRAMES(30)) g_hero.short_beam_count++;
        else g_hero.short_beam_count = 0;
        beam->target = 0;
        beam->secondary = 0;
        beam->target_ready = 0;
        beam->secondary_ready = 0;
        beam->length = 0;
        stub_empty_11();
        actor->state = 1;
        break;
    case 2:
    case 4:
    case 5:
        break;
    }
    if (beam->light != -1) {
        qzero_nc(&direction);
        direction.f[0] = 2;
        direction.f[2] = 2;
        matrix_mul_vec3(&direction, &direction, g_hero.basis);
        (g_point_lights + beam->light)->position[0] = g_hero.motion.pos[0] + direction.f[0];
        (g_point_lights + beam->light)->position[1] = g_hero.motion.pos[1] + direction.f[1];
        (g_point_lights + beam->light)->position[2] = g_hero.motion.pos[2] + direction.f[2];
        (g_point_lights + beam->light)->radius = 7.5f;
        fade = IntToFloat(beam->fade) * 0.125f;
        (g_point_lights + beam->light)->blue = fade;
        (g_point_lights + beam->light)->green = fade * 0.7f;
        (g_point_lights + beam->light)->red = (g_point_lights + beam->light)->green;
        if (stopping && beam->light != -1) {
            gfx_free_point_light(beam->light);
            beam->light = -1;
        }
    }
    if (stopping && beam->light == -1) actor->state = 4;
}
