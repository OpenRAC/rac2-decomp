#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"

extern s32 g_player_stats[] __attribute__((sda));
typedef struct {
    f32 scale[5];
} PlayerDamageScale;
extern PlayerDamageScale g_player_damage_scale;
extern f32 IntToFloat(int value);
extern int FloatToInt(f32 value);
extern void module_l00_call_handler_with_arg_4_us2(int argument);

/* Subtract scaled damage, clamp health to zero, and notify the registered handler. */
void AdjustPlayerHealth_us2(int amount)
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
        level = *(s16 *)((u8 *)g_player_stats + 0x18);
        level = level < 5 ? level : 4;
        level = level > -1 ? level : 0;
        scale = g_player_damage_scale;
        damage = FloatToInt(IntToFloat(amount) * scale.scale[level] + 0.5f);
        damage = damage > mode ? damage : 1;
    }
    g_hero.health.hp -= damage;
    if (g_hero.health.hp < 0)
        g_hero.health.hp = 0;
    module_l00_call_handler_with_arg_4_us2(360);
}

