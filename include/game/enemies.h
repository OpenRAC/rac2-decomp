#ifndef GAME_ENEMIES_H
#define GAME_ENEMIES_H

/* Enemies: aiming, states and spawners. */

#include "common.h"

struct Moby;
struct MoveController;

extern int AdvancePathWaypoint(struct Moby *obj, char *path);
extern void bot_update_timers_and_path(struct Moby *object);
extern void creature_push_from_walls(struct Moby *obj, struct MoveController *data, char *target, char *unused,
    char *transform);
extern s32 enemy_aim_at_target(struct Moby *moby);
extern s32 enemy_check_line_of_sight(struct Moby *moby, s32 checkSolid, s32 fromPathPoint, s32 lowShot);
extern void enemy_choose_nearest_visible_path_point(struct Moby *moby);
extern void enemy_choose_next_action(struct Moby *obj);
extern s32 enemy_claim_attack_turn(struct Moby *moby, u32 slot);
extern void enemy_destroy_child_cleanup_b(struct Moby *object);
extern void enemy_face_hero_sway(struct Moby *object);
extern void enemy_move_along_path(struct Moby *object);
extern void enemy_move_along_path_keep_height(struct Moby *object);
extern int enemy_process_activation(struct Moby *obj);
extern void enemy_record_position_trail(struct Moby *object);
extern void enemy_tick_timers(struct Moby *moby);
extern void enemy_tick_timers_age(struct Moby *moby);
extern int enemy_try_notice_player(struct Moby *moby);
extern void enemy_update_move_by_type(struct Moby *object);
extern int enemy_walk_to_next_path_point(struct Moby *object, int index);
extern void group_release_attack_slot(struct Moby *moby);
extern void group_try_claim_attack_slot(struct Moby *moby);
extern int guard_alt_init_check(struct Moby *obj);
extern void guard_alt_update_hit_timer(struct Moby *object);
extern int guard_init_check(struct Moby *obj);
extern void guard_update_hit_timer(struct Moby *object);
extern void hopping_enemy_alert_group(struct Moby *moby);
extern void moby_follow_platform(struct Moby *object, struct MoveController *state);
extern void moby_probe_ground(struct Moby *object, struct MoveController *state);
extern void moby_rotate_away_from_dir(void *self, void *base, void *arg);
extern void moby_turn_toward_hero(struct Moby *object);
extern void part_spawn_joint_hit_effects(char *object, float *position, int joint, float intensity);
extern s32 path_toggle_handle_cache(struct Moby *moby);
extern void receiver_bot_move_toward_target(struct Moby *moby);
extern char *receiver_bot_spawn_streak_projectile(void *position, struct Moby *owner, float *direction, int kind,
    int flags, float x, float y, float z);
extern s32 receiver_bot_start_sequence(struct Moby *moby);
extern void receiver_bot_update_targeting(struct Moby *moby);
extern void robot_destroy_child_cleanup(struct Moby *object);
extern void robot_draw_joint_flash(void *moby);
extern void robot_guard_init_update_state(struct Moby *obj);
extern int robot_init_check_health(struct Moby *object);
extern void robot_spawn_death_debris(struct Moby *moby);
extern void robot_update_timers_limbs(struct Moby *object);
extern s32 rps_judge_round(struct Moby *object);
extern s32 shooter_is_enemy_alive(struct Moby *moby);
extern void spawner_activate_nearest_enemy(struct Moby *obj);
extern char *spider_bot_create(char *position, char *velocity);
extern void spinning_part_update_angles(struct Moby *moby);
extern void tourist_increment_counters(s32 groupId);
extern void trooper_attach_arm_parts(struct Moby *object);
extern void trooper_compute_aim_target(struct Moby *moby);
extern void trooper_draw_flame_sprays(struct Moby *moby);
extern void trooper_fire_arm_shot(struct Moby *obj);
extern void trooper_legs_update_frame(struct Moby *object);
extern void trooper_torso_update_attachment(struct Moby *object);

#endif /* GAME_ENEMIES_H */
