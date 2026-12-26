#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselOrbitTetherVars {
    /* 0x00 */ u8 pad_00[0x2A0];
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ u8 pad_2A4[0xCD];
    /* 0x371 */ u8 unk_371;
    /* 0x372 */ u8 pad_372[0x3E];
    /* 0x3B0 */ f32 unk_3B0;
} DamoselOrbitTetherVars;

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselMobyInitVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
} DamoselMobyInitVars;

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselWeaponGetVars {
    /* 0x00 */ u8 pad_00[0x324];
    /* 0x324 */ s16 unk_324;
} DamoselWeaponGetVars;

extern float g_tether_glow_angle_degrees __attribute__((sda));

extern float g_mothership_hit_damage_scale __attribute__((sda));

extern void func_3242D0(int, int, int);

extern void enemy_handle_hit_sparks(char *);

extern void func_31AF00(int, int, char *);

extern void func_2F8EA8(char *, int, float);

extern float func_2F91F0(float, float);

/* Updates the tether glow of an object: starts its effect once, then advances the glow angle each frame. */
void tether_update_glow(Moby *moby) {
    DamoselOrbitTetherVars *state = moby->pvars;

    if (state->unk_371 == 0)
        func_31AF00(state->unk_2A0, 2, (char *)state + 0x370);
    func_2F8EA8((char *)state + 0x380, 2, state->unk_3B0);
    state->unk_3B0 = func_2F91F0(state->unk_3B0,
                                            g_tether_glow_angle_degrees * 0.000290888245f);
}

/* Starts an object: sets its look and size according to its initial state, then runs the shared setup. */
void moby_init_look(Moby *moby) {
    DamoselMobyInitVars *state = moby->pvars;
    unsigned char kind = moby->state;

    if (kind == 0) {
        moby->flags |= MOBY_OWN_MATRIX;
        moby->draw_dist = 0xFF;
        moby->update_dist = 0xFF;
        state->unk_20 = 2000.0f;
        state->unk_24 = 2000;
        moby->parts_left = 0x3FF;
        func_3242D0(moby, 1, 0);
        moby->flags |= MOBY_TAKES_HITS;
    } else if (kind == 1) {
        float f = g_mothership_hit_damage_scale;

        if (f != 0.0f) {
            state->unk_20 = f;
            state->unk_24 = f;
        }
        func_3242D0(moby, 2, 0);
    }
    enemy_handle_hit_sparks(moby);
}

extern int g_selected_moby;

extern float g_target_point_dot_threshold __attribute__((sda));


extern void FastVecSub(char *out, char *a, char *b);

extern void vec_scale_to_length(char *out, char *in, float length);

extern float FastVecDot(char *a, char *b);

/* in state 8, with the flag at 0x001B36B0 clear, the object drawn and the half-word at +0x324 of
   its state set: compares the normalised offset from D_00189EA0 with the vector at +0xC0 of the
   object D_00189EA0 holds at +0x2210, and within the threshold hands back the float at +0x27C */
int weapon_get_targetable_point(Moby *moby, float *outValue) {
    DamoselWeaponGetVars *state = moby->pvars;
    char dir[16];

    if (moby->state == 8 && g_selected_moby == 0 &&
        moby->in_view != 0 && state->unk_324 != 0) {
        FastVecSub(dir, moby->position, g_hero.motion.pos);
        vec_scale_to_length(dir, dir, 1.0f);
        if (FastVecDot(dir, (char *)((int)g_hero.moby + 0xC0)) <= g_target_point_dot_threshold) {
            *outValue = *(float *)(moby->pvars + 0x27C);
            return 1;
        }
    }
    return 0;
}
