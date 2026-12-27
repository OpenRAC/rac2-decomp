#include "common.h"
#include "vector_math.h"
#include "game/collision.h"

#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
typedef struct {
    VecQuad position;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
} MobyDirectedState;
extern int part_alloc_effect_slot(void *obj, f32 x, f32 y, f32 z, void *src);
extern VecQuad hero_copy_vector_to_out(int, VecQuad *);
extern VecQuad hero_copy_vector_to_out(int, VecQuad *);

/* Spawns a directed projectile moby (class 0xEAA) at the position, aimed along the direction, and
 * returns it (PAL version). */
char *moby_spawn_directed_pal(void *owner, void *position, void *velocity)
{
    VecQuad up;
    VecQuad forward;
    Moby *moby;
    MobyDirectedState *vars;
    int effect_slot;

    gravity_get_up_direction(position, &up, 1);
    moby = CreateMoby(MOBY_CLASS_FLYING_SHOT);
    if (moby != 0) {
        vars = moby->pvars;
        vars->f10 = 0x43;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->state = 0;
        qcopy(moby->position, position);
        qcopy(vars, velocity);
        vars->f18 = 0;
        vars->f14 = 0;
        vec_scale_to_length(&forward, velocity, 1.0f);
        qcopy(moby->rot_rows, &forward);
        FastVecCross(moby->rot_rows[1], moby->rot_rows, &up);
        vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], 1.0f);
        FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows);
        moby->rot_rows[0][3] = moby->rot_rows[1][3] = moby->rot_rows[2][3] = 0.0f;
        effect_slot = part_alloc_effect_slot(moby, 1.0f, 1.0f, 1.0f, 0);
        vars->f1C = effect_slot;
        vars->f20 = (int)owner;
    }
    return moby;
}
