#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PortalVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad_18[0x6];
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ f32 unk_30[4];
} PortalVars;

extern unsigned char g_game_flag_table[0x100];
extern void FastVecSub(void *, void *, void *);
extern char *g_moby_l02_pool __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern unsigned char g_moby_group_flags[];
extern unsigned char g_game_flag_table[];
extern unsigned char g_map_visited_flags[] __attribute__((sda));
extern unsigned int g_pad_held_flags __attribute__((nosda));
extern unsigned char g_message_queue[];
extern void anim_start_blended(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern void moby_set_flag_bit(void *, int);
extern void state_set_flag_one(void);
extern void part_start_record_effect_by_index(int, int);
extern void level_capture_checkpoint_state(void *, void *);
extern void snd_play_indexed_us2(int);
extern void vec_transform_by_object_or_given(void *, void *, void *, int);
extern int TryClaimNotice(int, int, int);
extern void data_set_small_value_and_refresh(int, int);
extern int req_push_queue(void *, int);
extern int req_launch_queued(void *);
extern void moby_call_helper_two_one(void);
extern void game_set_stored_value_pair(void (*)(void), void *);
extern void moby_mark_flag_and_append_to_list(int);

/* Update for a portal moby. On the first frame it sets up its look and level link; later it sends the hero to the linked level when they step into it (USA v2.00). */
void portal_update_us2(Moby *moby) {
    PortalVars *vars = moby->pvars;
    float position[4];
    int dest;

    switch (moby->state) {
    case 0: {
        int zone;
        if (moby->next_seq != 2) anim_start_blended(moby, 2, 0, 1);
        moby_set_state(moby, 1, -1);
        moby->update_dist = 255;
        if (g_current_map_index[0] == 26) moby->draw_dist = 255;
        qcopy(vars->unk_20, moby->position);
        qcopy(vars->unk_30, moby->rot);
        zone = g_current_map_index[0] << 4;
        vars->unk_1E = g_moby_group_flags[moby->mission + zone] >> 7;
        if (g_moby_group_flags[moby->mission + zone] & 0x80) {
            if (vars->unk_04) moby_set_flag_bit(g_moby_l02_pool + (vars->unk_04 << 8), 1);
        }
        if (g_current_map_index[0] == 2 && g_game_flag_table[0x71] == 26) {
            state_set_flag_one();
            g_game_flag_table[0x71] = 1;
            part_start_record_effect_by_index(vars->unk_14, vars->unk_10);
            level_capture_checkpoint_state(&g_hero.motion, ((char *)&g_hero + 0x80) + 0x10);
            if (g_map_visited_flags[4] && !g_game_flag_table[0xa5]) {
                g_game_flag_table[0xa5] = 1;
                snd_play_indexed_us2(4);
            }
        }
    }
    case 1:
        if (g_hero.ground_moby == moby && g_hero.grounded_frames) {
            FastVecSub(position, (&g_hero.motion), moby->position);
            vec_transform_by_object_or_given(moby, position, position, 0);
            if (position[2] < -0.6f) {
                int map_index;
                map_index = g_current_map_index[0];
                g_hero.jump_lock_timer = 2;
                dest = 2;
                if (map_index == 26) {
                    TryClaimNotice(8, 0x1303, 1);
                } else {
                    TryClaimNotice(8, g_moby_group_flags[moby->mission + (map_index << 4)] & 0x80 ? 0x131F : 0x1302, 1);
                    dest = 26;
                }
                if (g_pad_held_flags & 0x10) {
                    level_capture_checkpoint_state(&g_hero.motion, ((char *)&g_hero + 0x80) + 0x10);
                    data_set_small_value_and_refresh(dest, 1);
                    if (dest == 26) g_game_flag_table[1] = 1;
                }
            }
        }
        if (g_current_map_index[0] == 26 && (g_moby_group_flags[0x1a0 + moby->mission] & 0x80)) {
            if (g_map_visited_flags[4]) return;
            if (req_push_queue(g_message_queue, 0xa7)) {
                req_push_queue(g_message_queue, 4);
                req_push_queue(g_message_queue, 0xa8);
                req_launch_queued(g_message_queue);
                game_set_stored_value_pair(moby_call_helper_two_one, moby);
                g_hero.vent_updraft = 0;
                moby_mark_flag_and_append_to_list(4);
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    }
}
