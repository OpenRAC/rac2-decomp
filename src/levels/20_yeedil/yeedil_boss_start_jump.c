#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/yeedil_boss.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/gameplay.h"


extern float g_yeedil_jump_small_angle __attribute__((sda));
extern float g_yeedil_jump_angle __attribute__((sda));
extern float g_yeedil_jump_accel __attribute__((sda));
extern float g_yeedil_jump_height __attribute__((sda));


/* Gets the enemy ready to jump. It picks the turn speed, remembers the ground height and works out how fast to go up. */
void yeedil_boss_start_jump(Moby *actor)
{
    YeedilBossVars *state = actor->pvars;
    moby_set_controller_speed_limits((unsigned char *)actor, 0.0f, 0.0f,
                 g_yeedil_jump_small_angle * DEG_PER_SEC_SQ(1),
                 g_yeedil_jump_angle * DEG_PER_SEC(1));
    state->move.gravity = g_yeedil_jump_accel * PER_SEC_SQ(1);
    state->move.ground_height = coll_probe_ground_height_below(actor->position, 0, 0.5f);
    qzero(state->move.velocity);
    state->move.velocity[2] = square_root(state->move.gravity * 2.0f * g_yeedil_jump_height);
}
