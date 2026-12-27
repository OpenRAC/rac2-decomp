#include "common.h"
#include "structs/path.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"

#include "structs/moby.h"
#include "pvars/robot_guard.h"
#include "structs/hero.h"
extern CameraSystem g_camera_l12;
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern int weapon_select_aim_target(void *, int, int, int, float, float);
extern void value_set_and_smooth_pal(void *, void *, int, int, float);
extern void STUB_printf(const char *, ...);
extern LevelPath *g_paths_l12[];
extern char g_str_debug_robot_guard_init[];
extern unsigned short g_robot_guard_init_value __attribute__((sda));
extern float g_robot_guard_spawn_height __attribute__((sda));
extern float g_robot_guard_smooth_value __attribute__((sda));
extern int g_level_frame_count_l12 __attribute__((sda));
extern CollisionHit g_collision_hit_l12 NOT_SDA;

/* Updates the robot guard: sets it up on its first frame, then handles its hit reactions, aiming, timers and glow (PAL: 50 Hz timings). */
void robot_guard_init_update_state_pal(Moby *obj) {
    RobotGuardVars *vars = obj->pvars;
    unsigned char old_state, old_anim;
    int hit_result;
    float angle;
    float pos[4];
    if (!obj->state) {
        obj->pclass->type = 5;
        obj->flags |= MOBY_IS_TARGET;
        vars->info.aim_height = 2.25f;
        vars->info.look_range = FloatToInt(20.0f);
        vars->info.look_height = FloatToInt(24.0f);
        vars->reaction.state = 17;
        vars->reaction.behavior = 3;
        vars->reaction.small_anim = 4;
        vars->reaction.big_anim = 5;
        vars->reaction.death_anim = 6;
        vars->reaction.speed = PAL_SPEED(PER_SEC(10));
        vars->reaction.rise_speed = PAL_SPEED(PER_SEC(4));
        vars->reaction.fall_gravity = PAL_ACCEL(PER_SEC_SQ(25));
        vars->reaction.drag = vars->reaction.gravity = 0.006f;
        vars->reaction.height = vars->reaction.radius = 0.5f;
        vars->reaction.bounce = 0.4f;
        vars->reaction.small_land_time = 26;
        vars->reaction.big_top_time = 8;
        vars->reaction.big_land_time = vars->reaction.small_top_time = 11;
        vars->reaction.death_top_time = 10;
        vars->reaction.death_land_time = 17;
        vars->reaction.no_repeat = 1;
        if (vars->path == -1) {
            DeleteMoby(obj);
            return;
        }
        vars->move.flags |= 0x15;
        vars->info.weight = 3;
        vars->move.arrive_distance = 0.3f;
        vars->move.radius = 1.25f;
        vars->move.max_step_down = vars->move.max_step_up = vars->move.clearance = 2.0f;
        vars->move.max_slope = DEG(180);
        vars->move.walk_angle = DEG(30);
        vars->move.gravity = PAL_ACCEL(PER_SEC_SQ(20));
        vars->reaction.no_motion = 1;
        moby_set_state(obj, ROBOT_GUARD_RESTS, ROBOT_GUARD_IS_CALM);
        if (obj->next_seq)
            anim_start_blended_pal(obj, 0, 0, 0);
        vars->area = vars->sleep_area;
        if (vars->entry_path == -1)
            qcopy(obj->position, (char *)g_paths_l12[vars->path]->points);
        else
            qcopy(obj->position, (char *)g_paths_l12[vars->entry_path]->points);
        if (vars->entry_path != -1)
            moby_set_state(obj, ROBOT_GUARD_WAITS_UNSEEN, ROBOT_GUARD_IS_ABSENT);
        if (vars->attacker_slot)
            *(int *)((u8 *)(vars->attacker_slot)) = -1;
    }
    if (obj->in_view && fast_vec_dist(obj->position, g_camera_l12.pos) < 24.0f) {
        moby_update_ground_check(obj);
        obj->shadow_range = 22;
    }
    if (vars->removes_itself && flag_is_third_pending_set(obj))
        moby_set_state(obj, ROBOT_GUARD_SWITCHES_OFF, ROBOT_GUARD_REMOVES_ITSELF);
    old_state = obj->state;
    old_anim = obj->behavior;
    hit_result = moby_apply_damage_to_object_pal(obj, &vars->reaction, 0);
    if (hit_result) {
        if (hit_result == 4) {
            STUB_printf(g_str_debug_robot_guard_init);
            vars->hit_kind = ROBOT_GUARD_HIT_DEAD;
        } else
            vars->hit_kind = ROBOT_GUARD_HIT_REACTS;
        obj->state = old_state;
        obj->behavior = old_anim;
        flag_set_first_pending(obj);
        flag_set_second_pending(obj);
        vars->info.hit_timer = g_robot_guard_init_value;
        vars->hit_timer = 125;
    }
    if (FastDecTimer(&vars->hit_timer)) {
        if (vars->hit_kind != ROBOT_GUARD_HIT_REACTS)
            vars->hit_kind = ROBOT_GUARD_NOT_HIT;
        else
            vars->hit_timer = 42;
    }
    vars->sees_hero = weapon_select_aim_target(obj, vars->sleep_area, 0, 0, 6.0f, 0.0f);
    vars->target = vars->aim.moby;
    if (vars->aim.moby && vec_distance_xy(vars->aim.moby->position, obj->position) < 16.0f) {
        qcopy(pos, obj->position);
        pos[2] += g_robot_guard_spawn_height;
        if (!CollLine(pos, vars->aim.position, 16, 0, 0) || (char *)g_collision_hit_l12.moby == g_hero.moby) {
            if (vars->sees_hero != 1)
                vars->sees_hero = 1;
        }
    }
    if (obj->in_view) {
        angle = IntToFloat(g_level_frame_count_l12 % 50);
        angle = angle * (2 * PI) / IntToFloat(50) - PI;
        obj->glow_color = PulseColor(0x80808080, 0x80303030, angle);
    }
    value_set_and_smooth_pal(obj, &vars->head_turn, 1, 1, g_robot_guard_smooth_value);
}

/* moby_init_state_byte_pal, the PAL copy of moby_init_state_byte: the same C, where the word read of
   g_moby_init_state_value (a `lhu` in USA) takes the 50 Hz scale. */
extern int g_moby_init_state_value __attribute__((sda));

/* Sets the object's byte at +0x95 to 9 and stores a level-wide halfword, scaled for 50 Hz, in its private data. */
void moby_init_state_byte_pal(Moby *moby) {
    moby->behavior = ROBOT_GUARD_LOSES_TURN;
    ((RobotGuardVars *)moby->pvars)->wait_timer = PAL_FRAMES(g_moby_init_state_value);
}
