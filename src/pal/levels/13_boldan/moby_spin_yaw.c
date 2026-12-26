#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TriggerHintVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 cuboid_index_04;
    /* 0x08 */ s32 cuboid_index_08;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
} TriggerHintVars;

extern f32 FastAddRotations(f32, f32);
extern f32 g_hero_l13_height_limit __attribute__((sda));
extern u8 g_str_rising_platform_sound[];
extern u8 g_moby_group_flags[];
extern u8 *g_moby_slot_table __attribute__((sda));
extern u8 *D_L13_001B291C_2;
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_vec_dist(void *, void *);
extern SoundVoices g_sound_state;
extern u8 g_str_linked_door_msg_a[];
extern u8 g_str_linked_door_msg_b[];
extern u8 g_game_flag_table[];
extern u8 g_str_rising_platform_sound[];

/* Spins the moby around its yaw by 1.2 degrees each frame. */
void moby_spin_yaw_pal(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], 0.020943955f);
}


/* Spins the moby around its yaw by 1.2 degrees each frame (alternate copy). */
void moby_spin_yaw_alt_pal(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], 0.020943955f);
}


/* Spins the moby around its yaw by 2 degrees each frame. */
void moby_spin_yaw_fast_pal(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], 0.03490659f);
}


/* Spins the moby around its yaw by 1.2 degrees each frame (slow copy). */
void moby_spin_yaw_slow_pal(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], 0.020943955f);
}


/* Spins the moby around its yaw by 1.2 degrees each frame (small copy). */
void moby_spin_yaw_small_pal(Moby *moby) {
    moby->rot[1] = FastAddRotations(moby->rot[1], 0.020943955f);
}


extern u8 g_progress_statistics[];
extern u32 g_frame_counter[] __attribute__((sda));
extern u8 g_item_enabled_flags[] __attribute__((sda));
extern s32 g_scene_trigger_flag[] __attribute__((sda));
extern s32 g_hint_index;
extern s32 IsPointInCuboid(void *moby, s32 a1);
extern int snd_play_from_global_bank(s32 moby, s32 a1, s32 a2);
extern void value_set_entry_by_index_pal(s32 moby, s32 a1);
extern int subtitle_request_voice_line_pal(s32 moby, s32 a1);

/* func_PAL_L13_003EC9C0, the PAL copy of func_L13_003E8850: the same C, where the frame counter is scaled to 50 Hz and 0x69780 becomes 0x57E40. */
void trigger_hint_update_pal(Moby *self)
{
    TriggerHintVars *state = self->pvars;
    s16 h;
    Hero *hero;
    u8 *timers;
    u8 *counters;

    if (self->state == 0) {
        self->update_dist = 0xFF;
        state->unk_0C = 0;
        self->state = 1;
    }
    if (self->state != 1)
        return;
    h = state->unk_0E;
    switch (h) {
    case 0:
        if (IsPointInCuboid(&g_hero.motion, state->cuboid_index_04) != 0 && g_hero.state.control_mode == HERO_MODE_GRIND)
            state->unk_0E = 1;
        break;
    case 1:
        hero = &g_hero;
        if (hero->state.current == HERO_STATE_GRIND_HURT) {
            state->unk_0E = 0;
        } else if (IsPointInCuboid(&hero->motion, state->cuboid_index_08) != 0 && g_item_enabled_flags[ITEM_HYDRO_PACK] == 0) {
            g_item_enabled_flags[ITEM_HYDRO_PACK] = 1;
            snd_play_from_global_bank(1, 0, 0);
            value_set_entry_by_index_pal(0x1233, -1);
            g_scene_trigger_flag[0] = 1;
        }
        break;
    }
    if (IsPointInCuboid(&g_hero.motion, *(s32 *)state) == 0)
        return;
    timers = g_progress_statistics;
    if (*(u16 *)(timers + 0x1BC) != 0 && !((((int)(g_frame_counter[0]) * 5 + 2) / 6) - *(u32 *)(timers + 0x1C0) > 0x57E40))
        return;
    counters = g_game_flag_table;
    if (counters[0x7E] < 2 && state->unk_0C == 0) {
        if (g_hint_index >= 0)
            subtitle_request_voice_line_pal(0x9E3, 0x3A);
        counters[0x7E] = counters[0x7E] + 1;
        state->unk_0C = 1;
    }
}
