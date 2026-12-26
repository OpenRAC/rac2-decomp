#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ShipVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 next_target;
    /* 0x18 */ s32 target;
    /* 0x1C */ s32 unk_1C;
} ShipVars;

extern int slot_find_active_in_chain(int);
extern float *moby_get_private_value_0(void *);
extern void *ship_find_lock_target(void *,void *,void *);
extern void FastVecSub(void *,void *,void *);
extern float FastVecLength(void *),FastVecDot(void *,void *);
extern float FastArcSin(float),math_fabs(float);
extern int CollLine(void *,void *,int,void *,int);
extern char g_spawn_entry_table[];
extern int g_ship_lock_duration_alt __attribute__((sda)),g_ship_lock_duration_normal __attribute__((sda));
extern float g_ship_lock_angle_limit __attribute__((sda));
extern int g_feltzin_mission_index;
extern char g_camera_l05_position[];
/* Keeps the ship's target lock. It looks for a new enemy to lock onto and drops the lock when the enemy dies, drifts off to the side or is hidden. */
void ship_update_target_lock(Moby *object)
{
    float delta[4];
    ShipVars *state=object->pvars;
 int index=slot_find_active_in_chain(1);
    char *table;
    int limit;
    char *target;
    float *health;
    float length,dot;
    if(index<0 || *(int *)((table=g_spawn_entry_table)+index*40+20)<=0) {
        state->target=0; state->next_target=0; state->unk_1C=0;
        return;
    }
    limit=*(int *)(table+0x168)?g_ship_lock_duration_alt:g_ship_lock_duration_normal;
    target=(char *)state->target;
    if(!target) {
        char *nextTarget;
        object->collision=0;
        nextTarget=ship_find_lock_target((char *)state+0x20,0,(void *)state->next_target);
        object->collision=object->pclass->collision;
        if(nextTarget==(char *)state->next_target) {
            if(++state->unk_1C<=limit) return;
            state->unk_1C=limit;
            goto clamp;
        }
        *(char * *)&state->next_target=nextTarget;
    } else {
        {
            if ((u8)target[0x20] == 0xfe) goto invalid;
            if ((u8)target[0x20] == 0xfd) goto invalid;
            health=moby_get_private_value_0(target);
            if(health && *health<=0.0f) {
                invalid:
                state->unk_1C=state->target=0; return;
            }
            FastVecSub(delta,(char *)state->target+0x10,object->position);
            length=FastVecLength(delta);
            dot=FastVecDot(object->rot_rows,delta);
            if(length==0.0f) goto zeroLength;
            {
                object->collision=0;
                if(math_fabs(1.5707964f-FastArcSin(dot/length))>g_ship_lock_angle_limit*0.017453294f ||
                   (g_feltzin_mission_index%5==0 && CollLine(g_camera_l05_position,(char *)state->target+0x10,16,(void *)state->target,0))) {
                    state->target=0; state->next_target=0; state->unk_1C=0;
                } else { if(++state->unk_1C>limit) state->unk_1C=limit; }
                object->collision=object->pclass->collision;
            }
        }
        goto clamp;
zeroLength:
        state->target=0;
        state->next_target=0;
    }
    state->unk_1C=0;
clamp:
    if(state->unk_1C>limit) state->unk_1C=limit;
}
