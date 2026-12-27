#include "common.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/siberius_boss.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern u8 g_visited_tabora[] __attribute__((sda));
extern s32 g_boss_counter __attribute__((sda));
extern s32 g_boss_active_flag __attribute__((sda));
extern f32 g_boss_default_param __attribute__((sda));
extern s32 g_boss_hit_counters[] NOT_SDA;
extern void boss_reset_with_children(void *);
extern f32 moby_update_aim_target_strength_pal(void *, void *);
extern void gfx_start_color_fade_pal(void *, void *, s32);
extern s32 weapon_select_aim_target(void *, s32, void *, s32, f32, f32);

/* Updates a Siberius enemy that has several health stages. It spawns two attached parts when it starts, takes damage, and switches animation each time a stage is lost. */
void UpdatePhasedDamageState_pal(Moby *moby)
{
    SiberiusBossVars *vars = moby->pvars;
    Moby *part;
    f32 damage, scale;

    if (moby->state == 0) {
        if (g_visited_tabora[0]) {
            moby_set_state(moby, SIBERIUS_BOSS_WAITS, 2);
            DeleteMoby(moby);
            return;
        }
        vars->info.look_range = FloatToInt(30.0f);
        vars->info.look_height = FloatToInt(11.2f);
        vars->info.morph = 1;
        moby->update_dist = 255;
        part = CreateMoby(0xD41);
        if (part) {
            moby_init_child_from_parent(part, moby);
            part->flags |= MOBY_HAS_SHADOW;
            vars->main_part = part;
        }
        part = CreateMoby(MOBY_CLASS_UNKNOWN_THIEFS_WEAPON);
        if (part) {
            moby_init_child_from_parent(part, moby);
            vars->child = part;
            part->flags |= MOBY_OWN_MATRIX;
        }
        if (vars->info.max_health == 0) {
            vars->info.max_health = 100;
            vars->info.health = 100.0f;
        } else {
            scale = 1.0f - math_interpolate_between_limits(5, 20, 0.0f, 0.5f);
            vars->info.max_health = FloatToInt(scale * (f32)vars->info.max_health);
            vars->info.health *= scale;
        }
        {
            s32 active = g_boss_active_flag;

            moby->pclass->type = 5;
            moby->flags |= MOBY_IS_TARGET | MOBY_TAKES_HITS;
            if (active)
                g_boss_counter++;
        }
        g_boss_active_flag = 0;
        moby_set_state(moby, SIBERIUS_BOSS_WAITS, 2);
        boss_reset_with_children(moby);
    }
    vars->info.aim_height = g_boss_default_param;
    damage = moby_update_aim_target_strength_pal(moby, moby_get_hit(moby, 0x10000, 0));
    if ((vars->tier >= 3 || (u32)(moby->state - 10) >= 5) &&
        (damage != 0.0f || vars->info.morph == 2)) {
        s32 amount = (s32)(damage * 32.0f);

        g_boss_hit_counters[vars->info.hit_kind] += amount;
        vars->fade.color[0] = 150;
        gfx_start_color_fade_pal(moby, &vars->fade, amount);
        if (vars->tier < 2)
            ApproachValue(&vars->info.health, vars->health_goal, damage);
        else
            ApproachValue(&vars->info.health, 0.0f, damage);
        if (vars->info.morph == 2) {
            if ((f32)vars->tier <= 1.0f)
                vars->info.health = vars->health_goal;
            else
                vars->info.health = 0.0f;
        }
        if (vars->info.health <= vars->health_goal) {
            vars->health_goal = (f32)vars->info.max_health - (f32)vars->info.max_health *
                ((f32)(vars->tier + 2) * 0.16694492f);
            vars->tier++;
            vars->shots_left = FloatToInt(math_interpolate_between_limits(3, 7, 1.0f, 4.0f));
            if (vars->info.health - 1.0f < vars->health_goal)
                vars->health_goal = vars->info.health - 1.0f;
            if (vars->health_goal < 0.0f)
                vars->health_goal = 0.0f;
            if (moby->behavior == 0)
                moby_set_state(moby, SIBERIUS_BOSS_LAUGHS, -1);
            else
                moby_set_state(moby, SIBERIUS_BOSS_IS_HIT, -1);
        }
    }
    moby->hit_slot = 255;
    vars->info.morph = 1;
    if (moby->behavior == 0)
        weapon_select_aim_target(moby, -1, g_hero.motion.pos, 0, 16.0f, 4.0f);
    else
        weapon_select_aim_target(moby, vars->aim_target, 0, 0, 0.0f, 0.0f);
}
