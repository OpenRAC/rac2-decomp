#include "common.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/collision.h"
#include "vector_math.h"

#include "pvars/mining_vehicle.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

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
extern int level_set_game_state_pair_pal(int, int, unsigned int);
extern void ref_L08_0041EA88_00(void *, int);

/* Ends the hero's ride on a vehicle: frees the vehicle's effects, resets the hero's state and places the hero on the ground in front of the vehicle. */
void vehicle_end_ride_pal(Moby *vehicle)
{
    MiningVehicleVars *vars;
    L08Scratch spot;

    vars = vehicle->pvars;
    script_queue_keyed_request(vars->request_key, vars->request);
    level_set_game_state_pair_pal(0, 0, 1);
    g_hero.hide_hero = 0;
    ref_L08_0041EA88_00(0, 1);
    g_hero.motion.platform_delta[2] = PAL_SPEED(PER_SEC(10));
    g_hero.ship_class = -1;
    g_hero.ship_moby = 0;
    if (vars->unk_074 != 0)
        DeleteMoby((void *)vars->unk_074);
    vars->unk_074 = 0;
    vars->unk_088 = 0;
    vars->unk_08A = 0;
    qcopy(&spot, g_camera_l08.matrix[0]);
    spot.s.scale = 0.0f;
    vec_scale_to_length((char *)&spot, (char *)&spot, 2.5f);
    spot.s.scale = 0.7f;
    FastVecAdd((char *)&spot, vehicle->position, (char *)&spot);
    vehicle->collision = 0;
    if (CollLine(g_hero.motion.pos, (char *)&spot, 2, (void *)(u32)g_hero.moby, 0) != 0) {
        qcopy(&spot, g_collision_hit_l08.point.i);
        if (coll_test_point((char *)&spot, 2, (void *)(u32)g_hero.moby, 0.4f) != 0) {
            qcopy(&spot, g_collision_hit_l08.point.i);
        }
    }
    qcopy(g_hero.motion.pos, &spot);
    vehicle->collision = vehicle->pclass->collision;
    g_hero.moby->ray_collision = 0;
}
