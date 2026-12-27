#include "common.h"
#include "moby_classes.h"
#include "pal_frames.h"
#include "pvars/damosel_enemy2.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/math.h"
#include "globals/path_end_masks.h"

extern float g_enemy_probe_length __attribute__((sda));
extern int g_enemy_timer_base __attribute__((sda));
extern u8 *g_tether_hit_result_l23 NOT_SDA;
extern int *g_path_piece_table;
extern u8 *g_path_lists[];
extern PathEndMasks g_path_end_masks[];
extern void mothership_project_point_onto_surface(char *,float);
extern int IsPathClear(void *,void *,void *);
extern int enemy_probe_ahead_point_pal(void *);
extern void moby_play_anim_and_link_pal(char *,int,int,int,int,float);
extern void SelectNearestPathNode(void *,int);
extern void path_choose_next_piece(char *,u64,int,int);
extern void enemy_snap_to_ground_pal(char *,int);
/* Moves an enemy toward its target: dodges obstacles ahead, otherwise follows the path nodes toward the target and steers the moby and its child. (PAL) */
void path_following_update_pal(Moby *moby)
{
    float destination[4] __attribute__((aligned(16))),reference[4] __attribute__((aligned(16))),node[4] __attribute__((aligned(16))),direction[4] __attribute__((aligned(16)));
    Moby *target;
    DamoselEnemy2Vars *state=moby->pvars;
    u8 *path;
    int arrived,allow,mode,choice,index,path_index,next,base;
    unsigned short allow_mode;
    float side,first,second;
    {
        Moby *copy_target=state->target;
        qcopy(destination, copy_target);
        qcopy(reference, copy_target);
    }
    mothership_project_point_onto_surface((char *)reference,0.0f);
    target=(void *)state->target;
    arrived=(float *)target==g_hero.motion.pos ? state->sees_hero : IsPathClear(moby,moby->position,target);
    if (arrived==0 && state->allow_mode==0 && state->has_side==0) state->allow_mode=1;
    if (state->has_side == 0) {
        allow=1;
        allow_mode=(u16)state->allow_mode;
        if (state->allow_mode==2) allow=0;
        else if (state->allow_mode==4) { if (arrived) allow=0; }
        else if ((void *)state->target==g_hero.motion.pos && state->sees_hero!=0) allow=0;
        else {
            if (allow_mode==0 && arrived!=0) allow=0;
            else allow = state->allow_mode==3 ? 0 : allow;
        }
        if (allow) {
            if (enemy_probe_ahead_point_pal(moby)) {
                qcopy(destination, state->follow_point);
                qcopy(state->last_position, moby->position);
                state->timer_26E=PAL_FRAMES(g_enemy_timer_base+math_random_int_range(-g_enemy_timer_base/2,g_enemy_timer_base/2));
            }
        } else {
            {
                state->unk_326=0;
                FastVecScale(node,moby->rot_rows,g_enemy_probe_length);
                FastVecAdd(node,node,moby->position);
            if (CollLine(moby->position,node,17,moby,0) && g_tether_hit_result_l23 && ((Moby *)g_tether_hit_result_l23)->oclass==MOBY_CLASS_STATE_MACHINE_ENEMY) {
                choice=math_random_int_below(3);
                switch (choice) {
                case 0: side=1.0f; state->has_side=1; break;
                case 1: side=-1.0f; state->has_side=1; break;
                case 2:
                default: {
                    state->has_side=-1;
                    moby_play_anim_and_link_pal((char *)moby,3,0,3,1,1.0f);
                    side=0.0f;
                }
                }
                if (side!=0.0f) {
                    FastVecScale(direction,moby->rot_rows[1],side);
                    FastVecAdd(direction,direction,moby->rot_rows);
                    FastVecScale(direction,direction,12.0f);
                    FastVecAdd(state->follow_point,moby->position,direction);
                    mothership_project_point_onto_surface(state->follow_point,0.0f);
                }
                base=g_enemy_timer_base;
                state->allow_mode=0;
                state->unk_326=1;
                state->timer_26E=PAL_FRAMES(g_enemy_timer_base+math_random_int_range(-base/2,base/2));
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
            SelectNearestPathNode(moby,1);
            path=g_path_lists[g_path_piece_table[state->path_end]];
            {
                int initial_index=state->initial_index;
                qcopy(node, (path+0x10+initial_index*16));
                state->allow_mode=2;
                first=fast_vec_dist(path+0x10+initial_index*16,reference);
            }
            index=state->initial_index;
            if (index==0) {
                second=fast_vec_dist(path+0x20,reference);
                if (second<first) {
                    state->path_direction=1;
                    coll_project_point_on_segment(state->saved_node,node,(float *)(path+0x20+state->initial_index*16),moby->position);
                } else { VecQuad saved_node=*(VecQuad *)node; state->path_direction=-1; *(VecQuad *)state->saved_node=saved_node; }
            } else if (index==*(int *)(path)-1) {
                second=fast_vec_dist(path+(*(int *)(path)*16-4*4),reference);
                if (second<first) {
                    state->path_direction=-1;
                    coll_project_point_on_segment(state->saved_node,node,(float *)(path+state->initial_index*16),moby->position);
                } else { VecQuad saved_node=*(VecQuad *)node; state->path_direction=1; *(VecQuad *)state->saved_node=saved_node; }
            } else {
                direction[0]=fast_vec_dist(path+index*16,reference);
                direction[1]=fast_vec_dist(path+0x20+state->initial_index*16,reference);
                if (direction[0]<direction[1]) state->path_direction=-1; else state->path_direction=1;
                coll_project_point_on_segment(state->saved_node,node,(float *)(path+0x10+state->path_direction*16),moby->position);
            }
            mothership_project_point_onto_surface(state->saved_node,0.0f);
            break;
        }
        case 2: {
            float *path_target=state->saved_node;
            if (fast_vec_dist(moby->position,path_target)<2.0f) { state->allow_mode=3; break; }
            qcopy(destination,path_target);
            break;
        }
        case 3: {
            if (fast_vec_dist(state->goal,reference)<20.0f && arrived) { state->allow_mode=4; break; }
            if (fast_vec_dist(moby->position,state->saved_node)<2.0f) {
                next=state->initial_index+state->path_direction;
                if (next<0) path_choose_next_piece((char *)moby,g_path_end_masks[g_path_piece_table[state->path_end]].first,1,1);
                else {
                    path_index=g_path_piece_table[state->path_end];
                    if (next>=*(int *)(g_path_lists[path_index])) {
                        path_choose_next_piece((char *)moby,g_path_end_masks[path_index].last,1,1);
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
    FastVecSub(node,destination,moby->position);
    vec_scale_to_length(node,node,state->attack_delay*0.020000001f);
    moby_check_target_point_from_offset(moby,destination);
    moby_copy_vector_to_child(moby,node);
    enemy_snap_to_ground_pal(moby,1);
}
