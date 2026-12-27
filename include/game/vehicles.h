#ifndef GAME_VEHICLES_H
#define GAME_VEHICLES_H

/* Hoverbikes, ships and racers. */

#include "common.h"

struct Camera;
struct EnemyHoverbikeVars;
struct HoverbikeRacerVars;
struct Moby;
struct SpaceShotVars;
struct VehicleHandleVars;

extern void UpdateRaceSelectionMenu(struct Moby *controller, struct HoverbikeRacerVars *vars);
extern void UpdateRacerRouteChoice(u8 *self);
extern void UpdateShipWeapons(struct Moby *moby, char *driver);
extern void UpdateSpaceProjectilePool(void *unused);
extern void bike_animate_boost_flame_streak(struct Moby *moby);
extern void bike_compute_target_height(void *object, struct HoverbikeRacerVars *state, float height, float base,
    float factor, float speed, float margin);
extern void hoverbike_init_race_course(struct Moby *obj);
extern void hoverbike_select_route_point(struct Moby *racer, struct EnemyHoverbikeVars *bike, s32 snap_to_point);
extern void hoverbike_update_racing_movement(struct Moby *object, struct EnemyHoverbikeVars *bike);
extern void hoverbike_update_rail_grind_trick(struct Moby *self, struct HoverbikeRacerVars *s);
extern void hoverbike_update_rider_entry_state(struct Moby *obj, struct HoverbikeRacerVars *aux);
extern int lane_pick_random_point_away_from_ship(char *outPoint, int requireAllowed, float extra);
extern int race_draw_results_panel(void);
extern void race_recompute_branch_route_links(struct Moby *moby);
extern void race_reset_controller(struct Moby *controller, int hidden);
extern void race_set_state_flags_a(void);
extern void race_set_state_flags_c(void);
extern void race_sort_racers_by_finish_time(struct Moby *player);
extern void racer_draw_trail(struct Moby *obj);
extern int racer_is_in_jump_window(int anim_id, int anim_frame, float limit);
extern void racer_release_link_state(char *moby, char *vars);
extern void racer_spawn_exhaust_effects(unsigned char *self);
extern void racer_update_bike_animation(struct Moby *moby, struct HoverbikeRacerVars *vars);
extern void racer_update_bike_lean(struct Moby *moby, struct EnemyHoverbikeVars *vars);
extern void racer_update_boost(struct Moby *moby);
extern void racer_update_engine_sounds(struct Moby *racer, struct HoverbikeRacerVars *vars);
extern void racer_update_event_streak(void);
extern void racer_update_item_use(struct Moby *racer);
extern void racer_update_trails(void);
extern void ship_apply_steering_rotation(void *obj, float *yaw_rate, float *pitch_rate);
extern u8 *ship_find_lock_target(void *position, u8 **excluded, u8 *current);
extern int ship_get_docking_state(void);
extern void ship_point_camera_at_target(void *target, void *position);
extern void ship_respawn_at_best_saved_slot(struct Camera *obj);
extern void ship_restore_settings(void);
extern void ship_spawn_engine_flame(void *object, int index, int alternate);
extern void ship_spawn_thruster_particles(void *object);
extern void ship_start_crash_recovery(struct Camera *obj);
extern void ship_update_aim_point(char *obj, struct Moby *moby);
extern void ship_update_record_transform(char *object, float strength);
extern void ship_update_target_lock(struct Moby *object);
extern int ship_update_turn_animation(char *object);
extern int space_debris_emit_on_hit(struct Moby *moby);
extern char *space_debris_spawn_piece(struct Moby *owner, void *position, int kind);
extern void space_draw_tail_trails(struct Moby *obj);
extern void space_drop_available_reward(char *object);
extern void space_drop_random_reward(char *object, int bonus, int unused);
extern char *space_explosion_emit_burst(void *position, int shake, int debris_count, int smoke_count, int a4,
    int spark_count, int a6, int alternate_sparks, float size);
extern void space_pickup_draw_red_glow(struct Moby *moby);
extern int space_ship_trace_safe_point_ahead(struct Moby *obj);
extern void space_shot_apply_hit(struct Moby *moby, struct SpaceShotVars *shot_pvars, float *spark_position);
extern void vehicle_align_to_ground_surface(struct Moby *object);
extern void vehicle_compute_height_limits(struct Moby *entry);
extern void vehicle_end_ride(struct Moby *vehicle);
extern int vehicle_handle_collision(struct Moby *object, void *prev_pos);
extern void vehicle_settle_on_ground(struct Moby *object);
extern void vehicle_update_gun_aiming(struct Moby *moby);
extern void vehicle_update_steering(struct Moby *vehicle, struct VehicleHandleVars *steer, float inputScale);

#endif /* GAME_VEHICLES_H */
