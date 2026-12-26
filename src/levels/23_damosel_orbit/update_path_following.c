#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdatePathFollowingVars {
    /* 0x00 */ u8 pad_00[0x26C];
    /* 0x26C */ s16 unk_26C;
    /* 0x26E */ s16 timer;
    /* 0x270 */ u8 pad_270[0x38];
    /* 0x2A8 */ f32 unk_2A8;
    /* 0x2AC */ u8 pad_2AC[0x4];
    /* 0x2B0 */ s16 allow_mode;
    /* 0x2B2 */ s16 unk_2B2;
    /* 0x2B4 */ s16 unk_2B4;
    /* 0x2B6 */ s16 initial_index;
    /* 0x2B8 */ u8 pad_2B8[0x8];
    /* 0x2C0 */ f32 unk_2C0[4];
    /* 0x2D0 */ f32 unk_2D0[4];
    /* 0x2E0 */ f32 unk_2E0[4];
    /* 0x2F0 */ u8 pad_2F0[0x10];
    /* 0x300 */ f32 unk_300[4];
    /* 0x310 */ u8 pad_310[0x10];
    /* 0x320 */ void *target;
    /* 0x324 */ s16 unk_324;
    /* 0x326 */ s16 unk_326;
} UpdatePathFollowingVars;

/* func_L23_003C02C8 is a unit of its own: it reads $gp data (D_L23_001AFA50, D_L23_001AFA54).
 * The probe's 0x326 store is a struct member at a varying address, which alias analysis keeps
 * apart from the fixed scalar D_L23_001AFA50, so the probe length loads straight into $f12. */

typedef struct { u64 first,last; } L23PathLinks;
extern float g_enemy_probe_length __attribute__((sda));
extern int g_enemy_timer_base __attribute__((sda));
extern u8 *g_tether_l23_hit_result NOT_SDA;
extern int *g_path_piece_table;
extern u8 *g_path_lists[];
extern L23PathLinks g_path_end_masks[];
extern void mothership_project_point_onto_surface(char *,float);
extern int IsPathClear(void *,void *,void *);
extern int enemy_probe_ahead_point(void *);
extern void FastVecScale(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern int CollLine(void *,void *,int,void *,void *);
extern s32 math_random_int_below(s32);
extern void moby_play_anim_and_link(char *,int,int,int,int,float);
extern s32 math_random_int_range(s32,s32);
extern int FastDecTimer(s16 *);
extern float fast_vec_dist(void *,void *);
extern void SelectNearestPathNode(void *,int);
extern f32 coll_project_point_on_segment(f32 *,const f32 *,const f32 *,const f32 *);
extern void path_choose_next_piece(char *,u64,int,int);
extern void FastVecSub(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern int moby_check_target_point_from_offset(char *,void *);
extern int moby_copy_vector_to_child(char *,VecQuad *);
extern void enemy_snap_to_ground(char *,int);
/* Steers the enemy along its path nodes toward its target, dodging sideways when blocked and stopping to wait when it must. */
void UpdatePathFollowing(Moby *object)
{
    float destination[4] __attribute__((aligned(16))),reference[4] __attribute__((aligned(16))),node[4] __attribute__((aligned(16))),direction[4] __attribute__((aligned(16)));
    float *target;
    UpdatePathFollowingVars *state=object->pvars;
    u8 *path;
    int arrived,allow,mode,choice,index,pathIndex,next,base;
    unsigned short allowMode;
    float side,first,second;
    {
        float *copyTarget=state->target;
        qcopy(destination, copyTarget);
        qcopy(reference, copyTarget);
    }
    mothership_project_point_onto_surface((char *)reference,0.0f);
    target=state->target;
    arrived=target==(&g_hero.motion) ? state->unk_324 : IsPathClear(object,object->position,target);
    if (arrived==0 && state->allow_mode==0 && state->unk_26C==0) state->allow_mode=1;
    if (state->unk_26C!=0) goto timer;
    allow=1;
    allowMode=(u16)state->allow_mode;
    if (state->allow_mode==2) allow=0;
    else if (state->allow_mode==4) { if (arrived) allow=0; }
    else if (state->target==(&g_hero.motion) && state->unk_324!=0) allow=0;
    else {
        if (allowMode==0 && arrived!=0) allow=0;
        else allow = state->allow_mode==3 ? 0 : allow;
    }
    if (allow) {
        if (enemy_probe_ahead_point(object)) {
            qcopy(destination, state->unk_2D0);
            qcopy(state->unk_2E0, object->position);
            state->timer=math_random_int_range(-g_enemy_timer_base/2,g_enemy_timer_base/2)+g_enemy_timer_base;
            goto follow;
        }
        goto follow;
    }
    {
        state->unk_326=0;
        FastVecScale(node,object->rot_rows,g_enemy_probe_length);
        FastVecAdd(node,node,object->position);
    if (CollLine(object->position,node,17,object,0) && g_tether_l23_hit_result && *(s16 *)(g_tether_l23_hit_result+0xAA)==0x7E5 /* moby class 2021 */) {
        choice=math_random_int_below(3);
        switch (choice) {
        case 0: side=1.0f; state->unk_26C=1; break;
        case 1: side=-1.0f; state->unk_26C=1; break;
        case 2:
        default: {
            state->unk_26C=-1;
            moby_play_anim_and_link((char *)object,3,0,4,1,1.0f);
            side=0.0f;
        }
        }
        if (side!=0.0f) {
            FastVecScale(direction,object->rot_rows[1],side);
            FastVecAdd(direction,direction,object->rot_rows);
            FastVecScale(direction,direction,12.0f);
            FastVecAdd(state->unk_2D0,object->position,direction);
            mothership_project_point_onto_surface(state->unk_2D0,0.0f);
        }
        base=g_enemy_timer_base;
        state->allow_mode=0;
        state->unk_326=1;
        state->timer=math_random_int_range(-base/2,base/2)+g_enemy_timer_base;
        goto follow;
    }
    }
    goto follow;
timer:
    if (state->timer) FastDecTimer((s16 *)&state->timer);
    if (!state->timer) state->unk_26C=0;
    if (state->unk_26C==-1) return;
    qcopy(destination, state->unk_2D0);
follow:
    mode=state->allow_mode;
    if (mode==0) goto update;
    switch (mode) {
    case 1: {
        u8 *path;
        SelectNearestPathNode(object,1);
        path=g_path_lists[g_path_piece_table[state->unk_2B4]];
        {
            int initialIndex=state->initial_index;
            qcopy(node, (path+0x10+initialIndex*16));
            state->allow_mode=2;
            first=fast_vec_dist(path+0x10+initialIndex*16,reference);
        }
        index=state->initial_index;
        if (index==0) {
            second=fast_vec_dist(path+0x20,reference);
            if (second<first) {
                state->unk_2B2=1;
                coll_project_point_on_segment(state->unk_2C0,node,(float *)(path+0x20+state->initial_index*16),object->position);
            } else { VecQuad savedNode=*(VecQuad *)node; state->unk_2B2=-1; *(VecQuad *)state->unk_2C0=savedNode; }
        } else if (index==*(int *)((u8 *)path + 0)-1) {
            second=fast_vec_dist(path+(*(int *)((u8 *)path + 0)*16-4*4),reference);
            if (second<first) {
                state->unk_2B2=-1;
                coll_project_point_on_segment(state->unk_2C0,node,(float *)(path+state->initial_index*16),object->position);
            } else { VecQuad savedNode=*(VecQuad *)node; state->unk_2B2=1; *(VecQuad *)state->unk_2C0=savedNode; }
        } else {
            direction[0]=fast_vec_dist(path+index*16,reference);
            direction[1]=fast_vec_dist(path+0x20+state->initial_index*16,reference);
            if (direction[0]<direction[1]) state->unk_2B2=-1; else state->unk_2B2=1;
            coll_project_point_on_segment(state->unk_2C0,node,(float *)(path+0x10+state->unk_2B2*16),object->position);
        }
        mothership_project_point_onto_surface(state->unk_2C0,0.0f);
        goto update;
    }
    case 2: {
        float *pathTarget=state->unk_2C0;
        if (fast_vec_dist(object->position,pathTarget)<2.0f) { state->allow_mode=3; goto update; }
        qcopy(destination,pathTarget);
        goto update;
    }
    case 3: {
        if (fast_vec_dist(state->unk_300,reference)<20.0f && arrived) { state->allow_mode=4; goto update; }
        if (fast_vec_dist(object->position,state->unk_2C0)<2.0f) {
            next=state->initial_index+state->unk_2B2;
            if (next<0) path_choose_next_piece((char *)object,g_path_end_masks[g_path_piece_table[state->unk_2B4]].first,1,1);
            else {
                pathIndex=g_path_piece_table[state->unk_2B4];
                if (next>=*(int *)((u8 *)(g_path_lists[pathIndex]) + 0)) {
                    path_choose_next_piece((char *)object,g_path_end_masks[pathIndex].last,1,1);
                    goto loadPath;
                }
                state->initial_index=next;
            }
loadPath:
            path=g_path_lists[g_path_piece_table[state->unk_2B4]];
            qcopy(state->unk_2C0, (path+0x10+state->initial_index*16));
            mothership_project_point_onto_surface(state->unk_2C0,0.0f);
        }
        qcopy(destination,state->unk_2C0);
        goto update;
    }
    case 4: state->allow_mode=0; goto update;
    default: goto update;
    }
update:
    FastVecSub(node,destination,object->position);
    vec_scale_to_length(node,node,state->unk_2A8*0.016666668f);
    moby_check_target_point_from_offset((char *)object,destination);
    moby_copy_vector_to_child((char *)object,(VecQuad *)node);
    enemy_snap_to_ground((char *)object,1);
}
