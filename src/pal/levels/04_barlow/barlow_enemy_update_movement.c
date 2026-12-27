#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "vector_math.h"

#include "structs/vector.h"
extern f32 g_barlow_enemy_move_time __attribute__((sda));
extern CollisionHit g_collision_hit_l04;
extern void MobySpringTurn(void *, float *, f32, f32, f32, f32);
extern void coll_probe_ahead_of_moby_pal(void *, void *);
extern void mat_build_axis_angle_rotation(void *, void *, f32);
typedef struct {
    u8 pad0[0x140]; int steps; f32 time;
    u8 pad148[0x240-0x148]; f32 target[2];
    u8 pad248[0x2f0-0x248]; int channel;
    u8 pad2f4[0x310-0x2f4]; f32 turn, heading;
    u8 pad318[8]; void *ground; f32 velocity;
} D428Data;
typedef struct {
    u8 pad0[0x10]; f32 position[4]; u8 state;
    u8 pad21[0x68-0x21]; D428Data *vars;
    u8 pad6c[0x95-0x6c]; u8 animation;
    u8 pad96[0xf0-0x96]; union { VecQuad q; f32 f[4]; } rotation;
} D428Object;

/* Turns the enemy toward its target while it walks and keeps it on the ground each frame, riding moving ground if there is any (PAL). */
void barlow_enemy_update_movement_pal(D428Object *moby) {
    union { VecQuad q; f32 f[4]; } angles;
    VecQuad rotation;
    D428Data *vars = moby->vars;
    f32 heading, floor;
    if (moby->state == 4) {
        heading = fast_arc_tan(vars->target[0] - moby->position[0],
                               vars->target[1] - moby->position[1]);
        heading = FastAddRotations(heading, vars->heading);
        MobySpringTurn(moby, &vars->turn, heading, 0.05f, 0.3f, PAL_SPEED(PER_SEC(DEG(360))));
        vars->steps = FloatToInt(g_barlow_enemy_move_time * 1024.0f);
        vars->time = g_barlow_enemy_move_time;
        coll_probe_ahead_of_moby_pal(moby, &vars->steps);
        if (vars->channel != -1)
            path_push_point_away(vars->channel, moby->position, moby->position, g_barlow_enemy_move_time);
    } else if (moby->state == 5) {
        heading = fast_arc_tan(vars->target[0] - moby->position[0],
                               vars->target[1] - moby->position[1]);
        heading = FastAddRotations(heading, vars->heading);
        MobySpringTurn(moby, &vars->turn, heading, 0.05f, 0.3f, PAL_SPEED(PER_SEC(DEG(360))));
    }
    if (vars->ground) {
        angles.q = 0;
        moby_transform_point_and_rotation_by_parent(moby, vars->ground, moby->position, &moby->rotation, moby->position, &angles);
        moby->rotation.f[2] = angles.f[2];
    }
    if (moby->animation != 3) {
        vars->velocity += 0.00392f;
        moby->position[2] -= vars->velocity - 2.0f;
        floor = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        moby->position[2] -= 2.0f;
        if (moby->position[2] < floor) {
            CollisionHit *controller = &g_collision_hit_l04;
            if ((void *)controller->moby && moby_get_ride((void *)controller->moby)) {
                vars->ground = (void *)controller->moby;
            } else if (vars->ground) {
                vars->ground = 0;
            }
            moby->position[2] = floor;
            vars->velocity = 0;
            if (vars->ground) {
                rotation = moby->rotation.q;
                angles.q = *(VecQuad *)((u8 *)&g_collision_hit_l04 + 0x40);
                mat_build_axis_angle_rotation(&angles, &rotation, moby->rotation.f[2]);
            }
        }
    }
}
