#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct WarpTriggerVars {
    /* 0x00 */ u8 pad_00[0x120];
    /* 0x120 */ s32 unk_120;
} WarpTriggerVars;

extern int g_hero_l19_mode __attribute__((sda));
extern u8 g_warp_trigger_flags[] __attribute__((sda));
extern int g_glow_state_flags[4] __attribute__((sda));
extern char *g_linked_object_table[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern u8 g_moby_group_flags[];
extern char g_request_l19_queue[];
extern void moby_reset_matching_effects(char *a0);
extern void DeleteMoby(char *a0);
extern void moby_set_state(char *a0, s32 a1, s32 a2);
extern void moby_reset_vars_defaults(char *a0);
extern s32 IsPointInCuboid(char *a0, s32 a1);
extern s32 req_push_queue(char *a0, s32 a1);
extern void level_apply_index_for_key(char *a0);
extern s32 req_launch_queued(char *a0);
extern s32 game_is_either_mode_two(void);
extern void moby_mark_flag_and_append_to_list(s32 a0);
extern void snd_play_indexed_us2(s32 a0);
extern void hero_reset_position_and_direction(char *a0, char *a1, s32 a2, s32 a3);
extern void moby_mark_table_entry_flagged(s32 a0);
extern void level_capture_checkpoint_state(char *a0, char *a1);
extern int MemcardSave(s32 a0, s32 a1);

/* Per-frame update for a warp trigger. When triggered it fades the screen and moves the hero to a linked spot (USA v2.00). */
void warp_trigger_update_us2(Moby *moby)
{
    WarpTriggerVars *vars = moby->pvars;
    u8 id;

    moby_reset_matching_effects(moby);
    switch (moby->state) {
    case 0:
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        if (g_warp_trigger_flags[0] != 0) {
            DeleteMoby(moby);
        } else {
            moby_set_state(moby, 1, -1);
            moby_reset_vars_defaults(moby);
        }
        break;
    case 1:
        if (IsPointInCuboid(&g_hero.motion, vars->unk_120) != 0) {
            if (req_push_queue(g_request_l19_queue, 0x96) != 0) {
                req_push_queue(g_request_l19_queue, 0x14);
                req_push_queue(g_request_l19_queue, 0x97);
                level_apply_index_for_key(moby);
                req_launch_queued(g_request_l19_queue);
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        g_glow_state_flags[1] = 1;
        if (g_hero_l19_mode == 2) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        if (game_is_either_mode_two() == 0) {
            g_glow_state_flags[1] = 0;
            moby_mark_flag_and_append_to_list(0x14);
            snd_play_indexed_us2(0x14);
            hero_reset_position_and_direction(g_linked_object_table[0] + (vars->unk_120 << 7) + 0x30,
                        g_linked_object_table[0] + (vars->unk_120 << 7) + 0x70, 0, 1);
            moby->flags &= ~MOBY_HIDDEN;
            moby->in_view = 1;
            if (moby->mission != MISSION_NONE) {
                id = moby->mission;
                if ((g_moby_group_flags[id + (g_current_map_index[0] << 4)] & 0x80) == 0)
                    moby_mark_table_entry_flagged(id);
                level_capture_checkpoint_state(&g_hero.motion, ((char *)&g_hero + 0x80) + 0x10);
                MemcardSave(0, -1);
            } else {
                MemcardSave(0, -1);
            }
            DeleteMoby(moby);
        }
        break;
    }
}
