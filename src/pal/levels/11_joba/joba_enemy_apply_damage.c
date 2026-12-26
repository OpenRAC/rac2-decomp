#include "include_asm.h"

#include "common.h"
#include "pvars/arachnoid.h"
#include "pvars/sliding_gate.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void moby_set_state(u8 *arg0, s32 arg1, s32 arg2);


extern u8 *moby_get_hit(s32 arg0, s32 arg1, s32 arg2);

extern f32 moby_update_aim_target_strength(u8 *arg0, u8 *arg1);

extern void gfx_start_color_fade(u8 *arg0, u8 *arg1);

/* The prototype returns a value: that keeps $v0 busy after the call, as the retail has it. */
extern s32 part_spawn_damage_debris(u8 *arg0, u8 *arg1, u8 *arg2);

extern s32 weapon_select_aim_target(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5);

extern void joba_enemy_reset(u8 *arg0);

/* The 7.0 the timed effect is compared against, reached through $gp. */
extern f32 g_joba_damage_threshold __attribute__((sda));

extern s32 g_enemy_damage_accum[];

/* Runs the object's timer down, keeps the shared step counter in step with it, and retires
   the object when the timed effect is over. */
/* Applies damage to the enemy, adds to a score counter, and removes the enemy when it runs
   out of health. */
void joba_enemy_apply_damage_pal(u8 *moby_arg) {
    Moby *moby = moby_arg;
    ArachnoidVars *vars;
    u8 *attacker;
    u8 *hit_info;
    u32 table_offset;
    f32 damage;

    if (moby->state == 0) {
        return;
    }
    vars = moby->pvars;
    attacker = moby_get_hit(moby, 0x10000, 0);
    damage = moby_update_aim_target_strength(moby, attacker);
    if (attacker != 0) {
        if (moby->state >= 3) {
            vars->info.health = vars->info.health - damage;
            /* The index is a byte offset into the table: keeping it in a variable leaves
               the constant out of the symbol's address, as the retail has it. */
            table_offset = vars->info.hit_kind * 4 + 0xE0;
            *(s32 *)((u8 *)g_enemy_damage_accum + table_offset) += (s32)(damage * 32.0f);
            if (*(f32 *)(attacker + 0x2C) != 0.0f) {
                hit_info = ((u8 *)&vars->hit_info);
                gfx_start_color_fade(moby, hit_info);
                if (*(f32 *)(attacker + 0x2C) >= g_joba_damage_threshold || vars->info.health <= 0.0f) {
                    gfx_start_color_fade(moby, hit_info);
                    moby_set_state(moby, 8, -1);
                }
            }
        }
    }
    moby->hit_slot = MOBY_NO_HIT;
    part_spawn_damage_debris(moby, vars->parts.thresholds, &vars->info.health);
    if (moby->state >= 2 && vars->info.morph == 2) {
        *(s32 *)&vars->info.health = 0;
        joba_enemy_reset(moby);
    }
    vars->has_aim = weapon_select_aim_target(moby, vars->aim_target, 0, 0, 200.0f, 200.0f);
}

/* Arms the object's two state records through two callbacks and the class setup, then, when
   the twin record is clear, starts the 0x2A0 animation. */


/* Places the measured point on the state's three vertices, then walks them: each one gets
   its angle to the shared origin and the class call its identifier names. */
