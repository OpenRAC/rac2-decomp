#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DobboGroupFlagVars {
    /* 0x00 */ u8 pad_00[0x310];
    /* 0x310 */ s32 unk_310;
} DobboGroupFlagVars;

/* This file holds the bodies of L09_002F8BA0.c that address a global through
   $gp: the level's small-data area. It is compiled with -G8 (tools/build.py
   picks that up from the -g8.c suffix), which is what turns the scalar below
   into a $gp-relative load. Everything absolute stays absolute: the offsets
   from $gp are far outside the 16-bit displacement, so the compiler keeps
   emitting lui/addiu for them. */

/* The level's per-frame step coefficient, reached as 0x1EF8($gp). */
extern f32 g_rescale_vector_factor __attribute__((sda));

extern void FastVecSub(f32 *, const f32 *, const f32 *);
extern void FastVecScale(char *, char *, f32);
extern void FastVecAdd(char *, char *, char *);

/* Rescales the object's vector: the sub-object's pair of points is differenced
   into a 16-byte frame local, that difference is scaled by the level's step
   coefficient, and the scaled vector is written back through both points. The
   sub-object itself is left alone. */
void moby_rescale_vector(unsigned char *moby) {
    Moby *self = moby;
    unsigned char *point_a = self->pvars;
    unsigned char *point_b = point_a + 0x10;
    char buf[16];
    FastVecSub((f32 *)buf, (const f32 *)point_a, (const f32 *)point_b);
    FastVecScale(buf, buf, g_rescale_vector_factor);
    FastVecAdd((char *)point_b, (char *)point_b, buf);
    FastVecAdd((char *)self->position, (char *)self->position, (char *)point_b);
}

/* The pulse table's entry count, reached as 0x21E8($gp). */
extern int g_light_ring_point_count __attribute__((sda));
extern int g_color_pulse_colors[];
extern int g_color_pulse_phases[];
extern int FloatToInt(float);

/* Advances the object's pulse timer by half a step (wrapping it to zero at 1.0) and adds its integer
   part (FloatToInt, so one step every other frame) to every live phase in the D_L09_002A27A0 table.
   A phase above 0x90 falls back by 0x80; the phase, folded back above 0x50, becomes the alpha byte of
   the matching D_L09_002A2658 colour. */
void gfx_update_color_pulse_table(Moby *moby) {
    unsigned char *state = moby->pvars;
    float *timer = (float *)(state + 0x384);
    float t = *timer + 0.5f;
    int step;
    int i;
    *timer = t;
    step = FloatToInt(t);
    if (*timer >= 1.0f)
        *timer = 0.0f;
    for (i = 0; i < g_light_ring_point_count; i++) {
        int phase = g_color_pulse_phases[i];
        if (phase != 0) {
            phase += step;
            if (phase >= 0x91)
                phase -= 0x80;
            g_color_pulse_phases[i] = phase;
            if (phase >= 0x51)
                phase = 0xA0 - phase;
            g_color_pulse_colors[i] = (g_color_pulse_colors[i] & 0xFFFFFF) | (phase << 24);
        }
    }
}

/* The walk below reads the group count through $gp; the group table of id lists is absolute and
   the entity base (the level's record table, D_L09_001B285C) is the bare `lui`/`lw` pair here, a
   second name sized over 8 bytes with `sda` in this -G8 unit. */
extern int g_max_l09_group_id __attribute__((sda));

extern unsigned char *D_L09_001B285C_1[3] __attribute__((sda));

extern unsigned short *g_track_entry_table[];

/* Flags the peers of the object: sets the byte at +0x440 of the private state of every entity of
   the object's group whose own word at +0x310 equals the object's. Nothing happens when the
   object's group byte (+0x21) or the word at +0x310 of its state is 0xFF. The state pointer is
   loaded ahead of the first test, as retail does. */
void group_flag_peers(Moby *moby) {
    DobboGroupFlagVars *state;
    unsigned short *track_entry;
    unsigned char *peer;
    unsigned char *peer_state;

    state = moby->pvars;
    if (moby->group == MOBY_NO_GROUP)
        return;
    if (state->unk_310 == 0xFF)
        return;
    for (track_entry = g_track_entry_table[moby->group];
         moby->group != MOBY_NO_GROUP && moby->group <= g_max_l09_group_id && track_entry != 0 &&
         ((track_entry != 0 && (short)track_entry[-1] >= 0) || track_entry == g_track_entry_table[moby->group]);
         track_entry++) {
        peer = D_L09_001B285C_1[0] + ((*track_entry & 0x7FFF) << 8);
        if (peer == 0)
            break;
        peer_state = *(unsigned char **)(peer + 0x68);
        if (peer_state != 0) {
            if (*(int *)(peer_state + 0x310) == state->unk_310)
                peer_state[0x440] = 1;
        }
    }
}

/* The level's other per-frame coefficient, reached as 0x1F14($gp). */
extern f32 g_blend_target_height_offset __attribute__((sda));

extern void matrix_from_basis_rows(f32 *, f32 *);
extern void transform_vector(f32 *, f32 *, f32 *);
extern void matrix_mul_vec3(f32 *, f32 *, f32 *);
extern f32 math_fabs(f32);

/* Turns the object's pair of points into a vector, takes the angle of the
   result against the object's own angle and adds the scaled difference to it.
   The frame holds five vectors: the two the body uses and three the retail
   frame leaves unused, which its 0x90 frame size records. */
void moby_blend_pos_toward_target(unsigned char *moby, f32 blend) {
    Moby *self = moby;
    unsigned char *vars = self->pvars;
    f32 v[4];
    f32 w[4];
    f32 x[4];
    f32 y[4];
    f32 z[4];
    FastVecSub(v, self->position, (f32 *)(*(int *)(vars + 0x20) + 0x10));
    matrix_from_basis_rows(w, (f32 *)(*(int *)(vars + 0x20) + 0xC0));
    transform_vector(v, v, w);
    v[1] = v[1] + (v[1] / math_fabs(v[1])) *
        (*(f32 *)(vars + 0x28) - math_fabs(v[1])) * blend;
    matrix_mul_vec3(v, v, (f32 *)(*(int *)(vars + 0x20) + 0xC0));
    FastVecAdd((char *)self->position, (char *)v, (char *)(*(int *)(vars + 0x20) + 0x10));
    self->position[2] = self->position[2] +
        (*(f32 *)(*(int *)(vars + 0x20) + 0x18) + g_blend_target_height_offset - self->position[2]) * blend;
}
