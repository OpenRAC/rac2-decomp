#include "include_asm.h"

#include "common.h"
#include "pvars/chickenbot.h"
#include "structs/moby.h"

extern void DeleteMoby(void *);
extern float math_random_angle(void);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern int g_tether_lock_active __attribute__((sda));
extern char g_camera_l02_position[];
extern float func_002A7878_range(float, float) __asm__("func_002A7878");
extern float math_random_signed_float_range(float, float);
extern int FloatToInt(float);
extern float fast_vec_dist(void *, void *);
extern int g_current_map_index[] __attribute__((sda));
extern char *g_enemy_init_table __attribute__((sda));
extern char g_arena_anchor_pos[] __attribute__((sda));
extern float coll_get_ground_distance_below(void *, void *, void *);
extern void moby_update_ground_check(void *);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void chickenbot_alert_group(void *);
extern int weapon_select_aim_target(void *, int, float, float, int, int);
extern void gravity_get_up_direction(void *, void *, int);

/* Sets up an enemy when it first appears, with its speed, size and turn limits. Then it checks
   hits and plays its starting animation. */
void enemy_init_pal(Moby *obj) {
    ChickenbotVars *vars = obj->pvars;
    char *entry;
    int hit;
    if (obj->state == 0) {
        if (g_current_map_index[0] == 26) {
            if (g_tether_lock_active == 0) return;
            coll_get_ground_distance_below(obj->position, obj, obj->position);
            vars->on_planet = 1;
            obj->ray_collision = 3;
            obj->flags |= MOBY_OWN_MATRIX;
            vars->reaction.min_height = fast_vec_dist(obj->position, g_arena_anchor_pos) - 1.5f;
        } else {
            obj->ray_collision = 12;
            vars->reaction.min_height = obj->position[2] - 1.0f;
        }
        if (vars->aim_target == -1) {
            DeleteMoby(obj);
            return;
        }
        entry = g_enemy_init_table + vars->aim_target * 0x30;
        if (*(short *)(entry + 0x30)) {
            vars->move.area_path = vars->path = **(int **)(entry + 0x3c);
        } else vars->path = -1;
        vars->body_scale = func_002A7878_range(1.0f, 1.332999945f);
        obj->scale = obj->pclass->scale * vars->body_scale;
        vars->info.look_range = FloatToInt(15.0f);
        vars->info.look_height = FloatToInt(6.4f);
        vars->reaction.behavior = 3;
        vars->reaction.radius = 0.2f;
        vars->reaction.height = 0.2f;
        vars->reaction.bounce = 0.4f;
        vars->move.max_step_up = 0.4f;
        vars->move.arrive_distance = 0.05f;
        vars->reaction.state = 11;
        vars->info.weight = 3;
        vars->info.aim_height = 0.3330000043f;
        vars->move.clearance = vars->body_scale * 0.2f;
        vars->move.radius = vars->body_scale * 0.3f;
        vars->move.max_step_down = 0.4f;
        vars->move.max_slope = 1.57079649f;
        vars->move.walk_angle = 0.52359885f;
        vars->move.flags |= 0x280;
        vars->move.weave_angle = math_random_signed_float_range(18.0f, 22.0f) * 0.01745329425f;
        vars->move.weave_min_frames = 100;
        vars->move.weave_max_frames = 150;
        vars->move.walk_anim = 7;
        vars->move.run_anim = 6;
        vars->move.max_anim_speed = 3.0f;
        vars->move.anim_base_speed = 0.080000006f;
        vars->angle = math_random_angle();
        if (vars->unk_214) {
            obj->collision = 0;
            obj->flags = (obj->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xefff;
            moby_set_state(obj, 13, 4);
            if (obj->next_seq != 10) anim_start_blended_pal(obj, 10, 0, 0);
        } else {
            moby_set_state(obj, 1, 0);
            if (obj->next_seq) anim_start_blended_pal(obj, 0, 0, 0);
        }
        qcopy(vars->path_pos, obj->position);
    }
    if (obj->in_view && fast_vec_dist(obj->position, g_camera_l02_position) < 24.0f) {
        moby_update_ground_check(obj);
        obj->shadow_range = 22;
    }
    hit = moby_apply_damage_to_object_pal(obj, &vars->reaction.fade.timer, 0);
    if (hit) {
        chickenbot_alert_group(obj);
        if (hit >= 4) moby_set_state(obj, 12, -1);
    }
    if ((unsigned int)(obj->behavior - 3) >= 2)
        vars->sees_target = weapon_select_aim_target(obj, vars->aim_target, 16.0f, 0.0f, 0, 0);
    if (vars->on_planet) gravity_get_up_direction(obj->position, vars->up, 0);
}

extern int FastDecTimer(void *);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern void value_set_and_smooth_pal(void *, void *, int, float, int);

/* Clears the two angle words at +0x310 and +0x312 and counts up the +0x96 word, then runs the
   two placement helpers on the sub-object at +0x260. */
void moby_reset_turn_place_pal(Moby *a0) {
    char *p = a0->pvars;
    char *q;
    unsigned short n;

    FastDecTimer(p + 0x310);
    FastDecTimer(p + 0x312);
    n = a0->state_time;
    if (n <= 0xFFFE)
        a0->state_time = n + 1;
    q = p + 0x260;
    moby_update_eased_node(a0, q, 0, 0.0432f, 0.43200004f);
    value_set_and_smooth_pal(a0, q, 0, 1.79999995231628417968750f, 1);
}
