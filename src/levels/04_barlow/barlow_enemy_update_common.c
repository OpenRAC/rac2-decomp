#include "common.h"
#include "pvars/gadgetron_hound.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/impact.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/animation.h"
/* barlow_enemy_update_common: a -G8 unit (g_moby_pool_start_l04, g_barlow_enemy_move_time and g_barlow_enemy_data_block are
 * read through $gp). The same set-up as grulch_init_state_check_hits in
 * effect_spawner_update.c, whose field-order tuning block it follows. */
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/hero.h"

extern Moby *g_moby_pool_start_l04 __attribute__((sda));
extern float g_barlow_enemy_move_time __attribute__((sda));
extern u8 g_barlow_enemy_data_block[8] __attribute__((sda));
extern CameraSystem g_camera_l04;
extern void gadgetron_hound_flag_group(void *);
extern int weapon_select_aim_target(void *, int, float, float, void *, int);

/* Sets the state record up on the first update (ground height, spawn-point height,
   tuning block, timer, home position), then runs its distance, collision and
   moby_apply_damage_to_object checks on every update. */
void barlow_enemy_update_common(Moby *obj)
{
    GadgetronHoundVars *vars = obj->pvars;
    Impact *hit;
    int result;

    obj->alpha = 128;
    if (obj->state == 0) {
        obj->position[2] = coll_probe_ground_height_below(obj->position, 0, 0.5f);
        qzero_nc(obj->rot);
        if (vars->linked_moby != -1) {
            obj->position[2] = g_moby_pool_start_l04[vars->linked_moby].position[2] + 1.4f;
            obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            obj->collision = 0;
        }
        vars->unk_320 = 0;
        vars->unk_324 = 0;
        vars->info.look_range = FloatToInt(15.0f);
        vars->info.look_height = FloatToInt(4.0f);
        vars->info.is_living = 1;
        vars->reaction.state = 6;
        vars->reaction.behavior = 3;
        vars->reaction.small_anim = 9;
        vars->reaction.big_anim = 9;
        vars->reaction.death_anim = 10;
        vars->reaction.tumble_anim = 11;
        vars->reaction.speed = PER_SEC(6);
        vars->reaction.rise_speed = PER_SEC(3);
        vars->reaction.gravity = PER_SEC_SQ(11);
        vars->reaction.fall_gravity = PER_SEC_SQ(11);
        vars->reaction.drag = PER_SEC_SQ(2);
        vars->reaction.radius = 0.35f;
        vars->reaction.height = 0.35f;
        vars->reaction.bounce = 0.4f;
        vars->reaction.small_top_time = 6;
        vars->reaction.small_land_time = 11;
        vars->reaction.big_top_time = 6;
        vars->reaction.big_land_time = 11;
        vars->reaction.death_top_time = 6;
        vars->reaction.death_land_time = 11;
        MoveCtl_Init(&vars->step);
        vars->step.max_step_down = 2.5f;
        vars->step.max_step_up = 2.0f;
        vars->step.steps = FloatToInt(g_barlow_enemy_move_time * 1024.0f);
        vars->step.radius = g_barlow_enemy_move_time;
        vars->step.max_speed = vars->speed_bonus * (1.0f / 60.0f);
        if (vars->hero_position[3] != 12439.4f) {
            *(VecQuad *)vars->hero_position = *(VecQuad *)obj->position;
            vars->hero_position[3] = 12439.4f;
        }
        qcopy(vars->wander.home, vars->hero_position);
        vars->wander.height = 0.5f;
        vars->jump_delay = math_random_int_range(120, 700);
        vars->timer_31C = 0;
        moby_copy_hero_light(obj);
        vars->full_scale = obj->scale;
        vars->fall_speed = vars->info.aim_height;
        vars->info.weight = 0;
        vars->look_delay = 0;
        vars->unk_200 = g_barlow_enemy_data_block;
        vars->damage = (float)vars->info.damage;
        moby_set_state(obj, 1, 0);
        if (obj->next_seq)
            anim_start_blended(obj, 0, 0, 0);
    }
    if (obj->in_view && fast_vec_dist(obj->position, g_camera_l04.pos) < 24.0f) {
        moby_update_ground_check(obj);
        obj->shadow_range = 22;
    }
    hit = (u8 *)moby_get_hit(obj, 0x230000, 0);
    if (hit && hit->kind == 8) {
        obj->state = 8;
        obj->command = 4;
    }
    result = moby_apply_damage_to_object(obj, &vars->reaction, 0);
    if (result) {
        if (result == 5) {
            vars->reaction.spin[0] = 0.0f;
            vars->reaction.spin[1] = PER_SEC(DEG(2880));
        }
        gadgetron_hound_flag_group(obj);
    }
    weapon_select_aim_target(obj, -1, vars->unk_2F4, 10.0f, vars->hero_position, 0);
}
