#include "common.h"
#include "enums/item_id.h"
#include "enums/text_id_pal.h"
#include "structs/usage_stat.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/ui.h"
#include "game/save.h"
#include "game/camera.h"
#include "game/text.h"

/* cutscene_trigger_update_pal, the PAL copy of cutscene_trigger_update: the same C, where the turn rate takes
   6/5, the subtitle timer's 180 frames and each read of the frame counter take the 5/6 scale. */
extern u8 *g_moby_pool_start_l01 __attribute__((sda));
extern u8 g_has_dynamo __attribute__((sda));
extern UsageStat g_subtitle_history[];
extern RequestQueue g_request_queue_l01;
extern Cuboid *g_cuboids_l01 __attribute__((sda));
extern int g_current_game_mode_l01 __attribute__((sda));
extern int g_cutscene_flag __attribute__((sda));
extern float g_black_fade_l01 __attribute__((sda));
extern u32 g_frame_counter __attribute__((sda));
extern void part_spawn_sparkles_and_glow_rings_pal(void *);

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

/* Cutscene trigger. When the hero walks into its zone it plays a movie, runs the level event and removes itself (PAL: 50 Hz timings). */
void cutscene_trigger_update_pal(Moby *moby)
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
        moby->rot[2] = FastAddRotations(moby->rot[2], PAL_SPEED(DEG_PER_SEC(270)));
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid)) {
            vars = &g_request_queue_l01;
            if (req_push_queue(vars, 0x26)) {
                req_launch_queued(vars);
                moby_set_state(moby, 2, -1);
            }
        }
        if (moby->in_view)
            part_spawn_sparkles_and_glow_rings_pal(moby);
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
        msg_box_show_short_text_id(TEXT_YOU_GOT_THE_DYNAMO, -1);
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

                if (start + elapsed >= PAL_FRAMES(now) - 2) {
                    vars->elapsed = ++elapsed;
                    if (elapsed >= PAL_FRAMES(180)) {
                        subtitle_request_voice_line(0x9B9, 0x10);
                        vars->elapsed = 0;
                    }
                } else {
                    if (start < PAL_FRAMES(now))
                        vars->start = ((s32)(now) * 5 + 2) / 6;
                    vars->elapsed = 0;
                }
            }
        }
        DeleteMoby(moby);
        break;
    }
}
