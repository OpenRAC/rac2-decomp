#include "common.h"
#include "structs/cuboid.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "globals/swamp_patrol_positions.h"
#include "globals/moby_entry.h"

typedef struct {
    unsigned char pad00[0x20];
    float track[4];                 /* 0x20 */
    unsigned char pad30[0x2C];
    int flags;                      /* 0x5C */
    float start_position[4];        /* 0x60 */
    float start_rotation[4];        /* 0x70 */
    int index;                      /* 0x80 */
    float duration;                 /* 0x84 */
    float t;                        /* 0x88 */
    int link;                       /* 0x8C */
    int sound;                      /* 0x90 */
} PoseMotion;

extern MobyEntry *g_moby_pool_start_l01 __attribute__((sda));
extern Cuboid *g_cuboids_l01 MACRO_ADDR;
extern unsigned char g_has_gravity_boots[];
extern unsigned char g_has_box_breaker[];

/* Eases into its table pose once its command byte is set, its linked moby is
   missing or dying (state 0xFE/0xFD), g_has_gravity_boots is clear or g_has_box_breaker set;
   then sets bit 2 of its flags. */
/* Moves the object smoothly to a set position and angle when triggered, then keeps it there. */
void move_to_pose_update(Moby *moby)
{
    float position[4], rotation[4], delta[4];
    PoseMotion *p = moby->pvars;
    float blend;

    qcopy(position, moby->position);
    qcopy(rotation, moby->rot);
    switch (moby->state) {
    case 0:
        p->t = 0.0f;
        p->flags |= 1;
        qcopy(p->start_position, moby->position);
        qcopy(p->start_rotation, moby->rot);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby->command || p->link == -1 ||
            g_moby_pool_start_l01[p->link].bytes[0x20] == 0xfe ||
            g_moby_pool_start_l01[p->link].bytes[0x20] == 0xfd ||
            !g_has_gravity_boots[0] || g_has_box_breaker[0])
            moby_set_state(moby, 2, -1);
        moby->hit_slot = 255;
        break;
    case 2:
        p->t += 1.0f / p->duration;
        if (p->t > 1.0f) p->t = 1.0f;
        blend = (1.0f - FastCos(p->t * PI)) * 0.5f;
        FastVecSub(delta, g_cuboids_l01[p->index].position, p->start_position);
        FastVecScale(delta, delta, blend);
        FastVecAdd(moby->position, p->start_position, delta);
        moby->rot[2] = math_move_angle_toward_target(p->start_rotation[2], g_cuboids_l01[p->index].rotation[2], blend);
        moby->rot[1] = math_move_angle_toward_target(p->start_rotation[1], g_cuboids_l01[p->index].rotation[1], blend);
        moby->rot[0] = math_move_angle_toward_target(p->start_rotation[0], g_cuboids_l01[p->index].rotation[0], blend);
        if (p->t >= 1.0f) moby_set_state(moby, 3, -1);
        break;
    case 3:
        moby->flags |= MOBY_NO_UPDATE;
        break;
    }
    if (moby->state < 3) {
        FastVecSub(delta, moby->position, position);
        moby_ride_from_poses(p->track, delta, rotation, moby->rot);
    }
}
