#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SwingingArmVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ void *unk_10;
} SwingingArmVars;

typedef int TI128 __attribute__((mode(TI)));
typedef union {
    TI128 q;
    float f[4];
} Vec4;

extern char *g_group_l20_member_table __attribute__((sda));
extern void moby_set_state(char *, int, int);
extern float fast_subtract_rotations(float, float);
extern void FastVecAdd(char *, char *, char *);
extern unsigned char g_moby_group_flags[];
extern float math_step_value_toward_target(char *, char *, float, float, float, float);
extern int g_current_map_index __attribute__((sda));
extern void moby_destroy_with_explosion(char *);
extern void vec_scale_to_length(void *, void *, float);
extern int flag_is_third_pending_set(char *);
extern int flag_set_first_pending(char *);
extern int PlayMobySound(int, int, char *);
extern void yeedil_wake_group_troopers(char *);
extern void *jtbl_002B5940[];

/* Runs the swinging arm (moby class 4584). It goes through its raise, drop and settle steps and keeps its linked object attached to it. */
void swinging_l20_arm_update(Moby *moby) {
    /* Keep all eight destinations represented by the level's dispatch table. */
    static void *volatile states[] = {
        &&c0, &&c1, &&c2, &&c3, &&c4, &&c5, &&c6, &&c7
    };
    Vec4 up_offset, side_offset;
    unsigned int arm_state;
    SwingingArmVars *state = moby->pvars;
    char *linked = g_group_l20_member_table + (*(int *)state << 8);

    arm_state = moby->state;
    if (arm_state >= 8) goto c7;
    goto *jtbl_002B5940[arm_state];
    c0:
        if (state->unk_08>=0) state->unk_10=(char *)(g_group_l20_member_table+(state->unk_08<<8));
        else state->unk_10=0;
        moby_set_state(moby, 1, -1); goto c7;
    c1:
        if (flag_is_third_pending_set(linked)) {
            PlayMobySound(0, 0, moby);
            moby_set_state(moby, 2, -1);
        }
        if (g_moby_group_flags[(unsigned char)(s8)moby->mission+g_current_map_index*16]&0x80) {
            moby->rot[0]=fast_subtract_rotations(moby->rot[0], 1.57079649f);
            moby_set_state(moby, 6, -1);
        }
        goto c7;
    c2:
        math_step_value_toward_target(moby->rot, &state->unk_04, -1.57079649f, 0.000533295097f, 174.532944f, 290.888275f);
        if (moby->rot[0]<=-0.785398245f) {
            char *tank=state->unk_10;
            if (tank && *(short *)(tank + 0xAA)==MOBY_CLASS_MEGACORP_HOVER_TANK && (unsigned char)tank[0x20]!=0xFE && (unsigned char)tank[0x20]!=0xFD)
                moby_destroy_with_explosion(tank);
        }
        if (moby->rot[0]<=-1.57079649f) { state->unk_04=0; moby_set_state(moby, 3, -1); PlayMobySound(1, 0, moby); }
        goto c7;
    c3:
        math_step_value_toward_target(moby->rot, &state->unk_04, -1.30899704f, 0.0174532942f, 0.000436332368f, 0.87266475f);
        if (moby->rot[0]>=-1.30899704f) { state->unk_04=0; moby_set_state(moby, 4, -1); }
        goto c7;
    c4:
        math_step_value_toward_target(moby->rot, &state->unk_04, -1.57079649f, 0.000436332368f, 0.17453295f, 2.90888262f);
        if (moby->rot[0]<=-1.57079649f) { state->unk_04=0; moby_set_state(moby, 5, -1); PlayMobySound(1, 0, moby); }
        goto c7;
    c5:
        math_step_value_toward_target(moby->rot, &state->unk_04, -1.48353004f, 0.0174532942f, 0.000436332368f, 0.87266475f);
        if (moby->rot[0]>=-1.48353004f) { state->unk_04=0; moby_set_state(moby, 6, -1); }
        goto c7;
    c6:
        if (flag_set_first_pending(moby)) yeedil_wake_group_troopers(moby);
        math_step_value_toward_target(moby->rot, &state->unk_04, -1.57079649f, 0.000436332368f, 0.17453295f, 2.90888262f);
        if (moby->rot[0]<=-1.57079649f) { state->unk_04=0; moby_set_state(moby, 7, -1); PlayMobySound(1, 0, moby); }
        goto c7;
    c7:
    {
        char *pos = linked + 0x10;

        qcopy(pos, moby->position);
        vec_scale_to_length(&up_offset, moby->rot_rows[2], 5.7f);
        FastVecAdd(pos, pos, (char *)&up_offset);
        vec_scale_to_length(&side_offset, moby->rot_rows[1], 0.35f);
        FastVecAdd(pos, pos, (char *)&side_offset);
    }
}
