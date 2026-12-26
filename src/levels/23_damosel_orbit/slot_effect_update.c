#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SlotEffectVars {
    /* 0x00 */ u8 pad_00[0x3C];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ f32 unk_40;
} SlotEffectVars;

extern float g_slot_effect_scale_table[] __attribute__((sda));
extern int g_slot_effect_alpha_table[] __attribute__((sda));
extern int g_slot_effect_in_use[] __attribute__((sda));
extern float g_active_slot_effect_count __attribute__((sda));
extern char g_camera_l23_position[];
extern float fast_vec_dist(void *, void *);
extern int FastDecTimer(void *);
extern void DeleteMoby(void *);
extern void gfx_add_draw_callback_second(void *, void *);
extern void DrawExpandingBillboardEffect(void *);

/* Per-frame update of an effect object. It picks its strength from the distance to the
   camera and removes itself when it is done. */
void slot_effect_update(Moby *object)
{
    SlotEffectVars *state = object->pvars;

    if (!object->state) {
        g_slot_effect_scale_table[state->unk_3C] = 0.01f;
        g_slot_effect_alpha_table[state->unk_3C] = 0xFF;
        object->state = 1;
        if (fast_vec_dist(object->position, g_camera_l23_position) > 200.0f)
            state->unk_40 = 4.0f;
        else if (fast_vec_dist(object->position, g_camera_l23_position) > 100.0f)
            state->unk_40 = 2.0f;
        else if (fast_vec_dist(object->position, g_camera_l23_position) > 25.0f)
            state->unk_40 = 1.0f;
        else if (fast_vec_dist(object->position, g_camera_l23_position) > 0.0f)
            state->unk_40 = 0.5f;
    }
    if (!FastDecTimer(state)) {
        FastDecTimer((char *)state + 4);
        gfx_add_draw_callback_second(DrawExpandingBillboardEffect, object);
    } else {
        g_slot_effect_in_use[state->unk_3C] = 0;
        g_active_slot_effect_count -= 1.0f;
        DeleteMoby(object);
    }
}

