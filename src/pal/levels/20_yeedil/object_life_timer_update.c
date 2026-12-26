#include "include_asm.h"

#include "common.h"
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
    char *state = obj->pvars;
    float zero;
    float step;
    float left;

    if (obj->state == 0) {
        if (*(f32 *)(state + 0x20) == 0.0f) {
            *(u16 *)(state + 0x24) = 0x1E;
            *(f32 *)(state + 0x20) = 30.0f;
        }
        moby_change_class_from_tables(obj, 0xCBC);
        obj->draw_dist = 0xFF;
        obj->flags &= 0xFFFB;
        obj->scale = *(f32 *)(obj->pclass + 0x24) * g_object_life_timer_scale;
        *(int *)(state + 0x190) = 1;
        obj->collision = 0;
        obj->flags = (obj->flags | 0x41) & 0xEFFF;
        moby_set_state(obj, 1, -1);
    }
    zero = 0.0f;
    weapon_select_aim_target(obj, *(int *)(state + 0x80), 0, zero, zero, 0);
    if (*(int *)(state + 0x60) == 0)
        *(int *)(state + 0x60) = g_pHeroMoby[0];
    step = moby_update_aim_target_strength_pal(obj, moby_get_hit(obj, 0x10000, 0));
    left = *(f32 *)(state + 0x20) - step;
    *(f32 *)(state + 0x20) = left;
    if (left <= zero)
        moby_set_state(obj, 5, -1);
    if (5.0f <= step)
        moby_set_state(obj, 4, -1);
    obj->hit_slot = 0xFF;
}
