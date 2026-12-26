#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaSubtitleTriggersUpdateVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 timer_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 timer_10;
} JobaSubtitleTriggersUpdateVars;

extern s32 FloatToInt(f32 a0);
extern u8 *g_moby_l11_table;
extern u8 g_sound_l11_slot_table[];
extern void *g_group_id_lists[];
extern f32 FastAddRotations(f32, f32);
extern f32 FastCos(f32);
extern void vec_scale_to_length(void *, void *, f32);
extern void FastVecAdd(void *, void *, void *);
extern s32 PlayMobySound(s32, s32, u8 *);
extern void snd_stop_voice(s32);
extern s32 g_pulsing_platform_trigger_counter __attribute__((sda));

/* Once the linked object is in state 2 and the shared step counter is in phase, moves the object
   through one cycle along its vector from its start position, keeping its sound playing; when its
   trigger value is set, flags the objects of the two listed groups (0xCF5, 0xCF6, 0xD07) and sets
   its own state to 4.
   The two sound lookups are separate values, and the early exits return without stepping the
   shared counter, as retail does. */
void pulsing_platform_trigger_update_pal(u8 *moby) {
    f32 offset[4];
    u8 *base = g_moby_l11_table;
    Moby *self = moby;
    u8 *vars = self->pvars;
    u8 *target = base + *(s32 *)(vars+8)*256;
    u8 *sound_slot;
    s16 *member_id;
    s16 *group_list;
    Moby *member;
    switch (self->state) {
    case 0:
        self->state = 1;
        *(f32 *)(vars+0xC) = 3.1415927410125732f;
        *(s32 *)(vars+0x10) = 0;
        g_pulsing_platform_trigger_counter = 0;
        qcopy(vars+0x20,self->position);
        *(s32 *)(vars+0x1C) = 0;
        /* fall through */
    case 1:
        if (*(s32 *)vars && *(u8 *)(target+0x20) == 2 &&
            g_pulsing_platform_trigger_counter == FloatToInt(*(f32 *)(vars+4)*15.0f)) {
            self->state = 2;
            *(f32 *)(vars+0xC) = 3.1415927410125732f;
            *(s32 *)(vars+0x10) = 0;
        }
        break;
    case 2: {
        s32 sound_handle;
        *(f32 *)(vars+0x10) += 0.062831864f;
        *(f32 *)(vars+0xC) = FastAddRotations(*(f32 *)(vars+0xC),0.062831864f);
        sound_handle = *(s32 *)(vars+0x30);
        sound_slot = g_sound_l11_slot_table + sound_handle * 0x70;
        if (*(u8 **)(sound_slot+0x88) != self || !*(u8 *)(sound_slot+0x74))
            *(s32 *)(vars+0x30) = PlayMobySound(0,4,self);
        if (*(f32 *)(vars+0x10) >= 6.2831854820251465f) {
            if (*(u8 *)(target+0x20) != 2) {
                self->state = 1;
                if (*(s32 *)(vars+0x30) != -1) {
                    u8 *sound = g_sound_l11_slot_table + *(s32 *)(vars+0x30)*0x70;
                    if (*(u8 **)(sound+0x88) == self && *(u8 *)(sound+0x74))
                        snd_stop_voice(*(s32 *)(vars+0x30));
                }
                *(s32 *)(vars+0x30) = -1;
            }
            *(s32 *)(vars+0x10) = 0;
            *(f32 *)(vars+0xC) = 3.1415927410125732f;
            qcopy(self->position,vars+0x20);
        } else {
            vec_scale_to_length(offset,self->rot_rows[1],-(FastCos(*(f32 *)(vars+0xC))+1.0f)*2.2f);
            FastVecAdd(self->position,offset,vars+0x20);
        }
        break;
    }
    }
    if (*(f32 *)(vars+4) == 1337.0f) {
        if (*(u8 *)(target+0x20) == 2) {
            if (*(s32 *)(vars+0x1C) == 0) {
                *(s32 *)(vars+0x1C) = 1;
                if (*(s32 *)(vars+0x14) == 255 || (group_list = g_group_id_lists[*(s32 *)(vars+0x14)]) == 0) {
                    self->state = 4;
                    return;
                }
                member_id = group_list;
                do {
                    member = g_moby_l11_table + ((*member_id & 0x7FFF) << 8);
                    if ((s8)member->state >= 0) {
                        s32 member_class = member->oclass;
                        if (member_class == MOBY_CLASS_JOBA_TRIBESMAN) member->behavior = 1;
                        else if (member_class == 0xCF6) member->behavior = 1;
                        else if (member_class == MOBY_CLASS_JOBIAN_SAUR_BEAST) member->behavior = 1;
                    }
                } while (*member_id++ >= 0);
                if (*(s32 *)(vars+0x18) == 255 || (group_list = g_group_id_lists[*(s32 *)(vars+0x18)]) == 0) {
                    self->state = 4;
                    return;
                }
                member_id = group_list;
                do {
                    member = g_moby_l11_table + ((*member_id & 0x7FFF) << 8);
                    if ((s8)member->state >= 0) {
                        s32 member_class = member->oclass;
                        if (member_class == MOBY_CLASS_JOBIAN_SAUR_BEAST) member->behavior = 1;
                        else if (member_class == 0xCF6) member->behavior = 1;
                        else if (member_class == MOBY_CLASS_JOBA_TRIBESMAN) member->behavior = 1;
                    }
                } while (*member_id++ >= 0);
                self->state = 4;
            }
            if (++g_pulsing_platform_trigger_counter > 104) g_pulsing_platform_trigger_counter = 0;
        } else g_pulsing_platform_trigger_counter = 0;
    }
}

extern void trigger_subtitle_in_cuboid_pal(s32, s32, s32, s32, s32);
extern s32 IsPointInCuboid(void *, s32);
extern s32 fast_dec_word_timer(void *);
extern s32 subtitle_request_voice_line_pal(s32, s32);
extern u16 g_level_id_word NOT_SDA;
extern u16 g_level_flag_word NOT_SDA;
extern u16 g_arena_flag_word NOT_SDA;
extern s32 g_arena_progress_level __attribute__((sda));
extern u8 g_inventory_have_flags[0x38] __attribute__((sda));
extern s32 g_arena_l11_active_flag[] __attribute__((sda));

/* Queues Joba subtitles when inventory and cuboid gates permit, with retry timers. */
void joba_subtitle_triggers_update_pal(Moby *object) {
    JobaSubtitleTriggersUpdateVars *state = object->pvars;

    if (object->state == 0) {
        object->state = 1;
        object->update_dist = 0xFF;
        state->timer_08 = 0x15E;
        state->timer_10 = 0xFA;
    }
    if (object->state != 1) {
        return;
    }
    if (g_inventory_have_flags[0]) {
        trigger_subtitle_in_cuboid_pal(0x9FF, 0x56, 3, state->unk_04, -1);
    }
    if (g_arena_l11_active_flag[0] != 0 && g_arena_progress_level >= 3) {
        g_level_id_word = 0xFFFF;
    }
    if (IsPointInCuboid(&g_hero.motion, state->cuboid_index) != 0) {
        if (fast_dec_word_timer((u8 *)state + 0x8) != 0) {
            if (g_level_flag_word == 0) {
                subtitle_request_voice_line_pal(0xA00, 0x57);
                state->timer_08 = 0x15E;
            }
        }
    }
    if (g_inventory_have_flags[0x2E]) {
        trigger_subtitle_in_cuboid_pal(0xA03, 0x5A, 0, state->unk_0C, -1);
    }
    if (g_inventory_have_flags[0xB]) {
        if (g_arena_flag_word == 0) {
            if (fast_dec_word_timer((u8 *)state + 0x10) != 0) {
                subtitle_request_voice_line_pal(0xA3D, 0x94);
            }
        }
    }
}
