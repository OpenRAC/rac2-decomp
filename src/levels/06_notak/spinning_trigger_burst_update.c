#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SpinningTriggerVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 state_id;
} SpinningTriggerVars;

typedef int TI128 __attribute__((mode(TI)));

extern void moby_set_state(char *, int, int);
extern void *moby_get_hit(void *, int, int);
extern void mat_apply_offset_to_object(void *, float, float, float);
extern void part_spawn_masked_debris(char *, int, char *, float, float, float, float, int);
extern int PlayMobySound(int, int, char *);
extern void DeleteMoby(char *);

/* A rotating trigger that waits to be hit, remembers if a certain object hit it, then bursts and removes itself. */
void spinning_trigger_burst_update(Moby *obj)
{
    int stateId = obj->state;
    SpinningTriggerVars *vars = obj->pvars;
    float vec[4];
    char *hit;
    char *hitMoby;

    switch (stateId) {
    case 0:
        vars->state_id = 0;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        mat_apply_offset_to_object(obj, 0.0f, 0.0f, -(*(float *)vars * 0.0002908882452175021f));
        hit = moby_get_hit(obj, 0x4010000, 0);
        if (hit != 0) {
            hitMoby = *(char **)(hit + 0x20);
            if (hitMoby != 0 && *(short *)(hitMoby + 0xAA) == 0x12C4 /* moby class 4804 */) {
                vars->state_id = stateId;
            }
            moby_set_state(obj, 2, -1);
        }
        obj->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        *(TI128 *)vec = 0;
        if (vars->state_id != 0) {
            vec[0] = -0.16666667f;
        } else {
            vec[0] = 0.16666667f;
        }
        part_spawn_masked_debris(obj, 0x1FE, (char *)vec, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
        PlayMobySound(0, 0, obj);
        DeleteMoby(obj);
        break;
    }
}
