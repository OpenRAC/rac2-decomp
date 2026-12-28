#include "common.h"
#include "enums/text_id_jp.h"
#include "game/audio.h"
#include "game/moby.h"
#include "enums/level.h"

extern void msg_box_show_short_text_id_jp(int first, int second);

extern int g_destroyed_target_count __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern unsigned char g_skill_point_moving_violation __attribute__((nosda));
extern int g_scene_trigger_flag_l02 __attribute__((sda));

struct TriggerState {
    unsigned char pad00[0x20];
    unsigned char initialized;
    unsigned char pad21[15];
    unsigned char state;
};

/* Update for the moby class 4810 trigger. Once the level counter is high enough in the right level, it sets a story flag and plays the one-time event. */
void one_shot_trigger_update_jp(struct TriggerState *self) {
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
    msg_box_show_short_text_id_jp(TEXT_YOU_GOT_A_SKILL_POINT, -1);
    g_scene_trigger_flag_l02 = 1;
}
