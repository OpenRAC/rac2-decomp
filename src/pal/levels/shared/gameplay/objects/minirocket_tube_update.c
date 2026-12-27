#include "names.h"
/* minirocket_tube_update_pal, the PAL copy of minirocket_tube_update: the same C, where rename EmitLayeredSparks becomes EmitLayeredSparks_pal; rename hero_set_move_state_l00 becomes hero_set_move_state_l00_pal; rename anim_start_blended becomes anim_start_blended_pal; rename part_spawn_fragment_fan_and_smoke becomes part_spawn_fragment_fan_and_smoke_pal; rename weapon_spawn_muzzle_effect becomes weapon_spawn_muzzle_effect_pal; rename set_hero_animation becomes set_hero_animation_pal; rename start_equipped_item_animation becomes start_equipped_item_animation_pal; lit 10 becomes 12. */
#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
#include "enums/hero_anim.h"
#include "structs/collision.h"
#include "structs/moby.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/camera.h"
#include "game/hero.h"
#include "game/audio.h"
#include "game/particles.h"
#include "game/render.h"
#include "structs/point_light.h"

typedef struct {
    float cooldown;
    u8 pad04[0xC];
    Moby *target;
    int lockTimer;
    float lockHeight;
    s16 light;
    s16 flash;
    Moby *candidate;
    int candidateTimer;
    int aiming;
    int sound;
} TurretVars;

extern int g_current_game_mode_l00 MACRO_ADDR;
extern int g_minirocket_fire_held MACRO_ADDR;
extern CameraSystem g_camera_l00;
extern Moby *g_nearby_mobys_l00[];
extern CollisionHit g_collision_hit_l00;
extern PointLight g_point_lights_l00[];
extern WeaponRow g_weapon_table_alt[];
extern u8 g_minirocket_rumble_waves[];

extern void EmitLayeredSparks_pal(void *);
extern int hero_set_move_state_l00_pal(int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern void hud_add_moby_marker(void *, float, unsigned int, void *, int, float, int, float, int);
extern int coll_process_hit(float, void *, int, void *, void *);
extern void part_spawn_fragment_fan_and_smoke_pal(Moby *);
extern void weapon_spawn_muzzle_effect_pal(Moby *);
extern void set_hero_animation_pal(int, int, float);
extern void start_equipped_item_animation_pal(void);

/* Acquires a stable target, fires and drives the short muzzle light. */
void minirocket_tube_update_pal(Moby *moby)
{
    TurretVars *vars = moby->pvars;
    Vec4 direction, origin, aim, muzzle, offset, lift;
    float horizontal, vertical;
    Moby *candidate;
    int ready;

    if (moby->state == 0) {
        moby->state = 1;
        vars->light = -1;
        vars->candidateTimer = 4;
        vars->sound = -1;
        vars->flash = 0;
        vars->target = 0;
        vars->candidate = 0;
        vars->aiming = 0;
    }
    EmitLayeredSparks_pal(moby);
    fast_dec_float_timer(vars);
    if (g_hero.state.current == HERO_STATE_LOOK)
        hero_set_move_state_l00_pal(HERO_STATE_LOOK_WITH_WEAPON, 1);
    if (moby->seq == moby->next_seq && (moby->anim_flags & MOBY_ANIM_ENDED))
        anim_start_blended_with_flags(moby, 1, 0, 2, 0);
    if (g_hero.lock_target != 0)
        g_hero.aim_target = g_hero.lock_target;

    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON && (g_hero.moby->flags & MOBY_HIDDEN)) {
        unsigned int color;
        if (vars->aiming == 0) {
            vars->target = 0;
            vars->candidateTimer = 4;
        }
        vars->aiming = 1;
        horizontal = vertical = DEG(4);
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
        horizontal = DEG(18);
        vertical = DEG(17);
        if (g_hero.item_near_wall != 0)
            FastVecScale(&direction, &moby->rot_rows[1], -1.0f);
        else
            qcopy(&direction, g_hero.facing);
        FastVecScale(&origin, &g_hero.moby->rot_rows[2], 0.75f);
        FastVecAdd(&origin, g_hero.motion.pos, &origin);
    }
    candidate = moby_get_or_find_target(&origin, &direction, horizontal, vertical, 75.0f, horizontal, horizontal, 1);

    if (vars->target != 0) {
        TargetInfo *hp = ((float *)moby_get_target_info(vars->target));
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
            TargetInfo *health;
            vars->lockTimer = 4;
            distance = fast_vec_dist(g_camera_l00.pos, candidate->position) * 0.006666667f;
            health = ((float *)moby_get_target_info(candidate));
            vars->lockHeight = health ? health->aim_height : 0.1f;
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
            health = ((float *)moby_get_target_info(candidate));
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
    }
    else
        g_hero.weapon_cooldown = 0x21;

    if (g_current_game_mode_l00 != GAME_MODE_CUTSCENE && vars->cooldown == 0.0f && g_hero.item_use_locked == 0 && moby->seq < 2 &&
        (g_pad_state.held & g_hero.items[0].button_mask) && g_hero.items[0].ready_frames >= 19 && ready) {
        if (moby->next_seq == 0)
            anim_start_blended_pal(moby, 1, 0, 3);
        if (weapon_spend_ammo(-1, 1)) {
            g_minirocket_fire_held = 1;
            if (candidate == 0) {
                int count, i;
                FastVecScale(&muzzle, &moby->rot_rows[1], -1.0f);
                FastVecAdd(&muzzle, &muzzle, moby->position);
                FastVecScale(&offset, moby->rot_rows, 0.275f);
                FastVecAdd(&muzzle, &muzzle, &offset);
                count = coll_process_hit(1.0f, &muzzle, 1, g_hero.moby, 0);
                if (count != 0) {
                    for (i = 0; i < count; i++) {
                        Moby *hit = g_nearby_mobys_l00[i];
                        TargetInfo *hp = ((float *)moby_get_target_info(hit));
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
            PlayMobySound(0, 0, moby);
            vars->flash = 12;
            part_spawn_fragment_fan_and_smoke_pal(moby);
            weapon_spawn_muzzle_effect_pal(moby);
            if (g_hero.state.control_mode == HERO_MODE_IDLE || (g_hero.state.current == HERO_STATE_RUN && g_hero.stick_magnitude < 0.7f))
                set_hero_animation_pal(HERO_ANIM_ITEM_RELEASE, 1, 8.0f);
            else
                start_equipped_item_animation_pal();
            anim_start_blended_pal(moby, 2, 0, 0);
            vars->sound = actuator_play_waves(g_minirocket_rumble_waves);
            {
                WeaponRow *weapon = &g_weapon_table_alt[g_item_slot_to_record[ITEM_MINIROCKET_TUBE]];
                vars->cooldown = 1.0f / weapon->shots_per_second;
            }
        } else if ((g_pad_state.pressed & g_hero.items[0].button_mask) || g_minirocket_fire_held == 1) {
            PlayMobySound(1, 0, moby);
            g_minirocket_fire_held = 0;
        }
        if (!((g_pad_state.held & g_hero.items[0].button_mask) && get_ammo(-1) && g_hero.item_anim_active) &&
            vars->sound >= 0) {
            actuator_end_looping_waves(vars->sound);
            vars->sound = -1;
        }
    }

    if (moby->seq != 2 && vars->flash > 0) {
        float alpha, width, power;
        Vec4 *off;
        Vec4 *pos;
        if (vars->flash >= 11) {
            float scale = 1.0f / IntToFloat(2);
            alpha = IntToFloat(12 - vars->flash) * scale;
            width = IntToFloat(12 - vars->flash) * (scale * 0.8f);
            power = IntToFloat(12 - vars->flash) * (scale * 0.5f);
        } else {
            float scale = 1.0f / IntToFloat(10);
            alpha = IntToFloat(vars->flash) * scale;
            width = IntToFloat(vars->flash) * (scale * 0.8f);
            power = IntToFloat(vars->flash) * (scale * 0.5f);
        }
        if (g_hero.item_near_wall != 0) {
            FastVecScale(&offset, &moby->rot_rows[1], -1.0f);
            moby_transform_joint_to_world(moby, 0, &muzzle);
            pos = &muzzle;
            off = &offset;
        } else {
            qcopy(&offset, g_hero.facing);
            moby_transform_joint_to_world(moby, 0, &muzzle);
            pos = &muzzle;
            off = &offset;
        }
        FastVecAdd(pos, pos, off);
        FastVecScale(&lift, &g_hero.moby->rot_rows[2], 0.3f);
        FastVecAdd(pos, pos, &lift);
        if (vars->light == -1) {
            vars->light = part_alloc_effect_slot_2_l00(pos, 8.0f, 0.0f, alpha, width, power);
        } else {
            PointLight *light = &g_point_lights_l00[vars->light];
            qcopy(light->position, pos);
            light->position[3] = 8.0f;
            light->red = alpha;
            light->green = width;
            light->blue = power;
        }
        FastDecTimer(&vars->flash);
    } else if (vars->light != -1) {
        gfx_free_point_light(vars->light);
        vars->light = -1;
        vars->flash = 0;
    }

    if (moby->next_seq == 2) {
        if (vars->light != -1)
            gfx_free_point_light(vars->light);
        vars->light = -1;
        vars->flash = 0;
    }
}
