#include "common.h"
#include "pvars/yeedil_small_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* func_US2_L20_00441208, the USA v2.00 copy of func_L20_0043FC70: the same C, where the arm
   for reaching zero clears st + 0x280 and calls func_US2_002A7AA8 and func_L01_003E9CF8
   instead of moving the object, and also sets obj + 0xA8 only there. */
extern float g_yeedil_small_speed_b __attribute__((sda));
extern float g_yeedil_small_accel_a __attribute__((sda));
extern float g_level_shared_float;
extern float math_random_signed_float_range(float, float);
extern int FloatToInt(float);
extern void moby_set_state(char *, int, int);
extern void anim_start_blended(char *, int, int, int);
extern char *moby_get_hit(char *, int, int);
extern float moby_update_aim_target_strength(char *, char *);
extern float ApproachValue(float *, float, float);
extern void SetDeathBits_us2(char *, int, int), part_queue_moby_for_glow(char *, int, void (*)(char *));
extern void moby_enter_state_six(char *);
extern int moby_apply_damage_to_object(char *, char *, int);
extern int weapon_select_aim_target(char *, int, void *, int, float, float);

/* Sets up the small Yeedil enemy on its first frame, then handles its hits, damage and death each frame (USA v2.00). */
void yeedil_small_enemy_init_damage_us2(Moby *moby) {
    YeedilSmallEnemyVars *vars = moby->pvars;

    if (moby->state == 0) {
        vars->reaction.radius = 0.5f;
        vars->reaction.state = 5;
        vars->reaction.behavior = 2;
        vars->reaction.height = 0.6f;
        vars->reaction.bounce = 0.15f;
        vars->move.arrive_distance = 0.05f;
        vars->move.clearance = 0.3f;
        vars->move.radius = 0.5f;
        vars->move.max_step_up = 0.4f;
        vars->move.max_step_down = 2.0f;
        vars->move.max_slope = 1.57079649f;
        vars->move.walk_angle = 0.785398245f;
        {
            float angle = math_random_signed_float_range(18.0f, 22.0f) * 0.0174532942f;
            float speed = g_yeedil_small_speed_b * 0.0166666675f;
            float accel = g_yeedil_small_accel_a * 0.00027777778f;

            vars->move.weave_min_frames = 0x78;
            vars->move.weave_max_frames = 0xB4;
            vars->move.weave_angle = angle;
            vars->move.max_speed = speed;
            vars->move.accel = accel;
            vars->move.braking = accel;
        }
        vars->move.flags |= 0x200;
        vars->info.look_range = FloatToInt(8.0f);
        vars->info.look_height = FloatToInt(12.0f);
        vars->info.unk_09 = 1;
        if (vars->info.max_health == 0) {
            vars->info.max_health = 3;
            vars->info.health = 3.0f;
        }
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby_set_state(moby, 6, 3);
        if (moby->next_seq != 0) {
            anim_start_blended(moby, 0, 0, 0);
        }
    }

    vars->reaction.min_height = g_level_shared_float;
    if (moby->state == 6) {
        return;
    }
    if (vars->info.morph == 2) {
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby_set_state(moby, 6, 3);
    }
    vars->info.morph = 1;

    if (moby->state == 7 && vars->info.health > 0.0f) {
        char *hit = moby_get_hit(moby, 0x10000, 0);
        float damage = moby_update_aim_target_strength(moby, hit);

        ApproachValue(&vars->info.health, 0.0f, damage);
        if (vars->info.health <= 0.0f) {
            vars->unk_280 = 0;
            SetDeathBits_us2(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, moby_enter_state_six);
            moby->hit_slot = MOBY_NO_HIT;
        }
    } else {
        moby_apply_damage_to_object(moby, &vars->reaction.fade.timer, 0);
    }
    weapon_select_aim_target(moby, vars->aim_target, 0, 0, 64.0f, 0.0f);

    if (vars->aim.found == 0) {
        Hero *hero = &g_hero;

        vars->aim.moby = hero->moby;
        qcopy(vars->aim.position, hero->moby->position);
        vars->aim.found = 1;
    }
}
