#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/protopet.h"
#include "game/moby.h"
#include "vector_math.h"
extern void protopet_reset_to_idle(u8 *);
extern Moby *g_moby_pool_start_l18 MACRO_ADDR;

/* Sets up a new Protopet: its timings, speeds, sizes and starting animation. */
void protopet_init(Moby *object)
{
    ProtopetVars *state = object->pvars;
    s16 mode;
    s32 configuration;
    ProtopetVars *settings = state;
    settings->info.look_range = FloatToInt(15.0f);
    settings->info.look_height = FloatToInt(6.0f);
    configuration = state->configuration;
    settings->reaction.state = 17;
    settings->info.is_living = 1;
    settings->reaction.behavior = 3;
    settings->reaction.radius = 0.49f;
    settings->reaction.height = 0.49f;
    settings->reaction.area_path = configuration;
    settings->reaction.bounce = 0.4f;
    if (settings->info.max_health == 0) {
        settings->info.max_health = 16;
        settings->info.health = 16.0f;
    }
    settings->info.weight = 3;
    settings->info.aim_height = 0.5f;
    state->info.morph = 1;
    state->move.arrive_distance = 1.4f;
    state->move.clearance = 0.2f;
    state->move.radius = 0.4f;
    state->move.gravity = PER_SEC_SQ(20);
    state->move.max_step_up = 2.0f;
    state->move.max_step_down = 5.0f;
    state->move.max_slope = DEG(90);
    moby_set_controller_speed_limits(object, PER_SEC_SQ(16), PER_SEC(8), DEG(0.2f), PER_SEC(DEG(720)));
    if (state->configuration != -1) state->move.area_path = state->configuration;
    state->full_scale = object->scale;
    if (state->linked_moby != -1) state->linked_pet = &g_moby_pool_start_l18[state->linked_moby];
    object->collision = object->pclass->collision;
    moby_set_state(object, PROTOPET_STANDS, 2);
    mode = state->mode;
    if (mode == 14) {
        if (state->route_26C != -1) moby_set_state(object, PROTOPET_FOLLOWS_PATH, 2);
    } else if (mode == 1) protopet_reset_to_idle(object);
    else if (mode == 2) moby_set_state(object, PROTOPET_WAITS_FOR_LAUNCH, 0);
    qcopy(state->home, object->position);
    qcopy(state->home_rotation, object->rot);
    moby_set_table_entry_byte(object, 0, 3);
}
