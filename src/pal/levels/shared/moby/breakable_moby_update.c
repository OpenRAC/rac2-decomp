#include "common.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/audio.h"

#include "structs/moby.h"
#include "structs/vector.h"
extern u8 *g_moby_pool_end_l03[3] __attribute__((sda));
extern unsigned short g_breakable_value_a __attribute__((sda));
extern unsigned short g_breakable_value_b __attribute__((sda));
extern int g_level_frame_count_l03[3] __attribute__((sda));
extern int g_breakable_tween_color_start __attribute__((sda));
extern int g_breakable_tween_colors[3] __attribute__((sda));
extern int g_breakable_debris_mask;
extern float g_breakable_debris_param_a __attribute__((sda));
extern float g_breakable_debris_param_b __attribute__((sda));
extern float g_breakable_debris_param_c __attribute__((sda));
extern float g_breakable_debris_param_d __attribute__((sda));
extern Vec4 g_zero_vector_l03 __attribute__((sda));
extern void DrawGadgebotSpawnContainer(void);
extern void part_spawn_glow_fade_effects_pal(void *, void *, float, float, float, float, int, int, void *, int, int);
extern void part_spawn_masked_debris_pal(void *, int, void *, int, float, float, float, float);

/* Updates a breakable object (moby class 2418). It waits to be hit, then bursts into effects and sound and switches to its broken state. (PAL) */
void breakable_moby_update_pal(Moby *moby) {
    float burst_pos[4] __attribute__((aligned(16)));
    float burst_vel[4] __attribute__((aligned(16)));
    switch (moby->state) {
    case 0:
        if ((int)moby < (int)g_moby_pool_end_l03[0]) {
            moby->ray_collision = 15;
            moby_set_state(moby, 3, -1);
        } else {
            moby->parts_left = g_breakable_value_a;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby->in_view) {
            gfx_add_draw_callback_first(DrawGadgebotSpawnContainer, moby);
            moby->glow_color = FastTweenColor(g_breakable_tween_color_start, g_breakable_tween_colors[0],
                (FastSin((g_level_frame_count_l03[0] % 150) * 0.04188787f - 3.14159f) + 1.0f) * 0.5f);
        }
        if (moby_get_hit(moby, 0x10000, 0)) {
            *(VecQuad *)burst_pos = 0; *(VecQuad *)burst_vel = 0;
            burst_vel[2] = 0.060000002f;
            burst_pos[2] = 0.5f;
            FastVecAdd(burst_pos, burst_pos, moby->position);
            part_spawn_glow_fade_effects_pal(moby,burst_pos,0.333f,3.0f,0.5f,1.0f,5,1,burst_vel,0x504040c0,0);
            part_spawn_masked_debris_pal(moby,g_breakable_debris_mask,&g_zero_vector_l03,255,g_breakable_debris_param_a,g_breakable_debris_param_b,g_breakable_debris_param_c,g_breakable_debris_param_d);
            PlayMobySound(0,0,moby);
            moby->parts_left = g_breakable_value_b;
            moby_set_flag_bit(moby,1);
            moby->ray_collision = 15;
            moby->flags |= MOBY_NO_UPDATE;
            moby_set_state(moby,2,-1);
        }
        break;
    }
}
