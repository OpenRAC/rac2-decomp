#include "common.h"
#include "structs/impact.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/audio.h"

/* hoverbike_bomb_update_pal, the PAL copy of hoverbike_bomb_update: the same C, where 0x79 becomes 0x65;
   SpawnExplosionEffects becomes SpawnExplosionEffects_pal. */
#include "pvars/hoverbike_bomb.h"
#include "structs/moby.h"

extern f32 g_bomb_fall_rate __attribute__((sda));
extern f32 g_bomb_velocity_scale __attribute__((sda));
extern f32 g_bomb_explosion_size __attribute__((sda));
extern CollisionHit g_collision_hit_l11;
extern Vec4 g_zero_vector_l11 __attribute__((sda));
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern void DeleteMoby(u8 *);
extern Impact *moby_get_hit(void *, int, int);
extern void moby_set_state(void *, int, int);

/* Update of a hoverbike bomb: it falls until it hits the ground, waits, and explodes on a hit or
   after 0x65 frames. */
void hoverbike_bomb_update_pal(Moby *moby) {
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
        if (moby->state_time >= 0x65) expired = state;
        break;
    }
    if (moby_get_hit(moby, -1, 0) != 0 || expired != 0) {
        SpawnExplosionEffects_pal(moby, &g_zero_vector_l11, moby->position, g_bomb_explosion_size, 1.0f, 10, 3, 16, 4.0f, 2.0f, 9.0f, 1.0f, -1, 15.0f, 1, 1, -1, 0, 0x810001);
        PlayMobySound(0, 0, moby);
        DeleteMoby(moby);
    }
}
