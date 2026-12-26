#include "include_asm.h"

#include "common.h"
#include "pvars/yeedil_enemy.h"
#include "structs/moby.h"

extern void moby_change_class_from_tables(void *, int);
extern void moby_set_state(void *, int, int);
extern s32 weapon_select_aim_target(void *, s32, s32, float, float, s32);
extern void *moby_get_hit(void *, int, int);
extern float moby_update_aim_target_strength_pal(void *, int);
extern const float g_object_life_timer_scale __attribute__((sda));
extern int g_pHeroMoby[];

/* A countdown object: set up once, then it drains its timer by the animation's step
   and changes state at the end of the count or on a long step. */
void object_life_timer_update_pal(Moby *obj)
{
    YeedilEnemyVars *state = obj->pvars;
    float zero;
    float step;
    float left;

    if (obj->state == 0) {
        if (state->info.health == 0.0f) {
            state->info.max_health = 0x1E;
            state->info.health = 30.0f;
        }
        moby_change_class_from_tables(obj, 0xCBC);
        obj->draw_dist = 0xFF;
        obj->flags &= ~MOBY_NO_BOUNDS;
        obj->scale = obj->pclass->scale * g_object_life_timer_scale;
        state->turn_side = 1;
        obj->collision = 0;
        obj->flags = (obj->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby_set_state(obj, 1, -1);
    }
    zero = 0.0f;
    weapon_select_aim_target(obj, state->aim_target, 0, zero, zero, 0);
    if ((s32)state->aim.moby == 0)
        *(s32 *)&state->aim.moby = g_pHeroMoby[0];
    step = moby_update_aim_target_strength_pal(obj, moby_get_hit(obj, 0x10000, 0));
    left = state->info.health - step;
    state->info.health = left;
    if (left <= zero)
        moby_set_state(obj, 5, -1);
    if (5.0f <= step)
        moby_set_state(obj, 4, -1);
    obj->hit_slot = MOBY_NO_HIT;
}
