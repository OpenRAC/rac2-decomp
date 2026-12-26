/* func_PAL_L14_0042ED80, the PAL copy of func_L14_004295D0: the same C, with the rates scaled for 50 Hz. */
#include "common.h"
#include "pvars/climbing_enemy.h"
#include "structs/moby.h"


typedef struct {
    char pad0[0x10];
    unsigned char hit_anim;   /* 0x10 */
    char pad11[0x30 - 0x11];
    float f30, f34;           /* 0x30 */
    char pad38[0x3C - 0x38];
    float f3c, f40;           /* 0x3C */
    char pad44[0x48 - 0x44];
    int hit_anim_mode;        /* 0x48 */
} DamageBlock;

#define DAMAGE(p) ((DamageBlock *)((p) + 0x140))

extern int FloatToInt(float);
extern int math_random_int_below(int);
extern void enemy_spawn_child_parts(void *, void *, int, int);
extern float coll_get_ground_distance_below(void *, void *, void *);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern void moby_init_with_callback(void *);
extern void moby_update_ground_check(void *);
extern float fast_vec_dist(void *, void *);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void climbing_enemy_die_pal(void *);
extern void group_destroy_attached_parts(void *, void *);
extern int weapon_select_aim_target(void *, int, void *, int, float, float);
extern char g_tether_l14_origin_vec[];
extern int g_moby_l14_pool __attribute__((sda));
extern float g_enemy_turn_degrees __attribute__((sda));
extern int g_enemy_u16_param_a __attribute__((sda));
extern int g_enemy_u16_params[] __attribute__((sda));

/* Initializes the entity on its first frame, then handles the player coming close, damage
   and the state-2 update. */
int enemy_update_common_pal(Moby *moby)
{
    unsigned char *vars = moby->pvars;
    float turn;
    if (moby->state == 0) {
        ((ClimbingEnemyVars *)vars)->info.look_range = FloatToInt(15.0f);
        ((ClimbingEnemyVars *)vars)->info.look_height = FloatToInt(9.6f);
        DAMAGE(vars)->hit_anim = 6;
        DAMAGE(vars)->f3c = 0.15f;
        DAMAGE(vars)->hit_anim_mode = 2;
        DAMAGE(vars)->f34 = DAMAGE(vars)->f30 = 1.0f;
        turn = g_enemy_turn_degrees * 0.017453294f;
        DAMAGE(vars)->f40 = moby->position[2] - 3.0f;
        ((ClimbingEnemyVars *)vars)->move.clearance = 0.3f;
        ((ClimbingEnemyVars *)vars)->move.radius = 1.0f;
        ((ClimbingEnemyVars *)vars)->move.max_speed = 0.120000005f;
        ((ClimbingEnemyVars *)vars)->move.braking = ((ClimbingEnemyVars *)vars)->move.accel = 0.0072000003f;
        ((ClimbingEnemyVars *)vars)->move.turn_braking = ((ClimbingEnemyVars *)vars)->move.turn_accel = 0.005026549f;
        ((ClimbingEnemyVars *)vars)->move.max_slope = 3.1415927f;
        *(float *)(vars + 0x12C) = math_random_int_below(2) ? -turn : turn;
        ((ClimbingEnemyVars *)vars)->move.weave_min_frames = ((s32)(g_enemy_u16_param_a) * 5 + 2) / 6;
        ((ClimbingEnemyVars *)vars)->move.weave_max_frames = ((s32)(g_enemy_u16_params[0]) * 5 + 2) / 6;
        ((ClimbingEnemyVars *)vars)->info.morph = 1;
        qcopy(((ClimbingEnemyVars *)vars)->goal, moby->position);
        ((ClimbingEnemyVars *)vars)->hero_is_above = 1;
        ((ClimbingEnemyVars *)vars)->range = 4.0f;
        enemy_spawn_child_parts(moby, &((ClimbingEnemyVars *)vars)->body_parts, 0, 2);
        ((ClimbingEnemyVars *)vars)->info.health = 3.0f;
        ((ClimbingEnemyVars *)vars)->info.max_health = 3;
        moby->position[2] += 0.5f;
        coll_get_ground_distance_below(moby->position, moby, moby->position);
        if (((ClimbingEnemyVars *)vars)->wake_region != -1) {
            moby_set_state(moby, 7, 3);
            if (moby->next_seq) anim_start_blended_pal(moby, 0, 0, 0);
        } else {
            moby_set_state(moby, 1, 0);
            if (moby->next_seq != 2) anim_start_blended_pal(moby, 2, 0, 0);
        }
        if (((ClimbingEnemyVars *)vars)->linked_moby != -1)
            moby_init_with_callback((char *)g_moby_l14_pool + ((ClimbingEnemyVars *)vars)->linked_moby * 256);
    }
    if (moby->in_view && fast_vec_dist(moby->position, g_tether_l14_origin_vec) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 22;
    }
    if (moby_apply_damage_to_object_pal(moby, (char *)DAMAGE(vars), 0) && ((ClimbingEnemyVars *)vars)->info.health <= 0.0f) {
        climbing_enemy_die_pal(moby);
        return 1;
    }
    if (((ClimbingEnemyVars *)vars)->info.morph == 2) {
        if ((unsigned char *)&((ClimbingEnemyVars *)vars)->body_parts)
            group_destroy_attached_parts(moby, &((ClimbingEnemyVars *)vars)->body_parts);
        return 1;
    }
    ((ClimbingEnemyVars *)vars)->sees_target = weapon_select_aim_target(moby, ((ClimbingEnemyVars *)vars)->aim_target, 0, 0, ((ClimbingEnemyVars *)vars)->range, 1.5f);
    return 0;
}
