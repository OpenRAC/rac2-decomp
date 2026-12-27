#include "common.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/mining_vehicle.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"

typedef union L08Scratch {
    VecQuad ti;
    struct {
        u8 pad[8];
        f32 scale;
        u8 pad2[4];
    } s;
} L08Scratch;

extern CameraSystem g_camera_l08;
extern CollisionHit g_collision_hit_l08;

extern int level_set_game_state_pair_us2(int, int, unsigned int);
extern s32 ref_US2_L08_00420068_00(s32, s32);

/* vehicle_end_ride_us2, the USA v2.00 copy of vehicle_end_ride: the same C, plus the store of 10
   at 0x1E0, and the store at 0x1830 moved up with it ahead of a new call to pad_clear_port_state.
   The ref is the player's change-action function, which returns s32 in both levels (L08 at
   hero_l08_set_move_state_us2, L19 at hero_l19_set_move_state_us2). */
/* Ends a vehicle ride: resets the hero state and puts the hero back at a safe spot beside the vehicle (v2.00 copy). */
void vehicle_end_ride_us2(Moby *moby)
{
    MiningVehicleVars *vars;
    L08Scratch scratch;

    vars = moby->pvars;
    script_queue_keyed_request(vars->request_key, vars->request);
    level_set_game_state_pair_us2(0, 0, 1);
    g_hero.hide_hero = 0;
    ref_US2_L08_00420068_00(0, 1);
    g_hero.move_lock_timer = 10;
    g_hero.ship_moby = 0;
    pad_clear_port_state();
    g_hero.motion.platform_delta[2] = PER_SEC(10);
    g_hero.ship_class = -1;
    if (vars->unk_074 != 0)
        DeleteMoby((void *)vars->unk_074);
    vars->unk_074 = 0;
    vars->unk_088 = 0;
    vars->unk_08A = 0;
    qcopy(&scratch, g_camera_l08.matrix[0]);
    scratch.s.scale = 0.0f;
    vec_scale_to_length((char *)&scratch, (char *)&scratch, 2.5f);
    scratch.s.scale = 0.7f;
    FastVecAdd((char *)&scratch, moby->position, (char *)&scratch);
    moby->collision = 0;
    if (CollLine(g_hero.motion.pos, (char *)&scratch, 2, (void *)(u32)g_hero.moby, 0) != 0) {
        qcopy(&scratch, g_collision_hit_l08.point.i);
        if (coll_test_point((char *)&scratch, 2, (void *)(u32)g_hero.moby, 0.4f) != 0) {
            qcopy(&scratch, g_collision_hit_l08.point.i);
        }
    }
    qcopy(g_hero.motion.pos, &scratch);
    moby->collision = moby->pclass->collision;
    g_hero.moby->ray_collision = 0;
}
