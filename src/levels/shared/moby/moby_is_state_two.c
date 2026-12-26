#include "common.h"
#include "pvars/hovering_object.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyCopyVars {
    /* 0x00 */ u8 pad_00[0x25];
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 pad_26[0x1A];
    /* 0x40 */ u8 unk_40;
} MobyCopyVars;

/* The private data of the object, as far as this file uses it. */
typedef struct MobyIs2Vars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
} MobyIs2Vars;

/* The private data of the object, as far as this file uses it. */
typedef struct MobyRebuildVars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 unk_30;
} MobyRebuildVars;

extern void func_0032B890(int, int, int);

typedef struct { u8 *child; float speed,turn,height; } CaptureState;
extern int moby_is_state_six(void *);
extern int flag_set_first_pending(void *);
extern void anim_start_blended(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern float FastAddRotations(float,float);

extern void func_0031E6A0(void *, int, int);
extern int func_0031E770(int);
extern void func_0031E3C0(void *, int, int, int);
extern int func_002F1BE0(void *);
extern float func_0031E808(float, float);
extern int func_002F3158(float);

extern void func_002F1F70(void *, void *, void *);
extern void func_002F20A0(void *, void *, void *);
extern void func_002F2270(void *, void *, float);
extern float func_0031E8D0(void);

/* func_L02_00410450 is defined in L02_00410450-controller-g8.c. */

/* func_L02_00410D00 is defined in L02_00410D00-g8.c. */

/* func_L02_00410E58 is defined in L02_00410E58.c. */

/* func_L02_00410F68 is defined in L02_00410F68-g8.c. */

/* Plays one of nine resident messages, chosen by the sub-object's state word. */
/* func_L02_004114A0 is defined in L02_004114A0.c. */

/* func_L02_00411530 is matched in L02_00411530.c (built with -frac2-hazard-labels). */

/* True while the record's state byte still says 2. */
int moby_is_state_two(Moby *object) {
    return object->state == 2;
}

/* Copies the sub-object's byte 0x40 down to its byte 0x25. */
void moby_copy_sub_byte_40_to_25(Moby *object) {
    MobyCopyVars *vars = object->pvars;
    vars->unk_25 = vars->unk_40;
}

/* Advance the captured child's rising and settling states. */
void capture_lift_update(Moby *object)
{
    CaptureState *state=object->pvars;
    if (state->child && moby_is_state_six(state->child)) {
        state->child=0;
        state->speed=0;
    }
    switch (object->state) {
    case 0:
        state->child=0;
        state->speed=0;
        moby_set_state(object,1,-1);
        if(object->next_seq) anim_start_blended(object,0,0,7);
        return;
    case 2:
        if (flag_set_first_pending(object)) {
            if(object->next_seq!=1) anim_start_blended(object,1,0,7);
            object->anim_speed=1;
        }
        if (!state->child) {
            moby_set_state(object,4,-1);
            return;
        }
        *(float *)(state->child+0x18)+=state->speed;
        *(float *)(state->child+0xF8)=FastAddRotations(*(float *)(state->child+0xF8),state->turn);
        if (!(object->anim_flags&2)) return;
        moby_set_state(object,3,-1);
        return;
    case 3:
        if (flag_set_first_pending(object)) object->anim_speed=0;
        if (!state->child) {
            moby_set_state(object,4,-1);
            return;
        }
        {
            u8 *data=*(u8 **)(state->child+0x68);
            *(float *)(state->child+0x18)+=state->speed;
            *(float *)(state->child+0xF8)=FastAddRotations(*(float *)(state->child+0xF8),state->turn);
            *(int *)(data+0xAC)=2;
            if (!(*(float *)(state->child+0x18)>object->position[2]+0.2f)) return;
            *(int *)(data+0xAC)=8;
        }
        moby_set_state(object,4,-1);
        return;
    case 4:
        if (flag_set_first_pending(object)) {
            if(object->next_seq!=2) anim_start_blended(object,2,0,7);
            object->anim_speed=1;
        }
        if (!(object->anim_flags&2)) return;
        if (state->child) state->height=*(float *)(state->child+0x18);
        moby_set_state(object,1,-1);
        if(object->next_seq) anim_start_blended(object,0,0,7);
        return;
    case 1:
        if (!state->child) return;
        if (*(float *)(state->child+0x18)==state->height)
            *(int *)(*(u8 **)(state->child+0x68)+0xAC)=2;
        else
            state->height=*(float *)(state->child+0x18);
        return;
    }
}

/* func_L02_00416720 is defined in L02_00410450-qcopy.c. */

/* True when the record is in state 1 and its sub-object holds a cleared origin. */
int moby_is_state_one_cleared_vars(Moby *object) {
    int result;
    MobyIs2Vars *vars;

    result = 0;
    vars = object->pvars;
    if (((object->state) == 1) && ((*(int *)vars) == 0) && ((vars->unk_04) == 0.0f)) {
        result = 1;
    }
    return result;
}

/* func_L02_00421860 is defined in L02_00421860-g8.c. */


/* func_L02_00422270 is defined in L02_00422270-g8.c. */

/* Rebuilds the sub-object's frame from the record's own transform. */
void moby_rebuild_frame_from_transform(Moby *object) {
    MobyRebuildVars *vars = object->pvars;
    u8 *position = object->position;

    func_002F1F70(vars, position, (u8 *)vars + 0x40);
    func_002F20A0(vars, vars, position);
    func_002F2270(vars, vars, 0.25f);
    vars->unk_30 = func_0031E8D0();
}

/* func_L02_00422538 is defined in L02_00410450-g8.c (this unit has no $gp access for it). */

extern void gfx_l02_draw_beam_strips(u8 *);
extern void gfx_draw_beam_end_flare(u8 *);
extern void gfx_draw_beam_spark_point(u8 *);

/* One setup pass, then the five body passes of the resident effect. */
void gfx_draw_beam_effect_passes(u8 *object) {
    int i;

    gfx_l02_draw_beam_strips(object);
    i = 4;
    gfx_draw_beam_end_flare(object);
    do {
        gfx_draw_beam_spark_point(object);
    } while (--i >= 0);
}

/* func_L02_00422720 is defined in L02_00422720-g8.c. */

/* func_L02_00422BB8 is defined in L02_00422BB8-g8.c. */

/* func_L02_00422D68 is defined in L02_00422D68-g8.c. */


/* Restarts the record's resident effect once it has settled, picking the
   variant by the resident query and the record's own byte 0x43. */
void moby_start_idle_anim_variant(u8 *object) {
    Moby *self = object;

    if (self->state != 0)
        return;
    func_0031E6A0(self, 1, -1);
    if (func_0031E770(2) != 0) {
        if (self->next_seq != 0)
            func_0031E3C0(self, 0, 0, 0xA);
    } else {
        if (self->next_seq != 1)
            func_0031E3C0(self, 1, 0, 0xA);
    }
}

/* func_L02_0042EDD0 is matched in L02_0042EDD0-g8.c (built with -frac2-no-annulled-wide-stores -frac2-zero-ti-barrier). */


/* Picks the evasive state the object should take while the resident timer runs. */
void moby_pick_evasive_anim_state(u8 *object) {
    Moby *self = object;
    HoveringObjectVars *vars = self->pvars;
    int nextMode;

    if (func_002F1BE0(&vars->turn_delay) == 0)
        return;
    if (vars->is_idle != 0 || func_0031E808(0.0f, 1.0f) < 0.8f) {
        if (self->seq != 1)
            nextMode = 1;
        else
            nextMode = 2;
        if (self->next_seq != nextMode)
            func_0031E3C0(self, nextMode, 0, 0x1E);
    } else {
        if (self->next_seq != 0)
            func_0031E3C0(self, 0, 0, 0x1E);
    }
    vars->turn_delay = func_002F3158(func_0031E808(135.0f, 225.0f));
}
