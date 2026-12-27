#include "common.h"
#include "pvars/grulch.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/impact.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/hero.h"
extern Moby *g_moby_pool_start_l17 __attribute__((sda));
extern float g_grulch_frame_scalar __attribute__((sda));
extern u8 g_grulch_init_bytes[4] __attribute__((sda));
extern CameraSystem g_camera_l17;
extern char g_str_returned_null[];
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern int weapon_select_aim_target(void *, int, int, int, float, float);
extern void STUB_printf(void *, ...);

/* Sets the state record up on the first update (the tuning block in field order), then
   handles damage and keeps a target, falling back to *(u8 * *)g_hero.moby when the record has none. */
void grulch_init_state_check_hits_pal(Moby *obj)
{
    GrulchVars *vars = obj->pvars;
    Impact *hit;
    u8 *target;
    int result;

    obj->alpha = 128;
    if (obj->state == 0) {
        float ground = coll_probe_ground_height_below(obj->position, 0, 0.5f);
        float radius = obj->pclass->scale;

        obj->position[2] = ground;
        obj->scale = radius;
        qzero_nc(obj->rot);
        if (vars->linked_moby != -1) {
            obj->position[2] = g_moby_pool_start_l17[vars->linked_moby].position[2] + 1.4f;
            obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            obj->collision = 0;
        }
        vars->ground_moby = 0;
        vars->fall_velocity = 0;
        vars->info.look_range = FloatToInt(15.0f);
        vars->info.look_height = FloatToInt(4.0f);
        vars->info.is_living = 1;
        vars->reaction.state = 7;
        vars->reaction.behavior = 3;
        vars->reaction.small_anim = 9;
        vars->reaction.death_anim = 12;
        vars->reaction.tumble_anim = 15;
        vars->reaction.speed = PAL_SPEED(PER_SEC(25));
        vars->reaction.rise_speed = 0.060000002f;
        vars->reaction.gravity = 0.0044f;
        vars->reaction.fall_gravity = PAL_ACCEL(PER_SEC_SQ(20));
        vars->reaction.drag = PAL_ACCEL(PER_SEC_SQ(2));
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
        vars->step.steps = FloatToInt(g_grulch_frame_scalar * 1024.0f);
        vars->step.radius = g_grulch_frame_scalar;
        vars->step.max_speed = vars->speed_bonus * (0.020000001f);
        if (vars->hero_position[3] != 12439.4f) {
            *(VecQuad *)vars->hero_position = *(VecQuad *)obj->position;
            vars->hero_position[3] = 12439.4f;
        }
        qcopy_nc(vars->wander.home, vars->hero_position);
        vars->wander.height = 0.5f;
        vars->timer_400 = math_random_int_range(100, 583);
        vars->timer_41C = 0;
        moby_copy_hero_light(obj);
        vars->full_scale = obj->scale;
        vars->fall_speed = vars->info.aim_height;
        vars->info.weight = 0;
        vars->timer_418 = 0;
        vars->unk_310 = g_grulch_init_bytes;
        vars->damage = (float)vars->info.damage;
        moby_set_state(obj, 1, 0);
        if (obj->next_seq)
            anim_start_blended_pal(obj, 0, 0, 0);
        vars->partner = vars->linked_moby;
    }
    if (obj->in_view && fast_vec_dist(obj->position, g_camera_l17.pos) < 24.0f) {
        moby_update_ground_check(obj);
        obj->shadow_range = 22;
    }
    hit = (u8 *)moby_get_hit(obj, 0x230000, 0);
    if (hit && hit->kind == 8) {
        obj->state = 9;
        obj->command = 4;
    }
    result = moby_apply_damage_to_object_pal(obj, &vars->reaction, 0);
    if (result) {
        if (result == 5) {
            vars->reaction.spin[0] = 0.0f;
            vars->reaction.spin[1] = PAL_SPEED(PER_SEC(DEG(2880)));
        }
        moby_set_group_alert_flag_l17(obj);
    }
    vars->idle_count = weapon_select_aim_target(obj, -1, 0, 0, 15.0f, 3.0f);
    target = vars->aim.moby;
    if (!target) {
        STUB_printf(g_str_returned_null);
        target = g_hero.moby;
    }
    vars->target_408 = target;
}
