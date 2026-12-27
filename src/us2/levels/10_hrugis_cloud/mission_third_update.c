#include "common.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/text.h"
#include "moby_classes.h"
#include "globals/gate_first.h"
/* mission_third_update_us2, the v2.00 copy of mission_third_update: the same C, plus destroying the two
 * path markers gate_course_update_us2 may have left behind. Its own unit for -G8. */

extern int g_mission_initialized __attribute__((sda));
extern GateFirst *g_gate_first __attribute__((sda)), *g_gate_second __attribute__((sda));
extern int g_player_view_mode_l10 __attribute__((section(".data")));
extern void cloud_destroy_leftover_objects(void);
extern void cloud_spawn_objects(int, void *);
extern void hrugis_finish_mission_reward_us2(void *, int);

void mission_third_update_us2(void *object)
{
    unsigned char **entries;
    int i, count;

    if (!g_mission_initialized) {
        g_player_view_mode_l10 = 0;
        g_mission_initialized = 1;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        entries = level_get_object_list();
        count = level_get_saved_value();
        for (i = 0; i < count; i++) {
            if (*(short *)(entries[i] + 0xAA) == 0xF8E)
                entry_spawn_list_objects_with_flag(entries[i], 1);
        }
        cloud_destroy_leftover_objects();
        cloud_spawn_objects(0x32, (void *)0xC);
        if (g_gate_first && g_gate_first->flags) {
            DeleteMoby(g_gate_first);
            g_gate_first = 0;
        }
        if (g_gate_second && g_gate_second->flags) {
            DeleteMoby(g_gate_second);
            g_gate_second = 0;
        }
    }
    if (!list_count_ready_objects(level_find_object_by_class_id(MOBY_CLASS_MISSION_TARGET_SHIP)))
        hrugis_finish_mission_reward_us2(object, 2);
}
