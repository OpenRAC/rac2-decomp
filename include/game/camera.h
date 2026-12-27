#ifndef GAME_CAMERA_H
#define GAME_CAMERA_H

/* The cameras. See docs/game/camera.md. */

#include "common.h"

struct Camera;
struct Moby;

extern void UpdateHeroAttachment(int, void *, void *);
extern void *cam_alloc_override_slot(int kind);
extern int cam_claim_request_slot(struct Camera *request);
extern void cam_compute_aim_angles(void *angles, void *point, void *center, void *forward, void *side, void *axis);
extern int cam_compute_direction_angles(void *, void *, void *);
extern void cam_compute_offset(void *out, int uses_aimed_point, float scale);
extern void cam_end_override(struct Moby *object);
extern float cam_get_view_space_angle(void *vec);
extern float cam_get_view_space_height(void *in);
extern float cam_get_view_space_vector_length(void *vec);
extern int cam_hook_return_minus_one(void *owner);
extern int cam_is_mode_active(void);
extern int cam_is_trigger_ready(int index);
extern void cam_lock_entry(int index);
extern struct Moby *cam_moby_create(void *, int, int, int, void *, void *, void *, int, float, float);
extern int cam_moby_update(struct Moby *);
extern void cam_mode_noop(void *);
extern void cam_offset_point_by_side_direction(void *out, void *in, float scale);
extern void cam_offset_point_in_view_space(int, int, float);
extern void cam_play_effect_on_target(void *target, int flags, int duration, void *position, void *settings,
    int save);
extern void cam_project_vector_onto_view_plane(int, int);
extern int cam_release_request_slot(void *);
extern void cam_reset_default(void);
extern void cam_reset_entry(int index);
extern int cam_resolve_position(void *out, int test_line);
extern void cam_scale_view_space_height(void *dst, void *src, float k);
extern void cam_set_limits_first(float first, float second);
extern void cam_set_limits_fourth(float first, float second);
extern void cam_set_limits_second(float first, float second);
extern void cam_set_limits_third(float first, float second);
extern void cam_set_mode_state(int request);
extern void cam_set_state_rotation(void *position);
extern void cam_set_transition_frames(float frames);
extern void cam_set_value_target(int frames, int mode, float target, float extra1, float extra2, float extra3);
extern void cam_set_view_space_height(void *dst, void *src, float k);
extern void cam_set_view_space_vector_length(void *vec, int source, float length);
extern void cam_switch_active(void *camera);
extern void cam_switch_to_camera_27(void *first, void *second, void *user_data);
extern void cam_update_blend_angles(void);
extern void cam_update_state(void);
extern void cam_update_view_rotation(int view_index);
extern void follow_camera_lock_stick(void);
extern void follow_camera_no_pull_back(void);
extern void follow_camera_set_auto_pitch(float value);
extern void follow_camera_set_distance(int also_set_current, float goal, float rate);
extern void follow_camera_set_height(float first_value, float second_value);
extern void follow_camera_set_lateral_spring(float first, float second);
extern void follow_camera_set_look_height(int add_base, float offset, float speed);
extern void follow_camera_set_up_spring(float first, float second);
extern void follow_camera_start_slide(void);
extern void follow_camera_turn_to_direction_at(void *target, float strength, float threshold);
extern void follow_camera_turn_to_point_at(void *target, float strength, float threshold);
extern int get_ammo(int slot_index);
extern void *pickup_spawn_if_not_taken(void *position, u32 kind, int, int);
extern void set_follow_camera_orbit_clamp_mode(int value);

#endif /* GAME_CAMERA_H */
