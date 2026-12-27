#include "common.h"
#include "structs/space_ship_ammo.h"
#include "structs/hero.h"
#include "units.h"
#include "pvars/space_ship.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "game/animation.h"

/* Small-data file: these bodies reach their globals through $gp / the
 * one-instruction model, so they only reproduce at -G8. */

extern unsigned char g_flying_enemy_spawn_blocked[] __attribute__((sda));
extern SpaceShipAmmo *g_space_ship_ammo[4] __attribute__((sda));
extern int g_space_ship_owner_moby __attribute__((sda));

extern void pickup_spawn_in_free_slot_any(void *, int, int, int);

/* Per-frame housekeeping for a moby: advances its 16-bit age at +0x96 (stopping at 0xFFFF),
   counts down the timer at pvars +0x37C and runs two further helpers, one of them on pvars
   +0x464. */
void moby_update_timed(Moby *moby) {
    SpaceShipVars *pvars = moby->pvars;
    unsigned short *age;
    gfx_update_color_fade(moby, &pvars->fade);
    age = &moby->state_time;
    if (*age <= 0xFFFE) (*age)++;
    if (pvars->delay != 0) pvars->delay = pvars->delay - 1;
    fast_dec_word_timer(&pvars->has_landed);
    fast_dec_word_timer(g_flying_enemy_spawn_blocked);
}

/* Uses up one shot of the ship's second weapon. */
void table_decrement_timer(void) {
    SpaceShipAmmo *ship_ammo = g_space_ship_ammo[0];
    if (ship_ammo->second_ammo > 0) ship_ammo->second_ammo = ship_ammo->second_ammo - 1;
}

/* Forwards two values, with a fixed zero, to a helper on the stored object. */
void stored_object_forward(float *position, int a1) {
    pickup_spawn_in_free_slot_any(g_space_ship_owner_moby, position, a1, 0);
}

/* ---- 0x003A48F8 / 0x003A4C68: the same scan of the small-data table at
 * $gp+0x3C0, bounded by the count at 0x001B2AD4 (absolute, hence `nosda`).
 * No guard in the source: retail's leading `blez` is the loop's own entry
 * test, which is what splits the count between $v0 (the load) and $a2 (the
 * loop's bound copy). ---- */

extern int g_space_ship_lane_count __attribute__((nosda));
extern int g_lane_slot_list[1] __attribute__((sda));

/* Returns 0 when the key is in the list, 1 when it is not. */
int list_is_key_missing(int key) {
    int i;
    for (i = 0; i < g_space_ship_lane_count; i++) {
        if (g_lane_slot_list[i] == key) return 0;
    }
    return 1;
}

/* The same scan, looking for the second argument and reporting the opposite
 * way. */
int list_has_key(int unused, int key) {
    int i;
    for (i = 0; i < g_space_ship_lane_count; i++) {
        if (g_lane_slot_list[i] == key) return 1;
    }
    return 0;
}

/* ---- 0x003A45F0: the orbit's own update. ---- */

/* The six level words the update reads: the same addresses in every program
 * that carries the function, so they keep their level-22 names. */
extern float g_orbit_param_a __attribute__((sda));
extern float g_orbit_param_b __attribute__((sda));
extern float g_orbit_param_c __attribute__((sda));
extern float g_orbit_param_d __attribute__((sda));
extern float g_orbit_param_e __attribute__((sda));
extern float g_orbit_param_f __attribute__((sda));

/* The two boot helpers the update calls; each sits at its own address in
 * every program that carries the function. */
extern void moby_set_controller_speed_limits(void *, float, float, float, float); /* moby_set_controller_speed_limits */

/* Changes animation on the space ship moby and its attached child. Flag bit 0 sets the ship's
   speed limits and playback speed and starts the animation on the ship; bit 1 starts it on the
   child. The child always receives the ship's playback speed. */
void orbit_update(Moby *moby, int anim_id, int anim_frame, int blend_frames, int flags, float default_anim_speed) {
    Moby *obj = moby;
    SpaceShipVars *pvars = moby->pvars;
    Moby *child;
    float anim_speed;
    float max_accel;
    float max_speed;
    float max_turn_accel;
    float max_turn_speed;
    float g0;
    float g1;

    if (flags & 1) {
        if (pvars->is_on_path == 0) {
            pvars->last_seq = obj->next_seq;
            if (anim_id == 11) {
                max_accel = g_orbit_param_c * PER_SEC_SQ(1);
                max_speed = g_orbit_param_d * PER_SEC(1);
                max_turn_accel = g_orbit_param_e * DEG_PER_SEC_SQ(1);
                max_turn_speed = g_orbit_param_f * DEG_PER_SEC(1);
                moby_set_controller_speed_limits(obj, max_accel, max_speed, max_turn_accel, max_turn_speed);
                obj->anim_speed = 1.5f;
                pvars->move.max_speed = 0.5f;
            } else {
                max_accel = g_orbit_param_a * PER_SEC_SQ(1);
                max_speed = g_orbit_param_b * PER_SEC(1);
                max_turn_accel = g_orbit_param_e * DEG_PER_SEC_SQ(1);
                max_turn_speed = g_orbit_param_f * DEG_PER_SEC(1);
                moby_set_controller_speed_limits(obj, max_accel, max_speed, max_turn_accel, max_turn_speed);
                obj->anim_speed = 1.3f;
                pvars->move.max_speed = PER_SEC(20);
            }

            g0 = pvars->move.turn_braking;
            g1 = pvars->move.braking;
            g0 = g0 + g0;
            g1 = g1 * 8.0f;
            pvars->move.turn_braking = g0;
            pvars->move.braking = g1;
            if (obj->next_seq != anim_id) {
                anim_start_blended(obj, anim_id, anim_frame, blend_frames);
            }
        }
    }
    if (pvars->was_hit != 0) {
        return;
    }
    if (obj->next_seq < 11 || obj->next_seq > 12) {
        obj->anim_speed = default_anim_speed;
    }
    anim_speed = obj->anim_speed;
    pvars->child->anim_speed = anim_speed;
    if (flags & 2) {
        child = pvars->child;
        if (child != 0) {
            anim_start_blended(child, anim_id, anim_frame, blend_frames);
        }
    }
}

/* ---- 0x003A3B50: spawn one object of a random kind. ---- */

typedef struct Hero3B50 {
    unsigned char pad[0x43];
    unsigned char state;
} Hero3B50;

/* In .data, so that -G8 keeps the split lui/lw the entry block allocates around. */
extern int g_pickup_slot_table[3][60];
/* The target object: the same $gp slot in both levels, under a name each level binds itself. */
extern int g_pickup_spawn_source_moby __attribute__((sda));
extern int pickup_spawn_in_free_slot(char *, char *, int, int);

/* Picks a kind at random (one of two when the hero's or the target's state says so), scans that
 * kind's row of 50 slots and spawns the object at POS. */
void SpawnRandomKindAt(char *pos, int arg) {
    int kind_count;
    int kind = 0;
    int i;
    int *row;

    kind_count = 3;
    if (((Hero3B50 *)g_hero.moby)->state == 6 || ((Hero3B50 *)g_pickup_spawn_source_moby)->state == 4) kind_count = 2;
    switch (math_random_int_below(kind_count)) {
    case 0:
        kind = 1;
        break;
    case 1:
        kind = 2;
        break;
    case 2:
        kind = 0;
        break;
    }
    row = g_pickup_slot_table[kind];
    i = 0;
    if (*row != 0) {
        int *slot = row;
        do {
            i++;
            if (i > 0x31) break;
            slot++;
            if (*slot == 0) break;
        } while (i != 0x31);
    }
    pickup_spawn_in_free_slot((char *)g_pickup_spawn_source_moby, pos, kind, arg);
}
