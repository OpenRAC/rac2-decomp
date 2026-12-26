#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct JobaArenaVars {
    /* 0x00 */ u8 pad_00[0xC0];
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ u8 pad_C4[0x3C];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ s32 unk_108;
    /* 0x10C */ s32 unk_10C;
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ u32 unk_118;
    /* 0x11C */ u32 unk_11C;
    /* 0x120 */ u8 pad_120[0x20];
    /* 0x140 */ s32 active;
    /* 0x144 */ f32 unk_144;
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ f32 unk_14C;
    /* 0x150 */ u8 pad_150[0x8];
    /* 0x158 */ s32 unk_158;
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ u8 pad_160[0x4];
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ u8 pad_16C[0x4];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 pad_174[0xC];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ void *unk_184;
    /* 0x188 */ u8 pad_188[0x4];
    /* 0x18C */ s32 unk_18C;
    /* 0x190 */ u8 pad_190[0xC];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 pad_1A0[0x1C];
    /* 0x1BC */ f32 unk_1BC;
    /* 0x1C0 */ u8 pad_1C0[0x4];
    /* 0x1C4 */ s32 unk_1C4;
    /* 0x1C8 */ u8 pad_1C8[0x18];
    /* 0x1E0 */ s32 score;
    /* 0x1E4 */ u8 pad_1E4[0x4];
    /* 0x1E8 */ s16 unk_1E8;
    /* 0x1EA */ u8 pad_1EA[0x2];
    /* 0x1EC */ s16 unk_1EC;
    /* 0x1EE */ s16 timer;
    /* 0x1F0 */ s16 unk_1F0;
    /* 0x1F2 */ s16 unk_1F2;
    /* 0x1F4 */ u8 pad_1F4[0xC];
    /* 0x200 */ u16 unk_200;
    /* 0x202 */ u8 pad_202[0xF2];
    /* 0x2F4 */ void *request_key;
    /* 0x2F8 */ u8 pad_2F8[0x4];
    /* 0x2FC */ void *request;
} JobaArenaVars;

extern unsigned char g_game_flag_table[0x100];

extern int g_challenge_score_words[2];

extern int g_player_bolts;

extern unsigned char g_item_enabled_flags __attribute__((sda));

extern int g_scene_trigger_flag;



extern int arena_get_challenge_flag_index(int);

extern int arena_queue_voice_line(char *, int);

extern void help_unlock_entry(int);

extern int moby_handle_request_slot_state(int);

extern int math_random_int_below(int);

extern int moby_compute_scaled_entry_value_shifted(int);

extern int moby_compute_scaled_entry_value(int);

extern void module_l00_call_handler_with_arg_4(int);

extern int snd_play_from_global_bank(int, unsigned int, void *);

extern void value_set_entry_by_index(int, int);

extern int MemcardSave(int, int);

/* Starts the next scene for a1 and counts the entry, as func_L02_003FCCA0 does in level 2. For
   a1 == 0 and a1 == 1 with no count yet it plays scene 1 or 3 and keeps the hero's word at
   +0x22C8; otherwise it takes scene func_002A77E0(2) + 0x1E, adds the two scores and starts
   func_L00_0030C7F8(0x168). For a1 == 10
   with the once-only byte clear it sets it, starts func_002E5E58 and raises D_001A903C. */
/* Starts the scene that follows a finished challenge and records that the challenge was done. */
void arena_start_challenge_result_scene(Moby *obj, int challengeIndex) {
    JobaArenaVars *state = obj->pvars;
    int saved;
    int score;

    if (challengeIndex == 0 && g_game_flag_table[arena_get_challenge_flag_index(0)] == 0) {
        saved = g_hero.pending_item[0];
        arena_queue_voice_line(obj, 1);
        help_unlock_entry(0x13);
        moby_handle_request_slot_state(0x13);
        g_hero.pending_item[0] = saved;
    } else if (challengeIndex == 1 && g_game_flag_table[arena_get_challenge_flag_index(1)] == 0) {
        saved = g_hero.pending_item[0];
        arena_queue_voice_line(obj, 3);
        help_unlock_entry(0x33);
        g_hero.pending_item[0] = saved;
    } else {
        arena_queue_voice_line(obj, math_random_int_below(2) + 0x1E);
        g_challenge_score_words[1] = g_challenge_score_words[1] + moby_compute_scaled_entry_value_shifted(challengeIndex);
        score = moby_compute_scaled_entry_value(challengeIndex);
        *(int *)((char *)state + 0x1E0) = score;
        g_player_bolts = g_player_bolts + score;
        module_l00_call_handler_with_arg_4(0x168);
    }
    if (challengeIndex == 10 && g_item_enabled_flags == 0) {
        g_item_enabled_flags = 1;
        snd_play_from_global_bank(1, 0, 0);
        value_set_entry_by_index(0x1233, -1);
        g_scene_trigger_flag = 1;
    }
    g_game_flag_table[arena_get_challenge_flag_index(challengeIndex)] += 1;
    MemcardSave(0, -1);
}
