#include "include_asm.h"

#include "common.h"
#include "pvars/spinning_target.h"
#include "structs/moby.h"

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
        state->info.max_health = 0x12;
        state->info.health = 18.0f;
        moby_set_state(obj, 1, -1);
        return;
    case 1:
        if (snd_is_voice_playing_for_owner(obj, state->sound) == 0) {
            state->sound = PlayMobySound(0, 4, obj);
        }
        hit_flash = (u8 *)state + 0x50;
        obj->rot[2] = FastAddRotations(obj->rot[2],
                                               state->spin_speed * 0.0003490659f);
        damage = moby_update_aim_target_strength_pal(obj, moby_get_hit(obj, 0x230000, 0));
        if (damage > 0.0f) {
            state->fade.color[0] = 0xFF;
            state->fade.color[1] = 0x40;
            state->fade.color[2] = 0;
            gfx_start_color_fade_pal(obj, hit_flash);
            state->info.health = state->info.health - damage;
        }
        gfx_update_color_fade_pal(obj, hit_flash);
        obj->hit_slot = MOBY_NO_HIT;
        return;
    }
}

