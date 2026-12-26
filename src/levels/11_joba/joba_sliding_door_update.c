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
/* Slides the object one way while its trigger object is active, then back the other way when it stops, playing a sound while it moves. */
void joba_sliding_door_update(u8 *moby_arg) {
    f32 step[4];
    f32 duration;
    Moby *moby = moby_arg;
    u8 *vars = moby->pvars;
    u8 *trigger_moby = g_moby_l11_table[0] + *(s32 *)(vars + 0x6C) * 256;
    if (g_moby_group_flags[g_current_map_index[0]][moby->mission] & 0x80) return;
    if (moby->state == 0) {
        if (moby->oclass == 0xB71 /* moby class 2929 */) *(u32 *)(vars + 0x5C) |= 1;
        moby->state = 1;
    }
    if (moby->state == 1) {
        if (IsPointInCuboid(trigger_moby + 0x10, *(s32 *)(vars + 0x60))) {
            u8 *sound_slot;
            moby->state = 2;
            sound_slot = g_sound_l11_slot_table + *(s32 *)(vars + 0x70) * 0x70;
            if (*(u8 **)(sound_slot + 0x88) != moby || *(u8 *)(sound_slot + 0x74) == 0)
                *(s32 *)(vars + 0x70) = PlayMobySound(0, 4, moby);
            *(s32 *)(vars + 0x64) = 45;
        }
    }
    if (moby->state == 2) {
        qcopy(step, moby->rot_rows);
        duration = IntToFloat(45);
        duration = *(f32 *)(vars + 0x68) / duration;
        vec_scale_to_length(step, step, duration);
        FastVecAdd(moby->position, moby->position, step);
        if (fast_dec_word_timer(vars + 0x64)) {
            s32 sound = *(s32 *)(vars + 0x70);
            if (sound != -1) {
                u8 *sound_slot = g_sound_l11_slot_table + sound * 0x70;
                if (*(u8 **)(sound_slot + 0x88) == moby && *(u8 *)(sound_slot + 0x74)) snd_stop_voice(sound);
            }
            *(s32 *)(vars + 0x70) = -1;
            moby->state = 3;
        }
    }
    if (moby->state == 3) {
        if (!IsPointInCuboid(trigger_moby + 0x10, *(s32 *)(vars + 0x60))) {
            u8 *sound_slot = g_sound_l11_slot_table + *(s32 *)(vars + 0x70) * 0x70;
            if (*(u8 **)(sound_slot + 0x88) != moby || *(u8 *)(sound_slot + 0x74) == 0)
                *(s32 *)(vars + 0x70) = PlayMobySound(0, 4, moby);
            moby->state = 4;
            *(s32 *)(vars + 0x64) = 45;
        }
    }
    if (moby->state == 4) {
        qcopy(step, moby->rot_rows);
        duration = IntToFloat(45);
        duration = *(f32 *)(vars + 0x68) / duration;
        vec_scale_to_length(step, step, duration);
        FastVecSub(moby->position, moby->position, step);
        if (fast_dec_word_timer(vars + 0x64)) {
            s32 sound = *(s32 *)(vars + 0x70);
            if (sound != -1) {
                u8 *sound_slot = g_sound_l11_slot_table + sound * 0x70;
                if (*(u8 **)(sound_slot + 0x88) == moby && *(u8 *)(sound_slot + 0x74)) snd_stop_voice(sound);
            }
            *(s32 *)(vars + 0x70) = -1;
            moby->state = 1;
        }
    }
}
