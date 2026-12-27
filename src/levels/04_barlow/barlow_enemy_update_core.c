#include "common.h"
#include "structs/impact.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/barlow_creature.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/render.h"
#include "game/animation.h"

typedef struct {
    char pad[0x30];
    VecQuad position;
    char tail[0x40];
} PositionRecord;

extern int weapon_select_aim_target(void *, int, float, float, int, int);
extern void barlow_creature_start_paired_anims(unsigned char *, int, int, int, int);
extern void find_point_across_line(void *, void *);
extern void barlow_creature_release_target(unsigned char *);
extern Cuboid *g_cuboids_l04 __attribute__((sda));
extern CameraSystem g_camera_l04;

/* Updates a walking enemy: sets up its stats on the first frame, then handles damage, hits on the player and switching between its states. */
int barlow_enemy_update_core(Moby *moby)
{
    BarlowCreatureVars *vars = moby->pvars;
    Impact *target;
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
        vars->reaction.speed = PER_SEC(6);
        vars->reaction.rise_speed = PER_SEC(4);
        vars->reaction.gravity = PER_SEC_SQ(15);
        vars->reaction.fall_gravity = PER_SEC_SQ(30);
        vars->reaction.death_land_time = -1;
        vars->reaction.drag = PER_SEC_SQ(15);
        vars->move.radius = 1.0f;
        vars->move.clearance = 0.25f;
        vars->move.max_slope = DEG(85);
        vars->move.walk_angle = DEG(30);
        vars->move.gravity = PER_SEC_SQ(20);
        moby_set_controller_speed_limits(moby, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        qcopy(vars->home, moby->position);
        scale = 1.25f;
        vars->body_scale = scale;
        vars->effect_size = vars->target_effect_size;
        vars->effect_frames = 10.0f;
        result = math_random_int_range(120, 700);
        vars->info.weight = 3;
        vars->info.is_living = 1;
        vars->info.morph = 1;
        vars->timer_2BC = result;
        vars->bite_damage = vars->info.damage;
        vars->beam_damage = vars->info.damage;
        vars->info.aim_height = 0.75f;
        moby_set_state(moby, BARLOW_CREATURE_STANDS, BARLOW_CREATURE_IS_CALM);
        if (vars->home_slots[0] != -1) {
            moby->scale = moby->pclass->scale * 0.4f;
            vars->current = 0;
            *(VecQuad *)vars->aim_direction = *(VecQuad *)moby->position =
                ((PositionRecord *)g_cuboids_l04)[vars->home_slots[0]].position;
            barlow_creature_start_paired_anims(moby, 1, 1,
                math_random_int_below(moby->pclass->seqs[1]->nframes), 10);
            vars->timer_300 = math_random_int_range(1200, 3000);
            moby_set_state(moby, BARLOW_CREATURE_WAITS_IN_SLOT, BARLOW_CREATURE_IS_CALM);
            vars->move.radius *= 0.4f;
            vars->unk_307 = 0;
            vars->move.clearance = vars->move.radius + 0.01f;
        } else {
            barlow_creature_start_paired_anims(moby, 4, 1,
                math_random_int_below(moby->pclass->seqs[4]->nframes), 0);
            moby->anim_speed = math_random_float_range(0.5f, scale);
        }
    }
    if (moby->in_view && fast_vec_dist(moby->position, g_camera_l04.pos) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 22;
    }
    if (vars->info.morph == 2) {
        barlow_creature_release_target(moby);
        return 1;
    }
    if (vars->home_slots[0] != -1) {
        target = moby_get_hit(moby, 0x10000, 1);
        if (moby->state == 22 || vars->unk_307) {
            moby->hit_slot = MOBY_NO_HIT;
        } else if (target) {
            find_point_across_line(moby, vars->aim_direction);
            target->damage = vars->info.max_health * 0.3f;
        }
        if (vars->unk_307) {
            vars->unk_307--;
        }
    }
    result = moby_apply_damage_to_object(moby, &vars->reaction.fade.timer, 0);
    if (result) {
        vars->frames = 0;
        if (vars->light_slot >= 0) {
            gfx_free_point_light(vars->light_slot);
            vars->light_slot = -1;
        }
        if (result == 5) {
            *(s32 *)vars->reaction.spin = 0;
            vars->reaction.spin[1] = PER_SEC(DEG(2880));
        }
        if (vars->target_moby) {
            switch (result) {
            case 2:
            case 3:
                anim_start_blended(vars->target_moby, 8, 0, 3);
                break;
            case 4:
            case 5:
                anim_start_blended(vars->target_moby, 9, 0, 3);
                *(int *)(vars->target_moby->pvars + 0x27C) = 0;
                break;
            case 1:
            default:
                break;
            }
        }
        moby_set_group_alert_flag_l04(moby);
        if (!moby->behavior) {
            if (vars->previous_path != -1) {
                moby_set_state(moby, BARLOW_CREATURE_STARTS_PATH, BARLOW_CREATURE_IS_ALERT);
                barlow_creature_start_paired_anims(moby, 4, 3, 0, 12);
            } else {
                moby_set_state(moby, BARLOW_CREATURE_ROAMS, BARLOW_CREATURE_IS_ALERT);
                vars->attack_delay = math_random_int_range(580, 600);
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 10);
            }
        }
    }
    if (vars->home_slots[0] != -1) {
        vars->info.health = vars->info.max_health;
    }
    vars->sees_near = weapon_select_aim_target(moby, vars->near_target, vars->near_distance, 10.0f, 0, 0);
    vars->sees_far = weapon_select_aim_target(moby, vars->far_target, vars->far_distance, 10.0f, 0, 0);
    return 0;
}
