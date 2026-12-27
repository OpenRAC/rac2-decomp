#include "common.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"

#include "pvars/triggered_burst.h"
#include "structs/moby.h"
extern char *D_L20_001B2F9C_1 __attribute__((sda));
extern float g_frame_time_scale_l20 __attribute__((sda));
extern Vec4 g_zero_vector_l20;
extern char D_L20_001A8F20_1[];
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern void part_spawn_masked_debris_pal(char *, int, float *, float, float, float, float, unsigned char);
extern void part_spawn_scaled_bolts_pal(char *, int, f32);

/* Updates moby class 4890: waits for its trigger, puts out a burst of effects and a sound, then removes itself after a short timer (PAL). */
void triggered_burst_update_l20_pal(char *moby_arg) {
    Moby *moby = moby_arg;
    TriggeredBurstVars *vars;
    f32 effect_pos[4];
    f32 zero;
    f32 size;
    int value;

    vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        value = moby_get_hit(moby, 0x04010000, 0);
        if (value == 0) {
            value = 0xFF;
        } else if (vars->is_loop != 0) {
            value = 0xFF;
        } else {
            moby_set_state(moby, 2, -1);
            break;
        }
        moby->hit_slot = value;
        value = vars->start_delay;
        if (value <= 0) {
            break;
        }
        value = (int)((char *)D_L20_001B2F9C_1 + (value << 8));
        if (value == 0) {
            break;
        }
        {
            s32 mode = *(u8 *)(value + 0x20);
            if (mode != 0xFE) {
                if (mode != 0xFD) {
                    if (mode != 3) break;
                }
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        zero = 0.0f;
        size = 3.0f;
        vec_local_offset_to_world(moby, effect_pos, zero, zero, size);
        if (moby->in_view != 0 && g_frame_time_scale_l20 < 0.9f) {
            SpawnExplosionEffects_pal(moby, &g_zero_vector_l20, effect_pos, zero, zero, 10, 3, 16,
                          1.0f, 0.5f, 9.0f, moby->scale * 1.3f, -1, 15.0f,
                          0, 1, -1, 0, 0);
            part_spawn_masked_debris_pal(moby, 1, (float *)D_L20_001A8F20_1, size, 6.0f, size, 6.0f, 0xFF);
        } else {
            part_spawn_masked_debris_pal(moby, 1, (float *)D_L20_001A8F20_1, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
        }
        part_spawn_scaled_bolts_pal(moby, 1, 0.0f);
        PlayMobySound(0, 0, moby);
        moby_set_state(moby, 3, -1);
        break;
    case 3:
        if (flag_set_first_pending(moby) != 0) {
            moby->flags |= MOBY_HIDDEN;
            moby->collision = 0;
            moby->in_view = 0;
            vars->burst_delay = 0x64;
        }
        if (fast_dec_word_timer(&vars->burst_delay) != 0) {
            DeleteMoby(moby);
        }
        break;
    }
}
