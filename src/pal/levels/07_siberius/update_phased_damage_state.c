#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern u8 g_moby_update_inhibit_flag[] __attribute__((sda));
extern s32 g_boss_counter __attribute__((sda));
extern s32 g_boss_active_flag __attribute__((sda));
extern f32 g_boss_default_param __attribute__((sda));
extern s32 g_boss_hit_counters[] NOT_SDA;
extern void moby_set_state(void *, s32, s32);
extern void DeleteMoby(void *);
extern void moby_init_child_from_parent(void *, void *);
extern s32 FloatToInt(f32);
extern f32 math_interpolate_between_limits(s32, s32, f32, f32);
extern void boss_reset_with_children(void *);
extern void *moby_get_hit(void *, u32, s32);
extern f32 moby_update_aim_target_strength_pal(void *, void *);
extern void gfx_start_color_fade_pal(void *, void *, s32);
extern f32 ApproachValue(f32 *, f32, f32);
extern s32 weapon_select_aim_target(void *, s32, void *, s32, f32, f32);

/* Updates a Siberius enemy that has several health stages. It spawns two attached parts when it starts, takes damage, and switches animation each time a stage is lost. */
void UpdatePhasedDamageState_pal(Moby *moby)
{
    u8 *vars = moby->pvars;
    u8 *child;
    f32 damage, scale;

    if (moby->state == 0) {
        if (g_moby_update_inhibit_flag[0]) {
            moby_set_state(moby, 1, 2);
            DeleteMoby(moby);
            return;
        }
        vars[0x48] = FloatToInt(30.0f);
        vars[0x4A] = FloatToInt(11.2f);
        vars[0x2E] = 1;
        moby->update_dist = 255;
        child = CreateMoby(0xD41);
        if (child) {
            moby_init_child_from_parent(child, moby);
            *(u16 *)(child + 0x34) |= 0x400;
            *(u8 **)(vars + 0x410) = child;
        }
        child = CreateMoby(0xD45);
        if (child) {
            moby_init_child_from_parent(child, moby);
            *(u8 **)(vars + 0x414) = child;
            *(u16 *)(child + 0x34) |= 0x100;
        }
        if (*(s16 *)(vars + 0x24) == 0) {
            *(s16 *)(vars + 0x24) = 100;
            *(f32 *)(vars + 0x20) = 100.0f;
        } else {
            scale = 1.0f - math_interpolate_between_limits(5, 20, 0.0f, 0.5f);
            *(s16 *)(vars + 0x24) = FloatToInt(scale * (f32)*(s16 *)(vars + 0x24));
            *(f32 *)(vars + 0x20) *= scale;
        }
        {
            s32 active = g_boss_active_flag;

            *(s16 *)((u8 *)moby->pclass + 0x46) = 5;
            moby->flags |= 0x5000;
            if (active)
                g_boss_counter++;
        }
        g_boss_active_flag = 0;
        moby_set_state(moby, 1, 2);
        boss_reset_with_children(moby);
    }
    *(f32 *)(vars + 0x30) = g_boss_default_param;
    damage = moby_update_aim_target_strength_pal(moby, moby_get_hit(moby, 0x10000, 0));
    if ((*(s32 *)(vars + 0x420) >= 3 || (u32)(moby->state - 10) >= 5) &&
        (damage != 0.0f || vars[0x2E] == 2)) {
        s32 amount = (s32)(damage * 32.0f);

        g_boss_hit_counters[vars[0x37]] += amount;
        vars[0x167] = 150;
        gfx_start_color_fade_pal(moby, vars + 0x160, amount);
        if (*(s32 *)(vars + 0x420) < 2)
            ApproachValue((f32 *)(vars + 0x20), *(f32 *)(vars + 0x430), damage);
        else
            ApproachValue((f32 *)(vars + 0x20), 0.0f, damage);
        if (vars[0x2E] == 2) {
            if ((f32)*(s32 *)(vars + 0x420) <= 1.0f)
                *(f32 *)(vars + 0x20) = *(f32 *)(vars + 0x430);
            else
                *(f32 *)(vars + 0x20) = 0.0f;
        }
        if (*(f32 *)(vars + 0x20) <= *(f32 *)(vars + 0x430)) {
            *(f32 *)(vars + 0x430) = (f32)*(s16 *)(vars + 0x24) - (f32)*(s16 *)(vars + 0x24) *
                ((f32)(*(s32 *)(vars + 0x420) + 2) * 0.16694492f);
            (*(s32 *)(vars + 0x420))++;
            *(s32 *)(vars + 0x458) = FloatToInt(math_interpolate_between_limits(3, 7, 1.0f, 4.0f));
            if (*(f32 *)(vars + 0x20) - 1.0f < *(f32 *)(vars + 0x430))
                *(f32 *)(vars + 0x430) = *(f32 *)(vars + 0x20) - 1.0f;
            if (*(f32 *)(vars + 0x430) < 0.0f)
                *(f32 *)(vars + 0x430) = 0.0f;
            if (moby->behavior == 0)
                moby_set_state(moby, 10, -1);
            else
                moby_set_state(moby, 12, -1);
        }
    }
    moby->hit_slot = 255;
    vars[0x2E] = 1;
    if (moby->behavior == 0)
        weapon_select_aim_target(moby, -1, &g_hero.motion, 0, 16.0f, 4.0f);
    else
        weapon_select_aim_target(moby, *(s32 *)(vars + 0x188), 0, 0, 0.0f, 0.0f);
}
