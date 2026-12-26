#include "structs/impact.h"
#include "names.h"

/* The part of the collision result that this file uses. */
typedef struct {
    u8 unk_00[0x14];
    /* 0x14 */ s32 next_impact; /* the place in g_impact_queue that is used next */
} CollisionResult;

extern CollisionResult g_collision_hit;
extern Impact g_impact_queue[];
extern float FastVecLength(void *vector);

/* Queues a hit for a moby. When a stronger one already waits for it, only the flags are added to that. */
void moby_queue_hit(Moby *target, Moby *source, int new_flags, void *position, void *push, float damage)
{
    int index = g_collision_hit.next_impact;
    int flags = 0;
    Impact *impact;

    if (target->hit_slot != MOBY_NO_HIT) {
        Impact *waiting = &g_impact_queue[target->hit_slot];

        if (waiting->target == target) {
            if (damage < waiting->damage) {
                waiting->flags |= new_flags;
                return;
            }
            flags = waiting->flags;
        }
    }
    impact = &g_impact_queue[index];
    impact->flags = new_flags | flags;
    impact->source = source;
    impact->target = target;
    impact->damage = damage;
    impact->second_damage = damage;
    impact->unk_3C = 0;
    if (FastVecLength(push) > 0.0001f) {
        impact->has_push = 1;
    } else {
        impact->has_push = 0;
    }
    qcopy(g_impact_queue[index].position, position);
    qcopy(g_impact_queue[index].push, push);
    target->hit_slot = index;
    g_collision_hit.next_impact = (index + 1) & (IMPACT_COUNT - 1);
}
