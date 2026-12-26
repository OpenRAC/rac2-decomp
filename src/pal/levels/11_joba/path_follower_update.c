#include "include_asm.h"

#include "common.h"
#include "pvars/path_follower.h"
#include "structs/moby.h"
extern void moby_set_state(u8 *, s32, s32);
extern s32 FloatToInt(f32);
extern float math_step_value_toward_target(void *, void *, f32, f32, f32, f32);
extern u8 *g_path_l11_table[];
extern s32 fast_dec_word_timer(void *);
extern void lerp_vector(void *, void *, void *, f32);

/* Moves a moby along a level 11 path back and forth. It waits at each end, then eases along the
   path points and flips direction when it arrives (PAL: 50 Hz timings). */
void path_l11_follower_update_pal(u8 *object) {
    Moby *moby = object;
    PathFollowerVars *vars = moby->pvars;
    u8 *path;
    s32 i;
    f32 t;
    switch (moby->state) {
    case 0:
        if (vars->unk_00 == -1) {
            moby->flags |= MOBY_NO_UPDATE;
            break;
        }
        moby->update_dist = 255;
        moby_set_state(moby, 1, -1);
        qcopy(moby->position, g_path_l11_table[vars->unk_00] + 0x10);
        vars->acceleration = 0.0016000001f / (vars->unk_04 * vars->unk_04);
        vars->unk_1C = (s32)(vars->unk_08 * 5e+01f);
        break;
    case 1:
        if (fast_dec_word_timer(&vars->unk_1C)) {
            moby_set_state(moby, 2, -1);
            vars->unk_14 = (vars->unk_14 + 1) & 1;
        }
        break;
    case 2:
        path = g_path_l11_table[vars->unk_00];
        math_step_value_toward_target(&vars->unk_18, (u8 *)vars + 0xC, (f32)vars->unk_14, vars->acceleration, vars->acceleration, 1.0f);
        i = FloatToInt(vars->unk_18 * (f32)(*(s32 *)path - 1));
        t = vars->unk_18 * (f32)(*(s32 *)path - 1) - (f32)i;
        if (i > *(s32 *)path - 2) {
            i = *(s32 *)path - 2;
            t = 1.0f;
        }
        lerp_vector(moby->position, path + 0x10 + i * 16, path + 0x20 + i * 16, t);
        if (vars->unk_14 ? vars->unk_18 >= (f32)vars->unk_14 : vars->unk_18 <= (f32)vars->unk_14) {
            moby_set_state(moby, 1, -1);
            vars->unk_1C = (s32)(vars->unk_08 * 5e+01f);
        }
        break;
    }
}
