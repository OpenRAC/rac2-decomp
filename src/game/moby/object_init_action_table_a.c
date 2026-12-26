#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PartDrawVars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 origin[4];
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ u8 pad_50[0x14];
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ u8 pad_68[0x10];
    /* 0x78 */ s32 unk_78;
} PartDrawVars;

/* The private data of the object, as far as this file uses it. */
typedef struct VehicleVars {
    /* 0x00 */ u8 pad_00[0x58];
    /* 0x58 */ f32 unk_58;
} VehicleVars;

/* Functions of 0032EB28.c whose retail body reaches its resident object through $gp
   (`addiu $v0,$gp,-0x16C8`). A file named *-g8.c is built with -G8 (config/cflags.txt),
   which is what makes the compiler emit that form. */

extern int g_meter_vtable_a __attribute__((sda));
extern int g_meter_vtable_b __attribute__((sda));
extern void F7242f0a4_FUN_00335AE0(void *);

/* Sets up an object with the first shared table of actions. */
void object_init_action_table_a(void *object) {
    *(void **)object = &g_meter_vtable_a;
    F7242f0a4_FUN_00335AE0(object);
}

/* Sets up an object with the second shared table of actions. */
void object_init_action_table_b(void *object) {
    *(void **)object = &g_meter_vtable_b;
    F7242f0a4_FUN_00335AE0(object);
}

extern float g_screen_element_scale_y __attribute__((sda));
extern void gfx_draw_scaled_object_two_axes(int, int, float, float, float, float, float);

/* Draws a screen element at its stored place and size, unless it is switched off. */
void gfx_draw_screen_element_stored(char *object)
{
    float *first;
    float *second;
    if (**(float **)(object + 0x10) == 0.0f)
        return;
    if (*(int *)(object + 0x40) == 0)
        return;
    first = *(float **)object;
    second = *(float **)(object + 4);
    gfx_draw_scaled_object_two_axes(*(int *)(object + 0x40), **(int **)(object + 0xC), first[0], first[1],
                 second[0], second[1] * g_screen_element_scale_y, **(float **)(object + 0x38));
}

extern void gfx_append_vu1_preset_c(void);
extern void gfx_draw_shockwave_ring(void *);
extern void part_draw_spinning_billboard_pair(void *, void *, int, float);
extern float g_ring_effect_draw_limit __attribute__((sda));
/* Draws the ring effect while it is small and draws its trail while it is active. */
void part_draw_ring_effect_and_trail(Moby *owner)
{
    PartDrawVars *data;
    gfx_append_vu1_preset_c();
    data = owner->pvars;
    if (data->unk_64 < g_ring_effect_draw_limit)
        gfx_draw_shockwave_ring(owner);
    if (data->unk_78)
        part_draw_spinning_billboard_pair(data->origin, data->unk_40, 0, 0.2f);
}

extern int g_game_time;
extern char *g_moby_list_head;
extern float g_pickup_attract_radius __attribute__((sda));
extern float fast_vec_dist(void *, void *);
extern int pickup_start_fly_if_idle(void *, void *);

/* Pushes nearby objects of one kind away from this object while the effect is on. */
void moby_push_nearby_away(char *object)
{
    char *cursor;
    if (g_game_time & 1) {
        cursor = g_moby_list_head;
        while (cursor) {
            int kind = *(unsigned char *)(cursor + 0x20);
            if (kind == 0xfe) return;
            if (kind == 0xfd) return;
            if (cursor && *(char **)(cursor + 0x24) &&
                *(short *)(*(char **)(cursor + 0x24) + 0x46) == 0x13) {
                if (fast_vec_dist(cursor + 0x10, object + 0x10) < g_pickup_attract_radius)
                    pickup_start_fly_if_idle(cursor, object);
            }
            cursor = *(char **)(cursor + 0x28);
        }
    }
}

extern float g_stick_length;
/* The retail reaches 0x1B284C twice: through lui/lwc1 (D_001B284C) and through
   $gp+0x385C (ref_L00_0032FEA8_00).  The compiler picks one form per symbol. */
extern float g_stick_length_sda __attribute__((sda));
extern int g_vehicle_steer_active_flag;
extern float g_vehicle_steer_damping;
extern float g_vehicle_max_speed __attribute__((sda));
extern float math_fabs(float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void BuildObjectBasisVectors(void *);
extern void SweepMobyArcProbe(void *);
extern void vehicle_settle_on_ground(void *);

/* Speeds up or slows down the vehicle and moves it forward by that speed. It then updates its corners, ground probes and ground contact. */
void vehicle_update_speed_and_move(Moby *object)
{
    VehicleVars *data = object->pvars;
    float value;
    int flag;
    char buffer[16];

    if (g_stick_length != 0.0f && g_vehicle_steer_active_flag != 0) {
        value = data->unk_58 + g_stick_length * (1.0f / 120.0f);
        data->unk_58 = value;
        if (math_fabs(value) > g_vehicle_max_speed * (1.0f / 60.0f))
            data->unk_58 = g_vehicle_max_speed * g_stick_length_sda * (1.0f / 60.0f);
    } else {
        data->unk_58 = data->unk_58 * 0.85f;
    }

    flag = g_vehicle_steer_active_flag;
    value = data->unk_58 * 25.0f;
    object->anim_speed = value;
    if (flag == 0)
        object->anim_speed = value + (g_vehicle_steer_damping + g_vehicle_steer_damping);

    vec_scale_to_length(buffer, object->rot_rows, data->unk_58);
    FastVecAdd(object->position, object->position, buffer);
    BuildObjectBasisVectors(object);
    SweepMobyArcProbe(object);
    vehicle_settle_on_ground(object);
}

/* func_00335DC0: the retail reaches its three globals through $gp (the int at $gp+0x3710 and
   the float at $gp+0x3718) and through lui/addiu (the float at 0x1B2704), so the unit is the
   -G8 one.  The three live in the level's data, at an address that differs from level to
   level, so they are named without an address. */
extern int g_screen_element_pal_mode __attribute__((sda));
extern float g_screen_element_scale_x;
extern float g_screen_element_scale_y_sda __attribute__((sda));

/* func_00331718 reaches four of its globals through $gp, so it belongs in this unit.
   The float at the same address is reached twice under two names: once through $gp
   (ref_L00_00331718_03) and once through lui/lwc1 (ref_L00_00331718_04).

   It needs the unit ASSEMBLED with -Wa,-G32: the retail reaches the base of its two
   32-byte tables through $gp (addiu $a0,$gp,0x1940), and the assembler's relaxation of
   `la` into addiu $reg,$gp,off fires only for symbols of at most its -G threshold, which
   is 8 by default.  With -Wa,-G32 the function is the retail's 200 bytes, word for word;
   without it it is 208 bytes (the two lui/addiu pairs for the table addresses).
   config/cflags.txt needs:
       src/game/moby/object_init_action_table_a.c	-O2 -G8 -ffunction-sections -Wa,-G32
   The flag is safe for the rest of this unit: its other functions take the address of
   4-byte sda symbols, which the retail reaches through $gp as well. */
extern int *g_threshold_sound_moby __attribute__((sda));
extern int g_threshold_sound_ids[8] __attribute__((sda));
extern float g_threshold_sound_levels[8] __attribute__((sda));
extern float g_threshold_sound_previous_value_sda __attribute__((sda));
extern float g_threshold_sound_previous_value;

extern float moby_get_anim_value(int *);
extern int PlayMobySound(int, int, int *);

/* Plays a sound whenever a tracked value crosses one of eight set levels. */
void snd_play_on_threshold_crossing(void)
{
    float value;
    float threshold;
    float diff;
    float old;
    int i;

    if (g_threshold_sound_moby == 0)
        return;
    value = moby_get_anim_value(g_threshold_sound_moby);
    for (i = 0; i < 8; i++) {
        threshold = g_threshold_sound_levels[i];
        diff = value - threshold;
        if (diff > 0.0f) {
            /* the positive case is handled after the join */
        } else {
            old = g_threshold_sound_previous_value_sda - threshold;
            if (old > 0.0f) {
                /* fall through to the join */
            } else {
                continue;
            }
        }
        if (diff < 0.0f) {
            PlayMobySound(g_threshold_sound_ids[i], 0, g_threshold_sound_moby);
            g_threshold_sound_previous_value_sda = value;
            return;
        }
        old = g_threshold_sound_previous_value - threshold;
        if (old < 0.0f) {
            PlayMobySound(g_threshold_sound_ids[i], 0, g_threshold_sound_moby);
            g_threshold_sound_previous_value_sda = value;
            return;
        }
    }
    g_threshold_sound_previous_value = value;
}

/* Switches two scale values between their normal and changed settings. */
void gfx_set_scale_mode_values(int a0)
{
    float value;

    g_screen_element_pal_mode = a0;
    value = 1.076923f;
    if (a0 == 0)
        value = 1.0f;
    g_screen_element_scale_x = value;
    value = 0.9f;
    if (a0 == 0)
        value = 1.0f;
    g_screen_element_scale_y_sda = value;
}
