#include "common.h"
#include "enums/text_id.h"
#include "missions.h"
#include "structs/vector.h"
#include "pal_frames.h"
#include "structs/usage_stat.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/render.h"

typedef struct {
    int zone[4];
    int row;
    int hintZone;
    int count;
    int pad1C;
    int target;
    char *moby;
    int active;
} PrisonHelpState;

extern Vec4 g_zero_vector_l14 __attribute__((sda));
extern Moby *g_moby_pool_start_l14 __attribute__((sda));

extern UsageStat g_subtitle_history[];
extern unsigned char g_help_prompt_flags;
extern u8 g_saved_mission_flags[];
extern WeaponRow g_weapon_table_l14[];
extern int g_current_game_mode_l14 __attribute__((sda));
extern short g_weapon_wheel_slot_six_l14[] __attribute__((sda));
extern unsigned int g_frame_counter __attribute__((sda));
extern int g_current_map_index __attribute__((sda));

/* True once the gadget in slot 10 has reached level MAX. */
static inline int prisonGadgetUpgraded(int max)
{
    int level = g_weapon_table_l14[g_item_slot_to_record[ITEM_WRENCH]].level;
    return level >= max;
}

/* Shows help message MSG unless its history entry IDX says it was shown in the last 18 seconds. */
static inline void prisonHelpTimed(int msg, int idx)
{
    if (PAL_FRAMES(g_frame_counter) - g_subtitle_history[idx].last_time > 900 || !g_subtitle_history[idx].last_time)
        subtitle_request_voice_line(msg, idx);
    else if (g_subtitle_history[idx].last_time < PAL_FRAMES(g_frame_counter))
        g_subtitle_history[idx].last_time = PAL_FRAMES(g_frame_counter);
}

/* The first time only records history entry IDX as seen in this level; later times show MSG. */
static inline void prisonHelp(int msg, int idx)
{
    if (g_subtitle_history[idx].count) {
        prisonHelpTimed(msg, idx);
    } else {
        g_subtitle_history[idx].count++;
        if (g_subtitle_history[idx].last_time < PAL_FRAMES(g_frame_counter))
            g_subtitle_history[idx].last_time = PAL_FRAMES(g_frame_counter);
        g_subtitle_history[idx].level_mask = (g_subtitle_history[idx].level_mask | (1 << g_current_map_index)) | 0x80000000;
    }
}

/* help_prompt_update_pal, the PAL copy of help_prompt_update: the same C, where the help timers
   run on the 50 Hz scale and the gadget level comes from is_challenge_mode. */
void help_prompt_update_pal(Moby *obj)
{
    PrisonHelpState *st = obj->pvars;
    float vel[4] __attribute__((aligned(16)));
    int max_level = is_challenge_mode() ? 5 : 2;

    switch (obj->state) {
    case 0:
        obj->state_time = 0;
        obj->update_dist = 0xFF;
        if (st->target >= 0)
            st->moby = &g_moby_pool_start_l14[st->target];
        else
            st->moby = 0;
        if (!prisonGadgetUpgraded(max_level)) {
            if (st->moby)
                st->active = 1;
            else
                st->active = 0;
        } else {
            if (st->moby) {
                ((Moby *)st->moby)->flags |= MOBY_HIDDEN;
                st->moby[0x31] = 0;
            }
            st->active = 0;
        }
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (moby_enters_state(obj))
            st->count = 0;
        if (IsPointInCuboid(g_hero.motion.pos, st->zone[0])) {
            if (!prisonGadgetUpgraded(max_level))
                moby_set_state(obj, 2, -1);
        }
        if (st->active) {
            qcopy(vel, &g_zero_vector_l14);
            vel[1] -= 0.1f;
            moby_rotate_about_point(st->moby, vel, 0.05f, 0.0f, 0.0f);
        }
        break;
    case 2:
        if (moby_enters_state(obj))
            st->count = 0;
        if (g_current_game_mode_l14 != 2 && st->count >= 6) {
            weapon_set_level(10, max_level);
            gfx_run_screen_update_steps(2);
            if (st->moby) {
                ((Moby *)st->moby)->flags |= MOBY_HIDDEN;
                st->moby[0x31] = 0;
            }
            st->active = 0;
            moby_set_state(obj, 1, -1);
        }
        break;
    }

    if (IsPointInCuboid(g_hero.motion.pos, st->zone[1]) && !(g_help_prompt_flags & 2))
        prisonHelpTimed(TEXT_DOOR_NEEDS_MICRO_BOTS_HELP, 131);
    if (IsPointInCuboid(g_hero.motion.pos, st->zone[2])) {
        prisonHelp(TEXT_CATAPULT_HELP, 96);
        g_subtitle_history[97].count = 0xFFFF;
    }
    if (IsPointInCuboid(g_hero.motion.pos, st->zone[3]) && g_weapon_wheel_slot_six_l14[2])
        prisonHelp(TEXT_HAMMER_HELP, 97);
    if (IsPointInCuboid(g_hero.motion.pos, st->hintZone) && !MISSION_IS_DONE(st->row) &&
        g_subtitle_history[94].count < 2)
        prisonHelp(TEXT_FORCEFIELD_HELP, 94);
    st->count++;
}
