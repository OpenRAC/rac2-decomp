#include "include_asm.h"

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
extern void moby_destroy_with_explosion_pal(char *);
extern void vec_scale_to_length(void *, void *, float);
extern int flag_is_third_pending_set(char *);
extern int flag_set_first_pending(char *);
extern int PlayMobySound(int, int, char *);
extern void yeedil_wake_group_troopers(char *);
extern void *jtbl_002B5940[];

/* Runs the swinging arm (moby class 4584). It goes through its raise, drop and settle steps and keeps its linked object attached to it. (PAL) */
void swinging_l20_arm_update_pal(Moby *obj) {
    /* Keep all eight destinations represented by the level's dispatch table. */
    static void *volatile states[] = {
        &&c0, &&c1, &&c2, &&c3, &&c4, &&c5, &&c6, &&c7
    };
    Vec4 forward, side;
    unsigned int sel;
    SwingingArmVars *state = obj->pvars;
    char *target = g_group_l20_member_table + (*(int *)state << 8);

    sel = obj->state;
    if (sel >= 8) goto c7;
    goto *jtbl_002B5940[sel];
    c0:
        if (state->unk_08>=0) state->unk_10=(char *)(g_group_l20_member_table+(state->unk_08<<8));
        else state->unk_10=0;
        moby_set_state(obj, 1, -1); goto c7;
    c1:
        if (flag_is_third_pending_set(target)) {
            PlayMobySound(0, 0, obj);
            moby_set_state(obj, 2, -1);
        }
        if (g_moby_group_flags[(unsigned char)(s8)obj->mission+g_current_map_index*16]&0x80) {
            obj->rot[0]=fast_subtract_rotations(obj->rot[0], 1.5707965f);
            moby_set_state(obj, 6, -1);
        }
        goto c7;
    c2:
        math_step_value_toward_target(obj->rot, &state->unk_04, -1.5707965f, 0.000767945f, 251.32744f, 349.06592f);
        if (obj->rot[0]<=-0.785398245f) {
            Moby *other=state->unk_10;
            if (other && other->oclass==MOBY_CLASS_MEGACORP_HOVER_TANK && (unsigned char)(s8)other->state!=MOBY_FREE && (unsigned char)(s8)other->state!=MOBY_DELETED)
                moby_destroy_with_explosion_pal(other);
        }
        if (obj->rot[0]<=-1.5707965f) { state->unk_04=0; moby_set_state(obj, 3, -1); PlayMobySound(1, 0, obj); }
        goto c7;
    c3:
        math_step_value_toward_target(obj->rot, &state->unk_04, -1.308997f, 0.025132746f, 0.00062831864f, 1.0471977f);
        if (obj->rot[0]>=-1.308997f) { state->unk_04=0; moby_set_state(obj, 4, -1); }
        goto c7;
    c4:
        math_step_value_toward_target(obj->rot, &state->unk_04, -1.5707965f, 0.00062831864f, 0.25132746f, 3.4906592f);
        if (obj->rot[0]<=-1.5707965f) { state->unk_04=0; moby_set_state(obj, 5, -1); PlayMobySound(1, 0, obj); }
        goto c7;
    c5:
        math_step_value_toward_target(obj->rot, &state->unk_04, -1.48353f, 0.025132746f, 0.00062831864f, 1.0471977f);
        if (obj->rot[0]>=-1.48353f) { state->unk_04=0; moby_set_state(obj, 6, -1); }
        goto c7;
    c6:
        if (flag_set_first_pending(obj)) yeedil_wake_group_troopers(obj);
        math_step_value_toward_target(obj->rot, &state->unk_04, -1.5707965f, 0.00062831864f, 0.25132746f, 3.4906592f);
        if (obj->rot[0]<=-1.5707965f) { state->unk_04=0; moby_set_state(obj, 7, -1); PlayMobySound(1, 0, obj); }
        goto c7;
    c7:
    {
        char *pos = target + 0x10;

        qcopy(pos, obj->position);
        vec_scale_to_length(&forward, obj->rot_rows[2], 5.7f);
        FastVecAdd(pos, pos, (char *)&forward);
        vec_scale_to_length(&side, obj->rot_rows[1], 0.35f);
        FastVecAdd(pos, pos, (char *)&side);
    }
}

