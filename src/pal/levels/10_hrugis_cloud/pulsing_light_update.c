/* func_PAL_L10_00423AA0, the PAL copy of func_L10_0041EC10: the same C with the per-frame phase
   step 2*pi/60 becomes 2*pi/50 (0.12566373f); the callee is PAL's func_PAL_L10_00423BE0, and the
   8-byte callback is catalogued in PAL as func_L00_00410D18. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PulsingL10LightUpdateVars {
    /* 0x00 */ u8 pad_00[0x264];
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ f32 phase;
} PulsingL10LightUpdateVars;

extern u32 *func_0037BA88(u8 *arg0);
extern f32 func_00335320(void);
extern u8 *func_0037B670();
extern void func_0037BC48(u8 *arg0, s32 a1, s32 a2, s32 a3);
extern s32 func_0037D390(u8 *arg0, s32 a1, s32 a2, s32 a3);
extern f32 func_00309120(f32 f12);

extern f32 func_00309B38(f32 f12, f32 f13);
extern u8 func_L10_00423780(void);
extern s32 FastTweenColor(s32 a0, s32 a1, f32 f12);
extern void moby_update_empty_alt(void);
extern void pulsing_light_draw_group_glows(u8 *arg0);
extern s32 g_current_map_index[] __attribute__((sda));

extern void pulsing_light_init_pal(u8 *arg0);

/* Pulsing light: sets itself up in state 0, then steps its glow phase each frame and tints itself with it (PAL copy of pulsing_l10_light_update, 50 Hz phase step). */
void pulsing_l10_light_update_pal(Moby *moby) {
    PulsingL10LightUpdateVars *vars = moby->pvars;
    f32 phase;
    u8 *motion;
    s32 mode;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        if (func_0037B670() != 0) {
            pulsing_light_init_pal(moby);
            if (vars->unk_264 != 0) {
                func_0037BC48(moby, (s32)moby_update_empty_alt, (s32)pulsing_light_draw_group_glows, 0);
            }
            vars->phase = func_00335320();
        }
        break;
    case 1:
        motion = func_0037BA88(moby);
        mode = g_current_map_index[0];
        *(s32 *)((u8 *)motion + 0x14C) = 0;
        if (mode == 10 && func_L10_00423780() == 2) {
            moby->flags |= MOBY_IS_TARGET;
        } else {
            moby->flags &= ~MOBY_IS_TARGET;
        }
        func_0037D390(moby, 0, 0, 0);
        phase = func_00309B38(vars->phase, 0.12566373f);
        vars->phase = phase;
        moby->glow_color = FastTweenColor(0x20202020, -1, (func_00309120(phase) + 1.0f) * 0.5f);
        break;
    }
}
