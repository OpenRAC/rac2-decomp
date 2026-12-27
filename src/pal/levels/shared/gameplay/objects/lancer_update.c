#include "names.h"
/* lancer_update_pal, the PAL copy of lancer_update: the same C, with the frame timers
 * (g_lancer_state_short to g_other_weapon_state_int, read whole here, and g_frame_counter) scaled to 50 Hz,
 * the frame constants 10, 9 and 40 at 8, 7 and 33, and the 1/60 step at 1/50.
 * The null-candidate arm keeps two stores of the timer: the extra reference puts state in $s2.
 * Built with -g like its template.
 */
#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
#include "structs/usage_stat.h"
#include "structs/point_light.h"
#include "pvars/lancer.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "structs/pad.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "game/hero.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/render.h"
#include "structs/rumble.h"

typedef float Vector[4] __attribute__((aligned(16)));

extern UsageStat g_progress_statistics[];
extern u32 g_frame_counter;
extern u32 g_current_map_index;
extern RumbleWave g_lancer_shot_rumble_waves[], g_lancer_held_rumble_waves[];
extern int g_current_game_mode_l00;
extern float g_lancer_horizontal_arc;
extern float g_lancer_range;
extern float g_lancer_vertical_arc;
extern int g_lancer_fire_held;
extern int g_lancer_state_short __attribute__((sda));
extern int g_lancer_state_int __attribute__((sda));
extern int g_other_weapon_state_short __attribute__((sda));
extern int g_other_weapon_state_int __attribute__((sda));
extern CameraSystem g_camera_l00;
extern char *g_nearby_mobys_l00[];
extern PointLight g_point_lights_l00[];

extern void lancer_init_pal(char *);
extern void hud_add_moby_marker(void *, float, u32, void *, int, float, int, float, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern s32 hero_set_move_state_l00_pal(int, int);
extern void EmitParticleTrailLayers_pal(char *);
extern void part_spawn_line_at_moby_pal(char *);
extern void start_equipped_item_animation_pal(void);
extern void cancel_hero_item_animation_pal(void);
extern int gfx_add_point_light(void *, int, float, float);
extern char *CreateTargetedMovingEffect_pal(void *, char *, char *, float);
extern char *SpawnAimedShot_pal(void *, char *, char *);
extern int coll_process_hit(float, void *, int, void *, int);
extern void part_spawn_spark_burst_3_l00_pal(void *, int, int);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 *moby;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
} LancerUpdateDamage;

/* Per-frame update of the lancer: locks onto a target, shows the HUD markers, fires and drives the beam (PAL: 50 Hz timings). */
void lancer_update_pal(Moby *moby)
{
    Vector muzzle, targetPosition, playerPoint, offset, direction;
    char damage[0x30] __attribute__((aligned(16)));
    Vector center;
    LancerVars *state = moby->pvars;
    Moby *target = 0;
    float previousRange, horizontal, vertical;
    int specialMode = g_hero.items[0].state == HERO_ITEM_RELEASED;

    if (g_current_game_mode_l00 == GAME_MODE_WEAPON_UPGRADE)
        return;
    if (moby->state == 0) {
        moby->state = 2;
        lancer_init_pal(moby);
    }
    horizontal = g_lancer_horizontal_arc;
    previousRange = g_lancer_range;
    if (moby->oclass == MOBY_CLASS_LANCER)
        g_lancer_range = 20.0f;
    else
        g_lancer_range = 30.0f;
    if (moby->oclass == MOBY_CLASS_LANCER)
        moby_transform_joint_to_world(moby, 0, muzzle);
    else {
        FastVecScale(muzzle, moby->rot_rows[1], -1.3f);
        FastVecAdd(muzzle, muzzle, moby->position);
    }
    {
        float *dst = state->values_14;
        dst[0] = muzzle[0];
        dst[1] = muzzle[1];
        dst[2] = muzzle[2];
    }
    FastVecScale(playerPoint, g_hero.moby->rot_rows[2], 0.75f);
    FastVecAdd(playerPoint, g_hero.motion.pos, playerPoint);
    vertical = g_lancer_vertical_arc;
    g_lancer_horizontal_arc = g_lancer_vertical_arc = DEG(6);
    state->unk_2C = 0;
    FastDecTimer(&state->empty_delay);
    {
        Moby *locked = state->locked;
        if (locked) {
            TargetInfo *component;
            target = locked;
            component = moby_get_target_info(target);
            if (component) {
                FastVecScale(offset, target->rot_rows[2], component->aim_height);
                FastVecAdd(targetPosition, target->position, offset);
            } else {
                qcopy(targetPosition, target->position);
            }
            if (!locked || locked->state == MOBY_FREE || locked->state == MOBY_DELETED
                || (component && component->health <= 0.0f && !moby_is_in_special_class_range(locked))
                || !locked->in_view || g_hero.item_near_wall) {
                target = 0;
                state->target_class = -1;
                state->locked = 0;
                state->recoil = 0;
            } else {
                g_hero.aim_target = locked;
            }
        }
    }
    if (!g_hero.item_mode && moby->state == 1 && !g_hero.item_near_wall && state->empty_delay == 0) {
        Moby *candidate;
        vec_build_spherical_offset(offset, 1.0f, g_hero.held_pose_rot[2], g_hero.held_pose_rot[1]);
        candidate = moby_get_or_find_target(playerPoint, offset, vertical, horizontal, previousRange, DEG(45), DEG(35), 1);
        if (candidate) {
            if (candidate == state->last_target) {
                if (fast_dec_word_timer(&state->spark_delay)) {
                    TargetInfo *component;
                    target = candidate;
                    state->locked = target;
                    state->target_class = target->oclass;
                    state->recoil = 0;
                    state->empty_delay = PAL_FRAMES((moby->oclass) == MOBY_CLASS_LANCER ? g_lancer_state_short : g_other_weapon_state_short);
                    component = moby_get_target_info(candidate);
                    if (component) {
                        *(float *)&state->recoil = component->aim_height;
                        FastVecScale(direction, (void *)state->locked + 0xE0, component->aim_height);
                        FastVecAdd(targetPosition, state->locked->position, direction);
                    } else {
                        qcopy(targetPosition, state->locked->position);
                    }
                }
            } else {
                state->spark_delay = PAL_FRAMES((moby->oclass) == MOBY_CLASS_LANCER ? g_lancer_state_int : g_other_weapon_state_int);
            }
        } else {
            state->locked = 0;
            state->target_class = -1;
            state->recoil = 0;
            target = 0;
            if (moby->oclass == MOBY_CLASS_LANCER)
                state->spark_delay = PAL_FRAMES(g_lancer_state_int);
            else
                state->spark_delay = PAL_FRAMES(g_other_weapon_state_int);
        }
        state->last_target = candidate;
    } else if (g_hero.item_mode) {
        state->locked = 0;
    }
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode) {
        hud_add_moby_marker(moby, 1.0f, state->cooldown_left > 0.0f && get_ammo(-1) ? 0x600000FF : 0x600FFF0F, 0, 0x26, 0.0f, -1, 90.0f, 4);
    }
    if (state->locked) {
        float distance = fast_vec_dist(g_camera_l00.pos, targetPosition);
        hud_add_moby_marker(moby, math_fabs(0.9f - distance * 0.006666667f * 0.65f), 0xFF0FFF0F, targetPosition, 0x26, 0.0f, -1, 90.0f, 4);
    }
    if (state->fire_frames > 0
        && (state->fire_frames > 6 || !(g_pad_state.held &g_hero.items[0].button_mask) || !get_ammo(-1)))
        state->fire_frames--;
    if (moby->seq == moby->next_seq && (moby->anim_flags & MOBY_ANIM_ENDED))
        anim_start_blended_with_flags(moby, 1, 0, 2, 0);
    switch (moby->state) {
    case 1: {
        int ready;
        if (g_hero.state.current == HERO_STATE_LOOK)
            hero_set_move_state_l00_pal(HERO_STATE_LOOK_WITH_WEAPON, 1);
        ready = 1;
        if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON)
        {
            ready = 0;
            if (fast_dec_word_timer(&g_hero.weapon_cooldown))
                ready = 1;
        }
        else
            g_hero.weapon_cooldown = PAL_FRAMES(40);
        if (fast_dec_float_timer(&state->cooldown_left) && !g_hero.item_use_locked && (g_pad_state.held &g_hero.items[0].button_mask) && ready) {
            if (weapon_spend_ammo(-1, 1)) {
                int count, i;
                g_lancer_fire_held = 1;
                if (g_progress_statistics[33].count < 0xFFFF)
                    g_progress_statistics[33].count++;
                if (PAL_FRAMES(g_frame_counter) > g_progress_statistics[33].last_time)
                    g_progress_statistics[33].last_time = PAL_FRAMES(g_frame_counter);
                g_progress_statistics[33].level_mask = (g_progress_statistics[33].level_mask | (1 << g_current_map_index)) | 0x80000000;
                if (moby->oclass == MOBY_CLASS_LANCER)
                    EmitParticleTrailLayers_pal(moby);
                else
                    part_spawn_line_at_moby_pal(moby);
                if (state->is_lit == 0) {
                    start_equipped_item_animation_pal();
                    state->is_lit = 1;
                }
                if (moby->next_seq != 2)
                    anim_start_blended_pal(moby, 2, 0, 0);
                if (state->light == -1)
                    state->light = gfx_add_point_light(moby->position, 0, 4.0f, 0.0f);
                state->fire_frames = 8;
                snd_play_from_class_bank(0, 0, moby, moby->oclass);
                if (moby->oclass == MOBY_CLASS_LANCER)
                    actuator_play_waves(g_lancer_shot_rumble_waves);
                else if (state->rumble < 0)
                    state->rumble = actuator_play_waves(g_lancer_held_rumble_waves);
                if (moby->oclass == MOBY_CLASS_LANCER)
                    CreateTargetedMovingEffect_pal(muzzle, moby, target, previousRange);
                else
                    SpawnAimedShot_pal(muzzle, moby, target);
                {
                    WeaponRow *entry = &g_weapon_table_l00[g_item_slot_to_record[ITEM_LANCER]];
                    state->cooldown_left = 1.0f / entry->shots_per_second;
                }
                count = coll_process_hit(0.5f, muzzle, 0, moby, 0);
                for (i = 0; i < count; i++) {
                    TargetInfo *component;
                    if (g_nearby_mobys_l00[i] == g_hero.moby)
                        continue;
                    component = moby_get_target_info(g_nearby_mobys_l00[i]);
                    if (!component)
                        continue;
                    ((LancerUpdateDamage *)damage)->unk_14 = 0x10000;
                    ((LancerUpdateDamage *)damage)->unk_20 = 1;
                    ((LancerUpdateDamage *)damage)->moby = moby;
                    ((LancerUpdateDamage *)damage)->unk_1C = (&g_weapon_table_l00[g_item_slot_to_record[ITEM_LANCER]])->damage;
                    FastVecSub(offset, g_nearby_mobys_l00[i] + 0x10, muzzle);
                    vec_scale_to_length(offset, offset, (&g_weapon_table_l00[g_item_slot_to_record[ITEM_LANCER]])->shot_speed * PAL_SPEED(PER_SEC(1)));
                    qcopy(damage, offset);
                    vec_scale_to_length(damage, damage, 1.0f);
                    ((LancerUpdateDamage *)damage)->unk_0C = HIT_PUSH_MARK;
                    ((LancerUpdateDamage *)damage)->unk_1A = (moby->oclass);
                    ((LancerUpdateDamage *)damage)->unk_18 = 1;
                    ((LancerUpdateDamage *)damage)->unk_19 = 1;
                    QueueMobyImpact(g_nearby_mobys_l00[i], damage);
                    gravity_get_up_direction(g_nearby_mobys_l00[i] + 0x10, direction, 1);
                    FastVecScale(direction, direction, component->aim_height);
                    FastVecAdd(center, direction, g_nearby_mobys_l00[i] + 0x10);
                    part_spawn_spark_burst_3_l00_pal(center, 0x19, 1);
                }
            } else {
                if ((g_pad_state.pressed &g_hero.items[0].button_mask) || g_lancer_fire_held == 1) {
                    PlayMobySound(1, 0, moby);
                    g_lancer_fire_held = 0;
                }
                {
                    WeaponRow *entry = &g_weapon_table_l00[g_item_slot_to_record[ITEM_LANCER]];
                    state->cooldown_left = 1.0f / entry->shots_per_second;
                }
            }
        }
        if (!((g_pad_state.held &g_hero.items[0].button_mask) && get_ammo(-1) && g_hero.item_anim_active)) {
            if (state->rumble >= 0) {
                actuator_end_looping_waves(state->rumble);
                state->rumble = -1;
            }
        }
        if (state->rumble > 0 && !actuator_is_channel_active(state->rumble - 1))
            state->rumble = -1;
        if (!((g_pad_state.held &g_hero.items[0].button_mask) && get_ammo(-1))
            && !(g_hero.item_anim_frames < PAL_FRAMES(10) && g_hero.item_anim_active)) {
            cancel_hero_item_animation_pal();
            state->is_lit = 0;
        }
        break;
    }
    case 2:
        cancel_hero_item_animation_pal();
        if (fast_dec_float_timer(&state->cooldown_left))
            moby->state = 1;
        break;
    }
    if (state->light != -1) {
        if (specialMode || state->fire_frames <= 0) {
            gfx_free_point_light(state->light);
            state->light = -1;
        } else {
            float ratio;
            qzero_nc(offset);
            offset[0] = 2.0f;
            offset[2] = 2.0f;
            matrix_mul_vec3(offset, offset, g_hero.basis);
            (state->light + g_point_lights_l00)->position[0] = g_hero.motion.pos[0] + offset[0];
            (state->light + g_point_lights_l00)->position[1] = g_hero.motion.pos[1] + offset[1];
            (state->light + g_point_lights_l00)->position[2] = g_hero.motion.pos[2] + offset[2];
            (state->light + g_point_lights_l00)->position[3] = 4.0f;
            {
                float b;
                ratio = IntToFloat(state->fire_frames);
                b = IntToFloat(PAL_FRAMES(10));
                ratio /= b;
                /* Both weapons light the muzzle the same way. */
                if (moby->oclass == MOBY_CLASS_LANCER) {
                    (state->light + g_point_lights_l00)->red = ratio;
                    (state->light + g_point_lights_l00)->green = ratio * 0.5f;
                    (state->light + g_point_lights_l00)->blue = (state->light + g_point_lights_l00)->green;
                } else {
                    (state->light + g_point_lights_l00)->red = ratio;
                    (state->light + g_point_lights_l00)->green = ratio * 0.5f;
                    (state->light + g_point_lights_l00)->blue = (state->light + g_point_lights_l00)->green;
                }
            }
        }
    }
}
