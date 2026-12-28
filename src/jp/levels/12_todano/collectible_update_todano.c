#include "common.h"
#include "enums/item_id.h"
#include "enums/text_id_kr.h"
#include "kill_counts.h"
#include "units.h"
#include "structs/checkpoint.h"
#include "pvars/collectible_todano.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/ui.h"

extern void msg_box_show_short_text_id_jp(int first, int second);

extern CheckpointState g_level_checkpoint_l12;

extern void gfx_draw_sparkle_trail_to_hero(void *);
extern float g_collectible_angle_offset __attribute__((sda));
extern float g_collectible_spin_speed __attribute__((sda));
extern float g_collectible_tilt_x __attribute__((sda));
extern float g_collectible_tilt_y __attribute__((sda));
extern float g_todano_spin_degrees __attribute__((sda));
extern s32 g_current_map_index __attribute__((sda));
extern u8 g_collectible_angle_state_a[] MACRO_ADDR;
extern u8 g_collectible_angle_state_b[] MACRO_ADDR;
extern u8 g_moby_kill_counts[];
extern Moby *g_moby_pool_start_l12 MACRO_ADDR;

/* Each object has a three-bit counter in one half of a packed byte. */
#define OBJECT_COUNTERS(o) \
    (D_0019B4A8)[((s16)*(u16 *)((o) + 0xB2) >> 1) + (g_current_map_index << 10)]
#define INCREMENT_OBJECT_COUNTER(o) { \
    if (*(u16 *)((o) + 0xB2) & 1) { \
        if (((OBJECT_COUNTERS(o) >> 4) & 7) != 7) OBJECT_COUNTERS(o) += 16; \
    } else { \
        if ((OBJECT_COUNTERS(o) & 7) != 7) OBJECT_COUNTERS(o)++; \
    } \
}

/* Sets the object's rotation and bob from the level's tuning floats. An object whose packed
   counter is already set is removed; otherwise, once within 1.5 units of the target position,
   it plays its sound, bumps the counter and is removed. */
void collectible_update_todano_jp(Moby *object) {
    CollectibleTodanoVars *state = object->pvars;
    u16 flag_index;
    s32 counter_bits;

    if (object->state) return;
    object->rot[0] = g_collectible_tilt_x * DEG(1);
    object->rot[1] = g_collectible_tilt_y * DEG(1);
    object->rot[2] = g_todano_spin_degrees * DEG(1);
    moby_bob(object, g_collectible_angle_state_a, g_collectible_angle_state_b, g_collectible_angle_offset, g_collectible_spin_speed * DEG_PER_SEC(1), 0.0f);
    flag_index = (u16)object->uid;
    if (g_level_checkpoint_l12.mobys.gone[(s16)flag_index]) goto kill;
    counter_bits = (u8)KILL_COUNT_BYTE(flag_index);
    if (flag_index & 1) {
        if ((counter_bits >> 4) & 7) goto kill;
    } else if (counter_bits & 7) {
        DeleteMoby(object);
        return;
    }
    goto update;

kill:
    DeleteMoby(object);
    return;

update:
    gfx_draw_sparkle_trail_to_hero(object);
    if (vec_distance_xy(object->position, g_hero.motion.pos) < 1.5f) {
        msg_box_show_short_text_id_jp(TEXT_YOU_GOT_THE_SHEEPINATOR, 0x1F4);
        give_item(ITEM_SHEEPINATOR);
        moby_switch(&g_moby_pool_start_l12[state->linked_moby], 1);
        hero_equip_item(ITEM_SHEEPINATOR);
        INCREMENT_OBJECT_COUNTER((u8 *)object);
        DeleteMoby(object);
    }
}
