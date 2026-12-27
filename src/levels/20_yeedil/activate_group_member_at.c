#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
/* Own unit, default game profile (-O2 -G0 -ffunction-sections).  It cannot share
 * group_count_active_members.c: that unit declares g_moby_pool_start_l20 as an unsigned int and
 * moby_set_state with an int first argument, and the unsigned-int spelling of the
 * slot walk compiles to a different loop (488 bytes).  The group walk's last two
 * predicates are in retail's order: the previous entry's high bit first, then the
 * list head.
 */
#include "structs/moby.h"
#include "structs/hero.h"

extern u16 *g_moby_group_lists_l20[];
extern int g_moby_group_count_l20 __attribute__((sda));
typedef u8 ActorSlot[0x100];
extern ActorSlot *g_moby_pool_start_l20 __attribute__((sda));
extern void cam_moby_init_tracking(void *, int, int, const void *, const void *, unsigned char, float);

/* Finds the first unused object in a group, puts it at the given position and launches it with the given velocity. Returns that object, or 0 if none is free. */
u8 *ActivateGroupMemberAt(int group, const float position[4], const float velocity[4], float lifetime)
{
    float delta[4] __attribute__((aligned(16)));
    float origin[4] __attribute__((aligned(16)));
    u16 *entry;
    Moby *actor;
    u8 *state;
    u16 flags;

    for (entry = g_moby_group_lists_l20[group];
         (u8)group != 0xFF && group <= g_moby_group_count_l20 && entry != 0 &&
         ((s16)entry[-1] >= 0 || entry == g_moby_group_lists_l20[group]);
         ++entry) {
        actor = g_moby_pool_start_l20[*entry & 0x7FFF];
        if (actor == 0)
            break;
        if (actor->state == 6) {
            qcopy(actor->position, position);
            actor->rot[2] = fast_arc_tan(
                g_hero.motion.pos[0] - actor->position[0],
                g_hero.motion.pos[1] - actor->position[1]);
            flags = actor->flags;
            flags = (flags & 0xFFBE) | 0x1000;
            actor->flags = flags;
            actor->collision = actor->pclass->collision;
            actor->flags = flags & 0xEFFF;
            anim_start_immediate((s8 *)actor, 7, 0);
            moby_set_state(actor, 7, 3);
            refresh_moby_spatial_bounds(actor);
            set_vector_unit_z(origin);
            FastVecCross(delta, origin, velocity);
            vec_set_direction_with_complement(delta, delta, PER_SEC(DEG(360)));
            state = actor->pvars;
            actor->pvars = state + 0x210;
            cam_moby_init_tracking(actor, 3, 0, velocity, delta, 0xFF, 15.0f);
            actor->pvars = state;
            *(float *)(state + 0x288) = lifetime;
            {
                int cycle = actor->pclass->collision;
                u16 control = actor->flags | MOBY_IS_TARGET;
                actor->ray_collision = 1;
                actor->collision = cycle;
                actor->flags = control;
            }
            return actor;
        }
    }
    return 0;
}
