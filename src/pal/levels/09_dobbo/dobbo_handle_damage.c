#include "common.h"

#include "pvars/beam_link_emitter.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"

extern void sub_object_arm_defaults(void);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern f32 moby_update_aim_target_strength_pal(void *, s32);
extern void gfx_start_color_fade_pal(void *, void *);
extern void gfx_update_color_fade_pal(void *, void *);
extern int weapon_select_aim_target(void *, s32, s32, s32, f32, f32);

void dobbo_handle_damage_pal(Moby *moby) {
    BeamLinkEmitterVars *vars;
    s32 hit_damage;
    s32 hit_result;
    s32 can_take_hit ;
    void *color_fade;
    f32 new_health;
    f32 damage;

    vars = moby->pvars;
    if (moby->behavior == 0) {
        color_fade = (u8 *)vars + 0x70;
        sub_object_arm_defaults();
    } else {
        color_fade = (u8 *)vars + 0x70;
        hit_damage = 0;
        hit_result = moby_get_hit(moby, 0x10000, 0);
        can_take_hit = vars->info.hit_timer < 1;
        hit_damage = can_take_hit ? hit_result : hit_damage;
        damage = moby_update_aim_target_strength_pal(moby, hit_damage);
        if (hit_damage != 0) {
            if (damage > 0.0f) {
                new_health = vars->info.health - damage;
                vars->info.health = new_health;
                if (new_health <= 0.0f) {
                    moby_set_state(moby, BEAM_EMITTER_EXPLODES, 4);
                } else {
                    vars->unk_77 = (s8)(FloatToInt(damage * 20.0f) + 0x64);
                    gfx_start_color_fade_pal(moby, color_fade);
                    if (moby->next_seq != 4) {
                        anim_start_blended_pal(moby, 4, 0, 1);
                    }
                    moby_set_state(moby, BEAM_EMITTER_IS_HIT, -1);
                }
            }
        }
        moby->hit_slot = MOBY_NO_HIT;
    }
    gfx_update_color_fade_pal(moby, color_fade);
    weapon_select_aim_target(moby, vars->color, 0, 0, 0.0f, 0.0f);
}
