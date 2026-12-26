#include "common.h"
#include "pvars/patrol_drone.h"
#include "structs/moby.h"

/* EE integer and FP banks retain the helper's two pointers and scale. */
extern void vec_scale_to_length(float, void *, void *);
extern float g_dobbo_shot_speed __attribute__((sda));
extern float g_dobbo_projectile_size __attribute__((sda));
extern s32 g_dobbo_shot_interval __attribute__((sda));
extern s32 g_dobbo_shot_sound __attribute__((sda));
extern u8 g_dobbo_shot_cooldown __attribute__((sda));
extern s32 g_dobbo_burst_count __attribute__((sda));
extern u16 g_dobbo_shot_delay __attribute__((sda));
extern float vec_distance_xy(char *a0, char *a1);
extern void moby_transform_joint_point(char *a0, s32 a1, void *a2);
extern void FastVecSub(float *a0, char *a1, float *a2);
extern char *projectile_l09_spawn(float *a0, char *a1, float *a2, s32 a3, s32 t0, float f12, float f13, float f14, float f15);
extern s32 PlayMobySound(s32 a0, s32 a1, char *a2);
extern s32 fast_dec_byte_timer(char *a0);

/* Shoots at the hero when he is close: picks a muzzle, fires a shot, plays a sound and then waits to reload. */
void dobbo_fire_shots_at_hero(Moby *obj) {
    PatrolDroneVars *vars = obj->pvars;
    float matrix[16];
    float va[4];

    {
        if (vars->has_noticed != 0 && vec_distance_xy(vars->point, vars->aim.moby->position) < 3.0f) {
            vars->life = 600;
            if (vars->attack_delay == 0 && vars->shot_delay == 0) {
                moby_transform_joint_point(obj, vars->gun_side + 4, matrix);
                if (vars->is_diving && vec_distance_xy(vars->aim.position, vars->point) < 3.0f) {
                    FastVecSub(va, vars->aim.position, matrix + 12);
                } else {
                    FastVecSub(va, vars->point, matrix + 12);
                }
                vec_scale_to_length(g_dobbo_shot_speed * 0.016666668f, va, va);
                projectile_l09_spawn(matrix + 12, obj, va, 1, 1, (float)vars->info.damage, g_dobbo_projectile_size, 1.0f, 0.5f);
                if (vars->timer_42A % g_dobbo_shot_interval == 0)
                    PlayMobySound(g_dobbo_shot_sound, 0, obj);
                vars->gun_side ^= 1;
                vars->timer_42A += 1;
                vars->shot_delay = g_dobbo_shot_cooldown;
                if (g_dobbo_burst_count < vars->timer_42A) {
                    vars->timer_42A = 0;
                    vars->attack_delay = g_dobbo_shot_delay;
                }
            }
        } else if (vars->shot_delay == 0) {
            if (fast_dec_byte_timer(&vars->timer_42A) == 0)
                vars->shot_delay = g_dobbo_shot_cooldown;
        }
    }
}
