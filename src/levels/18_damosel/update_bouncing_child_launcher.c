#include "common.h"
#include "structs/vector.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "pvars/bouncing_child_launcher.h"

extern char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
extern void part_spawn_masked_debris(void *, int, void *, float, float, float, float, int);
extern Vec4 g_zero_vector_l18 __attribute__((sda));
extern float g_turret_velocity_z_max __attribute__((sda));
extern float g_turret_turn_x_max_deg __attribute__((sda));
extern float g_turret_turn_y_max_deg __attribute__((sda));
extern float g_turret_muzzle_jitter __attribute__((sda));
extern float g_turret_shot_speed_max __attribute__((sda));
extern float g_turret_shot_speed_min __attribute__((sda));
extern float g_turret_gravity __attribute__((sda));
extern int g_turret_fire_timer_min __attribute__((sda));
extern int g_turret_fire_timer_max __attribute__((sda));
extern u8 g_turret_muzzle_offset_l18[] SDATA(D_L18_001B1AE0);
extern u8 g_turret_shot_direction[] SDATA(D_L18_001B1AF0);



/* Updates a launcher (moby class 4440) that hops up and down and shoots out child objects when the player triggers it. It breaks when its health runs out. */
void UpdateBouncingChildLauncher(Moby *obj) {
    BouncingChildLauncherVars *vars = obj->pvars;
    Moby *child;
    float damage, z;
    float velocity[4] __attribute__((aligned(16)));
    float muzzle_pos[4] __attribute__((aligned(16)));
    int zero;

    damage = moby_update_aim_target_strength(obj, moby_get_hit(obj, 0x10000, 0));
    vars->health -= damage;
    if (damage > 0.0f) {
        gfx_start_color_fade(obj, vars->transform);
        if (vars->health <= 0.0f) {
            SpawnExplosion(obj->position, 1.0f, 1, 25, 20, 20, 20, 45, 1, 1, 1, 0, 0, 20.0f);
            part_spawn_masked_debris(obj, 0x3a, &g_zero_vector_l18, 3, 6, 3, 6, 255);
            PlayMobySound(1, 0, obj);
            DeleteMoby(obj);
            return;
        }
    }
    obj->hit_slot = 255;
    gfx_update_color_fade(obj, vars->transform);
    switch (obj->state) {
    case 0:
        vars->base_z = obj->position[2];
        if (!vars->initialized) {
            vars->initialized = 1;
            vars->health = 1;
        }
        vars->fire_timer = -1;
        vars->scale = 1;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (vars->start_region != -1 && IsPointInCuboid(g_hero.motion.pos, vars->start_region))
            moby_set_state(obj, 2, -1);
        break;
    case 2:
        if (moby_enters_state(obj)) {
            obj->rot[0] = 0;
            obj->rot[1] = 0;
            z = obj->rot[0];
            obj->position[2] = vars->base_z;
            vars->velocity_z += math_random_float_range(z, g_turret_velocity_z_max * (1.0f / 60.0f));
            vars->turn_x = math_random_float_range(z, g_turret_turn_x_max_deg * DEG_PER_SEC(1));
            vars->turn_y = math_random_float_range(z, g_turret_turn_y_max_deg * DEG_PER_SEC(1));
            obj->position[2] = vars->base_z;
            PlayMobySound(0, 0, obj);
        }
        if (obj->position[2] >= vars->base_z) {
            obj->position[2] += vars->velocity_z;
            vars->velocity_z -= g_turret_gravity * PER_SEC_SQ(1);
            if (vars->velocity_z > 0) {
                obj->rot[0] = FastAddRotations(vars->turn_x, obj->rot[0]);
                obj->rot[1] = FastAddRotations(vars->turn_y, obj->rot[1]);
            } else {
                obj->rot[0] = FastAddRotations(-vars->turn_x, obj->rot[0]);
                obj->rot[1] = FastAddRotations(-vars->turn_y, obj->rot[1]);
            }
        } else {
            moby_set_state(obj, 2, -1);
        }
        if (vars->fire_timer == 0) {
            zero = 0;
            child = protopet_count_group(vars->child_id, &zero);
            if (child) {
                vec_scale_to_length(velocity, g_turret_shot_direction, g_turret_shot_speed_max * (1.0f / 60.0f));
                matrix_mul_vec3(velocity, velocity, ((float *)obj->rot_rows[0]));
                vec_add_random_offset(velocity, g_turret_muzzle_jitter * (1.0f / 60.0f));
                matrix_mul_vec3(muzzle_pos, g_turret_muzzle_offset_l18, ((float *)obj->rot_rows[0]));
                FastVecAdd(muzzle_pos, muzzle_pos, obj->position);
                protopet_launch_shot(child, muzzle_pos, velocity);
                child->parent = obj;
                vars->fire_timer = math_random_int_range(g_turret_fire_timer_min, g_turret_fire_timer_max);
            }
        } else if (vars->fire_timer == -1) {
            if (vars->fire_region != -1 && IsPointInCuboid(g_hero.motion.pos, vars->fire_region)) {
                vars->fire_timer++;
                SpawnExplosion(obj->position, 1.0f, 1, 25, 20, 20, 20, 45, 1, 1, 1, 0, 0, 20.0f);
                PlayMobySound(1, 0, obj);
                vec_scale_to_length(velocity, g_turret_shot_direction, g_turret_shot_speed_min * (1.0f / 60.0f));
                matrix_mul_vec3(velocity, velocity, ((float *)obj->rot_rows[0]));
                vec_add_random_offset(muzzle_pos, g_turret_muzzle_jitter * (1.0f / 60.0f));
                FastVecAdd(velocity, velocity, muzzle_pos);
                part_spawn_masked_debris(obj, 5, velocity, 3, 6, 3, 6, 255);
            }
        } else {
            fast_dec_word_timer(&vars->fire_timer);
        }
        break;
    }
    if (obj->state_time < 65535)
        obj->state_time++;
}
