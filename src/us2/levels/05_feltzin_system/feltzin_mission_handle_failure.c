#include "common.h"
#include "pvars/feltzin_challenge.h"
#include "structs/moby.h"
#include "game/moby.h"

/* feltzin_mission_handle_failure_us2, the v2.00 copy of feltzin_mission_handle_failure: the same C, where the item strings
   0x31C9 and 0x31DE become 0x305F and 0x3074, and the second arm first calls pad_set_raw_input_value(10). */

extern s32 func_003062A0(u8 *a0);

extern void func_002FF9F8(s32 a0);

extern s32 func_0030CBA8(s32 a0);

extern void func_0037B210(void);

extern void pad_set_raw_input_value(unsigned int value);

extern void feltzin_challenge_reset(u8 *a0);

extern s32 g_feltzin_failure_flag __attribute__((sda));

void feltzin_mission_handle_failure_us2(Moby *actor, s32 mission)
{
    FeltzinChallengeVars *vars = actor->pvars;

    if (func_003062A0(&vars->first) == 0) {
        if (mission == 1)
            thrown_object_update(func_0030CBA8(0x305F), -1);
        else if (mission == 3) {
            pad_set_raw_input_value(0xA);
            thrown_object_update(func_0030CBA8(0x3074), -1);
        }
    } else {
        /* The two stores are written against the retail order: 0x48 first. */
        vars->first = 0x96;
        vars->delay = 0x1C20;
        func_002FF9F8(0x1E);
        feltzin_challenge_reset(actor);
        func_0037B210();
        g_feltzin_failure_flag = 0;
    }
}
