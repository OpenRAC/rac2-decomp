#include "common.h"
#include "structs/camera.h"
#include "structs/ship_item.h"
#include "game/gameplay.h"
#include "vector_math.h"

extern ShipItem g_ship_items_l05[];
extern int g_level_challenge_state_l05[];
extern CameraSystem g_camera_l05;
extern int hero_is_state_flag_set(void);
extern void ship_start_record_playback_pal(void *);
extern void hero_record_play_counters_pal(void);

/* Applies damage to the hero: absorbed by the armor slot first, the rest taken from health (PAL). */
void hero_apply_damage_pal(float amount)
{
    int slot,remaining,damage;
    int *state;
    int *initial;
    if (hero_is_state_flag_set()) amount *= 0.5f;
    damage = FloatToInt(amount);
    initial = g_level_challenge_state_l05;
    *(u16 *)((u8 *)initial+0x40) += damage;
    initial[0x80/4] = 1;
    slot = ship_item_get_owned_level(SHIP_ITEM_SHIELD);
    if (slot >= 0) {
        remaining = g_ship_items_l05[slot].ammo;
        remaining -= FloatToInt(amount);
        if (remaining <= 0) g_ship_items_l05[slot].ammo = 0;
        else { g_ship_items_l05[slot].ammo = remaining; return; }
        amount = IntToFloat(-remaining);
        if (amount == 0.0f) return;
    }
    state = g_level_challenge_state_l05;
    {
        *(u16 *)((u8 *)state+0x42) += FloatToInt(amount);
        state[0x28/4] -= FloatToInt(amount);
        if (state[0x28/4] <= 0) {
            state[0x88/4]++;
            state[0x28/4] = 0;
            if (*(s16 *)((char *)g_camera_l05.current+0x86) == 25) ship_start_record_playback_pal((char *)g_camera_l05.current);
            else hero_record_play_counters_pal();
        }
    }
    return;
}
