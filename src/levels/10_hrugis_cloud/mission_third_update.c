#include "common.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/text.h"
#include "moby_classes.h"

extern int g_mission_initialized __attribute__((sda));
extern int g_player_view_mode_l10 __attribute__((section(".data")));
extern void cloud_destroy_leftover_objects(void);
extern void cloud_spawn_objects(int, void *);
extern void hrugis_finish_mission_reward(void *, int);

/* Mission controller for the third challenge: sets up on the first frame, then ends the round
   once every class 3982 target is gone. */
void mission_third_update(void *object)
{
    unsigned char **entries;
    int i, count;

    if (!g_mission_initialized) {
        g_player_view_mode_l10 = 0;
        g_mission_initialized = 1;
        music_Unpause();
        space_reset_enemy_kinds();
        space_set_no_enemies(0);
        entries = space_get_enemy_kinds();
        count = level_get_saved_value();
        for (i = 0; i < count; i++) {
            if (((Moby *)entries[i])->oclass == MOBY_CLASS_MISSION_TARGET_SHIP)
                space_spawn_enemy_group(entries[i], 1);
        }
        cloud_destroy_leftover_objects();
        cloud_spawn_objects(0x32, (void *)0xC);
    }
    if (!space_count_active_in_group(space_find_enemy_kind(MOBY_CLASS_MISSION_TARGET_SHIP)))
        hrugis_finish_mission_reward(object, 2);
}
