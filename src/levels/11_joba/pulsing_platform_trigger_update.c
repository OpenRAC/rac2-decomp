#include "common.h"
#include "structs/moby.h"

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
void pulsing_platform_trigger_update(u8 *moby_arg) {
    f32 offset[4];
    u8 *moby_table = g_moby_l11_table;
    Moby *self = moby_arg;
    u8 *vars = self->pvars;
    u8 *target = moby_table + *(s32 *)(vars+8)*256;
    u8 *sound_slot;
    s16 *victims;
    s16 *group_list;
    Moby *victim;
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
        s32 handle;
        *(f32 *)(vars+0x10) += 0.05235988646745682f;
        *(f32 *)(vars+0xC) = FastAddRotations(*(f32 *)(vars+0xC),0.05235988646745682f);
        handle = *(s32 *)(vars+0x30);
        sound_slot = g_sound_l11_slot_table + handle * 0x70;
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
                victims = group_list;
                do {
                    victim = g_moby_l11_table + ((*victims & 0x7FFF) << 8);
                    if ((s8)victim->state >= 0) {
                        s32 kind = victim->oclass;
                        if (kind == MOBY_CLASS_JOBA_TRIBESMAN) victim->behavior = 1;
                        else if (kind == 0xCF6 /* moby class 3318 */) victim->behavior = 1;
                        else if (kind == MOBY_CLASS_JOBIAN_SAUR_BEAST) victim->behavior = 1;
                    }
                } while (*victims++ >= 0);
                if (*(s32 *)(vars+0x18) == 255 || (group_list = g_group_id_lists[*(s32 *)(vars+0x18)]) == 0) {
                    self->state = 4;
                    return;
                }
                victims = group_list;
                do {
                    victim = g_moby_l11_table + ((*victims & 0x7FFF) << 8);
                    if ((s8)victim->state >= 0) {
                        s32 kind = victim->oclass;
                        if (kind == MOBY_CLASS_JOBIAN_SAUR_BEAST) victim->behavior = 1;
                        else if (kind == 0xCF6 /* moby class 3318 */) victim->behavior = 1;
                        else if (kind == MOBY_CLASS_JOBA_TRIBESMAN) victim->behavior = 1;
                    }
                } while (*victims++ >= 0);
                self->state = 4;
            }
            if (++g_pulsing_platform_trigger_counter > 104) g_pulsing_platform_trigger_counter = 0;
        } else g_pulsing_platform_trigger_counter = 0;
    }
}
