#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MissionVars {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
} MissionVars;

/* func_US2_L05_00422780, the v2.00 copy of func_L05_004209D8: the same C, where the item strings
   0x31C9 and 0x31DE become 0x305F and 0x3074, and the second arm first calls func_L00_0032B280(10). */



extern s32 func_003062A0(u8 *a0);

extern void func_002FF9F8(s32 a0);

extern s32 func_0030CBA8(s32 a0);

extern void thrown_object_update(s32 a0, s32 a1);

extern void func_0037B210(void);

extern void pad_set_raw_input_value(unsigned int value);

extern void feltzin_challenge_reset(u8 *a0);

extern s32 g_feltzin_failure_flag __attribute__((sda));

void feltzin_mission_handle_failure_us2(Moby *actor, s32 mode)
{
    MissionVars *p = actor->pvars;

    if (func_003062A0(&p->unk_48) == 0) {
        if (mode == 1)
            thrown_object_update(func_0030CBA8(0x305F), -1);
        else if (mode == 3) {
            pad_set_raw_input_value(0xA);
            thrown_object_update(func_0030CBA8(0x3074), -1);
        }
    } else {
        /* The two stores are written against the retail order: 0x48 first. */
        p->unk_48 = 0x96;
        p->unk_44 = 0x1C20;
        func_002FF9F8(0x1E);
        feltzin_challenge_reset(actor);
        func_0037B210();
        g_feltzin_failure_flag = 0;
    }
}
