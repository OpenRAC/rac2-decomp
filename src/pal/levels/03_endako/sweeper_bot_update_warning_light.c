#include "common.h"
#include "pvars/endako_respawning_enemy.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int g_frame_l03_counter;
extern int FastDecTimer(short *);
extern int PulseColor(int, int, float);
extern float FastAddRotations(float, float);
extern int FastTweenColor(int, int, float);
extern void *part_spawn_object_following_effect(float *, u8 *, int, int, int, int, int, int, float, float);
extern void value_set_and_smooth_pal(void *, float *, float, int, int);

/* Advance the warning light and emit its attached effect while it is visible. */
void sweeper_bot_update_warning_light_pal(Moby *moby)
{
    EndakoRespawningEnemyVars *state = moby->pvars;
    unsigned int timer;
    int color;
    Vec4 effect;

    FastDecTimer((short *)&state->idle_delay);
    FastDecTimer((short *)(&state->timer_2D2));
    timer = moby->state_time;
    if (timer <= 0xFFFE) moby->state_time = timer + 1;
    if (!moby->in_view && g_frame_l03_counter >= 2) return;

    switch (moby->behavior) {
    case 2:
        color = PulseColor(0x502020D0, 0x50202070, state->phase);
        state->phase = FastAddRotations(state->phase, 0.17802362f);
        break;
    case 1:
        color = PulseColor(0x5020D0D0, 0x50207070, state->phase);
        state->phase = FastAddRotations(state->phase, 0.17802362f);
        break;
    default:
        color = PulseColor(0x5020D020, 0x50207020, state->phase);
        state->phase = FastAddRotations(state->phase, 0.08028516f);
        break;
    }
    if (g_frame_l03_counter < 2) moby->glow_color = color;
    else moby->glow_color = FastTweenColor(moby->glow_color, color, 0.2f);

    if (moby && moby->state != MOBY_FREE && moby->state != MOBY_DELETED) {
        effect.q = 0;
        effect.f[0] = 0.33f;
        effect.f[2] = 0.075f;
        part_spawn_object_following_effect(effect.f, moby, moby->glow_color,
                         0, 1, 2, 0, -1, 94500.0f, 0.1f);
    }
    value_set_and_smooth_pal(moby, (float *)(&state->joint0_turn), 1.8f, 0, 1);
}
