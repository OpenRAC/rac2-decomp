#include "common.h"
#include "enums/save_screen.h"
#include "enums/message_mode.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/camera.h"
#include "game/particles.h"
#include "game/moby.h"
#include "game/save.h"

extern unsigned int stub_return_zero_4_any(void);
extern u8 *build_resident_visibility_list(void);
extern u8 *g_moby_list_head_l00 __attribute__((sda));
extern void UpdateObjectPreviewSequence(void);
extern u32 g_save_menu_flags __attribute__((sda));
extern int g_level_game_mode __attribute__((sda));
extern u8 g_level_update_enable_flags[] __attribute__((sda));

/* Updates the level's mobies each frame: runs special ones, then hero, camera, particles and idle counters. */
void update_weapon_upgrade_frame_us2(void)
{
    u8 *head;
    Moby *object;
    short class_id;

    SetBackgroundColor(0, 0, 0);
    if (g_level_game_mode == GAME_MODE_PLAY && (g_save_menu_flags & SAVE_FLAG_CARD_REMOVED)) {
        if (game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, MESSAGE_MEMORY_CARD, 0, 0) == 0)
            return;
    }
    if (stub_return_zero_4_any() != 0)
        return;
    game_reset_frame_counters();
    UpdateSoundVoices();
    g_moby_list_head_l00 = head = build_resident_visibility_list();
    object = (Moby *)head;
    if (object != 0) {
        while (object != 0) {
            if ((signed char)object->state >= 0) {
                class_id = object->oclass;
                if (class_id == 0xDC1 /* moby class 3521 */) {
                    object->update(object);
                    if ((object->flags & MOBY_NO_BOUNDS) == 0)
                        refresh_moby_spatial_bounds(object);
                } else if (class_id == MOBY_CLASS_SYNTHENOID || class_id == MOBY_CLASS_KILONOID
                           || class_id == 0x259 /* moby class 601 */
                           || class_id == MOBY_CLASS_SHIELD_CHARGER || class_id == MOBY_CLASS_TESLA_BARRIER) {
                    MobyAnimAdvance(object);
                    refresh_moby_spatial_bounds(object);
                }
            }
            object = object->next;
        }
    }
    if (g_level_update_enable_flags[0])
        hero_update_frame_2_l00();
    if (g_level_update_enable_flags[1])
        cam_update_state();
    UpdateObjectPreviewSequence();
    part_update_all();
    game_update_idle_frame_counters();
}
