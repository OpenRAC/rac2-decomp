#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SpinningTriggerBurstUpdateVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} SpinningTriggerBurstUpdateVars;

typedef int TI128 __attribute__((mode(TI)));
extern void moby_set_state(char *, int, int);
extern void *moby_get_hit(void *, int, int);
extern void mat_apply_offset_to_object(void *, float, float, float);
extern void part_spawn_masked_debris_pal(char *, int, char *, float, float, float, float, int);
extern int PlayMobySound(int, int, char *);
extern void DeleteMoby(char *);

/* A rotating trigger that waits to be hit, remembers if a certain object hit it, then bursts and removes itself. */
void spinning_trigger_burst_update_pal(Moby *moby)
{
    int state = moby->state;
    SpinningTriggerBurstUpdateVars *vars = moby->pvars;
    float vec[4];
    char *effect_slot;
    char *hit_moby;

    switch (state) {
    case 0:
        vars->unk_04 = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        mat_apply_offset_to_object(moby, 0.0f, 0.0f, -(*(float *)vars * 0.0003490659f));
        effect_slot = moby_get_hit(moby, 0x4010000, 0);
        if (effect_slot != 0) {
            hit_moby = *(char **)(effect_slot + 0x20);
            if (hit_moby != 0 && *(short *)(hit_moby + 0xAA) == 0x12C4) {
                vars->unk_04 = state;
            }
            moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        *(TI128 *)vec = 0;
        if (vars->unk_04 != 0) {
            vec[0] = -0.20000002f;
        } else {
            vec[0] = 0.20000002f;
        }
        part_spawn_masked_debris_pal(moby, 0x1FE, (char *)vec, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
        PlayMobySound(0, 0, moby);
        DeleteMoby(moby);
        break;
    }
}
