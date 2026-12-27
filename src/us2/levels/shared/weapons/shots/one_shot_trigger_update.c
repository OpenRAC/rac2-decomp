#include "common.h"
#include "enums/text_id_us2.h"
#include "game/audio.h"
#include "enums/level.h"
/* one_shot_trigger_update_us2, the USA v2.00 copy of one_shot_trigger_update: the same C, where rename msg_box_show_short_text_id becomes msg_box_show_short_text_id_us2. */

/* One-shot trigger: on the first update it marks the object initialised; once the level's
   counter reaches 14 while the current level (0x1A79F0) is 16, it sets the resident flag at
   0x1A7A6B, makes the two calls RAC2's other copies of this one-shot make, and sets 0x1A903C.
   Built with -mno-split-addresses: retail keeps the absolute loads and stores as assembler
   macros (stores through $at). The counter is small data, so the copy reorg places in the
   first branch's delay slot is gp-relative while the fall-through load stays absolute. */

extern int g_destroyed_target_count __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern unsigned char g_skill_point_moving_violation __attribute__((nosda));
extern int g_scene_trigger_flag_l02 __attribute__((sda));

extern void msg_box_show_short_text_id_us2(int, int);

struct TriggerState {
    unsigned char pad00[0x20];
    unsigned char initialized;
    unsigned char pad21[15];
    unsigned char state;
};

void one_shot_trigger_update_us2(struct TriggerState *self) {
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
    msg_box_show_short_text_id_us2(TEXT_YOU_GOT_A_SKILL_POINT, -1);
    g_scene_trigger_flag_l02 = 1;
}
