#include "common.h"
#include "pvars/damosel_enemy2.h"
#include "structs/impact.h"
#include "units.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/math.h"

/* flying_enemy_init_and_update is a unit of its own: it reads $gp (hence -g8), and it is built with -g,
   whose line labels make the assembler pad its two divisions with two nops each, as retail
   has them (the same effect as anim_update_foot_tilt_angles). Each division stays on a line of its own.
   The structs are partial layouts measured from this function. The accesses must be struct
   members: this cc1 lets a scalar global's load pass a store to a struct member at a
   varying address, and with pointer casts instead the global loads stay behind the stores. */



typedef struct {
    u8 pad000[0xAA];
    s16 fAA; /* 0x0AA */
} FlyingEnemyInfo;


extern f32 g_enemy_timer_float_base __attribute__((sda));

extern s32 g_boss_part_age_counter __attribute__((sda));

extern s32 g_flying_enemy_active_flag_any;

extern s32 g_flying_enemy_active_flag __attribute__((sda));

extern s32 g_enemy_relocate_count;

extern s32 g_enemy_effect_param;

extern u8 g_camera_eye_l23[];


extern void moby_reset_idle_clear_links(Moby *);


extern void enemy_relocate_near_hero(Moby *);


/* Sets up this flying enemy on its first frame (stats, speeds, a helper object), then each frame scales it, keeps its helper object in step and checks if it should die near the boss spot. */
void flying_enemy_init_and_update(Moby *moby)
{
    DamoselEnemy2Vars *vars = moby->pvars;
    f32 size_factor;

    if (moby->state == 0) {
        f32 fps;

        vars->attack_delay = g_enemy_timer_float_base;
        vars->sound = -1;
        vars->can_flee = 0;
        vars->has_side = 0;
        vars->timer_26E = 0;
        vars->beam_glow = 0;
        vars->beam = 0;
        vars->timer_2A6 = 0;
        moby->flags |= MOBY_OWN_MATRIX;
        vars->reaction.ignores_small = 1;
        vars->reaction.state = DAMOSEL_WALKER_IS_HIT;
        vars->reaction.small_anim = 8;
        vars->reaction.big_anim = 8;
        vars->reaction.death_anim = 8;
        vars->reaction.tumble_anim = 8;
        vars->reaction.small_top_time = -1;
        vars->reaction.small_land_time = -1;
        vars->reaction.big_top_time = -1;
        vars->reaction.big_land_time = -1;
        vars->reaction.death_top_time = -1;
        vars->reaction.death_land_time = -1;
        fps = g_enemy_effect_param;
        vars->reaction.speed = PER_SEC(35);
        vars->reaction.behavior = DAMOSEL_WALKER_WAS_HIT;
        vars->reaction.height = 4.0f;
        vars->reaction.rise_speed = PER_SEC(4);
        vars->reaction.gravity = PER_SEC(2.5f);
        vars->reaction.fall_gravity = PER_SEC(5);
        vars->reaction.drag = PER_SEC(1);
        vars->reaction.radius = 3.0f;
        vars->reaction.bounce = 0.4f;
        vars->reaction.big_hit = 150.0f / fps;
        vars->move.walk_anim = 5;
        vars->move.run_anim = 6;
        vars->reaction.small_hit = 40.0f / fps;
        vars->move.arrive_distance = 4.0f;
        vars->move.accel = PER_SEC_SQ(16);
        vars->move.braking = PER_SEC_SQ(16);
        vars->move.max_speed = PER_SEC(12);
        vars->move.radius = 2.5f;
        vars->move.clearance = 0.75f;
        vars->move.max_slope = 2.0f;
        vars->move.max_step_up = 2.75f;
        vars->move.max_step_down = 2.75f;
        vars->move.walk_angle = DEG(45);
        vars->info.health = g_enemy_effect_param;
        vars->info.max_health = g_enemy_effect_param;
        vars->info.weight = 3;
        vars->info.hit_timer = 60;
        vars->move.flags |= 0x81;
        moby->draw_dist = 0xFF;
        moby->update_dist = 0xFF;
        vars->target_moby = CreateMoby(0x7E6 /* moby class 2022 */);
        set_identity_rotation_rows(((unsigned char *)vars->target_moby->rot_rows[0]));
        vars->unk_258 = 0;
        moby_reset_idle_clear_links(moby);
        vars->info.look_range = FloatToInt(12.0f);
        vars->info.look_height = FloatToInt(14.4f);
    } else if (g_flying_enemy_active_flag_any != 0 && g_boss_part_age_counter == 0) {
        if (g_enemy_relocate_count < 10)
            enemy_relocate_near_hero(moby);
        else
            g_flying_enemy_active_flag = 0;
    }
    if (moby->state == DAMOSEL_WALKER_IS_OFF)
        return;
    moby_set_controller_speed_limits(moby, PER_SEC_SQ(16), PER_SEC(8), DEG_PER_SEC(6), PER_SEC(DEG(720)));
    size_factor = 1.4f;
    if (moby->state == DAMOSEL_WALKER_APPEARS)
        size_factor = 0.7f;
    moby->scale = moby->pclass->scale * size_factor;
    if (vars->target_moby != 0) {
        vars->target_moby->draw_dist = (u16)moby->draw_dist;
        vars->target_moby->update_dist = moby->update_dist;
        vars->target_moby->light = moby->light;
        vars->target_moby->glow_color = moby->glow_color;
        vars->target_moby->in_view = 1;
        vars->target_moby->scale = vars->target_moby->pclass->scale * size_factor;
        if (vars->target_moby->in_view != 0 && fast_vec_dist(vars->target_moby->position, g_camera_eye_l23) < 24.0f) {
            moby_update_ground_check(vars->target_moby);
            vars->target_moby->shadow_range = 22;
        }
    }
    if (moby->in_view != 0 && fast_vec_dist(moby->position, g_camera_eye_l23) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 22;
    }
    {
        Impact *found = moby_get_hit(moby, 0x30000, 1);

        if (found != 0 && (FlyingEnemyInfo *)found->source != 0 && ((FlyingEnemyInfo *)found->source)->fAA == MOBY_CLASS_CHARGED_PROJECTILE)
            vars->info.health = 0;
    }
    if (moby->state == DAMOSEL_WALKER_APPEARS)
        vars->reaction.flags = 0;
    moby_apply_damage_to_object(moby, &vars->reaction.fade, 0);
    gravity_get_up_direction(moby->position, vars->up, 0);
    vec_negate_and_forward(((unsigned char *)moby->rot_rows[0]), vars->up, 0);
}
