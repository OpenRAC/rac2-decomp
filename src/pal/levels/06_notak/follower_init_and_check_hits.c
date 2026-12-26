#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FollowerVars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35[0x47];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ u16 unk_98;
    /* 0x9A */ u8 pad_9A[0x2];
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ u8 pad_A0[0x8];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 pad_AC[0x174];
    /* 0x220 */ f32 unk_220[4];
    /* 0x230 */ u8 pad_230[0x1C];
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ u8 pad_250[0x4];
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ u8 pad_25C[0x10];
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ s32 unk_274;
    /* 0x278 */ u8 pad_278[0x30];
    /* 0x2A8 */ f32 unk_2A8;
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ u8 pad_2B0[0x8C];
    /* 0x33C */ s32 unk_33C;
} FollowerVars;

extern void moby_set_state(char *, int, int);
extern void anim_start_blended_pal(char *, int, int, int);
extern int math_random_int_range(int, int);
extern int PlayMobySound(int, int, char *);
extern int g_current_map_index;
extern unsigned char g_moby_group_flags[];
extern char *g_path_list[];
extern float path_l01_compute_segment_lengths(char *);
extern void FastMemSet(char *, int, int);
extern int actor_choose_path_goal(char *);
extern int moby_apply_damage_to_object_pal(char *, char *, int);
extern void trigger_linked_object(char *);
extern void math_update_wrapped_angle_offset(char *, char *, char *, float, float, float);
extern void moby_scale_owner_words_by_angles(char *, char *, char *, float, float, float);

/* Sets up the path follower the first time, then handles its hits and keeps its turning in step (PAL: 50 Hz timings). */
int follower_init_and_check_hits_pal(Moby *obj)
{
    FollowerVars *state = obj->pvars;
    int hit, old_alert_state;
    if (obj->state == 0) {
        if ((g_moby_group_flags[obj->mission + (g_current_map_index << 4)] & 0x80) && state->unk_33C) return 1;
        state->unk_2AC = 0;
        obj->flags |= 0x800;
        state->unk_254 = -1;
        state->unk_A8 = 3;
        ((char *)state)[0x70] = 7; ((char *)state)[0x71] = 5; ((char *)state)[0x72] = 6; ((char *)state)[0x76] = 6; ((char *)state)[0x77] = 6;
        state->unk_7C = 0.120000005f;
        state->unk_80 = 0;
        state->unk_84 = 0.006f;
        state->unk_88 = 0.012f;
        state->unk_8C = 0.006f;
        state->unk_90 = 2.5f; state->unk_94 = 0;
        state->unk_9C = .4f;
        ((char *)state)[0xCC] = 4; ((char *)state)[0xCD] = 8; ((char *)state)[0xCE] = 4; ((char *)state)[0xCF] = 8;
        ((char *)state)[0xD2] = 4; ((char *)state)[0xD3] = 8; ((char *)state)[0xD4] = 0; ((char *)state)[0xD6] = 1;
        state->unk_2A8 = state->unk_34;
        ((char *)state)[0x28] = 3;
        state->unk_30 = 0; state->unk_258 = 0; state->unk_26C = 0;
        qzero((char *)state + 0x230);
        qcopy(state->unk_220, g_path_list[state->unk_274] + 0x10);
        moby_set_state((char *)obj, 1, 0);
        if (obj->next_seq != 1) anim_start_blended_pal((char *)obj, 1, 0, 0);
        obj->update_dist = 0x80; obj->draw_dist = 0x80;
        path_l01_compute_segment_lengths(g_path_list[state->unk_274]);
        path_l01_compute_segment_lengths(g_path_list[state->unk_270]);
        FastMemSet((char *)state + 0x2B0, 0, 0x80);
    }
    state->unk_258 = actor_choose_path_goal((char *)obj);
    obj->scale = obj->pclass->scale;
    old_alert_state = obj->behavior;
    hit = moby_apply_damage_to_object_pal((char *)obj, (char *)state + 0x60, 0);
    if (hit) {
        trigger_linked_object((char *)obj);
        if (hit < 4) PlayMobySound(2, 0, (char *)obj);
        if (old_alert_state == 1) state->unk_24C = ((s32)(math_random_int_range(300, 360)) * 5 + 2) / 6;
        if ((unsigned int)(hit - 4) < 2) moby_set_state((char *)obj, 8, -1);
    }
    if (state->unk_98 & 3) obj->collision = 0;
    math_update_wrapped_angle_offset((char *)obj, (char *)state + 0x280, (char *)state + 0x284, .3f, 0.027925273f, -1);
    moby_scale_owner_words_by_angles((char *)obj, (char *)state + 0x288, (char *)state + 0x28C, .1047197655f, 0.0062831864f, 0.007330384f);
    return 0;
}
