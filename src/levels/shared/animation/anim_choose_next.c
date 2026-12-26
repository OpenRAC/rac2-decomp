#include "common.h"
#include "structs/moby.h"
typedef struct { u8 pad[0x1874]; int clock; u8 pad2[0x229c-0x1878]; int mode; } Resident;
extern Resident g_hero_state;
typedef struct { u8 pad[0x6c]; short time; u8 pad2[4]; short mode; } Animation;
extern Animation g_music_stream_state;
extern int g_anim_choose_next_disabled __attribute__((sda));
extern int g_frame_l22_counter;
extern void anim_start_free_slot_in_range(void *,int,int), anim_start_slot(void *,int);
extern int fast_dec_word_timer(void *),math_random_int_below(int);
extern float vec_dist_squared(void *,void *);
extern s32 snd_resume_music_stream(void);
/* Chooses which animation the object should play next, based on its health, the player's state and a few level flags. */
void anim_choose_next(Moby *obj) {
    u8 *ctl = obj->pvars;
    float health_ratio = *(float *)(ctl + 0x20) / *(short *)(ctl + 0x24);
    float seconds = g_hero_state.clock * 0.00083333335f;
    if (g_anim_choose_next_disabled) return;
    if (g_frame_l22_counter && !(*(int *)(ctl + 0x4E0) & 0x1000000)) {
        *(int *)(ctl + 0x4E0) |= 0x1000000;
        anim_start_free_slot_in_range(obj,0,2);
    }
    if (*(int *)(ctl + 0x344) && !(*(int *)(ctl + 0x4E0) & 0x800000))
        anim_start_slot(obj,23);
    if (g_hero_state.clock == 0)
        anim_start_free_slot_in_range(obj,20,22);
    if (health_ratio < 0.25f && !(*(int *)(ctl + 0x4E0) & 0x80))
        anim_start_slot(obj,7);
    if (health_ratio > 0.02f && seconds > 0.04f) {
        if (fast_dec_word_timer(ctl + 0x4E4) && obj->in_view &&
            vec_dist_squared(obj->position, (u8 *)&g_hero_state + 0x80) < 1600.0f)
            anim_start_free_slot_in_range(obj,3,6);
        if (g_hero_state.mode == 7 &&
            !*(int *)((u8 *)&g_hero_state + 0x1B8) && math_random_int_below(2) == 0)
            anim_start_free_slot_in_range(obj,8,12);
    }
    if (g_music_stream_state.mode == 3 && g_music_stream_state.time < 6000)
        snd_resume_music_stream();
}
