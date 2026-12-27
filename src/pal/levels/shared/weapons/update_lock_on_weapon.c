#include "names.h"
/* UpdateLockOnWeapon_pal, the PAL copy of UpdateLockOnWeapon: the same C, where rename-macro hero_set_move_state_l03 and rename hero_set_move_state_l00 become hero_set_move_state_l00_pal; rename start_equipped_item_animation becomes start_equipped_item_animation_pal; rename weapon_spawn_muzzle_burst becomes weapon_spawn_muzzle_burst_pal; rename SpawnAimedProjectile becomes aimed_projectile_spawn_pal; rename cancel_hero_item_animation becomes cancel_hero_item_animation_pal. */
/* UpdateLockOnWeapon_pal (UpdateLockOnWeapon): gathers the mobys in a cone ahead of the weapon, marks
 * each one, fires a shot at the target with a cooldown from the weapon table and sets a muzzle
 * light. It needs its own unit for -frac2-zero-ti-por and -frac2-hazard-labels.
 */
#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
#include "structs/collision.h"
#include "structs/point_light.h"
#include "structs/moby.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/audio.h"
#include "game/animation.h"
#include "game/hero.h"
#include "game/particles.h"
#include "game/render.h"
#include "structs/moby_blocks.h"
#include "game/system.h"
#include "globals/charge_aim_config.h"

typedef struct {
    float cooldown;
    u8 pad04[0xC];
    Moby *target;
    u8 pad14[8];
    s16 light;
    s16 timer;
    int unknown20;
    int sound;
} LockOnWeaponVars;

typedef float Vec[4] __attribute__((aligned(16)));

extern int g_current_game_mode_l00;
extern int g_charge_weapon_fire_held;
extern ChargeAimConfig g_charge_aim_config;
extern CameraSystem g_camera_l00;
extern Moby *g_nearby_mobys_l00[];
extern CollisionHit g_collision_hit_l00;
extern PointLight g_point_lights_l00[];
extern u8 g_lock_on_weapon_rumble_waves[];
extern Vec4 g_zero_vector_l00 __attribute__((sda));

extern int hero_set_move_state_l00_pal(int, int);
extern Moby *SelectBestTargetInCone(void *, void *, float, float, void *, void *, int, int, float, float, float, int, void *);
extern void hud_add_moby_marker(void *, float, unsigned int, void *, int, float, int, float, int);
extern void start_equipped_item_animation_pal(void);
extern int coll_process_hit(float, void *, int, void *, void *);
extern void weapon_spawn_muzzle_burst_pal(void *);
extern Moby *aimed_projectile_spawn_pal(void *, void *, void *, void *, float, float, float, float);
extern void cancel_hero_item_animation_pal(void);

static __inline__ void MarkTarget(void *moby, float alpha, unsigned int color, void *position, int kind, float a, int b, float c, int d)
{
    hud_add_moby_marker(moby, alpha, color, position, kind, a, b, c, d);
}

void UpdateLockOnWeapon_pal(Moby *moby)
{
    LockOnWeaponVars *vars = moby->pvars;
    Vec4 aim_dir, origin, marker_pos;
    Moby *candidates[32];
    int candidate_count;
    int can_fire;
    int i, j;
    Moby *target;
    int animation;
    Moby **candidate_list;

    if (moby->state == 0) {
        vars->timer = 0;
        vars->light = -1;
        vars->target = 0;
        vars->unknown20 = 0;
        moby->state = 1;
        vars->sound = -1;
    }
    fast_dec_float_timer(vars);
    if (g_hero.state.current == HERO_STATE_LOOK)
        hero_set_move_state_l00_pal(HERO_STATE_LOOK_WITH_WEAPON, 1);
    can_fire = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (fast_dec_word_timer(&g_hero.weapon_cooldown) == 0)
            can_fire = 0;
    } else {
        g_hero.weapon_cooldown = 0x21;
    }
    if ((s32)g_hero.lock_target != 0)
        g_hero.aim_target = g_hero.lock_target;
    vars->unknown20 = 0;
    if (g_hero.item_near_wall != 0) {
        FastVecScale(&aim_dir, &moby->rot_rows[1], -1.0f);
    } else {
        qcopy(&aim_dir, g_hero.facing);
    }
    FastVecScale(&origin, &g_hero.moby->rot_rows[2], 0.75f);
    FastVecAdd(&origin, g_hero.motion.pos, &origin);
    candidate_count = 0;
    FastMemZero16(candidates, 0x80);
    ReleaseDeadOrExpiredSlots(moby);
    /* Two scopes: config shares its slot with the vectors declared further down. */
    {
    {
        ChargeAimConfig config = g_charge_aim_config;

        SelectBestTargetInCone(moby->position, &aim_dir, DEG(25), DEG(25), &candidate_count, candidates, 0x20, 0, 48.0f, DEG(45), DEG(45), 1, &config);
    }
    }
    i = 0;
    candidate_list = candidates;
    if (candidate_count > 0) {
        do {
            float height = 0.0f;
            TargetInfo *info = moby_get_target_info(candidate_list[i]);

            if (info != 0)
                height = info->aim_height;
            if ((s32)g_hero.lock_target == 0) {
                float scaled_distance = fast_vec_dist(g_camera_l00.pos, &candidate_list[i]->position) * 0.006666667f;

                FastVecScale(&marker_pos, &candidate_list[i]->rot_rows[2], height);
                FastVecAdd(&marker_pos, &candidate_list[i]->position, &marker_pos);
                MarkTarget(moby, math_fabs(0.9f - scaled_distance * 0.65f), 0xFF0FFF0F, &marker_pos, 0x26, 0.0f, -1, 90.0f, 4);
            }
            i++;
        } while (i < candidate_count);
    }
    target = 0;
    if (g_current_game_mode_l00 == GAME_MODE_PLAY && vars->cooldown == 0.0f && g_hero.item_use_locked == 0 &&
        (g_pad_state.held & g_hero.items[0].button_mask) && g_hero.items[0].ready_frames >= 0x13 && can_fire != 0) {
        if ((s32)g_hero.lock_target != 0)
            g_hero.aim_target = g_hero.lock_target;
        if (get_ammo(-1)) {
            Vec start, side_offset, muzzle, offset;
            int hit_count;
            float target_height;
            TargetInfo *info;
            Moby *shot;

            start_equipped_item_animation_pal();
            FastVecScale(start, &moby->rot_rows[1], -1.0f);
            FastVecAdd(start, start, moby->position);
            FastVecScale(side_offset, moby->rot_rows, 0.275f);
            FastVecAdd(start, start, side_offset);
            hit_count = coll_process_hit(1.0f, start, 1, g_hero.moby, 0);
            if (hit_count != 0) {
                for (j = 0; j < hit_count; j++) {
                    Moby *hit = g_nearby_mobys_l00[j];
                    TargetInfo *hp = moby_get_target_info(hit);

                    if (hit->in_view != 0 && hit->draw_dist > 0 && hit != 0 && hit->state != MOBY_FREE && hit->state != MOBY_DELETED &&
                        hit->oclass != MOBY_CLASS_DECAYING_ENEMY && hit->oclass != 0xECC && hp != 0 &&
                        (hp->health > 0.0f || moby_is_in_special_class_range(hit) != 0) && (hit->pclass == 0 || hit->pclass->type != 5)) {
                        target = g_collision_hit_l00.moby;
                        vars->target = target;
                        break;
                    }
                }
            }
            target_height = 0.0f;
            PlayMobySound(1, 0, moby);
            vars->timer = 0xc;
            weapon_spawn_muzzle_burst_pal(moby);
            anim_start_blended_with_flags(moby, 2, 0, 1, 0);
            moby->anim_speed = 0.9f;
            vars->sound = actuator_play_waves(g_lock_on_weapon_rumble_waves);
            *(VecQuad *)offset = 0;
            offset[0] = 0.513f;
            offset[1] = -1.0f;
            offset[2] = 0.183f;
            offset[3] = 1.0f;
            matrix_mul_vec3(offset, offset, moby->rot_rows);
            FastVecAdd(muzzle, moby->position, offset);
            if (target == 0) {
                int locked = 0;

                target = (Moby *)pair_choose_owner_for_key(moby, candidates, candidate_count, &locked, -1);
                if (target == 0)
                    goto fire;
                if (locked != 0)
                    KeyOwnerTableInsert(moby, target, 0x11);
            }
            info = moby_get_target_info(target);
            if (info != 0)
                target_height = info->aim_height;
        fire:
            if (g_hero.aim_target != 0)
                shot = aimed_projectile_spawn_pal(moby, muzzle, g_hero.aim_target, &g_zero_vector_l00, target_height, 2.0f, 5.0f, 0.6f);
            else
                shot = aimed_projectile_spawn_pal(moby, muzzle, target, &g_zero_vector_l00, target_height, 2.0f, 5.0f, 0.6f);
            if (shot != 0)
                shot->parent = moby;
            weapon_spend_ammo(-1, 1);
            g_charge_weapon_fire_held = 1;
        } else if ((g_pad_state.pressed & g_hero.items[0].button_mask) || g_charge_weapon_fire_held == 1) {
            PlayMobySound(2, 0, moby);
            g_charge_weapon_fire_held = 0;
        }
        if (!(g_pad_state.held & g_hero.items[0].button_mask) || g_hero.item_anim_active == 0) {
            if (vars->sound >= 0) {
                actuator_end_looping_waves(vars->sound);
                vars->sound = -1;
                cancel_hero_item_animation_pal();
            }
        }
        {
            WeaponRow *weapon = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[ITEM_RYNO_II]].is_weapon;

            vars->cooldown = 1.0f / weapon->shots_per_second;
        }
    }
    animation = moby->seq;
    if (animation == 2) {
        if (moby->anim_flags & MOBY_ANIM_ENDED)
            anim_start_blended_with_flags(moby, 1, 0, 1, 0);
        if (moby->seq == animation)
            goto done;
    }
    if (vars->timer > 0) {
        float red, green, blue, t;
        Vec light_pos, light_dir, offset;

        if (vars->timer >= 0xb) {
            float scale = 1.0f / IntToFloat(2);

            red = IntToFloat(0xc - vars->timer) * scale;
            green = IntToFloat(0xc - vars->timer) * (scale * 0.8f);
            t = IntToFloat(0xc - vars->timer);
            scale *= 0.5f;
            blue = t * scale;
        } else {
            float scale = 1.0f / IntToFloat(0xa);

            red = IntToFloat(vars->timer) * scale;
            green = IntToFloat(vars->timer) * (scale * 0.8f);
            t = IntToFloat(vars->timer);
            scale *= 0.5f;
            blue = t * scale;
        }
        if (g_hero.item_near_wall != 0) {
            FastVecScale(light_dir, &moby->rot_rows[1], -1.0f);
            *(VecQuad *)offset = 0;
            offset[0] = 0.513f;
            offset[1] = -1.0f;
            offset[2] = 0.183f;
            offset[3] = 1.0f;
            matrix_mul_vec3(offset, offset, moby->rot_rows);
            FastVecAdd(light_pos, moby->position, offset);
        } else {
            qcopy(light_dir, g_hero.facing);
            *(VecQuad *)offset = 0;
            offset[0] = 0.513f;
            offset[1] = -1.0f;
            offset[2] = 0.183f;
            offset[3] = 1.0f;
            matrix_mul_vec3(offset, offset, moby->rot_rows);
            FastVecAdd(light_pos, moby->position, offset);
        }
        FastVecAdd(light_pos, light_pos, light_dir);
        FastVecScale(offset, &g_hero.moby->rot_rows[2], 0.3f);
        FastVecAdd(light_pos, light_pos, offset);
        if (vars->light == -1) {
            vars->light = part_alloc_effect_slot_2_l00(light_pos, 8.0f, 0.0f, red, green, blue);
        } else {
            PointLight *light = &g_point_lights_l00[vars->light];

            qcopy(&light->position, light_pos);
            light->radius = 8.0f;
            light->red = red;
            light->green = green;
            light->blue = blue;
        }
        FastDecTimer(&vars->timer);
        return;
    }
done:
    if (vars->light != -1) {
        gfx_free_point_light(vars->light);
        vars->light = -1;
        vars->timer = 0;
    }
}
