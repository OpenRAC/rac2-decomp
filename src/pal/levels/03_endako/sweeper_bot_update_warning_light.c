#include "common.h"
#include "pal_units.h"
#include "pvars/endako_respawning_enemy.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/math.h"

extern int g_level_frame_count_l03;
extern void *part_spawn_object_following_effect(float *, u8 *, int, int, int, int, int, int, float, float);
extern void value_set_and_smooth_pal(void *, float *, float, int, int);

/* Advance the warning light and emit its attached effect while it is visible. */
void sweeper_bot_update_warning_light_pal(Moby *entity)
{
    EndakoRespawningEnemyVars *state = entity->pvars;
    unsigned int timer;
    int colour;
    Vec4 effect;

    FastDecTimer((short *)&state->idle_delay);
    FastDecTimer((short *)(&state->timer_2D2));
    timer = entity->state_time;
    if (timer <= 0xFFFE) entity->state_time = timer + 1;
    if (!entity->in_view && g_level_frame_count_l03 >= 2) return;

    switch (entity->behavior) {
    case ENDAKO_BOT_FIGHTS:
        colour = PulseColor(0x502020D0, 0x50202070, state->phase);
        state->phase = FastAddRotations(state->phase, PAL_SPEED(DEG_PER_SEC(510)));
        break;
    case ENDAKO_BOT_IS_ALERT:
        colour = PulseColor(0x5020D0D0, 0x50207070, state->phase);
        state->phase = FastAddRotations(state->phase, PAL_SPEED(DEG_PER_SEC(510)));
        break;
    default:
        colour = PulseColor(0x5020D020, 0x50207020, state->phase);
        state->phase = FastAddRotations(state->phase, PAL_SPEED(DEG_PER_SEC(230)));
        break;
    }
    if (g_level_frame_count_l03 < 2) entity->glow_color = colour;
    else entity->glow_color = FastTweenColor(entity->glow_color, colour, 0.2f);

    if (entity && entity->state != MOBY_FREE && entity->state != MOBY_DELETED) {
        effect.q = 0;
        effect.f[0] = 0.33f;
        effect.f[2] = 0.075f;
        part_spawn_object_following_effect(effect.f, entity, entity->glow_color,
                         0, 1, 2, 0, -1, 94500.0f, 0.1f);
    }
    value_set_and_smooth_pal(entity, (float *)(&state->joint0_turn), 1.8f, 0, 1);
}
