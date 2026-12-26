/* Scoped weapon update: targeting, zoom, firing, reload and muzzle light. */
#include "common.h"
#include "structs/point_light.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/camera.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/render.h"
#include "pvars/pulse_rifle.h"
#include "game/collision.h"

typedef union { u8 b[0x200]; s32 i[0x80]; } GameState;
typedef union { u8 b[0x70]; s32 i[0x1C]; char *p[0x1C]; } SoundSlot;

typedef struct {
    s16 zoomed;
    s16 fire_timer;
    f32 reload;
    f32 zoom_max;
    f32 zoom;
    s32 light;
    s32 flash;
    s32 model;
    char *record;
    s32 sound;
    s32 hud;
    s32 shots;
    s16 locked;
    s16 blink;
    char *target;
} ScopeState;

typedef struct { u8 b[0x10]; } TargetRecord;

extern u16 g_trigger_id_word[];
extern u8 g_beam_weapon_index[];

extern s32 g_render_state_word;
extern s32 g_frame_l00_counter;
extern f32 g_zoom_saved_param_a __attribute__((sda));
extern f32 g_zoom_saved_param_b __attribute__((sda));
extern f32 g_zoom_saved_param_c __attribute__((sda));
extern f32 g_zoom_saved_param_d __attribute__((sda));
extern f32 g_zoom_fov_value_a;
extern f32 g_zoom_fov_value_b;
extern f32 g_zoom_fov_value_c;
extern f32 g_zoom_fov_value_d;
extern f32 g_fast_math_ratio[];
extern char g_camera_l00_position[];
extern char *g_hit_l00_result[];
extern PointLight g_light_table[];
extern TargetRecord g_scoped_weapon_rumble_waves[];

extern void hud_add_moby_marker(void *, float, u32, void *, int, float, int, float, int);
extern int gfx_add_point_light(void *, float, float, u32);
extern void gfx_update_frame_time_scales(int);
extern void beam_fire_with_muzzle_flash(void *);
extern void beam_clear_particle_pool(int);

#define GAME ((GameState *)g_pad_state)

/* Per-frame update for the Pulse Rifle moby: lets the player zoom in, aim, fire and reload, and flashes the muzzle light. */
void UpdateScopedWeapon(Moby *moby)
{
    PulseRifleVars *st = moby->pvars;
    float saved[4];
    float muzzle[4];
    float offset[4];
    int found;
    int fire;

    if (g_hero.items[0].state == HERO_ITEM_RELEASED) {
        if (moby->state == 0)
            return;
        g_zoom_fov_value_b = g_zoom_saved_param_a;
        g_zoom_fov_value_c = g_zoom_saved_param_b;
        g_zoom_fov_value_d = g_zoom_saved_param_c;
        g_zoom_fov_value_a = g_zoom_saved_param_d;
        cam_set_value_target(0, 3, 1.1243411f, 0.005f, 0.2f, 0.0f);
        if (st->muzzle_light >= 0)
            gfx_free_point_light(st->muzzle_light);
        st->muzzle_light = -1;
        g_render_state_word = 0xE0;
        gfx_update_frame_time_scales(1);
        return;
    }
    if (g_hero.state.current == HERO_STATE_STAND_STILL) {
        if (moby->state == 4)
            return;
        moby->state = 4;
        if (st->muzzle_light >= 0)
            gfx_free_point_light(st->muzzle_light);
        st->muzzle_light = -1;
        g_zoom_fov_value_b = g_zoom_saved_param_a;
        g_zoom_fov_value_c = g_zoom_saved_param_b;
        g_zoom_fov_value_d = g_zoom_saved_param_c;
        g_zoom_fov_value_a = g_zoom_saved_param_d;
        cam_set_value_target(0, 3, 1.1243411f, 0.005f, 0.2f, 0.0f);
        gfx_update_frame_time_scales(1);
        return;
    }
    if (moby->state == 4)
        moby->state = 1;
    qcopy(saved, moby->position);
    if (moby->seq == moby->next_seq && (moby->anim_flags & MOBY_ANIM_ENDED))
        anim_start_blended_with_flags(moby, 1, 0, 2, 0);
    if (g_hero.item_mode != 0 && moby->state != 0) {
        if (g_frame_l00_counter & 4) {
            st->target = 0;
            st->locked = 0;
            vec_scale_to_length(muzzle, g_camera_l00_position + 0x230, 128.0f);
            FastVecAdd(muzzle, muzzle, g_camera_l00_position);
            if (CollLine(g_camera_l00_position, muzzle, 0x10, (s32)g_hero.moby, 0) != 0) {
                Moby *hit = (u8 *)g_hit_l00_result[0];
                if (hit != 0 && (hit->in_view) != 0) {
                    float *health = moby_get_target_info(hit);
                    if (moby_is_in_special_class_range(hit) != 0
                        || (health != 0 && *health > 0.0f && hit->pclass != 0
                            && *(s16 *)(*(u8 **)((char *)hit + 0x24) + 0x46) == 5)) {
                        st->target = (char *)hit;
                        st->locked = 1;
                    }
                }
            }
        }
        if (g_hero.weapon_cooldown == 0) {
            if (st->locked != 0) {
                st->blink++;
                if (st->blink > 20)
                    st->blink = 0;
                if (st->reload <= 0.0f && get_ammo(-1) != 0 && st->blink > 10)
                    hud_add_moby_marker(moby, 1.5f, 0x400000FF, 0, 0x20, 0.0f, -1, 90.0f, 4);
            }
            hud_add_moby_marker(moby, 2.0f, (st->reload > 0.0f && get_ammo(-1) != 0) ? 0x600000FF : 0x600FFF0F,
                          0, 0x27, 0.0f, -1, 90.0f, 4);
        }
    }
    switch (moby->state) {
    case 0: {
        float max;
        st->zoomed = 0;
        st->reload = 0.36666667f;
        moby->state = 3;
        max = fast_arc_tan(1.0f, g_fast_math_ratio[0]) * 2.0f;
        st->zoom_max = max;
        st->zoom = max + (0.17453295f - max) * 0.25f;
        g_zoom_saved_param_a = g_zoom_fov_value_b;
        g_zoom_saved_param_b = g_zoom_fov_value_c;
        g_zoom_saved_param_c = g_zoom_fov_value_d;
        g_zoom_saved_param_d = g_zoom_fov_value_a;
        st->flash = 0;
        st->locked = 0;
        st->blink = 0;
        st->target = 0;
        st->muzzle_light = -1;
        st->sound = -1;
        st->unk_24 = -1;
        st->handle = AcquireEntitySlot(moby, 0, &found);
        if (found == 0) {
            char *record = level_get_slot_body(moby->oclass, st->handle);
            int *size = level_get_slot_header(moby->oclass, st->handle);
            st->record = record;
            *size = mem_round_up_to_16(record + 0x2300) - (int)record;
        }
        if (st->handle >= 0)
            beam_clear_particle_pool(st->handle);
        break;
    }
    case 1: {
        float zoom_blend;
        if (g_hero.state.current == HERO_STATE_LOOK)
            hero_l00_set_move_state(HERO_STATE_LOOK_WITH_WEAPON, 1);
        fire = 1;
        if (g_hero.item_mode != 0) {
            fire = 0;
            if (fast_dec_word_timer(&g_hero.weapon_cooldown) != 0)
                fire = 1;
            if (st->zoomed == 0)
                g_render_state_word = 0;
            st->zoomed = 1;
        } else {
            g_hero.weapon_cooldown = 0x28;
        }
        if (g_hero.lock_target != 0)
            *(s32 *)&g_hero.aim_target = (s32)g_hero.lock_target;
        if (g_hero.item_mode != 0) {
            if ((g_pad_state.held & PAD_R1) && st->zoom > 0.17453295f) {
                SoundSlot *slot = VOICE_ROW(st->sound);
                if ((u8 *)slot->p[0x88 / 4] != moby || slot->b[0x74] == 0)
                    st->sound = PlayMobySound(2, 4, moby);
                g_trigger_id_word[0] = 0xFFFF;
                st->zoom -= 0.01f;
            } else if ((g_pad_state.held & PAD_R2) && st->zoom < st->zoom_max) {
                SoundSlot *slot = VOICE_ROW(st->sound);
                if ((u8 *)slot->p[0x88 / 4] != moby || slot->b[0x74] == 0)
                    st->sound = PlayMobySound(3, 4, moby);
                g_trigger_id_word[0] = 0xFFFF;
                st->zoom += 0.01f;
            } else {
                int h = st->sound;
                if (h != -1) {
                    SoundSlot *slot = VOICE_ROW(h);
                    if ((u8 *)slot->p[0x88 / 4] == moby && slot->b[0x74] != 0)
                        snd_stop_voice(h);
                }
                st->sound = -1;
            }
            if (st->zoom > st->zoom_max)
                st->zoom = st->zoom_max;
            else if (st->zoom < 0.17453295f)
                st->zoom = 0.17453295f;
            cam_set_value_target(0, 3, st->zoom, 0.02f, 0.2f, 0.0f);
            gfx_update_frame_time_scales(0);
        } else {
            int h = st->sound;
            if (h != -1) {
                SoundSlot *slot = VOICE_ROW(h);
                if ((u8 *)slot->p[0x88 / 4] == moby && slot->b[0x74] != 0)
                    snd_stop_voice(h);
            }
            st->sound = -1;
            if (st->zoomed != 0) {
                float max = st->zoom_max;
                st->zoom = max + (0.17453295f - max) * 0.25f;
                cam_set_value_target(0, 3, max, 0.005f, 0.2f, 0.0f);
                st->zoomed = 0;
                g_render_state_word = 0xE0;
                gfx_update_frame_time_scales(1);
            }
        }
        zoom_blend = (st->zoom - 0.17453295f) / (st->zoom_max - 0.17453295f);
        g_zoom_fov_value_b = (g_zoom_saved_param_a - 0.03f) * zoom_blend + 0.03f;
        g_zoom_fov_value_c = (g_zoom_saved_param_b - 0.4f) * zoom_blend + 0.4f;
        g_zoom_fov_value_a = (g_zoom_saved_param_d - 0.010471977f) * zoom_blend + 0.010471977f;
        if (g_hero.item_use_locked == 0 && (g_pad_state.pressed & g_hero.items[0].button_mask) && fire) {
            if (weapon_spend_ammo(-1, 1) != 0) {
                start_equipped_item_animation();
                st->unk_24 = actuator_play_waves(g_scoped_weapon_rumble_waves);
                st->fire_timer = 2;
                moby->state = 2;
                anim_start_blended(moby, 2, 0, 0);
            } else {
                PlayMobySound(1, 0, moby);
            }
        }
        if (!(g_pad_state.held & g_hero.items[0].button_mask) || get_ammo(-1) == 0 || g_hero.item_anim_active == 0) {
            if (st->unk_24 >= 0) {
                actuator_end_looping_waves(st->unk_24);
                st->unk_24 = -1;
            }
        }
        break;
    }
    case 2:
        if (g_hero.lock_target != 0)
            *(s32 *)&g_hero.aim_target = (s32)g_hero.lock_target;
        if (FastDecTimer(&st->fire_timer) != 0 || st->zoomed != 0) {
            int h = st->sound;
            if (h != -1) {
                SoundSlot *slot = VOICE_ROW(h);
                if ((u8 *)slot->p[0x88 / 4] == moby && slot->b[0x74] != 0)
                    snd_stop_voice(h);
            }
            st->sound = -1;
            PlayMobySound(0, 0, moby);
            beam_fire_with_muzzle_flash(moby);
            {
                WeaponRow *weapon = (WeaponRow *)&g_weapon_l00_table[g_beam_weapon_index[0]].is_weapon;
                st->reload = 1.0f / weapon->shots_per_second;
            }
            moby->state = 3;
            if (++st->shots == 5)
                subtitle_request_voice_line(0x9F3, 0x4A);
        }
        break;
    case 3:
        if (fast_dec_float_timer(&st->reload) != 0)
            moby->state = 1;
        break;
    }
    if (st->flash != 0) {
        if (fast_dec_word_timer(&st->flash) != 0) {
            if (st->muzzle_light >= 0)
                gfx_free_point_light(st->muzzle_light);
            st->muzzle_light = -1;
        } else {
            if (st->muzzle_light == -1)
                st->muzzle_light = gfx_add_point_light(moby->position, 15.0f, 0.0f, 0x7F608060);
            if (st->muzzle_light >= 0) {
                float flash_fraction;
                if (g_hero.item_near_wall == 1) {
                    moby_transform_joint_to_world(moby, 0, muzzle);
                    vec_scale_to_length(offset, moby->rot_rows[1], -1.5f);
                } else {
                    moby_transform_joint_to_world(moby, 0, muzzle);
                    vec_scale_to_length(offset, g_hero.facing, 1.5f);
                }
                {
                    float (*positions)[8] = (float (*)[8])g_light_table[0].position;
                    PointLight *lights;
                    FastVecAdd(positions[st->muzzle_light], muzzle, offset);
                    lights = (PointLight *)((char *)positions - 0x10);
                    lights[st->muzzle_light].position[3] = 15.0f;
                    flash_fraction = IntToFloat(st->flash) / IntToFloat(30);
                    lights[st->muzzle_light].green = flash_fraction;
                    lights[st->muzzle_light].red = flash_fraction * 0.75f;
                    lights[st->muzzle_light].blue = lights[st->muzzle_light].red;
                }
            }
        }
    }
}
