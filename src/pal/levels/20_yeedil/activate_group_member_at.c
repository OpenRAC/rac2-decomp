#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern u16 *g_group_l20_id_lists[];
extern int g_group_count __attribute__((sda));
typedef u8 ActorSlot[0x100];
extern ActorSlot *g_group_l20_member_table __attribute__((sda));
typedef struct { u8 prefix[0x80]; float position[4]; } ResidentPoseView;
extern ResidentPoseView g_hero_state;
extern float fast_arc_tan(float, float);
extern void anim_start_immediate(s8 *, int, int);
extern void moby_set_state(void *, int, int);
extern void func_002A0F48(void *);
extern void set_vector_unit_z(void *);
extern void FastVecCross(void *, const void *, const void *);
extern void vec_set_direction_with_complement(float *, float *, float);
extern void cam_moby_init_tracking_pal(void *, int, int, const void *, const void *, unsigned char, float);

/* Finds the first unused object in a group, puts it at the given position and launches it with the given velocity. Returns that object, or 0 if none is free. (PAL version) */
u8 *ActivateGroupMemberAt_pal(int group, const float position[4], const float velocity[4], float lifetime)
{
    float delta[4] __attribute__((aligned(16)));
    float origin[4] __attribute__((aligned(16)));
    u16 *entry;
    Moby *actor;
    u8 *state;
    u16 flags;

    for (entry = g_group_l20_id_lists[group];
         (u8)group != 0xFF && group <= g_group_count && entry != 0 &&
         ((s16)entry[-1] >= 0 || entry == g_group_l20_id_lists[group]);
         ++entry) {
        actor = g_group_l20_member_table[*entry & 0x7FFF];
        if (actor == 0)
            break;
        if (actor->state == 6) {
            qcopy(actor->position, position);
            actor->rot[2] = fast_arc_tan(
                g_hero_state.position[0] - actor->position[0],
                g_hero_state.position[1] - actor->position[1]);
            flags = actor->flags;
            flags = (flags & 0xFFBE) | 0x1000;
            actor->flags = flags;
            actor->collision = *(int *)(actor->pclass + 0x10);
            actor->flags = flags & 0xEFFF;
            anim_start_immediate((s8 *)actor, 7, 0);
            moby_set_state(actor, 7, 3);
            func_002A0F48(actor);
            set_vector_unit_z(origin);
            FastVecCross(delta, origin, velocity);
            vec_set_direction_with_complement(delta, delta, 0.12566373f);
            state = actor->pvars;
            actor->pvars = state + 0x210;
            cam_moby_init_tracking_pal(actor, 3, 0, velocity, delta, 0xFF, 15.0f);
            actor->pvars = state;
            *(float *)(state + 0x288) = lifetime;
            {
                int cycle = *(int *)(actor->pclass + 0x10);
                u16 control = actor->flags | 0x1000;
                actor->ray_collision = 1;
                actor->collision = cycle;
                actor->flags = control;
            }
            return actor;
        }
    }
    return 0;
}

