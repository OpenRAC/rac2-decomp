#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MuckdwellerPalVars {
    /* 0x00 */ u8 pad_00[0x3D6];
    /* 0x3D6 */ u16 timer;
    /* 0x3D8 */ u8 pad_3D8[0x2];
    /* 0x3DA */ s16 unk_3DA;
} MuckdwellerPalVars;

extern s32 moby_l01_turn_toward_target(void *, void *);
extern f32 func_310648();
extern f32 func_310580(f32 x, f32 y);
extern s32 func_310528(s32 a, s32 b);
extern f32 func_2E3A48(f32 x);
extern f32 func_2E3A60(f32 x);
extern s32 coll_process_hit(f32 radius, void *pos, s32 flag, void *obj, s32 arg);
extern u32 g_contact_moby_list[];
extern void gfx_update_color_fade(void *, void *);
extern int FastDecTimer(void *);
extern s32 fast_dec_word_timer(void *);
extern void value_set_and_smooth(void *, void *, s32, s32, f32);
extern u8 *g_camera_path_configs __attribute__((sda));
extern s32 cam_is_hero_in_trigger(void *);

/* Ticks the Muckdweller's colour fade, age counter and countdown timers (PAL copy). */
void muckdweller_tick_timers_pal(Moby *moby)
{
    u32 value;
    MuckdwellerPalVars *p = moby->pvars;

    gfx_update_color_fade(moby, (u8 *)p + 0x100);
    value = moby->state_time;
    if (value <= 0xFFFE) {
        moby->state_time = value + 1;
    }
    FastDecTimer((u8 *)p + 0x3D8);
    fast_dec_word_timer((u8 *)p + 0x404);
    FastDecTimer(&p->timer);
    value = p->unk_3DA;
    if (value != 0) {
        p->timer = 0x12C;
        p->unk_3DA = 0;
    }
    value_set_and_smooth(moby, (u8 *)p + 0x300, 1, 1, 1.8f);
}

