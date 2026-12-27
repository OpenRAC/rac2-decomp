#ifndef GAME_PARTICLES_H
#define GAME_PARTICLES_H

/* Particles and effects that a call spawns. */

#include "common.h"
#include "structs/water_pool.h"

struct BlastRecord;

struct HitInfo;
struct Moby;
struct Particle;
struct UiBar;
struct UiIcon;
struct UiSprite;
struct FallingChunkVars;
struct UiWidget;

extern struct UiBar *bar_construct(struct UiBar *widget);
extern void bar_init(void *, int, int, void *, void *);
extern void bar_set_fill_colors(struct UiBar *widget, int first, int second);
extern void bar_set_other_colors(struct UiBar *widget, int third, int fourth);
extern void effect_set_color(struct Moby *moby, int color);
extern void effect_set_enabled(struct Moby *moby, int enabled);
extern int find_nearest_path_point(void *path, void *point, void *out, void *index, void *offset, int wrap,
    float range, float step, float max_height);
extern struct UiIcon *icon_construct(struct UiIcon *widget);
extern void icon_init(void *, void *, void *);
extern void object_reset_type_and_free(void);
extern struct Particle *part_alloc(int type);
extern int part_alloc_effect_slot(struct Moby *owner, void *position, float ground_weight, float hero_weight,
    float attached_weight);
extern void part_claim_spark_record(struct Moby *self);
extern void part_draw_bolt_glow_rings(struct Moby *moby);
extern void part_draw_glint_effect(int, void *, void *, void *, int);
extern void part_draw_glow_quad(void *position, int rgb);
extern void part_draw_spinning_billboard_pair(float scale, void *context, void *vector, void *mode);
extern void part_draw_trail_ribbon(void *points, int point_count, void *positions, void *rotations, int newest,
    int step_count, int first_color, int last_color, float first_blend);
extern void part_emit_effects_at_nearby_mobys(void *, int);
extern void part_emit_hero_bow_wave(int max_head_start, int wait);
extern void part_emit_hero_radial_particles(void);
extern void part_emit_hero_splash(int ring_count, int drop_count, int with_moby);
extern void part_emit_hero_water_drop(int max_head_start, int wait);
extern void part_emit_sparkle(struct Moby *moby);
extern void part_explode_object_into_pieces(void *, void *, void *, void *, int, int, int, int, int, int, int);
extern void part_init_effect_record(struct HitInfo *record, struct Moby *value_a, int value_b, float scale);
extern void part_init_effect_table(u32 table);
extern void part_kill(void *);
extern int part_alloc_effect_slot_l00(int, u16, u16, int, int, int, void *);
extern int part_alloc_effect_slot_2_l00(void *position, float radius, float unk_0_c, float red, float green,
    float blue);
extern void part_draw_camera_facing_flash_l00(void *, void *position);
extern void part_spawn_impact_burst_l00(struct Moby *moby, void *velocity, void *normal);
extern void part_spawn_spark_burst_2_l00(void *position, void *direction, int count, int color);
extern void part_spawn_spark_burst_3_l00(void *position, int, int has_flash);
extern void part_spawn_spark_pairs_l00(void *position, int count);
extern void part_update_effect_slots_2_l00(void *);
extern struct Particle *part_spawn_glow_l01(void *position, int start_color, int end_color, float start_size,
    float end_size, int life);
extern void part_spawn_spark_burst_l01(void *position, void *matrix, int count, int color, int blends,
    float max_speed, float scale, float size_factor_max);
extern void part_spawn_burst_l04(void *position, void *direction, int count, int mode);
extern void part_spawn_spark_ring_l11(void *position, int count);
extern void part_spawn_hit_sparks_l23(void *hit_moby);
extern void part_queue_ground_shadow(struct Moby *moby, float scale);
extern void part_queue_moby_for_glow(void *, int, void *);
extern void part_reset_quad_record_c(void *record);
extern void part_spawn_big_explosion(struct Moby *object, void *direction, void *axis);
extern void *part_spawn_blast_effect_moby(void *, void *, void *, float);
extern struct Particle *part_spawn_bluish_fade(void *position, int life, int mode, int transforms);
extern void part_spawn_bolt_pickups(struct Moby *moby, int low, int high, int flags, int path, int max_count,
    float height);
extern void *part_spawn_bubble(void *, void *, float, float);
extern struct Particle *part_spawn_cloud(struct Moby *position, void *velocity, int life, int alpha, int rgb,
    int spin_speed, float size, float size_step, float velocity_scale, float up_speed, float carry);
extern int part_spawn_damage_debris(struct Moby *moby, void *damage, void *health);
extern void part_spawn_dust_pairs(void *position, int count);
extern void part_spawn_effect_burst(struct Moby *moby, int first, int count, int random_first, int random_count,
    int limit, int unk_flag, void *extra_velocity);
extern void part_spawn_effect_from_record(void *id);
extern void part_spawn_explosion_with_sparks(struct Moby *moby, void *position, int sound, float scale,
    float effect_size);
extern void *part_spawn_fading(void *, void *, int, int, int, int, int, float);
extern struct Particle *part_spawn_fading_drift(void *position, void *velocity, int life, int color, int spin_speed,
    int start_alpha, int end_alpha, float start_size, float end_size, float gravity, int picture);
extern void part_spawn_falling_puff(struct Moby *moby);
extern struct Moby *part_spawn_flying_fragment(struct Moby *source, int oclass, void *position, void *rotation,
    int life, int flags, void *velocity, void *spin, void *bsphere, float gravity);
extern void part_spawn_glow_record(void *, int, int, int, int, float, float);
extern void *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);
extern void part_spawn_growing_puff(void *position, void *velocity, int color, int end_color, int life, float size);
extern void part_spawn_hit_sparks(void *position, int count, int mode);
extern void part_spawn_homing_trail(int, void *, void *);
extern void part_spawn_jittered_after_delay(int, int);
extern void part_spawn_muzzle_spark_burst(void *shooter, void *position, void *direction);
extern struct Particle *part_spawn_object_relative_particle(struct Moby *owner, void *position, void *velocity,
    void *def, int adds);
extern void part_spawn_random_bubble(struct Moby *moby);
extern void part_spawn_random_direction_effect(void *, float, float);
extern void *part_spawn_ripple(void *, void *, int, float, float);
extern void part_spawn_scaled_bolts(struct Moby *moby, int multiplier, float height);
extern struct Particle *part_spawn_scaling(void *position, void *velocity, int color, int end_color, int life,
    int size_start, int size_gain, int adds);
extern struct Moby *part_spawn_shockwave_burst(void *position, int shake, int puff_count, int puff_count_2,
    int puff_count_3, int glow_count, int trail_count, int, int has_shockwave, int unk_1_c, int unk_38, float scale);
extern struct Moby *part_spawn_shockwave_ring(void *parent, void *position, void *unk_vector, int duration, int red,
    int green, int blue, int alpha, float scale);
extern struct Particle *part_spawn_short_lived(void *position, void *velocity, int max_alpha, struct Moby *owner);
extern struct Particle *part_spawn_size_changing(void *position, void *velocity, int life, int color, int spin_speed,
    int start_alpha, int end_alpha, float start_size, float end_size, float gravity, int picture);
extern void part_spawn_spark_effect(void *position, void *matrix, float speed);
extern void part_spawn_sparkle_drift(struct Moby *moby);
extern struct Moby *part_spawn_spinning_debris(void *position, void *velocity, int life, int mode, int flag);
extern struct Moby *part_spawn_spinning_effect_moby(struct Moby *parent, void *rot, void *position, int, void *unk_value, float scale);
extern struct Particle *part_spawn_streak_effect(void *position, void *velocity);
extern struct Particle *part_spawn_trail(void *position, void *start_velocity, void *end_velocity, int start_color,
    int end_color, int in_frames, int mid_frames, int out_frames, int texture);
extern struct Particle *part_spawn_trail_2(void *origin, void *velocity, int life, float gravity);
extern struct Particle *part_spawn_trailing_spark(void *position, void *velocity, int color, int color_end, int life,
    int has_trail, float size);
extern void *part_spawn_two_point_effect(void *, void *, float);
extern struct Particle *part_spawn_velocity_particle(void *position, void *velocity, int color, int life, float size);
extern struct Particle *part_spawn_water_drop(void *position, void *velocity, int mode, int frames);
extern void part_spawn_white_flash(void *position, void *velocity, int red_first, float size);
extern void *part_start_effect_in_front_of_hero(void *direction, int allow_special, float cone_angle,
    float vertical_angle, float range, float vertical_min, float angle_min);
extern void part_start_record_effect_by_index(int index, int);
extern void part_steer_effect_direction(int, void *, void *);
extern void part_update_all(void);
extern void part_update_object_particles(struct Moby *owner);
extern void part_update_orbiting_sparks(struct Moby *owner);
extern int path_advance_index(void *, int, int, int);
extern void path_sample_position(void *path, int loop, void *out, void *angles, int flags, float t);
extern struct UiSprite *sprite_construct(struct UiSprite *widget);
extern void sprite_init(void *, void *, void *);
extern void sprite_set_frame(struct UiSprite *widget, float value);
extern void sprite_set_image(void *, void *, int);
extern void AdvanceNodeRingCursor(void);
extern void BuildWaterRenderSetupPacket(void);
extern f32 ComputePeriodicLightBlend(char *params, f32 time);
extern char *CreateTargetedMovingEffect(char *pos, struct Moby *parent, struct Moby *target, float scale);
extern unsigned char *CreateTrailOwnerMoby(int mode);
extern void EmitExplosionParticles(struct Moby *object, void *radial, void *attachment, float distance);
extern int EmitFourTimedParticlePairs(struct Moby *moby);
extern void EmitLayeredSparks(struct Moby *moby);
extern void EmitParticleTrailLayers(struct Moby *moby);
extern void EmitTrailEffects(struct Moby *owner, void *pos, void *dir, float length);
extern void ResetBeamChainAndPulseState(struct Moby *owner);
extern void ShowSplashImage(int arg);
extern void UpdateBeamTrailParticles(struct Moby *object);
extern void UpdateLampGlowEffects(struct Moby *object);
extern void UpdateOwnedParticleTrails(struct Moby *owner);
extern void UpdateTrailStrips(struct Moby *object);
extern void beam_clear_particle_pool(char *index);
extern void beam_draw_anchor_glow(struct Moby *moby);
extern void beam_draw_anchor_glow_level(struct Moby *moby);
extern void beam_draw_jittered_curve(char *object, char *pointA, char *pointB, char *curveData);
extern void beam_draw_ring_and_core(struct Moby *moby);
extern void beam_draw_rings(struct Moby *object);
extern void beam_effect_draw(char *moby);
extern void beam_effect_update_l00(char *moby);
extern void beam_fire_with_muzzle_flash(struct Moby *moby);
extern int beam_get_glow_color(void);
extern void beam_glow_sprites_update_owned(char *moby);
extern void beam_spawn_flare(struct Moby *owner, float *position, int color, int alpha_base, float size);
extern char *beam_spawn_moving(void *position, void *velocity, int handle, int mode);
extern char *beam_trace_and_apply_damage(char *source, char *start, char *end, struct HitInfo *impactInfo);
extern int beam_update_particles(struct Moby *object);
extern void beam_update_wobble_points(struct Moby *unused, float *points, int point_count);
extern void blast_clear_saved_pointer(void);
extern void blast_clear_state(void);
extern void blast_draw_records(struct Moby *moby);
extern void blast_draw_ring_mesh_large(struct Moby *object);
extern void blast_draw_ring_mesh_small(struct Moby *object);
extern void blast_draw_ripple_mesh(struct Moby *object);
extern void blast_draw_screen_flash(struct Moby *object);
extern void blast_draw_shell_mesh(char *moby_arg);
extern void blast_init_effect_record(struct Moby *owner, int kind, void *target_pos, void *start_vec, float scale);
extern void blast_projectile_draw_glow(struct Moby *moby);
extern void blast_run_effect_frame(struct Moby *obj);
extern void blast_update_effect_records(struct Moby *moby);
extern void blast_update_pool_records(struct BlastRecord *owner);
extern void cam_clear_moby_in_view(void);
extern void cam_set_zoom_effect(float size);
extern void effect_clear_finished_entry(struct Moby *key);
extern void effect_clear_four_word_table(void);
extern void effect_clear_slot_tables(void);
extern void effect_controller_spawn(void);
extern void effect_draw_trails(struct Moby *owner);
extern void effect_init_moby_state(struct Moby *object);
extern int effect_is_count_two(void);
extern void *effect_spawn_moby(struct Moby *owner, char *param, char *position, char *vector);
extern struct Moby *effect_spawn_owned_moby(void *position, void *velocity, void *unused, void *preset_target);
extern void effect_update_in_state_one(struct Moby *object);
extern void effect_update_spark_slots(struct Moby *owner);
extern void enemy_step_animation(struct Moby *moby);
extern char *flare_spawn(float size, char *position, int trigger, int kind, int red, int green, int blue,
    int enabled, int flags, int extra, int control);
extern void gfx_draw_trail_ribbon(struct Moby *object);
extern void glow_fade_update(struct Moby *obj);
extern void glow_ring_draw_2_l05(struct Moby *object);
extern void glow_ring_draw_3_l05(struct Moby *object);
extern void glow_ring_draw_4_l05(struct Moby *object);
extern void glow_ring_draw_l05(struct Moby *moby);
extern void glow_ring_draw_sprites(struct Moby *moby);
extern void glow_ring_effect_update(struct Moby *object);
extern void glow_ring_free_entries(struct Moby *owner);
extern void glow_ring_init_2_l05(struct Moby *moby);
extern void glow_ring_init_l04(struct Moby *moby);
extern void glow_ring_init_l05(struct Moby *moby);
extern void glow_ring_init_state_2_l05(struct Moby *moby);
extern void glow_ring_init_state_3_l05(struct Moby *moby);
extern void glow_ring_init_state_l05(struct Moby *moby);
extern void glow_ring_init_variant(struct Moby *moby);
extern void glow_ring_update(struct Moby *moby);
extern void glow_ring_update_entries(char *object);
extern void glow_ring_update_variant(struct Moby *moby);
extern struct Moby *homing_rocket_spawn(struct Moby *owner, float *position, struct Moby *target, float aim_yaw,
    float aim_pitch, float aim_height, float facing_yaw, float facing_pitch);
extern void jitter_trail_draw(void);
extern f32 lens_flare_get_visibility(struct Moby *object);
extern void lens_flare_init(void *owner);
extern void light_flash_update(struct Moby *object, void *origin);
extern void light_spot_add_nearby_object(struct Moby *object);
extern void lightning_arcs_update_owned(char *moby);
extern void lightning_beam_update_l00(struct Moby *moby);
extern void lightning_bolt_build_jittered(char *object, char *state);
extern void lightning_build_and_draw_ribbon(char *moby, char *state);
extern void lightning_draw_curve(char *object, char *state);
extern void lightning_rebuild_bolt_points(struct Moby *object);
extern void lightning_update_arcs(struct Moby *object);
extern void lock_on_draw_sprites(void *owner);
extern void mem_clear_work_areas(void);
extern void menu_clear_block_fields(void);
extern int menu_get_saved_value(void);
extern void menu_init_block_fields(void);
extern void menu_init_pause_state(int mode);
extern s32 menu_is_index_allowed(s32 index);
extern void menu_reset_slots(void);
extern int menu_update_page_input(void);
extern void menu_update_pause(void);
extern void mini_nuke_blast_draw(struct Moby *object);
extern void miniturret_fire_shot(struct Moby *moby);
extern void moby_build_axis_vectors(struct Moby *moby, char *direction);
extern void moby_clear_fading_list(void);
extern void *moby_create_at_parent_pose(struct Moby *parent, void *oclass, float scale_factor);
extern void moby_damage_in_firing_cone(struct Moby *moby, void *vars_arg);
extern void moby_explode_into_parts(struct Moby *moby);
extern s32 moby_find_entry_index_by_id(struct Moby *id);
extern void moby_fire_shot(struct Moby *moby, char *shot);
extern void moby_init_effect_from_table(struct Moby *moby);
extern int moby_is_health_empty(struct Moby *moby);
extern void moby_release_slot_by_id(void *slot_id);
extern void moby_set_entry_list_flag_byte(int group, int value);
extern void moby_set_fading_alpha_color(int slot, void *from_color);
extern void *moby_spawn_at_parent_pose(struct Moby *parent, int oclass, float scale_factor);
extern void func_L05_00418508(struct Moby *moby);
extern void moby_update_attached_effect_by_state(struct Moby *moby);
extern void moby_update_empty_3_l00(void);
extern void moby_update_pulsating_scale(struct Moby *moby);
extern void owner_effect_draw_active(struct Moby *owner);
extern void part_claim_debris_piece(void *owner);
extern void part_claim_lightning_bolt(char *owner, void *target, int travel_time);
extern void part_claim_trail_node(struct Moby *owner, void *position, int max_alpha);
extern void part_clear_effect_buffers(void);
extern void part_clear_spark_records(void);
extern struct Moby *part_create_flash(float size, void *position, int shake_camera, int puff_count,
    int puff_count_2, int puff_count_3, int glow_count, int trail_count, int has_flash, int has_shockwave,
    int unk_1C);
extern struct Moby *part_create_interpolated_emitter(struct Moby *parent, int joint, void *position, void *offset,
    void *velocity, int duration, int timer, int ray_mask);
extern void part_draw_camera_facing_flash_2_l00(void *unused, f32 *position);
extern void part_draw_effect_records(void);
extern void part_draw_glow_sprite_flares(void *center, u32 color, float size, int alpha, float roll, int texture,
    int flags, float offset, void *owner);
extern void part_draw_lightning_bolts(struct Moby *owner);
extern void part_draw_trail_nodes(struct Moby *owner);
extern void part_emit_disk_particles(struct Moby *moby, void *position, int count, float speed, float rise,
    float outer_radius, float inner_radius, float start_size, float end_size);
extern void part_emit_shot_trail(struct Moby *moby, void *previous_position);
extern void part_emit_spark_burst_at_moby(struct Moby *moby);
extern void part_emit_spark_particle_pairs(char *position, int count, int mode);
extern void part_init_effect_slots(struct Moby *moby);
extern struct Moby *part_init_shared_effect_object(int oclass, int seq);
extern void part_pick_random_wind_and_count(int weather_type);
extern void part_reset_emitter_slot_effect(struct Moby *moby);
extern void part_rotate_anchor_table(void);
extern void *part_spawn_accelerated_puff(void *position, void *velocity, void *drift, float scale, int blend,
    int life);
extern void part_spawn_at_attachment_points(struct Moby *moby);
extern void part_spawn_below_object(struct Moby *moby);
extern void part_spawn_blast_sparks(struct Moby *moby, float *position);
extern void part_spawn_blue_explosion(struct Moby *moby);
extern void part_spawn_bursts_at_moby(struct Moby *moby);
extern void part_spawn_color_blend(void *position, void *velocity, int color, int end_color, int life, float size);
extern void *part_spawn_dark_puff(void *position, void *direction, float max_distance, int blend, int life);
extern struct Particle *part_spawn_drifting_2(void *position, struct FallingChunkVars *velocity, int life);
extern void part_spawn_drifting_puff_pair(float *position, int unused, void *base_velocity);
extern void part_spawn_explosion_burst_2_l00(struct Moby *moby, void *unused);
extern void part_spawn_explosion_burst_l16(struct Moby *moby, void *unused);
extern void part_spawn_explosion_burst_with_drift(struct Moby *moby, void *unused, float *drift);
extern void part_spawn_falling(struct Moby *moby);
extern void *part_spawn_falling_drop(void *position, void *velocity, int color, int end_color, float size, int life,
    int kind);
extern struct Moby *part_spawn_flying_chunk_a(struct Moby *owner, void *position, void *velocity);
extern struct Moby *part_spawn_flying_chunk_b(struct Moby *owner, void *position, void *velocity);
extern void part_spawn_fragment_fan_and_smoke(struct Moby *moby);
extern struct Particle *part_spawn_glow_effect(void *position, int picture, f32 angle);
extern void part_spawn_glow_in_front(struct Moby *moby);
extern void part_spawn_goal_hit(struct Moby *moby, void *position);
extern void part_spawn_goal_score(void *unused, void *center);
extern void part_spawn_ground_impact_effect(float *position);
extern void part_spawn_hit_sparks_l00(float *position, int count, int mode);
extern void part_spawn_impact_burst(void *origin, int count);
extern void part_spawn_impact_particles(void *origin, int count, int is_small);
extern void part_spawn_impact_spark_burst_2_l00(float *position, void *unused, int short_life);
extern void part_spawn_impact_trail(struct Moby *moby);
extern void part_spawn_line_at_moby(struct Moby *moby);
extern void part_spawn_linked_effect_with_sparks(struct Moby *owner, void *position, void *direction, int slot);
extern struct Moby *part_spawn_mode_effect_object(struct Moby *old_moby);
extern struct Moby *part_spawn_owned_effect(struct Moby *owner, void *position);
extern void part_spawn_paired_sparks_l04(float *position, int count);
extern void part_spawn_pool_particle(void *owner);
extern void part_spawn_random_burst_l18(struct Moby *moby);
extern void part_spawn_random_effect(struct Moby *unused, float *position, int color, int max_alpha, float max_size);
extern struct Particle *part_spawn_random_effect_record(void *position, void *velocity, int mode, float unk_0C);
extern void *part_spawn_random_tinted_effect(float size, float turn_speed, void *position, void *velocity,
    void *surface_z);
extern void *part_spawn_ribbon_effect_moby(void *position, void *end_point, int frames, int color_start,
    int color_middle, int color_end, int glow_color_start, int glow_color_end, float width_start,
    float width_middle, float glow_width_start, float glow_width_end);
extern void part_spawn_ring(struct Moby *moby, void *position, int count, float speed, float rise, float max_radius,
    float min_radius, float start_size, float end_size);
extern struct Particle *part_spawn_sized(struct Moby *moby, int joint, float width, u32 color, float end_width,
    int end_color);
extern void part_spawn_small_spark_spray(float *position);
extern void part_spawn_smoke_and_sparks(float *position, int unused, int is_red);
extern struct Moby *part_spawn_spark_moby(struct Moby *source, void *position, void *velocity, int mode,
    float sway_speed, float sway_width);
extern void part_spawn_spark_pairs(float *position, int count);
extern void part_spawn_spark_pairs_2_l00(void *position, int color);
extern void part_spawn_spark_side(struct Moby *moby);
extern void part_spawn_spark_spray_l00(void *position, int count, float gravity);
extern void part_spawn_sparkle_in_triangle(struct Moby *moby);
extern void part_spawn_sparkles(struct Moby *moby);
extern void part_spawn_sparkles_and_glow_rings(struct Moby *moby);
extern void part_spawn_sparks(void *position, int count, float gravity);
extern void part_spawn_sparks_along_segment(void *unused, void *position, void *direction);
extern void part_spawn_sparks_between_mobys(struct Moby *from, struct Moby *to);
extern void part_spawn_spinning_effect_record(void *position, void *velocity, u32 life, f32 full_size, f32 surface_z);
extern struct Particle *part_spawn_spinning_l04(void *position, void *velocity, void *unk_1C, int color, int picture, float size, float floor_z, float gravity);
extern void part_spawn_splash_burst(void *unused, void *position);
extern void part_spawn_spray(struct Moby *moby);
extern void part_spawn_sprite_line(void *start, void *step, int count, float from_size, float to_size, float jitter,
    int color);
extern void part_spawn_sprite_pair_burst(float *position, int count, int color, struct Moby *owner);
extern void part_spawn_tail_trail_marks_l05(struct Moby *moby);
extern void part_spawn_tail_trail_marks_l10(struct Moby *moby);
extern struct Moby *part_spawn_timed_effect_between_points(void *start, void *end);
extern void part_spawn_trail_at_owner(struct Moby *moby);
extern void *part_spawn_trail_effect_moby(void *position, void *unk_00, void *unk_10, float unk_6C, float unk_68,
    float unk_64, int unk_75, int unk_76, int unk_77);
extern void part_spawn_two_colored_sparkles(struct Moby *moby, void *position);
extern void part_spawn_upward(struct Moby *moby);
extern void part_spawn_weapon_impact_sparks(struct Moby *owner);
extern void part_start_timed_sequence(struct Moby *moby);
extern void part_update_effect_particles(struct Moby *moby);
extern void part_update_effect_records(void *owner);
extern void part_update_fading_drift_alt(struct Particle *particle);
extern void part_update_fading_effect_3_l00(struct Particle *particle);
extern void part_update_size_changing(struct Particle *particle);
extern void part_update_spin_falling(struct Particle *particle);
extern void part_update_timed_sequence(struct Moby *moby);
extern void puzzle_reset_linked_part_group(struct Moby *moby);
extern void racer_compute_route_lengths(struct Moby *racer);
extern void racer_reset_for_race(struct Moby *racer);
extern struct Moby *record_find_by_id(int unused, int id);
extern void sheepinator_reset_beam(struct Moby *owner);
extern void sheepinator_update_beam_shape(struct Moby *object);
extern u8 *shooter_fire_shot(struct Moby *moby, int side);
extern void smoky_spark_effect_update(struct Moby *arg);
extern void spark_burst_draw_glows(struct Moby *object);
extern void spark_destroy_moby_free_slot(struct Moby *object);
extern void spark_emit_random(struct Moby *obj);
extern void spark_lane_draw(u8 *moby);
extern void spark_process_owned_records(struct Moby *owner);
extern void spark_record_claim(struct Moby *owner, char *vel, int life);
extern u8 *spark_shot_spawn(u8 *owner, void *position, f32 *velocity, s32 value);
extern void spark_trail_draw_ribbon(struct Moby *object);
extern void spark_update_orbit(struct Moby *self);
extern void streak_effect_update(struct Moby *moby);
extern struct Moby *tether_create_fin_piece(struct Moby *owner_arg);
extern struct Moby *tether_create_holder(void *owner);
extern void three_part_turret_alert_group(struct Moby *self);
extern void three_part_turret_init_update(struct Moby *moby);
extern void three_part_turret_update_parts(struct Moby *moby);
extern void tracked_target_offsets_update(char *moby);
extern void trail_clear_by_owner(struct Moby *owner);
extern void trail_effect_clear_pointer(void);
extern void trail_effect_update_draw(struct Moby *moby);
extern void trail_spawn_group_burst(float x, float y, float z);
extern void trail_store_sample(struct Moby *self);
extern int trooper_legs_count_with_value(struct Moby *moby, int wanted_value);
extern int trooper_legs_find_largest_value(struct Moby *moby);
extern void trooper_rearm_spawn_timers(struct Moby *moby);
extern void tumbling_pieces_update(struct Moby *moby);
extern float vec_measure_distance_with_height(void *a, void *b, float max_height);
extern void visibomb_start_view(struct Moby *moby);
extern void warp_ring_show_help(struct Moby *moby);
extern void water_advance_ripple_step(PoolTile *tiles, s32 count);
extern void water_fill_grid_points(void *origin);
extern void water_normalize_table(f32 factor);
extern void water_process_patches(PoolTile *tiles, s32 (*places)[4], s32 count);
extern void water_sheet_draw(struct Moby *moby);
extern void weapon_get_attachment_world_pos(struct Moby *moby, int joint_index, char *out, char *offset);
extern int weapon_get_charge_grade(struct Moby *object);
extern void weapon_spawn_muzzle_effect(struct Moby *moby);
extern int widget_get_id(void);
extern s32 widget_is_visible(struct UiWidget *widget);
extern void wobbling_light_update(struct Moby *object);

#endif /* GAME_PARTICLES_H */
