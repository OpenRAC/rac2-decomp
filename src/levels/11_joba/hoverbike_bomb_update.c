#include "common.h"
#include "structs/impact.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "pvars/hoverbike_bomb.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/audio.h"


/* hoverbike_bomb_update: a Joba moby's update. State 0 moves it along its velocity and, on a
   CollLine hit, snaps to the hit point and switches to state 1; state 1 counts frames
   at 0x96. It is removed with an effect (SpawnExplosionEffects) when moby_get_hit finds a target,
   or from frame 0x79 of state 1.
   Built -O2 -G8 in its own unit. The flag takes the state value (1) only once the count
   reaches 0x79, which gives retail's movn; the effect table is the sda incomplete array
   most callers declare, so its address is one macro load beside the argument moves. */
extern f32 g_bomb_fall_rate __attribute__((sda));
extern f32 g_bomb_velocity_scale __attribute__((sda));
extern f32 g_bomb_explosion_size __attribute__((sda));
extern CollisionHit g_collision_hit_l11;
extern Vec4 g_zero_vector_l11 __attribute__((sda));
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern void DeleteMoby(u8 *);
extern Impact *moby_get_hit(void *, int, int);
extern void moby_set_state(void *, int, int);

/* Updates the Hoverbike Race Bomb (moby class 2679). It flies along its path, lands on a
   hit, and blows up when something touches it or after a short time. */
void hoverbike_bomb_update(Moby *moby) {
    u8 vec[16] __attribute__((aligned(16)));
    HoverbikeBombVars *vars = moby->pvars;
    s32 expired = 0;
    u8 state = moby->state;

    switch (state) {
    case 0:
        FastVecAdd(vec, moby->position, vars);
        vars->velocity_z = vars->velocity_z - vars->gravity;
        if (CollLine(moby->position, vec, 2, 0, 0) != 0) {
            qcopy(moby->position, g_collision_hit_l11.point.i);
            moby->position[2] = moby->position[2] + g_bomb_fall_rate * g_bomb_velocity_scale;
            moby_set_state(moby, 1, -1);
        } else {
            qcopy(moby->position, vec);
        }
        break;
    case 1:
        moby->state_time += 1;
        if (moby->state_time >= 0x79) expired = state;
        break;
    }
    if (moby_get_hit(moby, -1, 0) != 0 || expired != 0) {
        SpawnExplosionEffects(moby, &g_zero_vector_l11, moby->position, g_bomb_explosion_size, 1.0f, 10, 3, 16, 4.0f, 2.0f, 9.0f, 1.0f, -1, 15.0f, 1, 1, -1, 0, 0x810001);
        PlayMobySound(0, 0, moby);
        DeleteMoby(moby);
    }
}
