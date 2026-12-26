#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"

/* Select one of three measured pointer slots for the requested kind. */




/* The scaling index is a signed halfword at player-stats offset 0x18. */
extern s32 g_player_stats[] __attribute__((sda));
/* Five damage multipliers copied into a local lookup table. */
typedef struct {
    f32 scale[5];
} PlayerDamageScale;
extern PlayerDamageScale g_player_damage_scale;

extern f32 IntToFloat(int value);
extern int FloatToInt(f32 value);
extern void module_l00_call_handler_with_arg_4(int argument);

/* Return the complete supplied unsigned-long 64-bit value unchanged. */
/* Target: FUN_003427B0 — identity function returning its first argument */
/* Disassembly: jr ra; move v0,a0 (MIPS delay slot) */
/* Compiled with: -O2 -G0 -ffunction-sections */

unsigned long math_l00_return_argument(unsigned long value)
{
  return value;
}

/* Subtract scaled damage, clamp health to zero, and notify the registered handler. */
void AdjustPlayerHealth(int amount)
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
    module_l00_call_handler_with_arg_4(360);
}

/* select primary pointer forkind0/2/3/4/5, secondary for1,tertiary for6; otherwiseNULL */
void *attachment_get_owner_by_kind(int kind)
{
    if (kind == 0 || kind == 2 || kind == 3 || kind == 4 || kind == 5)
        return g_hero.moby;
    if (kind == 1)
        return g_hero.items[3].moby2;
    if (kind == 6)
        return g_hero.items[0].moby;
    return 0;
}

