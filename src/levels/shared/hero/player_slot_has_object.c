#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/space_ship.h"

/* The private data of the object, as far as this file uses it. */
typedef struct Sway2Vars {
    /* 0x00 */ u8 pad_00[0xB0];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ u8 pad_B4[0x8];
    /* 0xBC */ f32 amplitude;
    /* 0xC0 */ f32 unk_C0;
    /* 0xC4 */ f32 phase;
} Sway2Vars;

/* The private data of the object, as far as this file uses it. */
typedef struct MobyToggleVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 pad_18[0xB4];
    /* 0xCC */ s32 unk_CC;
} MobyToggleVars;

typedef int TI128 __attribute__((mode(TI)));

/* The resident global is an array here on purpose: with a scalar declaration
 * cc1 folds the load and reuses the destination as the address base, while the
 * retail materialises the address in its own register first -- declaring the
 * symbol as an array and indexing it [0] restores the two-instruction form
 * (`lui $v1,%hi; lw $a1,%lo($v1)`). */

extern int g_player_slot_flag_other __attribute__((sda));

extern int g_player_slot_flag_hero __attribute__((sda));

extern float g_space_ship_threshold __attribute__((sda));

extern float g_ship_align_turn_threshold __attribute__((sda));


extern f32 math_fabs(f32 f);

/* Says whether the given player has an object in its slot. */
s32 player_slot_has_object(u32 owner) {
    u32 hero_moby = (u32)g_hero.moby;
    int *slot_flag = (owner == hero_moby) ? &g_player_slot_flag_hero : &g_player_slot_flag_other;
    return *slot_flag != 0;
}

/* Says whether the ship is lined up well enough with its target to carry on. */
s32 space_ship_is_aligned_with_target(Moby *moby) {
    SpaceShipVars *pvars = moby->pvars;
    f32 angle_error;
    if (pvars->unk_3DC < g_space_ship_threshold) return 1;
    angle_error = math_fabs(pvars->unk_414 - pvars->unk_410);
    if (g_hero.air_frames < 0xB) return 0;
    if (pvars->unk_3E0 < g_space_ship_threshold) {
        if (angle_error < g_ship_align_turn_threshold) return 1;
    }
    return 0;
}

/* The four resident words sit at the level-22 addresses; in the other program that carries
 * func_L22_003B9358 they are elsewhere, so they take per-program names. */
extern int g_player_slot_object_hero __attribute__((sda));   /* the level-22 word D_L22_001AFA08 */

extern int g_player_slot_voice_hero __attribute__((sda));   /* the level-22 word D_L22_001AFA00 */

extern int g_player_slot_object_other __attribute__((sda));   /* the level-22 word D_L22_001AFA0C */

extern int g_player_slot_voice_other __attribute__((sda));   /* the level-22 word D_L22_001AFA04 */

extern void snd_stop_voice(int handle);

extern void gfx_free_point_light(int index);

extern void func_0029F338_22(char *object);

extern int g_charged_shot_active;
extern int g_charged_shot_screen_effect;

/* Drops the resident slot the argument's record selects: the slot word is released and stamped
 * -1, and the object the slot holds is torn down when its id is 0x5F3 and it has not started
 * (the two resident words it owns are cleared first, and its stored index is released when it is
 * not -1). An object with any other id only clears the slot. */
/* Removes the object held in a player's slot and cleans up what it was using. */
void player_slot_clear_object(u32 owner)
{
    u32 hero_moby = (u32)g_hero.moby;
    int *slot;
    Moby *object;

    if (owner == hero_moby) {
        slot = &g_player_slot_object_hero;
        if (g_player_slot_voice_hero != -1) {
            snd_stop_voice(g_player_slot_voice_hero);
            g_player_slot_voice_hero = -1;
        }
    } else {
        slot = &g_player_slot_object_other;
        if (g_player_slot_voice_other != -1) {
            snd_stop_voice(g_player_slot_voice_other);
            g_player_slot_voice_other = -1;
        }
    }
    object = (char *)*slot;
    if (object == 0)
        return;
    if (object->oclass != 0x5F3 /* moby class 1523 */) {
        *slot = 0;
        return;
    }
    if (object->state != 0)
        return;
    {
        char *pvars = object->pvars;
        int light_index;

        g_charged_shot_active = 0;
        g_charged_shot_screen_effect = 0;
        light_index = *(short *)(pvars + 0x2C);
        if (light_index != -1)
            gfx_free_point_light(light_index);
    }
    func_0029F338_22((char *)*slot);
    *slot = 0;
}

/* func_L22_003F54B8 sets up the motion that func_L22_003F5580 runs: the heading of the
 * object's variables is a coin toss of +/- pi/2 added to the angle of the vector from the
 * object to a level point (after func_002AFDD8), the phase step is a rate in degrees per
 * second turned into radians per frame (pi / 180 / 60), and the amplitude is a level
 * value. The point and both values take per-program names.
 */
extern void FastVecSub(void *, void *, void *);
extern void vec_transform_by_object_or_given(void *, void *, void *, int);
extern int math_random_int_below(int);
extern f32 fast_arc_tan(f32, f32);
extern f32 FastAddRotations(f32, f32);

typedef struct {
    u8 pad[0xB0];
    f32 heading;     /* 0xB0 */
    u8 pad_b4[8];
    f32 amplitude;   /* 0xBC */
    f32 phase_step;  /* 0xC0 */
    f32 phase;       /* 0xC4 */
} SwayVars;

extern char g_sway_heading_target_pos[];
extern f32 g_sway_speed_degrees __attribute__((sda));
extern f32 g_sway_start_amplitude __attribute__((sda));

/* Starts a swaying motion by choosing a random side and setting the speed and size of the sway. */
void sway_start(Moby *moby) {
    SwayVars *pvars = moby->pvars;
    f32 to_point[4];

    FastVecSub(to_point, g_sway_heading_target_pos, moby->position);
    vec_transform_by_object_or_given(moby, to_point, to_point, 0);
    pvars->heading = math_random_int_below(2) ? 1.5707964f : -1.5707964f;
    pvars->heading = FastAddRotations(pvars->heading, fast_arc_tan(to_point[0], to_point[1]));
    pvars->phase_step = g_sway_speed_degrees * 0.000290888245f;
    pvars->amplitude = g_sway_start_amplitude;
    pvars->phase = 0.0f;
}

/* func_L22_003F5580 is another function of this unit that reaches a level word through
 * $gp; the scale factor it multiplies is at a different address in the other program that
 * carries the function, so it takes a per-program name.
 */
extern f32 FastSin(f32);
extern f32 FastCos(f32);
extern void matrix_mul_vec3(f32 *, const f32 *, const f32 *);
extern void FastVecAdd(char *, char *, char *);
extern f32 FastAddRotations(f32, f32);
extern f32 ApproachValue(f32 *, f32, f32);
extern float g_sway_amplitude_decay_rate __attribute__((sda));

/* Scales the controller of the object: when the controller is idle its position is copied to
 * the object, otherwise the controller's values are scaled and written back.
 */
/* Moves the object in a sway that gets smaller over time, and stops it when it reaches zero. */
void sway_update_decaying(Moby *moby) {
    Sway2Vars *pvars = moby->pvars;
    f32 offset[4];
    f32 wave, amplitude, offset_x, offset_y, decay_rate, phase;

    if (pvars->amplitude == 0.0f) {
        if (pvars->unk_C0 == 0.0f)
            return;
        *(TI128 *)moby->rot_rows[2] = *(TI128 *)pvars;
        pvars->unk_C0 = 0.0f;
        return;
    }
    wave = FastSin(pvars->phase);
    amplitude = pvars->amplitude;
    offset_x = FastCos(pvars->unk_B0);
    amplitude = amplitude * wave;
    offset_x = offset_x * amplitude;
    offset[0] = offset_x;
    offset_y = FastSin(pvars->unk_B0);
    offset_y = offset_y * amplitude;
    offset[1] = offset_y;
    offset[2] = 0.0f;
    matrix_mul_vec3(offset, offset, moby->rot_rows);
    offset[3] = 0.0f;
    FastVecAdd(moby->rot_rows[2], offset, pvars);
    phase = FastAddRotations(pvars->phase, pvars->unk_C0);
    decay_rate = g_sway_amplitude_decay_rate;
    pvars->phase = phase;
    ApproachValue(&pvars->amplitude, 0.0f, decay_rate * (1.0f / 60.0f));
}


extern void gravity_get_up_direction(void *, void *, int);

extern f32 FastVecDot(void *, void *);

extern f32 IntToFloat(int);

extern f32 math_lerp_float(f32, f32, f32);

/* The resident object the point is derived from, the word that picks one of two threshold
   pairs, the four threshold words (read through $gp) and, for the two id lists, the table of
   lists and the base of the 32-byte records each one indexes (read bare: `lui`/`lw` in one
   register). */
extern u8 g_camera_l22_position[];

extern int g_hero_l22_mode_state;

extern f32 g_linked_toggle_near_b __attribute__((sda));

extern f32 g_linked_toggle_far_b __attribute__((sda));

extern f32 g_linked_toggle_near_a __attribute__((sda));

extern f32 g_linked_toggle_far_a __attribute__((sda));

extern u16 **g_linked_moby_lists_by_state;

extern u16 **g_linked_moby_lists_by_id;

extern u8 *g_toggle_link_table_b;

extern u8 *g_toggle_link_table_a;

/* Switches the object on (+0xCC set) when its position (+0xE0) comes within a threshold of the
   point func_002AFFD8 derives from D_L22_001B9C80 (func_00282DB0 measures it), and off when it
   moves beyond it; the threshold is interpolated between two words by the index at +0x14
   (divided by 14), the pair of words depending on D_L22_001A8F00 == 4. Only a change does
   anything more: switching off clears bit 2 of byte +0x1E of every record of the id list at
   +0x10 and bit 0 of byte +0x16 of every record of the list at +0x16; switching on sets those
   bits (a list index below zero means no list). */
/* Switches linked objects on when the player comes near and off again when the player moves away. */
void moby_toggle_linked_by_distance(Moby *moby) {
    MobyToggleVars *pvars = moby->pvars;
    f32 view_dir[4];
    f32 distance;
    f32 threshold;
    f32 blend;
    u16 *id;
    u8 *record;

    gravity_get_up_direction(g_camera_l22_position, view_dir, 1);
    distance = FastVecDot(moby->rot_rows[2], view_dir);
    blend = IntToFloat(pvars->unk_14) * 0.071428575f;
    if (g_hero_l22_mode_state == 4)
        threshold = math_lerp_float(g_linked_toggle_near_b, g_linked_toggle_far_b, blend);
    else
        threshold = math_lerp_float(g_linked_toggle_near_a, g_linked_toggle_far_a, blend);
    if (pvars->unk_CC != 0) {
        if (threshold < distance)
            pvars->unk_CC = 0;
        if (pvars->unk_CC != 0)
            return;
        if (pvars->unk_10 >= 0) {
            for (id = g_linked_moby_lists_by_state[pvars->unk_10];
                 id != 0 && ((s16)id[-1] >= 0 || id == g_linked_moby_lists_by_state[pvars->unk_10]);
                 id++) {
                record = g_toggle_link_table_b + ((*id & 0x7FFF) << 5);
                if (record == 0)
                    break;
                record[0x1E] &= 0xFB;
            }
        }
        if (pvars->unk_16 >= 0) {
            for (id = g_linked_moby_lists_by_id[pvars->unk_16];
                 id != 0 && ((s16)id[-1] >= 0 || id == g_linked_moby_lists_by_id[pvars->unk_16]);
                 id++) {
                record = g_toggle_link_table_a + ((*id & 0x7FFF) << 5);
                if (record == 0)
                    break;
                record[0x16] &= 0xFE;
            }
        }
    } else {
        if (distance < threshold)
            pvars->unk_CC = 1;
        if (pvars->unk_CC == 0)
            return;
        if (pvars->unk_10 >= 0) {
            for (id = g_linked_moby_lists_by_state[pvars->unk_10];
                 id != 0 && ((s16)id[-1] >= 0 || id == g_linked_moby_lists_by_state[pvars->unk_10]);
                 id++) {
                record = g_toggle_link_table_b + ((*id & 0x7FFF) << 5);
                if (record == 0)
                    break;
                record[0x1E] |= 4;
            }
        }
        if (pvars->unk_16 >= 0) {
            for (id = g_linked_moby_lists_by_id[pvars->unk_16];
                 id != 0 && ((s16)id[-1] >= 0 || id == g_linked_moby_lists_by_id[pvars->unk_16]);
                 id++) {
                record = g_toggle_link_table_a + ((*id & 0x7FFF) << 5);
                if (record == 0)
                    break;
                record[0x16] |= 1;
            }
        }
    }
}

/* func_L22_003FC338: draws a pulsing ring around an object.  The 290-vertex
 * mesh is scaled, transformed by a basis built from the object's axis and
 * written to the shared vertex buffer as three strips; then 32 quads are drawn
 * from the ring's index table, the outer two corners pushed out by a factor. */
typedef struct { f32 x, y, z; } RingVertex;
extern RingVertex g_ring_vertices[];
extern f32 g_ring_vertex_offsets[][4];
extern f32 g_ring_glint_params[][2];
extern f32 g_ring_packet_vertices[][4];
extern s16 g_ring_index_table[][4];
extern f32 g_ring_phase_step __attribute__((sda));
extern f32 g_ring_pulse_amplitude __attribute__((sda));
extern f32 g_ring_base_scale __attribute__((sda));
extern int g_ring_l22_texture_id __attribute__((sda));
extern int g_ring_gs_bits_a __attribute__((sda));
extern int g_ring_gs_bits_b __attribute__((sda));
extern int g_ring_gs_bits_c __attribute__((sda));
extern int g_ring_gs_bits_d __attribute__((sda));
extern int g_ring_gs_bits_e __attribute__((sda));
extern int g_ring_l22_vertex_color __attribute__((sda));
extern int g_ring_color_rgb __attribute__((sda));
extern f32 g_ring_outer_scale __attribute__((sda));
extern f32 g_ring_inner_scale __attribute__((sda));
extern f32 g_ring_scale_factor __attribute__((sda));
extern unsigned long GetEffectTextureDescriptor(int);
extern void VU1_addGSregister(int, unsigned long);
extern void FastVecScale(void *, void *, f32);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void FastVecCross(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern void font_queue_vu_state(void);
extern void part_draw_glint_effect(int, void *, void *, void *, int);
extern void draw_world_quad(void *, void *, int);
extern int FloatToInt(f32);

typedef struct {
    char pad[0x4C];
    f32 phase;
} RingController;

typedef struct {
    char pad0[0x10];
    f32 x, y, z;
    char pad1C[0x68 - 0x1C];
    RingController *controller;
    char pad6C[0xE0 - 0x6C];
    f32 axis[4];
} RingObject;

/* Draws a pulsing ring around an object, facing the camera. */
void gfx_draw_pulsing_ring(RingObject *moby) {
    struct {
        f32 verts[4][4];
        int colors[4];
        f32 uv[8];
        unsigned long state[4];
    } packet;
    f32 matrix[4][4], offset[4], to_camera[4], vertex[4];
    int vertex_colors[290];
    f32 scaled_offset[4];
    RingController *pvars = moby->controller;
    int i;
    f32 alpha = 1.0f;
    f32 wave;
    unsigned long gs_bits;

    pvars->phase = FastAddRotations(pvars->phase, g_ring_phase_step);

    packet.state[1] = GetEffectTextureDescriptor(g_ring_l22_texture_id);
    packet.state[2] = 0xFF9000000260UL;
    gs_bits = (unsigned long)g_ring_gs_bits_a | ((unsigned long)g_ring_gs_bits_b << 2);
    gs_bits |= (unsigned long)g_ring_gs_bits_c << 4;
    gs_bits |= (unsigned long)g_ring_gs_bits_d << 6;
    gs_bits |= (unsigned long)g_ring_gs_bits_e << 32;
    packet.state[3] = gs_bits;
    packet.state[0] = 0;
    VU1_addGSregister(0x47, 0x53001);

    matrix[3][0] = moby->x;
    matrix[3][1] = moby->y;
    matrix[3][2] = moby->z;
    matrix[3][3] = 1.0f;
    wave = FastSin(pvars->phase);
    FastVecScale(offset, moby->axis, g_ring_base_scale + g_ring_pulse_amplitude * wave);
    FastVecAdd((char *)matrix[3], (char *)matrix[3], (char *)offset);
    FastVecSub(to_camera, g_camera_l22_position, matrix[3]);
    vec_scale_to_length(matrix[0], to_camera, 1.0f);
    FastVecCross(matrix[1], matrix[0], moby->axis);
    vec_scale_to_length(matrix[1], matrix[1], 1.0f);
    FastVecCross(matrix[2], matrix[1], matrix[0]);

    packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3] = g_ring_l22_vertex_color;
    VU1_addGSregister(6, GetEffectTextureDescriptor(g_ring_l22_texture_id));
    VU1_addGSregister(0x42, 0x8000000044UL);
    VU1_addGSregister(8, 0);
    VU1_addGSregister(0x14, 0xFF9000000260UL);
    VU1_addGSregister(0x4A, 0);
    font_queue_vu_state();

    for (i = 0; i < 290; i++) {
        FastVecScale(scaled_offset, g_ring_vertex_offsets[i], g_ring_inner_scale);
        transform_vector(vertex, scaled_offset, matrix[0]);
        g_ring_vertices[i].x = vertex[0];
        g_ring_vertices[i].y = vertex[1];
        g_ring_vertices[i].z = vertex[2];
        vertex_colors[i] = packet.colors[0];
    }
    part_draw_glint_effect(148, &g_ring_vertices[0], &vertex_colors[0], g_ring_glint_params[0], 1);
    part_draw_glint_effect(109, &g_ring_vertices[146], &vertex_colors[146], g_ring_glint_params[146], 1);
    part_draw_glint_effect(36, &g_ring_vertices[254], &vertex_colors[254], g_ring_glint_params[254], 1);

    packet.state[1] = GetEffectTextureDescriptor(11);
    packet.state[3] = 0x8000000048UL;
    {
        int color = (FloatToInt(alpha * 64.0f + 128.0f) << 24) | g_ring_color_rgb;
        packet.colors[1] = color;
        packet.colors[0] = color;
        packet.colors[3] = 0;
        packet.colors[2] = 0;
    }
    {
        int ring;

        for (ring = 0; ring < 32; ring++) {
            for (i = 0; i < 4; i++) {
                int vertex_index = g_ring_index_table[ring][i];

                if (i >= 2) {
                    FastVecScale(packet.verts[i], g_ring_packet_vertices[vertex_index], g_ring_outer_scale * g_ring_scale_factor);
                } else {
                    FastVecScale(packet.verts[i], g_ring_packet_vertices[vertex_index], g_ring_outer_scale);
                }
            }
            packet.uv[0] = 0.5f;
            packet.uv[1] = 0.5f;
            packet.uv[2] = 0.5f;
            packet.uv[3] = 0.5f;
            packet.uv[4] = 0.5f;
            packet.uv[5] = 1.0f;
            packet.uv[6] = 0.5f;
            packet.uv[7] = 1.0f;
            draw_world_quad(packet.verts, matrix[0], 0);
        }
    }
    VU1_addGSregister(0x47, 0x5360B);
}
