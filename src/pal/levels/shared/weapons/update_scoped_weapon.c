#include "include_asm.h"

#include "common.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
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
typedef struct { f32 radius, spread, power, reserved; f32 position[4]; } MuzzleLight;
typedef struct { u8 pad[0x54]; f32 rate; u8 tail[0x88]; } WeaponEntry;
typedef struct { u8 b[0x10]; } TargetRecord;
extern PadState g_pad_state;
extern SoundVoices g_sound_state;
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
extern MuzzleLight g_light_table[];
extern WeaponRow g_weapon_l00_table[];
extern TargetRecord g_scoped_weapon_rumble_waves[];
extern void cam_set_value_target(int, int, float, float, float, float);
extern void hud_add_moby_marker(void *, float, u32, void *, int, float, int, float, int);
extern int CollLine(void *, void *, int, int, void *);
extern int fast_dec_word_timer(void *);
extern int FastDecTimer(void *);
extern int fast_dec_float_timer(void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float fast_arc_tan(float, float);
extern float IntToFloat(int);
extern int subtitle_request_voice_line_pal(int, int);
extern int gfx_add_point_light(float, void *, u32, float);
extern void gfx_free_point_light(s32);
extern void anim_start_blended_pal(void *, int, int, int);
extern void anim_start_blended_with_flags(void *, int, int, int, int);
extern float *moby_get_private_value_0(void *);
extern int moby_is_in_special_class_range(void *);
extern void snd_stop_voice(s32);
extern int PlayMobySound(int, int, void *);
extern void start_equipped_item_animation_pal(void);
extern s32 hero_l00_set_move_state_pal(int, int);
extern int weapon_spend_ammo(int, int);
extern int get_ammo(int);
extern int actuator_play_waves(TargetRecord *);
extern void actuator_end_looping_waves(int);
extern int AcquireEntitySlot(void *, int, int *);
extern char *mem_round_up_to_16(char *);
extern char *level_get_slot_body(int, int);
extern int *level_get_slot_header(int, int);
extern void gfx_update_frame_time_scales(int);
extern void beam_fire_with_muzzle_flash_pal(void *);
extern void beam_clear_particle_pool(int);
#define GAME ((GameState *)D_00138180)

/* Scoped weapon update: handles the zoom camera, lock-on target marker, firing, reload and muzzle light. (PAL: this release's version) */
void UpdateScopedWeapon_pal(Moby *moby)
{
    ScopeState *scope = moby->pvars;
    float saved[4];
    float vec_a[4];
    float vec_b[4];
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
        if (scope->light >= 0)
            gfx_free_point_light(scope->light);
        scope->light = -1;
        g_render_state_word = 0xE0;
        gfx_update_frame_time_scales(1);
        return;
    }
    if (g_hero.state.current == HERO_STATE_STAND_STILL) {
        if (moby->state == 4)
            return;
        moby->state = 4;
        if (scope->light >= 0)
            gfx_free_point_light(scope->light);
        scope->light = -1;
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
            scope->target = 0;
            scope->locked = 0;
            vec_scale_to_length(vec_a, g_camera_l00_position + 0x230, 128.0f);
            FastVecAdd(vec_a, vec_a, g_camera_l00_position);
            if (CollLine(g_camera_l00_position, vec_a, 0x10, (s32)g_hero.moby, 0) != 0) {
                u8 *hit = (u8 *)g_hit_l00_result[0];
                if (hit != 0 && hit[0x31] != 0) {
                    float *health = moby_get_private_value_0(hit);
                    if (moby_is_in_special_class_range(hit) != 0
                        || (health != 0 && *health > 0.0f && *(u8 **)(hit + 0x24) != 0
                            && *(s16 *)(*(u8 **)(hit + 0x24) + 0x46) == 5)) {
                        scope->target = (char *)hit;
                        scope->locked = 1;
                    }
                }
            }
        }
        if (g_hero.weapon_cooldown == 0) {
            if (scope->locked != 0) {
                scope->blink++;
                if (scope->blink > 17)
                    scope->blink = 0;
                if (scope->reload <= 0.0f && get_ammo(-1) != 0 && scope->blink > 8)
                    hud_add_moby_marker(moby, 1.5f, 0x400000FF, 0, 0x20, 0.0f, -1, 90.0f, 4);
            }
            hud_add_moby_marker(moby, 2.0f, (scope->reload > 0.0f && get_ammo(-1) != 0) ? 0x600000FF : 0x600FFF0F,
                          0, 0x27, 0.0f, -1, 90.0f, 4);
        }
    }
    switch (moby->state) {
    case 0: {
        float max;
        scope->zoomed = 0;
        scope->reload = 0.36666667f;
        moby->state = 3;
        max = fast_arc_tan(1.0f, g_fast_math_ratio[0]) * 2.0f;
        scope->zoom_max = max;
        scope->zoom = max + (0.17453295f - max) * 0.25f;
        g_zoom_saved_param_a = g_zoom_fov_value_b;
        g_zoom_saved_param_b = g_zoom_fov_value_c;
        g_zoom_saved_param_c = g_zoom_fov_value_d;
        g_zoom_saved_param_d = g_zoom_fov_value_a;
        scope->flash = 0;
        scope->locked = 0;
        scope->blink = 0;
        scope->target = 0;
        scope->light = -1;
        scope->sound = -1;
        scope->hud = -1;
        scope->model = AcquireEntitySlot(moby, 0, &found);
        if (found == 0) {
            char *record = level_get_slot_body(moby->oclass, scope->model);
            int *size = level_get_slot_header(moby->oclass, scope->model);
            scope->record = record;
            *size = mem_round_up_to_16(record + 0x2300) - (int)record;
        }
        if (scope->model >= 0)
            beam_clear_particle_pool(scope->model);
        break;
    }
    case 1: {
        float t;
        if (g_hero.state.current == HERO_STATE_LOOK)
            hero_l00_set_move_state_pal(HERO_STATE_LOOK_WITH_WEAPON, 1);
        fire = 1;
        if (g_hero.item_mode != 0) {
            fire = 0;
            if (fast_dec_word_timer(&g_hero.weapon_cooldown) != 0)
                fire = 1;
            if (scope->zoomed == 0)
                g_render_state_word = 0;
            scope->zoomed = 1;
        } else {
            g_hero.weapon_cooldown = 0x21;
        }
        if (g_hero.lock_target != 0)
            *(s32 *)&g_hero.aim_target = (s32)g_hero.lock_target;
        if (g_hero.item_mode != 0) {
            if ((g_pad_state.held & PAD_R1) && scope->zoom > 0.17453295f) {
                SoundSlot *s = VOICE_ROW(scope->sound);
                if ((u8 *)s->p[0x88 / 4] != moby || s->b[0x74] == 0)
                    scope->sound = PlayMobySound(2, 4, moby);
                g_trigger_id_word[0] = 0xFFFF;
                scope->zoom -= 0.01f;
            } else if ((g_pad_state.held & PAD_R2) && scope->zoom < scope->zoom_max) {
                SoundSlot *s = VOICE_ROW(scope->sound);
                if ((u8 *)s->p[0x88 / 4] != moby || s->b[0x74] == 0)
                    scope->sound = PlayMobySound(3, 4, moby);
                g_trigger_id_word[0] = 0xFFFF;
                scope->zoom += 0.01f;
            } else {
                int h = scope->sound;
                if (h != -1) {
                    SoundSlot *s = VOICE_ROW(h);
                    if ((u8 *)s->p[0x88 / 4] == moby && s->b[0x74] != 0)
                        snd_stop_voice(h);
                }
                scope->sound = -1;
            }
            if (scope->zoom > scope->zoom_max)
                scope->zoom = scope->zoom_max;
            else if (scope->zoom < 0.17453295f)
                scope->zoom = 0.17453295f;
            cam_set_value_target(0, 3, scope->zoom, 0.02f, 0.2f, 0.0f);
            gfx_update_frame_time_scales(0);
        } else {
            int h = scope->sound;
            if (h != -1) {
                SoundSlot *s = VOICE_ROW(h);
                if ((u8 *)s->p[0x88 / 4] == moby && s->b[0x74] != 0)
                    snd_stop_voice(h);
            }
            scope->sound = -1;
            if (scope->zoomed != 0) {
                float max = scope->zoom_max;
                scope->zoom = max + (0.17453295f - max) * 0.25f;
                cam_set_value_target(0, 3, max, 0.005f, 0.2f, 0.0f);
                scope->zoomed = 0;
                g_render_state_word = 0xE0;
                gfx_update_frame_time_scales(1);
            }
        }
        t = (scope->zoom - 0.17453295f) / (scope->zoom_max - 0.17453295f);
        g_zoom_fov_value_b = (g_zoom_saved_param_a - 0.03f) * t + 0.03f;
        g_zoom_fov_value_c = (g_zoom_saved_param_b - 0.4f) * t + 0.4f;
        g_zoom_fov_value_a = (g_zoom_saved_param_d - 0.010471977f) * t + 0.010471977f;
        if (g_hero.item_use_locked == 0 && (g_pad_state.pressed & g_hero.items[0].button_mask) && fire) {
            if (weapon_spend_ammo(-1, 1) != 0) {
                start_equipped_item_animation_pal();
                scope->hud = actuator_play_waves(g_scoped_weapon_rumble_waves);
                scope->fire_timer = 2;
                moby->state = 2;
                anim_start_blended_pal(moby, 2, 0, 0);
            } else {
                PlayMobySound(1, 0, moby);
            }
        }
        if (!(g_pad_state.held & g_hero.items[0].button_mask) || get_ammo(-1) == 0 || g_hero.item_anim_active == 0) {
            if (scope->hud >= 0) {
                actuator_end_looping_waves(scope->hud);
                scope->hud = -1;
            }
        }
        break;
    }
    case 2:
        if (g_hero.lock_target != 0)
            *(s32 *)&g_hero.aim_target = (s32)g_hero.lock_target;
        if (FastDecTimer(&scope->fire_timer) != 0 || scope->zoomed != 0) {
            int h = scope->sound;
            if (h != -1) {
                SoundSlot *s = VOICE_ROW(h);
                if ((u8 *)s->p[0x88 / 4] == moby && s->b[0x74] != 0)
                    snd_stop_voice(h);
            }
            scope->sound = -1;
            PlayMobySound(0, 0, moby);
            beam_fire_with_muzzle_flash_pal(moby);
            {
                WeaponEntry *weapon = (WeaponEntry *)&g_weapon_l00_table[g_beam_weapon_index[0]].is_weapon;
                scope->reload = 1.0f / weapon->rate;
            }
            moby->state = 3;
            if (++scope->shots == 5)
                subtitle_request_voice_line_pal(0x9F3, 0x4A);
        }
        break;
    case 3:
        if (fast_dec_float_timer(&scope->reload) != 0)
            moby->state = 1;
        break;
    }
    if (scope->flash != 0) {
        if (fast_dec_word_timer(&scope->flash) != 0) {
            if (scope->light >= 0)
                gfx_free_point_light(scope->light);
            scope->light = -1;
        } else {
            if (scope->light == -1)
                scope->light = gfx_add_point_light(15.0f, moby->position, 0x7F608060, 0.0f);
            if (scope->light >= 0) {
                float f;
                if (g_hero.item_near_wall == 1) {
                    moby_transform_joint_to_world(moby, 0, vec_a);
                    vec_scale_to_length(vec_b, moby->rot_rows[1], -1.5f);
                } else {
                    moby_transform_joint_to_world(moby, 0, vec_a);
                    vec_scale_to_length(vec_b, g_hero.facing, 1.5f);
                }
                {
                    float (*positions)[8] = (float (*)[8])g_light_table[0].position;
                    MuzzleLight *lights;
                    FastVecAdd(positions[scope->light], vec_a, vec_b);
                    lights = (MuzzleLight *)((char *)positions - 0x10);
                    lights[scope->light].position[3] = 15.0f;
                    f = IntToFloat(scope->flash) / IntToFloat(25);
                    lights[scope->light].spread = f;
                    lights[scope->light].radius = f * 0.75f;
                    lights[scope->light].power = lights[scope->light].radius;
                }
            }
        }
    }
}
