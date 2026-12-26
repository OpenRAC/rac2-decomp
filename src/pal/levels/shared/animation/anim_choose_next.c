#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AnimChooseNextVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 ratio;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x31E];
    /* 0x344 */ s32 unk_344;
    /* 0x348 */ u8 pad_348[0x198];
    /* 0x4E0 */ s32 unk_4E0;
} AnimChooseNextVars;

typedef struct { u8 pad[0x6c]; short time; u8 pad2[4]; short mode; } Animation;
extern Animation g_music_stream_state;
extern int g_anim_choose_next_disabled __attribute__((sda));
extern int g_frame_l22_counter;
extern void anim_start_free_slot_in_range_pal(void *,int,int), anim_start_slot_pal(void *,int);
extern int fast_dec_word_timer(void *),math_random_int_below(int);
extern float vec_dist_squared(void *,void *);
extern s32 snd_resume_music_stream(void);

/* Chooses which animation the object should play next, based on its health, the player's state and a few level flags. (PAL: 50 Hz timings) */
void anim_choose_next_pal(Moby *obj) {
    AnimChooseNextVars *vars = obj->pvars;
    float ratio = vars->ratio / vars->unk_24;
    float time = g_hero.vehicle_hud_time * 0.00083333335f;
    if (g_anim_choose_next_disabled) return;
    if (g_frame_l22_counter && !(vars->unk_4E0 & 0x1000000)) {
        vars->unk_4E0 |= 0x1000000;
        anim_start_free_slot_in_range_pal(obj,0,2);
    }
    if (vars->unk_344 && !(vars->unk_4E0 & 0x800000))
        anim_start_slot_pal(obj,23);
    if (g_hero.vehicle_hud_time == 0)
        anim_start_free_slot_in_range_pal(obj,20,22);
    if (ratio < 0.25f && !(vars->unk_4E0 & 0x80))
        anim_start_slot_pal(obj,7);
    if (ratio > 0.02f && time > 0.04f) {
        if (fast_dec_word_timer((u8 *)vars + 0x4E4) && obj->in_view &&
            vec_dist_squared(obj->position, g_hero.motion.pos) < 1600.0f)
            anim_start_free_slot_in_range_pal(obj,3,6);
        if (g_hero.state.control_mode == HERO_MODE_HURT &&
            !g_hero.state_timer && math_random_int_below(2) == 0)
            anim_start_free_slot_in_range_pal(obj,8,12);
    }
    if (g_music_stream_state.mode == 3 && g_music_stream_state.time < 6000)
        snd_resume_music_stream();
}
