/* -G8 for the $gp reads of the D_L14_001B1948/D_L14_001B1950 tuning values and the
 * D_L14_001B259C entity table. The level-14 counterpart of func_L07_003E69B8
 * (src/levels/07_siberius/shooter_entity_base_update.c), written the same way: the vars block is
 * reached through offsets, except for the damage block at +0x140 that func_002B0ED8 takes,
 * which is typed. Its +0x10 and +0x48 are the animation and mode func_002B0ED8 passes to
 * func_002A7750 on a hit.
 */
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
extern void anim_start_blended(void *, int, int, int);
extern void moby_init_with_callback(void *);
extern void moby_update_ground_check(void *);
extern float fast_vec_dist(void *, void *);
extern int moby_apply_damage_to_object(void *, void *, int);
extern void moby_explode_into_parts(void *);
extern void group_destroy_attached_parts(void *, void *);
extern int weapon_select_aim_target(void *, int, void *, int, float, float);
extern char g_tether_l14_origin_vec[];
extern int g_moby_l14_pool __attribute__((sda));
extern float g_enemy_turn_degrees __attribute__((sda));
extern unsigned short g_enemy_u16_param_a __attribute__((sda));
extern unsigned short g_enemy_u16_params[] __attribute__((sda));

/* Initializes the entity on its first frame, then handles the player coming close, damage
   and the state-2 update. */
int enemy_update_common(Moby *o)
{
    unsigned char *p = o->pvars;
    float turn;
    if (o->state == 0) {
        ((ClimbingEnemyVars *)p)->info.look_range = FloatToInt(15.0f);
        ((ClimbingEnemyVars *)p)->info.look_height = FloatToInt(9.6f);
        DAMAGE(p)->hit_anim = 6;
        DAMAGE(p)->f3c = 0.15f;
        DAMAGE(p)->hit_anim_mode = 2;
        DAMAGE(p)->f34 = DAMAGE(p)->f30 = 1.0f;
        turn = g_enemy_turn_degrees * 0.017453294f;
        DAMAGE(p)->f40 = o->position[2] - 3.0f;
        ((ClimbingEnemyVars *)p)->move.clearance = 0.3f;
        ((ClimbingEnemyVars *)p)->move.radius = 1.0f;
        ((ClimbingEnemyVars *)p)->move.max_speed = 0.10000001f;
        ((ClimbingEnemyVars *)p)->move.braking = ((ClimbingEnemyVars *)p)->move.accel = 0.005f;
        ((ClimbingEnemyVars *)p)->move.turn_braking = ((ClimbingEnemyVars *)p)->move.turn_accel = 0.0034906589f;
        ((ClimbingEnemyVars *)p)->move.max_slope = 3.1415927f;
        *(float *)(p + 0x12C) = math_random_int_below(2) ? -turn : turn;
        ((ClimbingEnemyVars *)p)->move.weave_min_frames = g_enemy_u16_param_a;
        ((ClimbingEnemyVars *)p)->move.weave_max_frames = g_enemy_u16_params[0];
        ((ClimbingEnemyVars *)p)->info.morph = 1;
        qcopy(((ClimbingEnemyVars *)p)->goal, o->position);
        ((ClimbingEnemyVars *)p)->hero_is_above = 1;
        ((ClimbingEnemyVars *)p)->range = 4.0f;
        enemy_spawn_child_parts(o, &((ClimbingEnemyVars *)p)->body_parts, 0, 2);
        ((ClimbingEnemyVars *)p)->info.health = 3.0f;
        ((ClimbingEnemyVars *)p)->info.max_health = 3;
        o->position[2] += 0.5f;
        coll_get_ground_distance_below(o->position, o, o->position);
        if (((ClimbingEnemyVars *)p)->wake_region != -1) {
            moby_set_state(o, 7, 3);
            if (o->next_seq) anim_start_blended(o, 0, 0, 0);
        } else {
            moby_set_state(o, 1, 0);
            if (o->next_seq != 2) anim_start_blended(o, 2, 0, 0);
        }
        if (((ClimbingEnemyVars *)p)->linked_moby != -1)
            moby_init_with_callback((char *)g_moby_l14_pool + ((ClimbingEnemyVars *)p)->linked_moby * 256);
    }
    if (o->in_view && fast_vec_dist(o->position, g_tether_l14_origin_vec) < 24.0f) {
        moby_update_ground_check(o);
        o->shadow_range = 22;
    }
    if (moby_apply_damage_to_object(o, (char *)DAMAGE(p), 0) && ((ClimbingEnemyVars *)p)->info.health <= 0.0f) {
        moby_explode_into_parts(o);
        return 1;
    }
    if (((ClimbingEnemyVars *)p)->info.morph == 2) {
        if ((unsigned char *)&((ClimbingEnemyVars *)p)->body_parts)
            group_destroy_attached_parts(o, &((ClimbingEnemyVars *)p)->body_parts);
        return 1;
    }
    ((ClimbingEnemyVars *)p)->sees_target = weapon_select_aim_target(o, ((ClimbingEnemyVars *)p)->aim_target, 0, 0, ((ClimbingEnemyVars *)p)->range, 1.5f);
    return 0;
}
