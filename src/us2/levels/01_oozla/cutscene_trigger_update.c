#include "common.h"
#include "enums/text_id_us2.h"
#include "enums/item_id.h"
#include "structs/usage_stat.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/ui.h"
#include "game/save.h"
#include "game/camera.h"
#include "game/particles.h"

/* Quadword copies and clears, the spelling that reaches lq/sq. */

extern u8 *g_moby_pool_start_l01 __attribute__((sda));

/* cutscene_trigger_update: scalar `sda` declarations under -G0 give retail's absolute accesses and
   its $gp loads in delay slots. */
extern u8 g_has_dynamo __attribute__((sda));
extern UsageStat g_subtitle_history[];
extern RequestQueue g_request_queue_l01;
extern Cuboid *g_cuboids_l01 __attribute__((sda));
extern int g_current_game_mode_l01 __attribute__((sda));
extern int g_cutscene_flag __attribute__((sda));
extern float g_black_fade_l01 __attribute__((sda));
extern u32 g_frame_counter __attribute__((sda));
extern void msg_box_show_short_text_id_us2(int, int);
extern int subtitle_request_voice_line_us2(int, int);

/* Frees the object at 0xD8 of the object at 0x68 and clears its 0xDC flag. */
/* Releases the sub-objects at 0xC0, 0xBC, 0xC4 and 0x26, first bumping the counter at 0x96. */

/* While the owner's kind (+0x95) is 6, serves the two entities whose ids lie at +0xA0 and +0xA4. */
/* Sends the timer string and steps the 0x2E/0x28/0x2A state fields of the owner. */

/* Seeds the state block (random timers, the saved position, its mode bytes), lets the table
   entry it names inherit the object's float at +0x18, then starts either the flagged (0xAC)
   or the plain animation. */
/* Releases the three sub-objects at 0xBC, 0xB4 and 0x26, first bumping the counter at 0x96. */
/* The group count and the entity base, read as bare symbols (`sda` arrays of unknown size: the
   assembler makes the loads $gp ones in a branch delay slot); the base takes a second name
   because g_moby_pool_start_l01 is declared above with its pointer type. */

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 cuboid;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 moby_index;
    /* 0x10 */ u8 pad_10[0x28];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 pad_40[0x80];
    /* 0xC0 */ u16 unk_C0;
    /* 0xC2 */ u16 elapsed;
    /* 0xC4 */ u32 start;
} CutsceneTriggerVars;

/* While the owner's kind (+0x95) is 5 or 6 and its timer (+0x20) is positive, finds the entity
   moby_get_hit names (only when the state's halfword at +0x26 is below 1) and its distance
   f20 from moby_update_aim_target_strength; when that is positive, walks the id list of the owner's group and
   sets the effect record each entity hands out (moby_get_target_info: class-dependent 60 or 0 at +6,
   the distance taken off its float at +0), otherwise takes the distance off the timer. Then
   it runs the timer out (releasing the entity at +0xCC and switching to state 5), or, below it,
   enters state 4 for a distance of 1.0 or more and scales the vector at +0x90. At the end the
   shared update runs and the timer ratio is handed to hud_start_overlay. The function keeps
   the second `p != 0` guard of the walk; swamp_monster_sync_linked_parts_health returns a word, and the retail
   copy of the 0.2 limit holds one ulp more than 0.2f. */
/* Three states on the byte at +0x20: 0 raises the moby by 0.75 and sets its scale to 1.5 times
   the class value (or frees it while g_has_dynamo is set); 1 turns it (+0xF8) and, once the point
   g_hero_position lies in the cuboid its vars name at +4, queues movie 0x26 (QueueMovie) and enters
   state 2; 2 bumps the counter at +0x96, waits for game_is_either_mode_two, then runs the level calls for
   the entry its vars name at +8, flags the object named at +0xC once, steps the subtitle history
   timer of entry 16 (TryQueueSubtitleSelection 0x9B9 after 180 frames) and frees the moby.
   The timer's three loads keep their retail order only when the frame counter is read last. */
/* Cutscene trigger. When the hero walks into its zone it plays a movie, runs the level event and removes itself. */
void cutscene_trigger_update_us2(Moby *moby)
{
    CutsceneTriggerVars *vars = moby->pvars;
    Cuboid *anchor;
    int screen_mode;

    switch (moby->state) {
    case 0:
        if (g_has_dynamo) {
            DeleteMoby(moby);
            break;
        }
        moby->position[2] += 0.75f;
        moby->scale = moby->pclass->scale * 1.5f;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby->rot[2] = FastAddRotations(moby->rot[2], DEG_PER_SEC(270));
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid)) {
            vars = &g_request_queue_l01;
            if (req_push_queue(vars, 0x26)) {
                req_launch_queued(vars);
                moby_set_state(moby, 2, -1);
            }
        }
        if (moby->in_view)
            part_spawn_sparkles_and_glow_rings(moby);
        break;
    case 2:
        screen_mode = g_current_game_mode_l01;
        moby->state_time++;
        if (screen_mode == 2) {
            moby->in_view = 0;
            moby->flags |= MOBY_HIDDEN;
        }
        if (game_is_either_mode_two())
            break;
        anchor = &g_cuboids_l01[vars->unk_08];
        g_cutscene_flag = 0;
        g_black_fade_l01 = 0;
        hero_reset_position_and_direction(anchor->position, anchor->rotation, 0x6F, 1);
        give_item(ITEM_DYNAMO);
        hero_equip_item(ITEM_DYNAMO);
        msg_box_show_short_text_id_us2(TEXT_YOU_GOT_THE_DYNAMO, -1);
        MemcardSave(0, -1);
        if (vars->moby_index != -1) {
            vars = ((Moby *)(g_moby_pool_start_l01 + (vars->moby_index << 8)))->pvars;
            if (!vars->unk_3C) {
                cam_start_path(vars->unk_38);
                vars->unk_3C = 1;
            }
            vars = g_subtitle_history;
            if (!vars->unk_C0) {
                u16 elapsed = vars->elapsed;
                u32 start = vars->start;
                u32 now = g_frame_counter;

                if (start + elapsed >= now - 2) {
                    vars->elapsed = ++elapsed;
                    if (elapsed >= 180) {
                        subtitle_request_voice_line_us2(0x9B9, 0x10);
                        vars->elapsed = 0;
                    }
                } else {
                    if (start < now)
                        vars->start = now;
                    vars->elapsed = 0;
                }
            }
        }
        DeleteMoby(moby);
        break;
    }
}
