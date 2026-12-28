#include "common.h"
#include "enums/save_screen.h"
#include "enums/message_mode.h"
#include "structs/collision.h"
#include "units.h"
#include "enums/game_mode.h"
#include "structs/world_quad.h"
#include "pvars/aranos_projectile_falling.h"
#include "pvars/miniturret.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/save.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/hero.h"
#include "game/text.h"
#include "game/ui.h"
#include "pvars/animated_point_light.h"
#include "structs/camera.h"
#include "globals/big_explosion_table_a.h"
#include "globals/extra_reset_entry.h"
#include "globals/moby_pool_entries.h"
#include "structs/pulse_kind.h"

extern void level_update_frame_kr(void);

/* Returns the weapon table record that belongs to item 12. */
static inline WeaponRow *V1306Current(void) { return (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[ITEM_BOMB_GLOVE]].is_weapon; }

/* Does nothing. */
void stub_nop_3_l00_kr(void)
{
}

/* The empty method this call reaches sits in a different copy in each level
 * (the catalogue splits the identical bodies), so the callee takes a ref_ name:
 * its value is read from the retail bytes at every place. */
extern unsigned int stub_return_zero_4_any(void);

extern u8 *build_resident_visibility_list(void);

extern u8 *g_moby_list_head_l00 __attribute__((sda));

extern void UpdateObjectPreviewSequence_kr(void);

extern void part_update_all(void);

extern u32 g_save_menu_flags __attribute__((sda));

/* The level's own data: each place resolves its own value from the retail
 * bytes. The two adjacent flags stay one array so both sites keep the retail's
 * in-place absolute load, which the sda attribute selects. */
extern int g_level_game_mode __attribute__((sda));

extern u8 g_level_update_enable_flags[] __attribute__((sda));

/* Runs one frame of the level's update: walks the moby list, updates class 0xDC1 and a few
   gadget-related classes itself, then updates the hero, camera, preview, particles and idle
   counters. Returns early if a flagged save request cannot start yet. */
void update_weapon_upgrade_frame_kr(void)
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
        level_update_frame_kr();
    if (g_level_update_enable_flags[1])
        cam_update_state();
    UpdateObjectPreviewSequence_kr();
    part_update_all();
    game_update_idle_frame_counters();
}

extern unsigned char g_has_box_breaker __attribute__((sda));

extern int moby_is_ammo(char *object);

extern int pickup_check_stock_increase_kr(char *value);

/* Walk the level's node list from g_moby_list_head_l00: each node's own measure is
 * compared with the limit (2.7, or 10.0 when g_has_box_breaker is set); a node of kind
 * 0x13 is then handed to pickup_start_fly_to_target, any other node to its own handler. A mode
 * of 0xFE or 0xFD, or a null next pointer, ends the walk. */
/* Looks for a nearby object to act on and stops after the first one that responds. */
void moby_trigger_nearby_response_kr(Moby *object)
{
    Moby *node;
    float limit;
    float step;
    float value;
    int mode;
    int result;
    PulseColorClass *kind;

    limit = 2.7f;
    if (g_has_box_breaker != 0)
        limit = 10.0f;
    node = (Moby *)g_moby_list_head_l00;
    if (node == 0)
        return;
    step = DEG(1);
    while (1) {
        mode = node->state;
        if (mode == 0xFE)
            return;
        if (mode == 0xFD)
            return;
        if (node != 0 && (kind = node->pclass) != 0 && kind->type == 0x13) {
            value = fast_vec_dist((char *)node + 0x10, object->position);
            if (value < limit) {
                value = math_random_float_range(-30.0f, 30.0f);
                result = pickup_start_fly_to_target(node, g_hero.moby, value * step, 0.0f);
            } else {
                node = node->next;
                goto next;
            }
        } else {
            if (moby_is_ammo((char *)node) == 0) {
                node = node->next;
                goto next;
            }
            value = fast_vec_dist((char *)node + 0x10, object->position);
            if (value < limit) {
                result = pickup_check_stock_increase_kr((char *)node);
            } else {
                node = node->next;
                goto next;
            }
        }
        if (result != 0)
            return;
        node = node->next;
next:
        /* The walk's end test: the goto above reaches it with the next pointer
         * already loaded, which is the shape retail's code has. */
        if (node == 0)
            return;
    }
}
