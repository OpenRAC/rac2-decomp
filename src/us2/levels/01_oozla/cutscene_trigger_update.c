#include "include_asm.h"
#include "common.h"
#include "pvars/swamp_monster_arm.h"
#include "pvars/swamp_monster_eye.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* Quadword copies and clears, the spelling that reaches lq/sq. */


extern void DeleteMoby(void *a0);


extern void moby_set_state(void *a0, s32 a1, s32 a2);

extern u8 *g_moby_l01_table __attribute__((sda));


/* func_L01_003CEDA0: scalar `sda` declarations under -G0 give retail's absolute accesses and
   its $gp loads in delay slots. */
extern u8 g_swamp_cutscene_flag __attribute__((sda));
extern u8 g_subtitle_history[];
extern u8 g_cutscene_vars[];
extern u8 *g_swamp_patrol_positions __attribute__((sda));
extern int g_hero_l01_control_mode __attribute__((sda));
extern int g_cutscene_flag __attribute__((sda));
extern float g_hero_l01_reach_timer_b __attribute__((sda));
extern u32 g_frame_counter __attribute__((sda));
extern float FastAddRotations(float, float);
extern int IsPointInCuboid(void *, int);
extern int req_push_queue(void *, int);
extern s32 req_launch_queued(void *);
extern void part_spawn_sparkles_and_glow_rings(void *);
extern int game_is_either_mode_two(void);
extern void hero_reset_position_and_direction(void *, void *, int, int);
extern void help_unlock_entry(int);
extern int moby_handle_request_slot_state(int);
extern void value_set_entry_by_index_us2(int, int);
extern int MemcardSave(int, int);
extern void cam_lock_entry(int);
extern int subtitle_request_voice_line_us2(int, int);

/* func_L01_003CAFE0 is in L01_003CAFE0-ctx-g16.c. */

/* func_L01_003CB668 is in L01_003CB668-g16.c. */

/* func_L01_003CBCD8 is in L01_003CBCD8-qcopy.c. */

/* Frees the object at 0xD8 of the object at 0x68 and clears its 0xDC flag. */
/* func_L01_003CBFF0 is defined in a sibling -g8.c unit. */

/* Releases the sub-objects at 0xC0, 0xBC, 0xC4 and 0x26, first bumping the counter at 0x96. */
/* func_L01_003CC280 is defined in L01_003CC280-g8.c. */


/* While the owner's kind (+0x95) is 6, serves the two entities whose ids lie at +0xA0 and +0xA4. */
/* Sends the timer string and steps the 0x2E/0x28/0x2A state fields of the owner. */

/* Seeds the state block (random timers, the saved position, its mode bytes), lets the table
   entry it names inherit the object's float at +0x18, then starts either the flagged (0xAC)
   or the plain animation. */
/* Releases the three sub-objects at 0xBC, 0xB4 and 0x26, first bumping the counter at 0x96. */
/* The group count and the entity base, read as bare symbols (`sda` arrays of unknown size: the
   assembler makes the loads $gp ones in a branch delay slot); the base takes a second name
   because D_L01_001B255C is declared above with its pointer type. */


/* While the owner's kind (+0x95) is 5 or 6 and its timer (+0x20) is positive, finds the entity
   func_002A9640 names (only when the state's halfword at +0x26 is below 1) and its distance
   f20 from func_002A96A0; when that is positive, walks the id list of the owner's group and
   sets the effect record each entity hands out (func_002AB1F0: class-dependent 60 or 0 at +6,
   the distance taken off its float at +0), otherwise takes the distance off the timer. Then
   it runs the timer out (releasing the entity at +0xCC and switching to state 5), or, below it,
   enters state 4 for a distance of 1.0 or more and scales the vector at +0x90. At the end the
   shared update runs and the timer ratio is handed to func_L01_002F14E8. The function keeps
   the second `p != 0` guard of the walk; func_L01_003CDB40 returns a word, and the retail
   copy of the 0.2 limit holds one ulp more than 0.2f. */
/* func_L01_003CE868 is defined in L01_003CE868-g8.c. */

/* Three states on the byte at +0x20: 0 raises the moby by 0.75 and sets its scale to 1.5 times
   the class value (or frees it while D_001A7B1C is set); 1 turns it (+0xF8) and, once the point
   D_00189EA0 lies in the cuboid its vars name at +4, queues movie 0x26 (QueueMovie) and enters
   state 2; 2 bumps the counter at +0x96, waits for func_002F5D10, then runs the level calls for
   the entry its vars name at +8, flags the object named at +0xC once, steps the subtitle history
   timer of entry 16 (TryQueueSubtitleSelection 0x9B9 after 180 frames) and frees the moby.
   The timer's three loads keep their retail order only when the frame counter is read last. */
/* Cutscene trigger. When the hero walks into its zone it plays a movie, runs the level event and removes itself. */
void cutscene_trigger_update_us2(Moby *moby)
{
    u8 *vars = moby->pvars, *anchor;
    int screen_mode;

    switch (moby->state) {
    case 0:
        if (g_swamp_cutscene_flag) {
            DeleteMoby(moby);
            break;
        }
        moby->position[2] += 0.75f;
        moby->scale = moby->pclass->scale * 1.5f;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby->rot[2] = FastAddRotations(moby->rot[2], 0.078539826f);
        if (IsPointInCuboid(&g_hero.motion, *(int *)(vars + 4))) {
            vars = g_cutscene_vars;
            if (req_push_queue(vars, 0x26)) {
                req_launch_queued(vars);
                moby_set_state(moby, 2, -1);
            }
        }
        if (moby->in_view)
            part_spawn_sparkles_and_glow_rings(moby);
        break;
    case 2:
        screen_mode = g_hero_l01_control_mode;
        (moby->state_time)++;
        if (screen_mode == 2) {
            moby->in_view = 0;
            moby->flags |= 1;
        }
        if (game_is_either_mode_two())
            break;
        anchor = g_swamp_patrol_positions + (*(int *)(vars + 8) << 7);
        g_cutscene_flag = 0;
        g_hero_l01_reach_timer_b = 0;
        hero_reset_position_and_direction(anchor + 0x30, anchor + 0x70, 0x6F, 1);
        help_unlock_entry(0x24);
        moby_handle_request_slot_state(0x24);
        value_set_entry_by_index_us2(0x1225, -1);
        MemcardSave(0, -1);
        if (*(int *)(vars + 0xC) != -1) {
            vars = *(u8 **)(g_moby_l01_table + (*(int *)(vars + 0xC) << 8) + 0x68);
            if (!*(int *)(vars + 0x3C)) {
                cam_lock_entry(*(int *)(vars + 0x38));
                *(int *)(vars + 0x3C) = 1;
            }
            vars = g_subtitle_history;
            if (!*(u16 *)(vars + 0xC0)) {
                u16 elapsed = *(u16 *)(vars + 0xC2);
                u32 start = *(u32 *)(vars + 0xC4);
                u32 now = g_frame_counter;

                if (start + elapsed >= now - 2) {
                    *(u16 *)(vars + 0xC2) = ++elapsed;
                    if (elapsed >= 180) {
                        subtitle_request_voice_line_us2(0x9B9, 0x10);
                        *(u16 *)(vars + 0xC2) = 0;
                    }
                } else {
                    if (start < now)
                        *(u32 *)(vars + 0xC4) = now;
                    *(u16 *)(vars + 0xC2) = 0;
                }
            }
        }
        DeleteMoby(moby);
        break;
    }
}

/* func_L01_003D1A48 lives in L01_003D1A48-g8.c. */

/* func_L01_003D1F40 is defined in L01_003D1F40-g8.c. */

/* func_L01_003D25B8 is defined in a sibling -g8.c unit. */

/* func_L01_003D26C0 is in L01_003D26C0-g8.c. */

/* func_L01_003D2890 is in L01_003CAFE0-launch.c. */

/* func_L01_003D2E50 is in L01_003D2E50.c. */

/* func_L01_003D68C0 is defined in a sibling -g8.c unit. */

/* func_L01_003D8358 lives in L01_003D8358-g8.c. */

/* func_L01_003D8830 is in L01_003CAFE0-burst.c. */

/* func_L01_003D8AD0 is defined in a sibling -g8.c unit. */

/* func_L01_003D8C00 is defined in L01_003D8C00-qcopy-barrier.c. */

/* func_L01_003D8E80 is defined in L01_003CAFE0-g8.c. */

/* func_L01_003D98E0 is defined in L01_003D98E0-g8.c. */

/* func_L01_003DA300 is in L01_003DA300-g8.c. */

/* func_L01_003DA3F0 is defined in L01_003DA3F0-g8.c. */
