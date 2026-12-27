#include "common.h"
#include "enums/save_screen.h"
#include "enums/message_mode.h"
#include "enums/game_mode.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/audio.h"
#include "game/particles.h"
#include "game/save.h"
#include "structs/moby.h"

extern unsigned int g_save_menu_flags __attribute__((sda));
extern int g_level_game_mode __attribute__((sda));
extern Moby *g_level_update_object __attribute__((sda));
extern void level_count_active_records(void);
extern unsigned int stub_return_zero_4_any_3(void);
extern void subtitle_update_state_machine(void);

/* Runs the level's tick chain once: the three-argument engine reset, a gate on the resident
 * word and the boot flag, then the subsystem updates and the resident object's callback. */
void update_puzzle_frame_pal(void)
{
    Moby *object;

    SetBackgroundColor(0, 0, 0);
    if (g_level_game_mode == GAME_MODE_PLAY && (g_save_menu_flags & SAVE_FLAG_CARD_REMOVED)) {
        if (game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_MEMORY_CARD, 0, 0) == 0)
            return;
    }
    if (stub_return_zero_4_any_3() != 0)
        return;
    game_reset_frame_counters();
    UpdateSoundVoices();
    part_update_all();
    level_count_active_records();
    object = g_level_update_object;
    object->update(object);
    game_update_idle_frame_counters();
    subtitle_update_state_machine();
}
