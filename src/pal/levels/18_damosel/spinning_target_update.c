#include "common.h"
#include "structs/level_chunks.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"

#include "pvars/spinning_target.h"
#include "structs/moby.h"

extern LevelChunks g_level_chunks_l18;
extern float moby_update_aim_target_strength_pal(void *, void *);
extern void gfx_start_color_fade_pal(void *, void *);
extern void gfx_update_color_fade_pal(void *, void *);
extern float moby_update_aim_target_strength_pal(void *, void *);
extern void gfx_start_color_fade_pal(void *, void *);
extern void gfx_update_color_fade_pal(void *, void *);

/* Spinning target: plays its hum, turns, takes damage from hits with a flash and spins on until it is destroyed (PAL: 50 Hz speeds). */
void spinning_target_update_pal(Moby *obj) {
    SpinningTargetVars *state;
    u8 *hit_flash;
    float hit_damage;

    if (g_level_chunks_l18.current != 0) return;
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
        hit_flash = &state->fade;
        obj->rot[2] = FastAddRotations(obj->rot[2],
                                               state->spin_speed * PAL_SPEED(DEG_PER_SEC(1)));
        hit_damage = moby_update_aim_target_strength_pal(obj, moby_get_hit(obj, 0x230000, 0));
        if (hit_damage > 0.0f) {
            state->fade.color[0] = 0xFF;
            state->fade.color[1] = 0x40;
            state->fade.color[2] = 0;
            gfx_start_color_fade_pal(obj, hit_flash);
            state->info.health = state->info.health - hit_damage;
        }
        gfx_update_color_fade_pal(obj, hit_flash);
        obj->hit_slot = MOBY_NO_HIT;
        return;
    }
}
