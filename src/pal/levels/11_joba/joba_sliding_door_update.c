#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern u8 *g_moby_l11_table[] __attribute__((sda));
extern s32 g_current_map_index[] __attribute__((sda));
extern u8 g_moby_group_flags[][16];
extern u8 g_sound_l11_slot_table[];
extern s32 PlayMobySound(s32,s32,u8 *);
extern void snd_stop_voice(s32);
extern void vec_scale_to_length(void *,void *,f32);
extern void FastVecAdd(void *,void *,void *);
extern void FastVecSub(f32 *,const f32 *,const f32 *);
extern s32 IsPointInCuboid(void *, s32);
extern f32 IntToFloat(s32);
extern s32 fast_dec_word_timer(void *);

/* Slides the object one way while its trigger object is active, then back the other way when it stops, playing a sound while it moves (PAL: 37 frame slide). */
void joba_sliding_door_update_pal(u8 *moby) {
    f32 step[4];
    f32 duration;
    Moby *self = moby;
    u8 *vars = self->pvars;
    u8 *trigger = g_moby_l11_table[0] + *(s32 *)(vars + 0x6C) * 256;
    if (g_moby_group_flags[g_current_map_index[0]][self->mission] & 0x80) return;
    if (self->state == 0) {
        if (self->oclass == 0xB71) *(u32 *)(vars + 0x5C) |= 1;
        self->state = 1;
    }
    if (self->state == 1) {
        if (IsPointInCuboid(trigger + 0x10, *(s32 *)(vars + 0x60))) {
            u8 *sound_slot;
            self->state = 2;
            sound_slot = g_sound_l11_slot_table + *(s32 *)(vars + 0x70) * 0x70;
            if (*(u8 **)(sound_slot + 0x88) != self || *(u8 *)(sound_slot + 0x74) == 0)
                *(s32 *)(vars + 0x70) = PlayMobySound(0, 4, self);
            *(s32 *)(vars + 0x64) = 37;
        }
    }
    if (self->state == 2) {
        qcopy(step, self->rot_rows);
        duration = IntToFloat(37);
        duration = *(f32 *)(vars + 0x68) / duration;
        vec_scale_to_length(step, step, duration);
        FastVecAdd(self->position, self->position, step);
        if (fast_dec_word_timer(vars + 0x64)) {
            s32 sound = *(s32 *)(vars + 0x70);
            if (sound != -1) {
                u8 *sound_slot = g_sound_l11_slot_table + sound * 0x70;
                if (*(u8 **)(sound_slot + 0x88) == self && *(u8 *)(sound_slot + 0x74)) snd_stop_voice(sound);
            }
            *(s32 *)(vars + 0x70) = -1;
            self->state = 3;
        }
    }
    if (self->state == 3) {
        if (!IsPointInCuboid(trigger + 0x10, *(s32 *)(vars + 0x60))) {
            u8 *sound_slot = g_sound_l11_slot_table + *(s32 *)(vars + 0x70) * 0x70;
            if (*(u8 **)(sound_slot + 0x88) != self || *(u8 *)(sound_slot + 0x74) == 0)
                *(s32 *)(vars + 0x70) = PlayMobySound(0, 4, self);
            self->state = 4;
            *(s32 *)(vars + 0x64) = 37;
        }
    }
    if (self->state == 4) {
        qcopy(step, self->rot_rows);
        duration = IntToFloat(37);
        duration = *(f32 *)(vars + 0x68) / duration;
        vec_scale_to_length(step, step, duration);
        FastVecSub(self->position, self->position, step);
        if (fast_dec_word_timer(vars + 0x64)) {
            s32 sound = *(s32 *)(vars + 0x70);
            if (sound != -1) {
                u8 *sound_slot = g_sound_l11_slot_table + sound * 0x70;
                if (*(u8 **)(sound_slot + 0x88) == self && *(u8 *)(sound_slot + 0x74)) snd_stop_voice(sound);
            }
            *(s32 *)(vars + 0x70) = -1;
            self->state = 1;
        }
    }
}
