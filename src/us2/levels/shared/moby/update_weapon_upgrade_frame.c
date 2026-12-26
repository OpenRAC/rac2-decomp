#include "common.h"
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

extern unsigned int ref_L00_0036F480_00(void);
extern u8 *build_resident_visibility_list(void);
extern u8 *g_moby_l00_list_head __attribute__((sda));
extern void UpdateObjectPreviewSequence(void);
extern u32 g_save_menu_flags __attribute__((sda));
extern int g_level_game_mode __attribute__((sda));
extern u8 g_level_update_enable_flags[] __attribute__((sda));

/* Updates the level's mobies each frame: runs special ones, then hero, camera, particles and idle counters. */
void update_weapon_upgrade_frame_us2(void)
{
    u8 *head;
    Moby *object;
    short id;

    SetBackgroundColor(0, 0, 0);
    if (g_level_game_mode == GAME_MODE_PLAY && (g_save_menu_flags & 1)) {
        if (game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK, 1, 0, 0) == 0)
            return;
    }
    if (ref_L00_0036F480_00() != 0)
        return;
    game_reset_frame_counters();
    UpdateSoundVoices();
    g_moby_l00_list_head = head = build_resident_visibility_list();
    object = (Moby *)head;
    if (object != 0) {
        while (object != 0) {
            if ((signed char)object->state >= 0) {
                id = object->oclass;
                if (id == 0xDC1 /* moby class 3521 */) {
                    object->update(object);
                    if ((object->flags & 4) == 0)
                        refresh_moby_spatial_bounds(object);
                } else if (id == MOBY_CLASS_SYNTHENOID || id == MOBY_CLASS_KILONOID
                           || id == 0x259 /* moby class 601 */
                           || id == MOBY_CLASS_SHIELD_CHARGER || id == MOBY_CLASS_TESLA_BARRIER) {
                    MobyAnimAdvance((char *)object);
                    refresh_moby_spatial_bounds(object);
                }
            }
            object = object->next;
        }
    }
    if (g_level_update_enable_flags[0])
        hero_l00_update_frame_2();
    if (g_level_update_enable_flags[1])
        cam_update_state();
    UpdateObjectPreviewSequence();
    part_update_all();
    game_update_idle_frame_counters();
}
