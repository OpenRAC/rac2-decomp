#include "common.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/math.h"

#include "pvars/muckdweller.h"
#include "structs/moby.h"

extern f32 func_310648();
extern f32 func_310580(f32 x, f32 y);
extern s32 func_310528(s32 a, s32 b);
extern f32 func_2E3A48(f32 x);
extern f32 func_2E3A60(f32 x);
extern s32 coll_process_hit(f32 radius, void *pos, s32 flag, void *obj, s32 arg);
extern u32 g_contact_moby_list[];
extern int FastDecTimer(void *);
extern void joint_turn_set_cheat_scale(void *, void *, s32, s32, f32);
extern u8 *g_camera_path_configs __attribute__((sda));
extern s32 cam_is_hero_in_trigger(void *);

/* Ticks the Muckdweller's colour fade, age counter and countdown timers (PAL copy). */
void muckdweller_tick_timers_pal(Moby *moby)
{
    u32 value;
    MuckdwellerVars *p = moby->pvars;

    gfx_update_color_fade(moby, (u8 *)p + 0x100);
    value = moby->state_time;
    if (value <= 0xFFFE) {
        moby->state_time = value + 1;
    }
    FastDecTimer(&p->timer_3D8);
    fast_dec_word_timer(&p->timer_404);
    FastDecTimer((u16 *)&p->timer_3D6);
    value = p->idle_frames;
    if (value != 0) {
        p->timer_3D6 = 0x12C;
        p->idle_frames = 0;
    }
    joint_turn_set_cheat_scale(moby, &p->joint1_turn, 1, 1, 1.8f);
}

