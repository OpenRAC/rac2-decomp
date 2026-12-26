#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct WarpPadVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ s32 voice_index;
} WarpPadVars;

extern void moby_set_state(void *, int, int);
extern int hero_is_current_selected_id(void *);
extern int TryClaimNotice(int, int, int);
extern int g_pad_held_flags[];
extern int g_warp_state __attribute__((sda));
extern char *g_hero_ptr_table[];
extern float g_warp_pad_glow_amount;
extern char *g_linked_object_table;
extern float ApproachValue(float *, float, float);
extern void load_scene_chunk(int, int);
extern void hero_reset_position_and_direction(void *, void *, int, int);
extern void snd_stop_voice(int);

/* Per-frame update for a warp pad (class 3804). It shows a prompt near the hero, and when the button is pressed it fades out, moves the hero to the target spot, and fades back in (USA v2.00 copy). */
void warp_pad_update_us2(Moby *obj)
{
    WarpPadVars *vars = obj->pvars;
    char *target;
    unsigned timer;
    int waiting;
    if (obj->state == 0) {
        obj->update_dist = 255;
        moby_set_state(obj, 1, -1);
        vars->voice_index = -1;
    }
    if (obj->state == 1) {
        if (hero_is_current_selected_id(obj)) {
            if (vars->unk_08 == 0) TryClaimNotice(8, 0x134C, 1);
            else if (vars->unk_08 == 1) TryClaimNotice(8, 0x134E, 1);
            else TryClaimNotice(8, 0x134B, 1);
            if ((g_pad_held_flags[0] & 0x10) && g_warp_state == 8 && g_hero.move_lock_timer == 0 && *(short *)(g_hero_ptr_table[0]+0x86) != 5) {
                obj->state_time = 0;
                g_hero.move_lock_timer = 2;
                moby_set_state(obj, 2, -1);
            }
        }
    }
    if (obj->state == 2) {
        ApproachValue(&g_warp_pad_glow_amount, 1.0f, 0.033333335f);
        timer = obj->state_time;
        waiting = timer++ < 0x20;
        obj->state_time = timer;
        if (!waiting) {
            target = g_linked_object_table + (vars->unk_04<<7);
            g_hero.water_surface_z = 0;
            g_hero.sink_surface_z = 0;
            load_scene_chunk(*(int *)vars, vars->unk_10);
            hero_reset_position_and_direction(target + 0x30, target + 0x70, 0, 1);
            g_warp_pad_glow_amount = 1.0f;
            moby_set_state(obj, 3, -1);
        } else g_hero.move_lock_timer = 2;
    }
    if (obj->state == 3) {
        ApproachValue(&g_warp_pad_glow_amount, 0.0f, 0.033333335f);
        if (g_warp_pad_glow_amount <= 0.0f) {
            g_warp_pad_glow_amount = 0.0f;
            moby_set_state(obj, 1, -1);
            if (vars->voice_index != -1) {
                snd_stop_voice(vars->voice_index);
                vars->voice_index = -1;
            }
        }
    }
}
