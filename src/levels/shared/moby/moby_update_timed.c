#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct Moby5Vars {
    /* 0x00 */ u8 pad_00[0x37C];
    /* 0x37C */ s32 unk_37C;
} Moby5Vars;

/* The private data of the object, as far as this file uses it. */
typedef struct OrbitVars {
    /* 0x00 */ u8 pad_00[0x128];
    /* 0x128 */ f32 unk_128;
    /* 0x12C */ u8 pad_12C[0x8];
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ f32 unk_138;
    /* 0x13C */ u8 pad_13C[0x210];
    /* 0x34C */ s16 unk_34C;
    /* 0x34E */ s16 unk_34E;
    /* 0x350 */ u8 pad_350[0x9C];
    /* 0x3EC */ s32 unk_3EC;
    /* 0x3F0 */ u8 pad_3F0[0x50];
    /* 0x440 */ void *child;
} OrbitVars;

/* Small-data file: these bodies reach their globals through $gp / the
 * one-instruction model, so they only reproduce at -G8. */

extern unsigned char g_flying_enemy_spawn_blocked[] __attribute__((sda));
extern int *g_space_ship_pickup_slots[4] __attribute__((sda));
extern int g_space_ship_owner_moby __attribute__((sda));

extern void ref_L22_003A1E50_00(char *, char *);
extern void ref_L22_003A1E50_01(void *);
extern void ref_L22_003A3C70_00(void *, int, int, int);

/* Per-frame housekeeping for a moby: advances its 16-bit age at +0x96 (stopping at 0xFFFF),
   counts down the timer at pvars +0x37C and runs two further helpers, one of them on pvars
   +0x464. */
void moby_update_timed(Moby *moby) {
    Moby5Vars *pvars = moby->pvars;
    unsigned short *age;
    ref_L22_003A1E50_00(moby, (char *)pvars + 0x50);
    age = (unsigned short *)&moby->state_time;
    if (*age <= 0xFFFE) (*age)++;
    if (pvars->unk_37C != 0) pvars->unk_37C = pvars->unk_37C - 1;
    ref_L22_003A1E50_01((char *)pvars + 0x464);
    ref_L22_003A1E50_01(g_flying_enemy_spawn_blocked);
}

/* Counts down a timer in the first entry of a small table until it reaches zero. */
void table_decrement_timer(void) {
    int *pickup_slot = g_space_ship_pickup_slots[0];
    if (pickup_slot[3] > 0) pickup_slot[3] = pickup_slot[3] - 1;
}

/* Forwards two values, with a fixed zero, to a helper on the stored object. */
void stored_object_forward(int position, int a1) {
    ref_L22_003A3C70_00(g_space_ship_owner_moby, position, a1, 0);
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
extern void ref_L22_003A45F0_00(void *, float, float, float, float); /* func_002B60B0 */
extern void ref_L22_003A45F0_01(void *, int, int, int);               /* func_002A7470 */

/* Changes animation on the space ship moby and its attached child. Flag bit 0 sets the ship's
   speed limits and playback speed and starts the animation on the ship; bit 1 starts it on the
   child. The child always receives the ship's playback speed. */
void orbit_update(Moby *moby, int anim_id, int anim_frame, int blend_frames, int flags, float default_anim_speed) {
    Moby *obj = moby;
    OrbitVars *pvars = moby->pvars;
    char *child;
    float anim_speed;
    float max_accel;
    float max_speed;
    float max_turn_accel;
    float max_turn_speed;
    float g0;
    float g1;

    if (flags & 1) {
        if (pvars->unk_34E == 0) {
            pvars->unk_3EC = obj->next_seq;
            if (anim_id == 11) {
                max_accel = g_orbit_param_c * 0.00027777778f;
                max_speed = g_orbit_param_d * 0.016666668f;
                max_turn_accel = g_orbit_param_e * 4.8481374e-06f;
                max_turn_speed = g_orbit_param_f * 0.00029088825f;
                ref_L22_003A45F0_00(obj, max_accel, max_speed, max_turn_accel, max_turn_speed);
                obj->anim_speed = 1.5f;
                pvars->unk_138 = 0.5f;
            } else {
                max_accel = g_orbit_param_a * 0.00027777778f;
                max_speed = g_orbit_param_b * 0.016666668f;
                max_turn_accel = g_orbit_param_e * 4.8481374e-06f;
                max_turn_speed = g_orbit_param_f * 0.00029088825f;
                ref_L22_003A45F0_00(obj, max_accel, max_speed, max_turn_accel, max_turn_speed);
                obj->anim_speed = 1.3f;
                pvars->unk_138 = 0.33333334f;
            }

            g0 = pvars->unk_128;
            g1 = pvars->unk_134;
            g0 = g0 + g0;
            g1 = g1 * 8.0f;
            pvars->unk_128 = g0;
            pvars->unk_134 = g1;
            if (obj->next_seq != anim_id) {
                ref_L22_003A45F0_01(obj, anim_id, anim_frame, blend_frames);
            }
        }
    }
    if (pvars->unk_34C != 0) {
        return;
    }
    if (obj->next_seq < 11 || obj->next_seq > 12) {
        obj->anim_speed = default_anim_speed;
    }
    anim_speed = obj->anim_speed;
    *(float *)(((char *)pvars->child) + 0x48) = anim_speed;
    if (flags & 2) {
        child = pvars->child;
        if (child != 0) {
            ref_L22_003A45F0_01(child, anim_id, anim_frame, blend_frames);
        }
    }
}

/* ---- 0x003A3B50: spawn one object of a random kind. ---- */

typedef struct Hero3B50 {
    unsigned char pad[0x43];
    unsigned char state;
} Hero3B50;

/* In .data, so that -G8 keeps the split lui/lw the entry block allocates around. */
extern Hero3B50 *g_hero_moby __attribute__((section(".data")));
extern int g_pickup_slot_table[3][60];
/* The target object: the same $gp slot in both levels, under a name each level binds itself. */
extern int g_pickup_spawn_source_moby __attribute__((sda));
extern int math_random_int_below(int);
extern int pickup_spawn_in_free_slot(char *, char *, int, int);

/* Picks a kind at random (one of two when the hero's or the target's state says so), scans that
 * kind's row of 50 slots and spawns the object at POS. */
void SpawnRandomKindAt(char *pos, int arg) {
    int kind_count;
    int kind = 0;
    int i;
    int *row;

    kind_count = 3;
    if (g_hero_moby->state == 6 || ((Hero3B50 *)g_pickup_spawn_source_moby)->state == 4) kind_count = 2;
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
