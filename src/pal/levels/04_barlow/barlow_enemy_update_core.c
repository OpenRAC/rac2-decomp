#include "include_asm.h"

#include "common.h"
#include "pvars/barlow_creature.h"
#include "structs/moby.h"
#include "structs/vector.h"

typedef struct {
    char pad[0x30];
    VecQuad position;
    char tail[0x40];
} PositionRecord;
extern float coll_probe_ground_height_below(void *, int, float);
extern int FloatToInt(float);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int math_random_int_range(int, int);
extern void moby_set_state(void *, int, int);
extern int math_random_int_below(int);
extern float math_random_float_range(float, float);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern char *moby_get_hit(void *, int, int);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void gfx_free_point_light(int);
extern int weapon_select_aim_target(void *, int, float, float, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern void object_set_linked_states(unsigned char *, int, int, int, int);
extern void find_point_across_line(void *, void *);
extern void object_release_linked_pal(unsigned char *);
extern void moby_l04_set_group_alert_flag(void *);
extern char *g_linked_record_table __attribute__((sda));
extern char g_camera_l04_position[];

/* Barlow enemy core: sets the creature up on its first frame, handles hits and death, and picks aim targets; returns 1 when it should be removed (PAL). */
int barlow_enemy_update_core_pal(Moby *moby)
{
    BarlowCreatureVars *vars = moby->pvars;
    char *hit;
    int result;
    float scale;

    if (moby->state == 0) {
        float ground = coll_probe_ground_height_below(moby->position, 0, 0.5f);

        vars->blocks.move = &vars->move.radius;
        moby->position[2] = ground;
        vars->frames = 0;
        vars->info.look_range = FloatToInt(20.0f);
        result = FloatToInt(11.2f);
        vars->reaction.behavior = 3;
        vars->reaction.radius = 0.5f;
        vars->reaction.height = 0.5f;
        vars->reaction.bounce = 0.4f;
        vars->reaction.ignores_small = 1;
        vars->move.max_step_up = 0.5f;
        vars->move.max_step_down = 0.5f;
        vars->reaction.small_top_time = -1;
        vars->reaction.small_land_time = -1;
        vars->reaction.big_top_time = -1;
        vars->reaction.big_land_time = -1;
        vars->reaction.death_top_time = -1;
        vars->info.look_height = result;
        vars->reaction.state = 22;
        vars->reaction.small_anim = 11;
        vars->reaction.big_anim = 11;
        vars->reaction.death_anim = 13;
        vars->reaction.tumble_anim = 14;
        vars->reaction.speed = 0.120000005f;
        vars->reaction.rise_speed = 0.080000006f;
        vars->reaction.gravity = 0.006f;
        vars->reaction.fall_gravity = 0.012f;
        vars->reaction.death_land_time = -1;
        vars->reaction.drag = 0.006f;
        vars->move.radius = 1.0f;
        vars->move.clearance = 0.25f;
        vars->move.max_slope = 1.483530f;
        vars->move.walk_angle = 0.52359885f;
        vars->move.gravity = 0.008f;
        moby_set_controller_speed_limits(moby, 0.0032000002f, 0.080000006f, 0.0016755164f, 0.12566373f);
        qcopy(vars->home, moby->position);
        scale = 1.25f;
        vars->body_scale = scale;
        vars->effect_size = vars->target_effect_size;
        vars->effect_frames = 10.0f;
        result = math_random_int_range(100, 583);
        vars->info.weight = 3;
        vars->info.unk_09 = 1;
        vars->info.morph = 1;
        vars->timer_2BC = result;
        vars->bite_damage = vars->info.damage;
        vars->beam_damage = vars->info.damage;
        vars->info.aim_height = 0.75f;
        moby_set_state(moby, 1, 0);
        if (vars->home_slot != -1) {
            moby->scale = moby->pclass->scale * 0.4f;
            vars->unk_306 = 0;
            *(VecQuad *)vars->aim_direction = *(VecQuad *)moby->position =
                ((PositionRecord *)g_linked_record_table)[vars->home_slot].position;
            object_set_linked_states(moby, 1, 1,
                math_random_int_below(*(unsigned char *)(((char *)moby->pclass->seqs[1]) + 0x10)), 8);
            vars->timer_300 = ((s32)(math_random_int_range(1200, 3000)) * 5 + 2) / 6;
            moby_set_state(moby, 5, 0);
            vars->move.radius *= 0.4f;
            vars->unk_307 = 0;
            vars->move.clearance = vars->move.radius + 0.01f;
        } else {
            object_set_linked_states(moby, 4, 1,
                math_random_int_below(*(unsigned char *)(((char *)moby->pclass->seqs[4]) + 0x10)), 0);
            moby->anim_speed = math_random_float_range(0.5f, scale);
        }
    }
    if (moby->in_view && fast_vec_dist(moby->position, g_camera_l04_position) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 22;
    }
    if (vars->info.morph == 2) {
        object_release_linked_pal(moby);
        return 1;
    }
    if (vars->home_slot != -1) {
        hit = moby_get_hit(moby, 0x10000, 1);
        if (moby->state == 22 || vars->unk_307) {
            moby->hit_slot = MOBY_NO_HIT;
        } else if (hit) {
            find_point_across_line(moby, vars->aim_direction);
            *(float *)(hit + 0x2C) = vars->info.max_health * 0.3f;
        }
        if (vars->unk_307) {
            vars->unk_307--;
        }
    }
    result = moby_apply_damage_to_object_pal(moby, &vars->reaction.fade.timer, 0);
    if (result) {
        vars->frames = 0;
        if (vars->light_slot >= 0) {
            gfx_free_point_light(vars->light_slot);
            vars->light_slot = -1;
        }
        if (result == 5) {
            *(s32 *)vars->reaction.spin = 0;
            vars->reaction.spin[1] = 1.0053098f;
        }
        if (vars->target_moby) {
            switch (result) {
            case 2:
            case 3:
                anim_start_blended_pal(vars->target_moby, 8, 0, 2);
                break;
            case 4:
            case 5:
                anim_start_blended_pal(vars->target_moby, 9, 0, 2);
                *(int *)(*(char **)(((char *)vars->target_moby) + 0x68) + 0x27C) = 0;
                break;
            case 1:
            default:
                break;
            }
        }
        moby_l04_set_group_alert_flag(moby);
        if (!moby->behavior) {
            if (vars->previous_path != -1) {
                moby_set_state(moby, 9, 1);
                object_set_linked_states(moby, 4, 3, 0, 10);
            } else {
                moby_set_state(moby, 8, 1);
                vars->attack_delay = ((s32)(math_random_int_range(580, 600)) * 5 + 2) / 6;
                object_set_linked_states(moby, 6, 5, 0, 8);
            }
        }
    }
    if (vars->home_slot != -1) {
        vars->info.health = vars->info.max_health;
    }
    vars->sees_near = weapon_select_aim_target(moby, vars->near_target, vars->near_distance, 10.0f, 0, 0);
    vars->sees_far = weapon_select_aim_target(moby, vars->far_target, vars->far_distance, 10.0f, 0, 0);
    return 0;
}
