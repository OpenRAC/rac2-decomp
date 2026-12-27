#ifndef GAME_WEAPONS_H
#define GAME_WEAPONS_H

/* Weapons, shots and gadgets. */

#include "common.h"

struct Camera;
struct HitInfo;
struct Knockback;
struct Moby;
struct Projectile4482Vars;

extern void UpdateWeaponAmmoPickup(struct Moby *object);
extern void charge_shot_start_effect(struct Moby *moby, void *param, s32 mode);
extern void glow_effect_init_vars(struct Moby *self);
extern char *gravity_bomb_spawn_projectile(struct Moby *owner, char *position, char *direction);
extern char *guided_rocket_create(struct Moby *owner, void *position, int aim_from_view, int slot_id,
    char *fallback_target, int from_hero);
extern void homing_shot_spawn_explosion(struct Moby *moby, void *normal, struct Moby *hitTarget);
extern char *homing_shot_spawn_l00(char *position, struct Moby *source, struct Moby *target);
extern char *hoverbomb_create_projectile(char *owner, void *pos, void *vel);
extern int knockback_step(struct Moby *moby, struct Knockback *knock);
extern void lava_gun_draw_shot(struct Moby *moby);
extern void lava_gun_spawn_entry_effect(struct Moby *object, void *entry);
extern void lightning_strands_update(struct Moby *object);
extern float missile_steer_toward_target(struct Moby *object, void *target, void *up);
extern void moby_update_empty_4_l00(void);
extern void part_spawn_spark_spray_2_l00(float *pos);
extern void projectile_apply_impact_sparks(struct Moby *object, struct Projectile4482Vars *state, float *position);
extern void projectile_launch_at_target(struct Moby *moby);
extern void projectile_move_check_hit(void *obj);
extern void projectile_move_check_hit_l00(struct Moby *owner);
extern struct Moby *projectile_spawn_targeted(struct Moby *owner, char *pos, struct Moby *target, char *arg,
    float aim_height, float spread_min, float spread_max, float unused);
extern void projectile_steer_around_walls(struct Moby *projectile, float *heading, float *pitch);
extern void rocket_draw_ribbon_strip(void *self, int color, int alpha);
extern void seeker_apply_projectile_hit(struct Moby *moby, void *direction, void *position);
extern void sheep_shot_resolve_hit(struct Moby *arg, void *p);
extern void shot_damage_around(char *moby, char *vars, char *position);
extern void shot_draw_impact_beam(struct Moby *obj, void *source, struct Moby *flags);
extern void shot_init_tables(void);
extern char *shot_moby_create(void *position, void *direction, float value60, float value68, float value70,
    float value74, unsigned char color0, unsigned char color1, unsigned char color2, unsigned char color3,
    unsigned short flags, void *owner);
extern void shot_spawn_fragments(struct Moby *object);
extern void shot_update_and_draw_trail(void *self);
struct SynthenoidVars;
extern void synthenoid_compute_orbit_point(void *unused, struct SynthenoidVars *vars);
extern void synthenoid_update_movement(struct Moby *object, struct SynthenoidVars *vars);
extern void vaporizer_bolt_draw_beam_rings(struct Moby *object);
extern void vaporizer_bolt_draw_sparks(struct Moby *object);
extern char *vaporizer_bolt_spawn(char *position, char *velocity, int id, int mode);
extern void vaporizer_bolt_start_trail_sample(struct Moby *self);
extern int vaporizer_bolt_test_hit(struct Moby *object, char *source);
extern int vaporizer_bolt_update_trail_sample(struct Moby *object);
extern char *visibomb_create_missile(struct Moby *owner, char *position, float yaw, float pitch);
extern int weapon_add_ammo(int slot_index, int amount);
extern void weapon_compute_spread_shot_velocity(struct Moby *obj, u8 *out, int mode, u8 *flag);
extern void weapon_draw_beam_network(void *object);
extern int weapon_fire_damage_ray(char *source, char *origin, char *target, struct HitInfo *result);
extern void weapon_menu_init_slots(void);
extern void weapon_menu_reset(void);
extern void weapon_menu_sync_slots(void);
extern void weapon_menu_update_entry(void);
extern char *weapon_pick_best_linked_target(char *self, int index, int *out);
extern void weapon_spawn_muzzle_burst(struct Moby *object);
extern void weapon_sync_anim_to_hero(struct Moby *target);
extern void weapon_update_anim_blend(struct Camera *moby, char *context);
extern void weapon_update_held_anim_state(struct Camera *moby);

#endif /* GAME_WEAPONS_H */
