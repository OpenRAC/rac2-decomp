#include "common.h"
#include "structs/usage_stat.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
#include "structs/collision.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/camera.h"

#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "enums/item_id.h"
#include "structs/moby_blocks.h"
#include "game/render.h"
typedef struct {
    Moby *target;
    int lockTimer;
    float lockHeight;
    s16 light;
    s16 flash;
    Moby *candidate;
    int candidateTimer;
    s16 aiming;
    s16 charge;
    float cooldown;
    int unknown20;
    int sound;
    int beam;
    int beamTimer;
    int chargeSound;
    int unknown34;
} BlasterVars;
extern int g_item_ammo_counts[];
extern UsageStat g_subtitle_history[];
extern int g_current_game_mode_l00 MACRO_ADDR;
extern Vec4 g_megarocket_nozzle_offset __attribute__((sda));
extern CameraSystem g_camera_l00;
extern Moby *g_nearby_mobys_l00[];
extern CollisionHit g_collision_hit_l00;
extern WeaponRow g_weapon_table_alt[];
extern u8 g_megarocket_rumble_waves[];
extern s32 hero_set_move_state_l00_pal(int, int);
extern void hud_add_moby_marker(void *, float, unsigned int, void *, int, float, int, float, int);
extern void charge_draw_glow_sprites_pal(Moby *);
extern void *part_spawn_cloud_pal(void *, void *, int, int, unsigned int, int, float, float, float, float, float);
extern int object_value_to_grade_pal(Moby *);
extern int coll_process_hit(float, void *, int, void *, void *);
extern void particle_burst_around_object_pal(Moby *, int);
extern void charge_shot_start_effect_pal(Moby *, Vec4 *, int);
extern void start_equipped_item_animation_pal(void);
extern int subtitle_request_voice_line_pal(int, int);
extern void sequenced_child_spawn_pal(Moby *, Vec4 *);
extern void light_flash_update_pal(Moby *, Vec4 *);

/* Charges and fires the blaster: target acquisition, charge sparks and release. */
void megarocket_cannon_update_pal(Moby *moby)
{
    BlasterVars *vars = moby->pvars;
    Vec4 nozzle, direction, origin, aim, work, spark;
    int ready, released, charged;
    float spread;
    Moby *candidate; /* the cone pick, then the locked target */

    if (moby->state == 0) {
        moby->state = 1;
        vars->light = -1;
        vars->candidateTimer = 4;
        vars->flash = 0;
        vars->target = 0;
        vars->candidate = 0;
        vars->aiming = 0;
        vars->charge = 0;
        vars->unknown20 = 0;
        vars->sound = -1;
        vars->unknown34 = -1;
        vars->beam = -1;
        vars->chargeSound = -1;
    }
    if (g_hero.state.current == HERO_STATE_LOOK)
        hero_set_move_state_l00_pal(HERO_STATE_LOOK_WITH_WEAPON, 1);
    matrix_mul_vec3(&nozzle, &g_megarocket_nozzle_offset, moby->rot_rows);
    FastVecAdd(&nozzle, &nozzle, moby->position);
    if (g_hero.lock_target != 0)
        g_hero.aim_target = g_hero.lock_target;

    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON && (g_hero.moby->flags & MOBY_HIDDEN)) {
        unsigned int color;
        if (vars->aiming == 0) {
            vars->target = 0;
            vars->candidateTimer = 4;
        }
        vars->aiming = 1;
        spread = DEG(4);
        if (vars->cooldown > 0.0f && get_ammo(-1))
            color = 0x600000FF;
        else
            color = 0x600FFF0F;
        hud_add_moby_marker(moby, 1.25f, color, 0, 0x27, 0.0f, -1, 90.0f, 4);
        qcopy(&direction, g_hero.facing);
        FastVecScale(&origin, &g_hero.moby->rot_rows[2], 0.75f);
        FastVecAdd(&origin, g_hero.motion.pos, &origin);
    } else {
        vars->aiming = 0;
        spread = DEG(20);
        if (g_hero.item_near_wall != 0) {
            FastVecScale(&direction, &moby->rot_rows[1], -1.0f);
            } else {
            qcopy(&direction, g_hero.facing);
            }
        FastVecScale(&origin, &g_hero.moby->rot_rows[2], 0.75f);
        FastVecAdd(&origin, g_hero.motion.pos, &origin);
    }
    fast_dec_float_timer(&vars->cooldown);
    if (moby->seq == moby->next_seq && (moby->anim_flags & MOBY_ANIM_ENDED))
        anim_start_blended_with_flags(moby, 1, 0, 2, 0);
    candidate = moby_get_or_find_target(&origin, &direction, spread, spread, 75.0f, spread, spread, 1);

    if (vars->target != 0) {
        TargetInfo *hp = moby_get_target_info(vars->target);
        if (vars->target == 0 || vars->target->state == MOBY_FREE || vars->target->state == MOBY_DELETED ||
            ((float *)hp != 0 && hp->health <= 0.0f) || vars->target->in_view == 0 || g_hero.item_near_wall != 0) {
            vars->target = 0;
            vars->candidateTimer = 4;
        } else if (candidate != vars->target) {
            if (fast_dec_word_timer(&vars->lockTimer)) {
                vars->target = 0;
                vars->candidateTimer = 4;
            }
        } else {
            float distance;
            vars->lockTimer = 4;
            distance = fast_vec_dist(g_camera_l00.pos, candidate->position) * 0.006666667f;
            FastVecScale(&aim, &candidate->rot_rows[2], vars->lockHeight);
            FastVecAdd(&aim, candidate->position, &aim);
            hud_add_moby_marker(moby, math_fabs(0.9f - distance * 0.65f), 0xFF0FFF0F, &aim, 0x26, 0.0f, -1, 90.0f, 4);
            g_hero.aim_target = candidate;
        }
    } else if (candidate == vars->candidate) {
        if (fast_dec_word_timer(&vars->candidateTimer)) {
            TargetInfo *health;
            vars->target = candidate;
            vars->lockTimer = 4;
            health = moby_get_target_info(candidate);
            if (health == 0)
                vars->lockHeight = 0.1f;
            else
                vars->lockHeight = health->aim_height;
        }
    } else {
        vars->candidateTimer = 4;
    }
    vars->candidate = candidate;
    candidate = vars->target;

    ready = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer(&g_hero.weapon_cooldown))
            ready = 0;
    } else {
        g_hero.weapon_cooldown = 0x21;
    }

    released = 0;
    charged = 0;
    if ((g_pad_state.held & g_hero.items[0].button_mask) && get_ammo(-1)) {
        VoicePoolRow *slot = VOICE_ROW(vars->chargeSound);
        int level;
        vars->charge++;
        if (slot->voice.moby != moby || !slot->voice.state)
            vars->chargeSound = PlayMobySound(6, 4, moby);
        gfx_register_overlay_draw_callback(charge_draw_glow_sprites_pal, moby);
        level = g_item_ammo_counts[g_hero.items[0].item_id];
        if (level >= 5)
            level = 4;
        if (level * 18 < vars->charge) {
            float size;
            int life;
            math_apply_axis_rotation_to_quat(&work, &moby->rot_rows[2], &moby->rot_rows[1], math_random_angle());
            FastVecScale(&work, &work, math_random_float_range(1.5f, 2.0f) * PAL_SPEED(PER_SEC(1)));
            life = FloatToInt(math_random_signed_float_range(1.0f, 3.0f));
            size = math_random_float_range(0.45f, 0.75f) * 210000.0f;
            spark.f[0] = nozzle.f[0] + math_random_signed_float_range(0.0f, 0.1f);
            spark.f[1] = nozzle.f[1] + math_random_signed_float_range(0.0f, 0.1f);
            spark.f[2] = nozzle.f[2] + math_random_signed_float_range(0.0f, 0.1f);
            part_spawn_cloud_pal(&spark, &work, 12, 0x7F, 0x7F7F7F, life, size, 500.0f, 1.0f, 0.0f, 0.0f);
        }
    } else {
        if (vars->chargeSound != -1) {
            VoicePoolRow *slot = VOICE_ROW(vars->chargeSound);
            if (slot->voice.moby == moby && slot->voice.state)
                snd_stop_voice(vars->chargeSound);
        }
        vars->chargeSound = -1;
        if ((g_pad_state.pressed & g_hero.items[0].button_mask) && !get_ammo(-1))
            PlayMobySound(1, 0, moby);
        if (vars->charge != 0) {
            released = 1;
            charged = object_value_to_grade_pal(moby);
        }
        vars->charge = 0;
        vars->unknown20 = 0;
    }

    if (g_current_game_mode_l00 == GAME_MODE_PLAY && vars->cooldown == 0.0f && g_hero.item_use_locked == 0 && ready && released &&
        g_hero.items[0].ready_frames >= 19) {
        if (get_ammo(-1)) {
            if (candidate == 0) {
                int count, i;
                FastVecScale(&work, &moby->rot_rows[1], -1.0f);
                FastVecAdd(&work, &work, moby->position);
                FastVecScale(&spark, moby->rot_rows, 0.275f);
                FastVecAdd(&work, &work, &spark);
                count = coll_process_hit(1.0f, &work, 1, g_hero.moby, 0);
                if (count != 0) {
                    for (i = 0; i < count; i++) {
                        Moby *hit = g_nearby_mobys_l00[i];
                        TargetInfo *hp = moby_get_target_info(hit);
                        if (hit->in_view == 0)
                            continue;
                        if (hit->draw_dist <= 0)
                            continue;
                        if (hit == 0)
                            continue;
                        if (hit->state == MOBY_FREE)
                            continue;
                        if (hit->state == MOBY_DELETED)
                            continue;
                        if (hit->oclass == MOBY_CLASS_DECAYING_ENEMY)
                            continue;
                        if (hit->oclass == 0xECC)
                            continue;
                        if (hp == 0)
                            continue;
                        if (!(hp->health > 0.0f) && !moby_is_in_special_class_range(hit))
                            continue;
                        if (hit->pclass == 0 || hit->pclass->type != 5) {
                            candidate = g_collision_hit_l00.moby;
                            vars->target = candidate;
                            break;
                        }
                    }
                }
            }
            vars->flash = 12;
            particle_burst_around_object_pal(moby, charged);
            charge_shot_start_effect_pal(moby, &nozzle, charged);
            anim_start_blended_with_flags(moby, 2, 0, 2, 0);
            start_equipped_item_animation_pal();
            vars->sound = actuator_play_waves(g_megarocket_rumble_waves);
            if (charged)
                g_subtitle_history[78].count = 0xFFFF;
            else if (g_subtitle_history[78].count < 40 && ++g_subtitle_history[78].count == 40)
                subtitle_request_voice_line_pal(0x9F7, 0x4E);
        }
        if (!((g_pad_state.held & g_hero.items[0].button_mask) && get_ammo(-1) && g_hero.item_anim_active) &&
            vars->sound >= 0) {
            actuator_end_looping_waves(vars->sound);
            vars->sound = -1;
        }
        {
            WeaponRow *weapon = &g_weapon_table_alt[g_item_slot_to_record[ITEM_MINIROCKET_TUBE]];
            vars->cooldown = 1.0f / weapon->shots_per_second;
        }
    }

    if (vars->beam >= 0 && fast_dec_word_timer(&vars->beamTimer))
        sequenced_child_spawn_pal(moby, &nozzle);
    light_flash_update_pal(moby, &nozzle);
}
