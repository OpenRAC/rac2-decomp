#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DobboHandleDamageVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 health;
    /* 0x24 */ u8 pad_24[0x2];
    /* 0x26 */ s16 can_take_hit;
    /* 0x28 */ u8 pad_28[0x4F];
    /* 0x77 */ s8 unk_77;
    /* 0x78 */ u8 pad_78[0x14];
    /* 0x8C */ s32 unk_8C;
} DobboHandleDamageVars;

extern void ref_L09_003F0378_00(void);
extern s32 ref_L09_003F0378_01(f32);
extern void ref_L09_003F0378_02(void *, s32, s32, s32);
extern void ref_L09_003F0378_03(void *, s32, s32);
extern s32 ref_L09_003F0378_04(void *, s32, s32);
extern f32 ref_L09_003F0378_05(void *, s32);
extern void ref_L09_003F0378_06(void *, void *);
extern void ref_L09_003F0378_07(void *, s32);
extern void ref_L09_003F0378_08(void *, s32, s32, s32, f32, f32);

void dobbo_handle_damage_pal(Moby *moby) {
    DobboHandleDamageVars *vars;
    s32 hit_flag;
    s32 hit_result;
    s32 is_dead ;
    void *hit_info;
    f32 new_health;
    f32 damage;

    vars = moby->pvars;
    if (moby->behavior == 0) {
        hit_info = (u8 *)vars + 0x70;
        ref_L09_003F0378_00();
    } else {
        hit_info = (u8 *)vars + 0x70;
        hit_flag = 0;
        hit_result = ref_L09_003F0378_04(moby, 0x10000, 0);
        is_dead = vars->can_take_hit < 1;
        hit_flag = is_dead ? hit_result : hit_flag;
        damage = ref_L09_003F0378_05(moby, hit_flag);
        if (hit_flag != 0) {
            if (damage > 0.0f) {
                new_health = vars->health - damage;
                vars->health = new_health;
                if (new_health <= 0.0f) {
                    ref_L09_003F0378_03(moby, 6, 4);
                } else {
                    vars->unk_77 = (s8)(ref_L09_003F0378_01(damage * 20.0f) + 0x64);
                    ref_L09_003F0378_06(moby, hit_info);
                    if (moby->next_seq != 4) {
                        ref_L09_003F0378_02(moby, 4, 0, 1);
                    }
                    ref_L09_003F0378_03(moby, 5, -1);
                }
            }
        }
        moby->hit_slot = MOBY_NO_HIT;
    }
    ref_L09_003F0378_07(moby, (s32)hit_info);
    ref_L09_003F0378_08(moby, vars->unk_8C, 0, 0, 0.0f, 0.0f);
}
