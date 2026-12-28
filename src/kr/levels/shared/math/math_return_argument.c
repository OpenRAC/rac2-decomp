#include "common.h"
#include "globals/player_stats.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "globals/player_damage_scale.h"

extern void ui_show_meter_l00_kr(int argument);

/* The scaling index is a signed halfword at player-stats offset 0x18. */
extern PlayerStats g_player_stats __attribute__((sda));
extern PlayerDamageScale g_player_damage_scale;

/* Subtract scaled damage, clamp health to zero, and notify the registered handler. */
void AdjustPlayerHealth_kr(int amount)
{
    u8 mode;
    int level;
    int damage;
    PlayerDamageScale scale;

    if (amount == 0)
        return;
    damage = amount;
    mode = g_hero.vehicle_mode;
    if (mode == HERO_AS_RATCHET && amount > 0) {
        level = g_player_stats.armor;
        level = level < 5 ? level : 4;
        level = level > -1 ? level : 0;
        scale = g_player_damage_scale;
        damage = FloatToInt(IntToFloat(amount) * scale.scale[level] + 0.5f);
        damage = damage > mode ? damage : 1;
    }
    g_hero.health.hp -= damage;
    if (g_hero.health.hp < 0)
        g_hero.health.hp = 0;
    ui_show_meter_l00_kr(360);
}
