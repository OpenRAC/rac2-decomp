#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "globals/racer_trail_entry.h"

typedef struct {
    f32 start[4];
    u8 pad10[0x80 - 0x10];
    f32 origin[4];
    u8 pad90[0x100 - 0x90];
    f32 dir[4];
    f32 *from;
    f32 *to;
    s16 h118;
    u8 pad11A[0x128 - 0x11A];
    s16 h128;
    u8 pad12A[0x138 - 0x12A];
    s32 i138;
    s32 i13C;
    u32 color;
    s32 active;
    u8 *owner;
    u8 pad14C[0x150 - 0x14C];
} L04_5EE8Bolt;

extern RacerTrailEntry g_racer_trail_pool[];
/* trail_update_active_entries is a near miss: nonmatching/levels/func_L04_00415E28.c */

/* trail_clear_by_owner is a near miss: nonmatching/levels/func_L04_00415EA8.c */

/* Starts a trail: takes the first free entry of the trail pool and fills it from the owner and the given points (PAL). */
void racer_start_trail_pal(Moby *owner, f32 *pos, f32 *to, f32 *from)
{
    f32 start_offset[4] __attribute__((aligned(16)));
    f32 owner_matrix[16] __attribute__((aligned(16)));
    L04_5EE8Bolt *trail;
    s32 i;

    for (i = 0; i < 140; i++) {
        trail = &((L04_5EE8Bolt *)g_racer_trail_pool)[i];
        if (trail->active == 0) {
            trail->active = 1;
            FastVecAdd(start_offset, from, pos);
            FastVecAdd(trail->start, start_offset, to);
            matrix_from_basis_rows(owner_matrix, owner->rot_rows);
            transform_vector(trail->dir, pos, owner_matrix);
            qcopy(trail->origin, pos);
            trail->to = to;
            trail->i138 = 1;
            trail->from = from;
            trail->i13C = 0x19;
            trail->owner = owner;
            trail->color = 0x80858585;
            trail->h128 = 0;
            trail->h118 = 0;
            return;
        }
    }
}
