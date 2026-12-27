#include "common.h"
#include "enums/text_id_pal.h"
#include "game/audio.h"
#include "enums/level.h"
/* one_shot_trigger_update_pal, the PAL copy of one_shot_trigger_update: the same C with the callee is PAL's
   msg_box_show_short_text_id_pal. */

extern int g_destroyed_target_count __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern unsigned char g_skill_point_moving_violation __attribute__((nosda));
extern int g_scene_trigger_flag_l02 __attribute__((sda));

extern void msg_box_show_short_text_id_pal(int, int);

struct TriggerState {
    unsigned char pad00[0x20];
    unsigned char initialized;
    unsigned char pad21[15];
    unsigned char state;
};

/* Fires the one-time reward once enough targets are destroyed on map 16. */
void one_shot_trigger_update_pal(struct TriggerState *self) {
    if (self->initialized == 0) {
        self->state = 0xFF;
        self->initialized = 1;
    }
    if (g_destroyed_target_count < 14)
        return;
    if (g_current_map_index != LEVEL_SNIVELAK)
        return;
    if (g_skill_point_moving_violation != 0)
        return;
    g_skill_point_moving_violation = 1;
    snd_play_from_global_bank(1, 0, 0);
    msg_box_show_short_text_id_pal(TEXT_YOU_GOT_A_SKILL_POINT, -1);
    g_scene_trigger_flag_l02 = 1;
}
