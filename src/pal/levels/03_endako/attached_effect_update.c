#include "common.h"
#include "game/moby.h"

#include "pvars/attached_effect.h"
#include "structs/moby.h"

extern void moby_init_controller_params_pal();
extern void moby_update_sway_pal(char *a0, char *a1, s32 a2);
extern s32  func_32AB10(char *a0);
extern s32  func_360A80(s32 a0, s32 a1, char *a2);
extern s32  func_312898(s32 a0, s32 a1, void *a2);
extern u8  *g_moby_record_base;
extern u8   g_clank_scene_done_flag;
extern u8   g_remote_view_done_flag;
extern u8   g_barlow_hint_inside_flag;
extern u8   g_unused_byte_c;
extern u8   g_unused_byte_a;
extern u8   g_unused_byte_d;
extern u8   g_unused_byte_b;
extern u8   g_unused_byte_e;

/* Starts an effect attached to the object and keeps it following the object each frame. */
void attached_effect_update_pal(Moby *moby)
{
    AttachedEffectVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        vars->unk_05C |= 1;
        moby_init_controller_params_pal(moby, &vars->sway, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby_update_sway_pal(moby, &vars->sway, 0);
        break;
    }
}
