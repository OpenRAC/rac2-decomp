#include "common.h"
#include "structs/ship_flight.h"
#include "structs/space_mission.h"
#include "structs/camera.h"
#include "structs/ship_item.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/system.h"

extern ShipItem g_ship_items_l05[];
extern SpaceMissionState g_space_mission_state_l05;
extern CameraSystem g_camera_l05;
extern void ship_start_record_playback_pal(void *);
extern void hero_record_play_counters_pal(void);

/* Applies damage to the hero: absorbed by the armor slot first, the rest taken from health (PAL). */
void hero_apply_damage_pal(float amount)
{
    int slot,remaining,damage;
    SpaceMissionState *state;
    SpaceMissionState *initial;
    if (ship_is_rolling()) amount *= 0.5f;
    damage = FloatToInt(amount);
    initial = &g_space_mission_state_l05;
    initial->damage += damage;
    initial->was_hit = 1;
    slot = ship_item_get_owned_level(SHIP_ITEM_SHIELD);
    if (slot >= 0) {
        remaining = g_ship_items_l05[slot].ammo;
        remaining -= FloatToInt(amount);
        if (remaining <= 0) g_ship_items_l05[slot].ammo = 0;
        else { g_ship_items_l05[slot].ammo = remaining; return; }
        amount = IntToFloat(-remaining);
        if (amount == 0.0f) return;
    }
    state = &g_space_mission_state_l05;
    {
        state->health_damage += FloatToInt(amount);
        state->health -= FloatToInt(amount);
        if (state->health <= 0) {
            state->crashes++;
            state->health = 0;
            if (g_camera_l05.current->id == CAMERA_ID_SHIP) ship_start_record_playback_pal(g_camera_l05.current);
            else hero_record_play_counters_pal();
        }
    }
    return;
}
