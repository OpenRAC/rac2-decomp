#ifndef GAME_PARTICLES_H
#define GAME_PARTICLES_H

/* Particles and effects that a call spawns. */

#include "common.h"

struct HitInfo;
struct Moby;
struct Particle;
struct UiBar;
struct UiIcon;
struct UiSprite;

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
extern void part_draw_spinning_billboard_pair(float scale, void *context, void *vector, int mode);
extern void part_draw_trail_ribbon(void *points, int point_count, void *positions, void *rotations, int newest,
    int step_count, int first_color, int last_color, float first_blend);
extern void part_emit_effects_at_nearby_mobys(int, int);
extern void part_emit_hero_bow_wave(int max_head_start, int wait);
extern void part_emit_hero_radial_particles(void);
extern void part_emit_hero_splash(int ring_count, int drop_count, int with_moby);
extern void part_emit_hero_water_drop(int max_head_start, int wait);
extern void part_emit_sparkle(struct Moby *moby);
extern void part_explode_object_into_pieces(void *, void *, void *, void *, int, int, int, int, int, int, int);
extern void part_init_effect_record(struct HitInfo *record, int value_a, int value_b, float scale);
extern void part_init_effect_table(u32 table);
extern void part_kill(void *);
extern int part_l00_alloc_effect_slot(int, u16, u16, int, int, int, void *);
extern int part_l00_alloc_effect_slot_2(void *position, float radius, float unk_0_c, float red, float green,
    float blue);
extern void part_l00_draw_camera_facing_flash(void *, void *position);
extern void part_l00_spawn_impact_burst(struct Moby *moby, void *velocity, void *normal);
extern void part_l00_spawn_spark_burst_2(void *position, void *direction, int count, int color);
extern void part_l00_spawn_spark_burst_3(void *position, int, int has_flash);
extern void part_l00_spawn_spark_pairs(void *position, int count);
extern void part_l00_update_effect_slots_2(void *);
extern struct Particle *part_l01_spawn_glow(void *position, int start_color, int end_color, float start_size,
    float end_size, int life);
extern void part_l01_spawn_spark_burst(void *position, void *matrix, int count, int color, int blends,
    float max_speed, float scale, float size_factor_max);
extern void part_l04_spawn_burst(void *position, void *direction, int count, int mode);
extern void part_l11_spawn_spark_ring(void *position, int count);
extern void part_l23_spawn_hit_sparks(void *hit_moby);
extern void part_queue_ground_shadow(struct Moby *moby, float scale);
extern void part_queue_moby_for_glow(void *, int, void *);
extern void part_reset_quad_record_c(void *record);
extern void part_spawn_big_explosion(struct Moby *object, void *direction, void *axis);
extern void *part_spawn_blast_effect_moby(void *, void *, void *, float);
extern struct Particle *part_spawn_bluish_fade(void *position, int life, int mode, int transforms);
extern void part_spawn_bolt_pickups(struct Moby *moby, int low, int high, int flags, int path, int max_count,
    float height);
extern void *part_spawn_bubble(int, int, float, float);
extern struct Particle *part_spawn_cloud(struct Moby *position, void *velocity, int life, int alpha, int rgb,
    int spin_speed, float size, float size_step, float velocity_scale, float up_speed, float carry);
extern int part_spawn_damage_debris(struct Moby *moby, void *damage, void *health);
extern void part_spawn_dust_pairs(void *position, int count);
extern void part_spawn_effect_burst(struct Moby *moby, int first, int count, int random_first, int random_count,
    int limit, int unk_flag, void *extra_velocity);
extern void part_spawn_effect_from_record(int id);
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
extern struct Moby *part_spawn_spinning_effect_moby(struct Moby *parent, void *rot, void *position, int,
    int unk_value, float scale);
extern struct Particle *part_spawn_streak_effect(void *position, void *velocity);
extern struct Particle *part_spawn_trail(void *position, void *start_velocity, void *end_velocity, int start_color,
    int end_color, int in_frames, int mid_frames, int out_frames, int texture);
extern struct Particle *part_spawn_trail_2(void *origin, void *velocity, int life, float gravity);
extern struct Particle *part_spawn_trailing_spark(void *position, void *velocity, int color, int color_end, int life,
    int has_trail, float size);
extern void *part_spawn_two_point_effect(int, int, float);
extern struct Particle *part_spawn_velocity_particle(void *position, void *velocity, int color, int life, float size);
extern struct Particle *part_spawn_water_drop(void *position, void *velocity, int mode, int frames);
extern void part_spawn_white_flash(void *position, void *velocity, int red_first, float size);
extern void *part_start_effect_in_front_of_hero(void *direction, int allow_special, float cone_angle,
    float vertical_angle, float range, float vertical_min, float angle_min);
extern void part_start_record_effect_by_index(int index, int);
extern void part_steer_effect_direction(int, void *, int);
extern void part_update_all(void);
extern void part_update_object_particles(struct Moby *owner);
extern void part_update_orbiting_sparks(struct Moby *owner);
extern int path_advance_index(int, int, int, int);
extern void path_sample_position(void *path, int loop, void *out, void *angles, int flags, float t);
extern struct UiSprite *sprite_construct(struct UiSprite *widget);
extern void sprite_init(void *, void *, void *);
extern void sprite_set_frame(struct UiSprite *widget, float value);
extern void sprite_set_image(void *, void *, int);

#endif /* GAME_PARTICLES_H */
