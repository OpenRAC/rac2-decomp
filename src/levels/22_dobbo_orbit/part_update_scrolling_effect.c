#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DobboPartVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 phase;
    /* 0x18 */ f32 unk_18;
} DobboPartVars;

typedef int TI128 __attribute__((mode(TI)));

extern float g_scroll_effect_size __attribute__((sda));

extern u32 g_scroll_effect_id_a __attribute__((sda));

extern u32 g_scroll_effect_id_b __attribute__((sda));

extern u32 g_scroll_effect_id_c __attribute__((sda));

extern u32 g_scroll_burst_type_a __attribute__((sda));

extern s32 g_scroll_burst_count_a __attribute__((sda));

extern u32 g_scroll_burst_type_b __attribute__((sda));

extern s32 g_scroll_burst_count_b __attribute__((sda));

extern u32 g_scroll_burst_type_c __attribute__((sda));

extern s32 g_scroll_burst_count_c __attribute__((sda));

extern float func_002F3BC8(void *);

extern float func_0031FDE8(void);

extern void func_002F2BB8(void *, s32, u32, s32, float, float, float);

extern void func_002F2990(void *, void *, s32, u32, s32, s32, float, float, float);

/* scrolls the effect's phase, spawns three particles around it, and once the phase passes the
   limit emits three more through the shared emitter with the local direction {0, 0, 0, 1} */
void part_update_scrolling_effect(Moby *obj) {
    float direction[4];
    DobboPartVars *vars = obj->pvars;
    float phase;
    float phase_step;
    float size;

    *(TI128 *)direction = 0;
    direction[3] = 1.0f;
    phase = vars->phase - 0.1f;
    vars->phase = phase;
    if (phase <= -8.0f) {
        vars->phase = phase + 8.0f;
    }
    phase_step = func_002F3BC8(vars);
    size = g_scroll_effect_size * 0.2f;
    vars->unk_18 = vars->unk_18 + phase_step;
    func_002F2BB8(obj->position, 0x31, g_scroll_effect_id_a, 1, size, 0.0f, func_0031FDE8());
    func_002F2BB8(obj->position, 0x31, g_scroll_effect_id_b, 1, g_scroll_effect_size * 0.1f, 0.0f, func_0031FDE8());
    func_002F2BB8(obj->position, 0x2F, g_scroll_effect_id_c, 1, g_scroll_effect_size * 0.05f, 0.0f, func_0031FDE8());
    if (vars->unk_18 > 1.0f) {
        func_002F2990(obj, direction, 1, g_scroll_burst_type_a, g_scroll_burst_count_a, 0x17, g_scroll_effect_size * 0.02f,
                          g_scroll_effect_size * 0.4f, vars->phase);
        func_002F2990(obj, direction, 1, g_scroll_burst_type_b, g_scroll_burst_count_b, 0x17, g_scroll_effect_size * 0.07f,
                          g_scroll_effect_size * 0.4f, vars->phase);
        func_002F2990(obj, direction, 1, g_scroll_burst_type_c, g_scroll_burst_count_c, 0x17, g_scroll_effect_size * 0.07f,
                          g_scroll_effect_size * 0.4f, vars->phase);
    }
}
