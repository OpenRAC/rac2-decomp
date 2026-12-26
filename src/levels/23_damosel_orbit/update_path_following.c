#include "include_asm.h"
#include "common.h"
#include "pvars/damosel_enemy2.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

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
    DamoselEnemy2Vars *state=object->pvars;
    u8 *path;
    int arrived,allow,mode,choice,index,pathIndex,next,base;
    unsigned short allowMode;
    float side,first,second;
    {
        float *copyTarget=(void *)state->target;
        qcopy(destination, copyTarget);
        qcopy(reference, copyTarget);
    }
    mothership_project_point_onto_surface((char *)reference,0.0f);
    target=(void *)state->target;
    arrived=target==(&g_hero.motion) ? state->sees_hero : IsPathClear(object,object->position,target);
    if (arrived==0 && state->allow_mode==0 && state->has_side==0) state->allow_mode=1;
    if (state->has_side == 0) {
        allow=1;
        allowMode=(u16)state->allow_mode;
        if (state->allow_mode==2) allow=0;
        else if (state->allow_mode==4) { if (arrived) allow=0; }
        else if ((void *)state->target==(&g_hero.motion) && state->sees_hero!=0) allow=0;
        else {
            if (allowMode==0 && arrived!=0) allow=0;
            else allow = state->allow_mode==3 ? 0 : allow;
        }
        if (allow) {
            if (enemy_probe_ahead_point(object)) {
                qcopy(destination, state->follow_point);
                qcopy(state->last_position, object->position);
                state->timer_26E=math_random_int_range(-g_enemy_timer_base/2,g_enemy_timer_base/2)+g_enemy_timer_base;
            }
        } else {
            {
                state->unk_326=0;
                FastVecScale(node,object->rot_rows,g_enemy_probe_length);
                FastVecAdd(node,node,object->position);
            if (CollLine(object->position,node,17,object,0) && g_tether_l23_hit_result && *(s16 *)(g_tether_l23_hit_result+0xAA)==0x7E5 /* moby class 2021 */) {
                choice=math_random_int_below(3);
                switch (choice) {
                case 0: side=1.0f; state->has_side=1; break;
                case 1: side=-1.0f; state->has_side=1; break;
                case 2:
                default: {
                    state->has_side=-1;
                    moby_play_anim_and_link((char *)object,3,0,4,1,1.0f);
                    side=0.0f;
                }
                }
                if (side!=0.0f) {
                    FastVecScale(direction,object->rot_rows[1],side);
                    FastVecAdd(direction,direction,object->rot_rows);
                    FastVecScale(direction,direction,12.0f);
                    FastVecAdd(state->follow_point,object->position,direction);
                    mothership_project_point_onto_surface(state->follow_point,0.0f);
                }
                base=g_enemy_timer_base;
                state->allow_mode=0;
                state->unk_326=1;
                state->timer_26E=math_random_int_range(-base/2,base/2)+g_enemy_timer_base;
            }
            }
        }
    } else {
        if (state->timer_26E) FastDecTimer((s16 *)&state->timer_26E);
        if (!state->timer_26E) state->has_side=0;
        if (state->has_side==-1) return;
        qcopy(destination, state->follow_point);
    }
    mode=state->allow_mode;
    if (mode != 0) {
        switch (mode) {
        case 1: {
            u8 *path;
            SelectNearestPathNode(object,1);
            path=g_path_lists[g_path_piece_table[state->path_end]];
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
                    state->path_direction=1;
                    coll_project_point_on_segment(state->saved_node,node,(float *)(path+0x20+state->initial_index*16),object->position);
                } else { VecQuad savedNode=*(VecQuad *)node; state->path_direction=-1; *(VecQuad *)state->saved_node=savedNode; }
            } else if (index==*(int *)((u8 *)path + 0)-1) {
                second=fast_vec_dist(path+(*(int *)((u8 *)path + 0)*16-4*4),reference);
                if (second<first) {
                    state->path_direction=-1;
                    coll_project_point_on_segment(state->saved_node,node,(float *)(path+state->initial_index*16),object->position);
                } else { VecQuad savedNode=*(VecQuad *)node; state->path_direction=1; *(VecQuad *)state->saved_node=savedNode; }
            } else {
                direction[0]=fast_vec_dist(path+index*16,reference);
                direction[1]=fast_vec_dist(path+0x20+state->initial_index*16,reference);
                if (direction[0]<direction[1]) state->path_direction=-1; else state->path_direction=1;
                coll_project_point_on_segment(state->saved_node,node,(float *)(path+0x10+state->path_direction*16),object->position);
            }
            mothership_project_point_onto_surface(state->saved_node,0.0f);
            break;
        }
        case 2: {
            float *pathTarget=state->saved_node;
            if (fast_vec_dist(object->position,pathTarget)<2.0f) { state->allow_mode=3; break; }
            qcopy(destination,pathTarget);
            break;
        }
        case 3: {
            if (fast_vec_dist(state->goal,reference)<20.0f && arrived) { state->allow_mode=4; break; }
            if (fast_vec_dist(object->position,state->saved_node)<2.0f) {
                next=state->initial_index+state->path_direction;
                if (next<0) path_choose_next_piece((char *)object,g_path_end_masks[g_path_piece_table[state->path_end]].first,1,1);
                else {
                    pathIndex=g_path_piece_table[state->path_end];
                    if (next>=*(int *)((u8 *)(g_path_lists[pathIndex]) + 0)) {
                        path_choose_next_piece((char *)object,g_path_end_masks[pathIndex].last,1,1);
                    } else {
                        state->initial_index=next;
                    }
                }
                path=g_path_lists[g_path_piece_table[state->path_end]];
                qcopy(state->saved_node, (path+0x10+state->initial_index*16));
                mothership_project_point_onto_surface(state->saved_node,0.0f);
            }
            qcopy(destination,state->saved_node);
            break;
        }
        case 4: state->allow_mode=0; break;
        default: break;
        }
    }
    FastVecSub(node,destination,object->position);
    vec_scale_to_length(node,node,state->attack_delay*0.016666668f);
    moby_check_target_point_from_offset((char *)object,destination);
    moby_copy_vector_to_child((char *)object,(VecQuad *)node);
    enemy_snap_to_ground((char *)object,1);
}
