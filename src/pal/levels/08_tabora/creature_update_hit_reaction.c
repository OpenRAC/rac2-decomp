#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TaboraCreatureVars {
    /* 0x00 */ u8 pad_00[0xC6];
    /* 0xC6 */ u8 unk_C6;
    /* 0xC7 */ u8 pad_C7[0x5];
    /* 0xCC */ s32 unk_CC;
    /* 0xD0 */ u8 pad_D0[0xD0];
    /* 0x1A0 */ f32 unk_1A0[4];
    /* 0x1B0 */ u8 pad_1B0[0x48];
    /* 0x1F8 */ void *unk_1F8;
    /* 0x1FC */ void *unk_1FC;
    /* 0x200 */ u8 pad_200[0xD];
    /* 0x20D */ u8 unk_20D;
    /* 0x20E */ u8 pad_20E[0x16];
    /* 0x224 */ s32 unk_224;
    /* 0x228 */ s32 unk_228;
} TaboraCreatureVars;

extern s32 g_moby_array __attribute__((sda));
extern f32 math_random_float_range(f32, f32);
extern f32 FastCos(f32);
extern f32 FastSin(f32);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void FastVecSub(void *, void *, void *);
extern f32 FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void moby_update_ground_probe(char *);
extern int moby_apply_damage_to_object_pal(char *, char *, int);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern s32 g_beam_slot_state[];
extern s32 g_beam_start_light_ids[];
extern s32 g_beam_end_light_ids[];
extern s32 g_beam_slot_key[];

/* The record's whole per-frame pass: the sibling step, the aim vector copied out of the
   sub-object, the shared sprite pass, then the dispatch the shared tag call returns. */
void creature_update_hit_reaction_pal(Moby *moby) {
    TaboraCreatureVars *vars = moby->pvars;
    int result;

    moby_update_ground_probe(moby);
    moby->scale = moby->pclass->scale;
    moby_halve_linked_scale(moby);
    result = moby_apply_damage_to_object_pal(moby, (char *)vars + 0x50, 0);
    if (result == 0) {
        return;
    }
    if (result == 1) {
        float vec[4];

        FastVecSub(vec, moby->position, g_hero.motion.pos);
        vec_scale_to_length(vars->unk_1A0, vec, 0.20000002f);
    } else {
        if (result == 4) {
            vars->unk_C6 = 0;
            vars->unk_CC = -1;
        }
        group_advance_turn(moby);
    }
    creature_release_sounds(moby);
}


