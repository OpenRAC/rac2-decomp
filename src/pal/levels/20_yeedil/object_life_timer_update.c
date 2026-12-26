#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilObjectLifeVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 left;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ u8 pad_26[0x3A];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 pad_64[0x1C];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ u8 pad_84[0x10C];
    /* 0x190 */ s32 unk_190;
} YeedilObjectLifeVars;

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
    YeedilObjectLifeVars *state = obj->pvars;
    float zero;
    float step;
    float left;

    if (obj->state == 0) {
        if (state->left == 0.0f) {
            state->unk_24 = 0x1E;
            state->left = 30.0f;
        }
        moby_change_class_from_tables(obj, 0xCBC);
        obj->draw_dist = 0xFF;
        obj->flags &= ~MOBY_NO_BOUNDS;
        obj->scale = obj->pclass->scale * g_object_life_timer_scale;
        state->unk_190 = 1;
        obj->collision = 0;
        obj->flags = (obj->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby_set_state(obj, 1, -1);
    }
    zero = 0.0f;
    weapon_select_aim_target(obj, state->unk_80, 0, zero, zero, 0);
    if (state->unk_60 == 0)
        state->unk_60 = g_pHeroMoby[0];
    step = moby_update_aim_target_strength_pal(obj, moby_get_hit(obj, 0x10000, 0));
    left = state->left - step;
    state->left = left;
    if (left <= zero)
        moby_set_state(obj, 5, -1);
    if (5.0f <= step)
        moby_set_state(obj, 4, -1);
    obj->hit_slot = MOBY_NO_HIT;
}
