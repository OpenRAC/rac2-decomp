#include "common.h"
#include "pal_frames.h"
#include "structs/music.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/particles.h"
#include "globals/object_preview_state.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 pad_10[0x4];
    /* 0x14 */ s32 unk_14;
} BeginPreviewTransitionRecord;

/* BeginPreviewTransition_pal, the PAL copy of BeginPreviewTransition: the same C, where the
   transition's length is scaled to 50 Hz and read as the int it is. A unit of
   its own: it is built with -g, whose line label before the division keeps
   the two padding nops retail has in front of div.s. */

extern int g_preview_frame_count SDATA(D_001AD7F8);
extern ObjectPreviewState g_object_preview_state __attribute__((sda));
extern int g_preview_music_flag SDATA(D_001AD7E4) __attribute__((sda));
extern int g_preview_timer SDATA(D_001AD7E8) __attribute__((sda));

/* Fills the transition from the preview vectors, asks the voice player for
   line 1511 (key 2000 + 1511) if it is idle, and picks the item's model. */
void BeginPreviewTransition_pal(void)
{
    g_object_preview_state.frames = PAL_FRAMES(g_preview_frame_count);
    g_object_preview_state.rate = 1.0f / IntToFloat(g_object_preview_state.frames);
    qcopy(g_object_preview_state.from, g_hero.motion.pos);
    qcopy(g_object_preview_state.hero_rot, g_hero.motion.rot);
    g_object_preview_state.state = 0;
    if (!(int)g_music_state.secondary.handle && g_music_state.queued_secondary_track == -1) {
        /* key before selection: the second store of the pair then holds the
           base's death, so sched1 keeps both ahead of the flag stores, and
           sched2 (where $a1 has no known base) issues selection first. */
        g_music_state.queued_secondary_track = 0xDB7;
        g_music_state.queued_volume = 0;
        g_preview_music_flag = 1;
        g_preview_timer = 0;
    }
    g_object_preview_state.flag1_c = 0;
    g_object_preview_state.b0_d = 0;
    if (g_object_preview_state.item == 31) {
        unsigned char *record = (unsigned char *)&g_weapon_table[g_item_slot_to_record[ITEM_SYNTHENOID]].is_weapon;
        g_object_preview_state.object = (unsigned char *)part_init_shared_effect_object(((BeginPreviewTransitionRecord *)record)->unk_14, 1);
        g_object_preview_state.spin = 0;
    } else if (g_object_preview_state.item == 45) {
        unsigned char *record = (unsigned char *)&g_weapon_table[g_item_slot_to_record[ITEM_SHIELD_CHARGER]].is_weapon;
        g_object_preview_state.object = (unsigned char *)part_init_shared_effect_object(((BeginPreviewTransitionRecord *)record)->unk_14, -1);
        g_object_preview_state.spin = 0;
    } else if (g_object_preview_state.item == 9) {
        g_object_preview_state.object = (unsigned char *)part_init_shared_effect_object(601, 0);
        g_object_preview_state.spin = 0;
    } else {
        unsigned char *record;
        Hero *resident;
        g_object_preview_state.spin = 1;
        record = (unsigned char *)&g_weapon_table[g_item_slot_to_record[g_object_preview_state.item]].is_weapon;
        resident = &g_hero;
        g_object_preview_state.object = *(unsigned char **)((char *)resident + ((BeginPreviewTransitionRecord *)record)->unk_0C * 0x50 + 0x1220);
    }
}
