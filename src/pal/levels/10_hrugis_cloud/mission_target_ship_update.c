#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MissionTargetVars {
    /* 0x00 */ u8 pad_00[0x260];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ u8 pad_268[0x4];
    /* 0x26C */ s32 effect_id;
} MissionTargetVars;

extern u8 *g_moby_pool_base __attribute__((sda));
extern u8 g_effect_l10_record_table[];
extern void *state_get_stored_pointer_value(u8 *arg0);
extern void hrugis_init_flying_piece_pal(u8 *arg0);
extern void vec_clear_128(u8 *a0);
extern void level_append_object(u8 *arg0, s32 a1, s32 a2, s32 a3);
extern u8 *moby_get_motion_data(u8 *arg0);
extern void follower_l05_update_pal(u8 *a0);
extern s32 moby_process_collision_hit(u8 *arg0, s32 a1, s32 a2, s32 a3);
extern void snd_stop_voice(s32 a0);
extern s32 snd_play_from_class_bank(s32 a, s32 b, u8 *c, s32 d);
extern void moby_check_player_in_view_and_range(u8 *a0, s32 a1, f32 f12);
extern void hrugis_start_timed_effect_pal(u8 *arg0);
extern s32 moby_can_take_next_step(u8 *a0);
extern void follower_start_wander_pal(u8 *a0);
extern int fast_dec_word_timer(u8 *a0);
extern void part_spawn_small_tail_trail_pal(u8 *arg0);
extern void snd_stop_moby_effect(u8 *arg0);

/* Updates the mission target ship: sets it up in state 0, then handles hits, the tail trail, the timed effect and its engine sound (PAL copy of mission_target_ship_update). */
void mission_target_ship_update_pal(Moby *moby) {
    MissionTargetVars *vars = moby->pvars;
    u8 *motion;
    u8 *sound;
    s32 voice;
    s32 zero[4];
    s32 one;

    if (moby->state == 0) {
        moby->update_dist = 0xFF;
        if (state_get_stored_pointer_value(moby) == 0)
            return;
        hrugis_init_flying_piece_pal(moby);
        vec_clear_128((u8 *)zero);
        if (vars->unk_264 != 0)
            level_append_object(moby, (s32)snd_stop_moby_effect, 0, 0);
        return;
    }
    motion = moby_get_motion_data(moby);
    if (*(s32 *)(motion + 0x110) == 0)
        return;
    follower_l05_update_pal(moby);
    one = 1;
    if (moby_process_collision_hit(moby, 0, 0, 0) == one) {
        voice = vars->effect_id;
        if (voice != -1) {
            sound = g_effect_l10_record_table + voice * 0x70;
            if (*(u8 **)(sound + 0x88) == moby && sound[0x74] != 0)
                snd_stop_voice(voice);
        }
        vars->effect_id = -1;
        snd_play_from_class_bank(2, 0, moby, 0xF8E);
    }
    moby_check_player_in_view_and_range(moby, 0, 176.0f);
    if (*(s32 *)(motion + 0x110) == 1) {
        if (vars->unk_260 != -1) {
            *(s32 *)(motion + 0x11C) = *(s32 *)(motion + 0x110);
            *(u8 **)(motion + 0x120) = g_moby_pool_base + (vars->unk_260 << 8);
        }
        if (*(s32 *)(motion + 0x104) != 0)
            hrugis_start_timed_effect_pal(moby);
        if (moby_can_take_next_step(moby) != 0)
            follower_start_wander_pal(moby);
        fast_dec_word_timer((u8 *)vars + 0x268);
        part_spawn_small_tail_trail_pal(moby);
    }
    sound = g_effect_l10_record_table + vars->effect_id * 0x70;
    if (*(u8 **)(sound + 0x88) != moby || sound[0x74] == 0)
        vars->effect_id = snd_play_from_class_bank(0, 6, moby, 0xF8E);
}
