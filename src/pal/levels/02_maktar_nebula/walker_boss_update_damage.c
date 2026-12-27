#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
/* walker_boss_update_damage_pal, the PAL copy of walker_boss_update_damage: the same C, where rename moby_update_aim_target_strength becomes moby_update_aim_target_strength_pal; rename gfx_start_color_fade becomes gfx_start_color_fade_pal; rename walker_boss_update_movement_shake becomes walker_boss_update_movement_shake_pal; rename twin_muzzle_turret_update becomes twin_muzzle_turret_update_pal. */
#include "structs/moby.h"
#include "pvars/brawler_legs.h"

extern int g_moby_pool_start_l02[] __attribute__((sda));
/* Read-only view: these loads may pass the state stores, as in retail. */
extern const int D_L02_001B359C_1[] __attribute__((sda));
extern int g_boss_damage_totals[];
extern void brawler_switch_off_actor(char *);
extern float moby_update_aim_target_strength_pal(char *, void *);
extern void gfx_start_color_fade_pal(Moby *, char *);
extern int weapon_select_aim_target(char *, int, int, int, float, float);
extern void chainblade_advance_health_phase(char *);
extern void arena_set_current_boss(void *, void *);
extern void walker_boss_update_movement_shake_pal(char *);
extern void twin_muzzle_turret_update_pal(char *);

/* Sets up a Maktar walker boss on its first frame, then handles damage taken, its health, and hit reactions every frame. */
void walker_boss_update_damage_pal(Moby *moby) {
    BrawlerLegsVars *vars = moby->pvars;
    Moby *owner_moby;
    Moby *body_part;
    char *legs_moby;
    BrawlerLegsVars *legs_moby2;
    Impact *hit_info;
    Moby *hit_source;
    float damage_amount;
    if (moby->state == 0) {
        BrawlerLegsVars *init_vars = vars;
        init_vars->info.look_range = FloatToInt(15.0f);
        init_vars->info.look_height = FloatToInt(24.0f);
        init_vars->move.run_anim = 1;
        init_vars->info.weight = 3;
        init_vars->move.max_anim_speed = 0.5f;
        init_vars->move.clearance = 1.0f;
        init_vars->move.max_step_up = 1.0f;
        init_vars->move.max_step_down = 1.0f;
        init_vars->move.flags = 2;
        init_vars->move.max_slope = DEG(65);
        init_vars->move.walk_angle = DEG(30);
        init_vars->move.arrive_distance = 0.01f;
        init_vars->move.gravity = PAL_ACCEL(PER_SEC_SQ(50));
        init_vars->info.aim_height = 11.0f;
        init_vars->info.unk_09 = 0;
        *(int *)&init_vars->move.radius = 0;
        owner_moby = (char *)((((BrawlerLegsVars *)moby->pvars)->body << 8) + D_L02_001B359C_1[0]);
        owner_moby->flags |= MOBY_NO_UPDATE | MOBY_NO_BOUNDS;
        vars->delay = 50;
        get_moby_color(moby, &vars->color, &vars->color_2, &vars->color_3);
        FastMemSet(&vars->part_170, 0, 0x40);
        FastMemSet(&vars->part_1B0, 0, 0x40);
        brawler_switch_off_actor(moby);
        *(char **)((((BrawlerLegsVars *)moby->pvars)->body << 8) + g_moby_pool_start_l02[0] + 0xB8) = moby;
        vars->glow_color = 0x40FF00EA;
        vars->glow_color_3 = 0x40FF00EA;
        vars->hit_source = 0;
        vars->is_hurt = 0;
        vars->glow_color_2 = 0x40FF00EA;
        vars->phase = 0;
        return;
    }
    hit_info = moby_get_hit(moby, 0x10000, 0);
    damage_amount = moby_update_aim_target_strength_pal(moby, hit_info);
    if (hit_info && hit_info->source) {
        hit_source = hit_info->source;
        if (hit_source->oclass == MOBY_CLASS_HOMING_SHOT_2 || hit_source->oclass == MOBY_CLASS_HOMING_MISSILE)
            damage_amount *= 0.35f;
    }
    if (damage_amount > 0.0f) {
        if (moby->state >= 5 && moby->state != 10 &&
            moby->state != 11) {
            vars->info.health -= damage_amount;
            { int at = vars->info.hit_kind * 4 + 0xE0; *(int *)((char *)g_boss_damage_totals + at) += (int)(damage_amount * 32.0f); }
            if (vars->flash == 0)
                gfx_start_color_fade_pal(moby, &vars->flash);
            if (damage_amount > 3.0f && moby->state == 6 && moby->seq == 7) {
                vars->previous_state = moby->state;
                legs_moby2 = (char *)((((BrawlerLegsVars *)moby->pvars)->body << 8) + D_L02_001B359C_1[0]);
                vars->saved_anim =
                    legs_moby2->info.unk_20[3] != 255 ? legs_moby2->info.unk_20[3]
                                                               : legs_moby2->info.unk_20[2];
                vars->previous_behavior = moby->command;
                moby_set_state(moby, 9, -1);
                vars->turn_limit = PAL_ACCEL(0.1939255f);
            }
            if (vars->info.health <= 0.0f) {
                vars->turn_limit = PAL_ACCEL(0.387851f);
                moby_set_state(moby, 10, -1);
            }
        }
    }
    moby->hit_slot = MOBY_NO_HIT;
    *(unsigned char *)((((BrawlerLegsVars *)moby->pvars)->body << 8) + g_moby_pool_start_l02[0] + 0xA8) = 255;
    legs_moby = (char *)(g_moby_pool_start_l02[0] + (((BrawlerLegsVars *)moby->pvars)->body << 8));
    if (legs_moby && (char *)((BrawlerLegsVars *)moby->pvars)->top)
        moby_copy_joint_transform_to_object(legs_moby, (char *)((BrawlerLegsVars *)moby->pvars)->top, 4, 0);
    vars->sees_target = weapon_select_aim_target(moby, vars->aim_target, 0, 0, 100.0f, 100.0f);
    body_part = vars->aim.moby;
    *(void **)&vars->body_part = body_part;
    if (moby->state != 3)
        qcopy(vars->target_position, body_part->position);
    if (vars->info.morph == 2) {
        hit_source = vars->hit_source;
        if (hit_source && hit_source->state != MOBY_FREE && hit_source->state != MOBY_DELETED &&
            hit_source->state >= 3) {
            chainblade_advance_health_phase(vars->hit_source);
            arena_set_current_boss(moby->parent, vars->hit_source);
        }
        brawler_switch_off_actor(moby);
    }
    walker_boss_update_movement_shake_pal(moby);
    twin_muzzle_turret_update_pal(moby);
}
