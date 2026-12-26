#include "include_asm.h"



#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SpinningTargetVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x31];
    /* 0x57 */ u8 unk_57;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
    /* 0x5A */ u8 pad_5A[0xA];
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ s32 sound;
} SpinningTargetVars;

extern float FastAddRotations(float, float);
extern int g_color_effect_freed_flag;
extern s32 snd_is_voice_playing_for_owner(void *, s32);
extern s32 PlayMobySound(s32, s32, void *);
extern void *moby_get_hit(void *, s32, s32);
extern float moby_update_aim_target_strength_pal(void *, void *);
extern void gfx_start_color_fade_pal(void *, void *);
extern void gfx_update_color_fade_pal(void *, void *);
extern void moby_set_state(void *, int, int);
extern u8 *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);
extern int snd_is_voice_playing_for_owner(void *,int),PlayMobySound(int,int,void *);
extern int g_color_effect_freed_flag;
extern float FastAddRotations(float, float);
extern s32 snd_is_voice_playing_for_owner(void *, s32);
extern s32 PlayMobySound(s32, s32, void *);
extern void *moby_get_hit(void *, s32, s32);
extern float moby_update_aim_target_strength_pal(void *, void *);
extern void gfx_start_color_fade_pal(void *, void *);
extern void gfx_update_color_fade_pal(void *, void *);

/* Spinning target: plays its hum, turns, takes damage from hits with a flash and spins on until it is destroyed (PAL: 50 Hz speeds). */
void spinning_target_update_pal(Moby *obj) {
    SpinningTargetVars *state;
    u8 *hit_flash;
    float damage;

    if (g_color_effect_freed_flag != 0) return;
    state = obj->pvars;
    switch (obj->state) {
    case 0:
        state->unk_24 = 0x12;
        state->unk_20 = 18.0f;
        moby_set_state(obj, 1, -1);
        return;
    case 1:
        if (snd_is_voice_playing_for_owner(obj, state->sound) == 0) {
            state->sound = PlayMobySound(0, 4, obj);
        }
        hit_flash = (u8 *)state + 0x50;
        obj->rot[2] = FastAddRotations(obj->rot[2],
                                               state->unk_64 * 0.0003490659f);
        damage = moby_update_aim_target_strength_pal(obj, moby_get_hit(obj, 0x230000, 0));
        if (damage > 0.0f) {
            state->unk_57 = 0xFF;
            state->unk_58 = 0x40;
            state->unk_59 = 0;
            gfx_start_color_fade_pal(obj, hit_flash);
            state->unk_20 = state->unk_20 - damage;
        }
        gfx_update_color_fade_pal(obj, hit_flash);
        obj->hit_slot = MOBY_NO_HIT;
        return;
    }
}




