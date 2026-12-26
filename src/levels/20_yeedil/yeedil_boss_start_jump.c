#include "common.h"
#include "structs/moby.h"
#include "pvars/yeedil_boss.h"

typedef int TI128 __attribute__((mode(TI)));

extern float g_yeedil_jump_small_angle __attribute__((sda));
extern float g_yeedil_jump_angle __attribute__((sda));
extern float g_yeedil_jump_accel __attribute__((sda));
extern float g_yeedil_jump_height __attribute__((sda));


extern void moby_set_controller_speed_limits(unsigned char *, float, float, float, float);
extern float coll_probe_ground_height_below(void *, int, float);
extern float square_root(float);

/* Gets the enemy ready to jump. It picks the turn speed, remembers the ground height and works out how fast to go up. */
void yeedil_boss_start_jump(Moby *actor)
{
    YeedilBossVars *state = actor->pvars;
    moby_set_controller_speed_limits((unsigned char *)actor, 0.0f, 0.0f,
                 g_yeedil_jump_small_angle * 4.84813745e-06f,
                 g_yeedil_jump_angle * 0.000290888245f);
    state->unk_7C = g_yeedil_jump_accel * 0.000277777785f;
    state->unk_E0 = coll_probe_ground_height_below(actor->position, 0, 0.5f);
    qzero((char *)state + 0xF0);
    state->unk_F8 = square_root(state->unk_7C * 2.0f * g_yeedil_jump_height);
}
