#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PathFollowingUpdateVars {
    /* 0x00 */ u8 pad_00[0x26C];
    /* 0x26C */ s16 unk_26C;
    /* 0x26E */ s16 timer;
    /* 0x270 */ u8 pad_270[0x38];
    /* 0x2A8 */ f32 unk_2A8;
    /* 0x2AC */ u8 pad_2AC[0x4];
    /* 0x2B0 */ s16 allow_mode;
    /* 0x2B2 */ s16 unk_2B2;
    /* 0x2B4 */ s16 unk_2B4;
    /* 0x2B6 */ s16 unk_2B6;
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
} PathFollowingUpdateVars;

/* func_PAL_L23_003C3B70, the PAL copy of func_L23_003C02C8: the same C, where both 0x26E timer stores
 * take the 50 Hz scale, the speed step becomes 1/50 and the fourth argument of func_PAL_L23_003C3868
 * is 3. A unit of its own: it reads $gp data (D_L23_001AFA50, D_L23_001AFA54).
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
extern int enemy_probe_ahead_point_pal(void *);
extern void FastVecScale(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern int CollLine(void *,void *,int,void *,void *);
extern s32 math_random_int_below(s32);
extern void moby_play_anim_and_link_pal(char *,int,int,int,int,float);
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
extern void enemy_snap_to_ground_pal(char *,int);
/* Moves an enemy toward its target: dodges obstacles ahead, otherwise follows the path nodes toward the target and steers the moby and its child. (PAL) */
void path_following_update_pal(Moby *moby)
{
    float destination[4] __attribute__((aligned(16))),reference[4] __attribute__((aligned(16))),node[4] __attribute__((aligned(16))),direction[4] __attribute__((aligned(16)));
    float *target;
    PathFollowingUpdateVars *vars=moby->pvars;
    u8 *path;
    int arrived,allow,mode,choice,index,path_index,next,base;
    unsigned short allow_mode;
    float side,first,second;
    {
        float *copy_target=vars->target;
        qcopy(destination, copy_target);
        qcopy(reference, copy_target);
    }
    mothership_project_point_onto_surface((char *)reference,0.0f);
    target=vars->target;
    arrived=target==(&g_hero.motion) ? vars->unk_324 : IsPathClear(moby,moby->position,target);
    if (arrived==0 && vars->allow_mode==0 && vars->unk_26C==0) vars->allow_mode=1;
    if (vars->unk_26C!=0) goto timer;
    allow=1;
    allow_mode=(u16)vars->allow_mode;
    if (vars->allow_mode==2) allow=0;
    else if (vars->allow_mode==4) { if (arrived) allow=0; }
    else if (vars->target==(&g_hero.motion) && vars->unk_324!=0) allow=0;
    else {
        if (allow_mode==0 && arrived!=0) allow=0;
        else allow = vars->allow_mode==3 ? 0 : allow;
    }
    if (allow) {
        if (enemy_probe_ahead_point_pal(moby)) {
            qcopy(destination, vars->unk_2D0);
            qcopy(vars->unk_2E0, moby->position);
            vars->timer=((s32)(g_enemy_timer_base+math_random_int_range(-g_enemy_timer_base/2,g_enemy_timer_base/2))*5+2)/6;
            goto follow;
        }
        goto follow;
    }
    {
        vars->unk_326=0;
        FastVecScale(node,moby->rot_rows,g_enemy_probe_length);
        FastVecAdd(node,node,moby->position);
    if (CollLine(moby->position,node,17,moby,0) && g_tether_l23_hit_result && *(s16 *)(g_tether_l23_hit_result+0xAA)==0x7E5) {
        choice=math_random_int_below(3);
        switch (choice) {
        case 0: side=1.0f; vars->unk_26C=1; break;
        case 1: side=-1.0f; vars->unk_26C=1; break;
        case 2:
        default: {
            vars->unk_26C=-1;
            moby_play_anim_and_link_pal((char *)moby,3,0,3,1,1.0f);
            side=0.0f;
        }
        }
        if (side!=0.0f) {
            FastVecScale(direction,moby->rot_rows[1],side);
            FastVecAdd(direction,direction,moby->rot_rows);
            FastVecScale(direction,direction,12.0f);
            FastVecAdd(vars->unk_2D0,moby->position,direction);
            mothership_project_point_onto_surface(vars->unk_2D0,0.0f);
        }
        base=g_enemy_timer_base;
        vars->allow_mode=0;
        vars->unk_326=1;
        vars->timer=((s32)(g_enemy_timer_base+math_random_int_range(-base/2,base/2))*5+2)/6;
        goto follow;
    }
    }
    goto follow;
timer:
    if (vars->timer) FastDecTimer((s16 *)&vars->timer);
    if (!vars->timer) vars->unk_26C=0;
    if (vars->unk_26C==-1) return;
    qcopy(destination, vars->unk_2D0);
follow:
    mode=vars->allow_mode;
    if (mode==0) goto update;
    switch (mode) {
    case 1: {
        u8 *path;
        SelectNearestPathNode(moby,1);
        path=g_path_lists[g_path_piece_table[vars->unk_2B4]];
        {
            int initial_index=vars->unk_2B6;
            qcopy(node, (path+0x10+initial_index*16));
            vars->allow_mode=2;
            first=fast_vec_dist(path+0x10+initial_index*16,reference);
        }
        index=vars->unk_2B6;
        if (index==0) {
            second=fast_vec_dist(path+0x20,reference);
            if (second<first) {
                vars->unk_2B2=1;
                coll_project_point_on_segment(vars->unk_2C0,node,(float *)(path+0x20+vars->unk_2B6*16),moby->position);
            } else { VecQuad saved_node=*(VecQuad *)node; vars->unk_2B2=-1; *(VecQuad *)vars->unk_2C0=saved_node; }
        } else if (index==*(int *)((u8 *)path + 0)-1) {
            second=fast_vec_dist(path+(*(int *)((u8 *)path + 0)*16-4*4),reference);
            if (second<first) {
                vars->unk_2B2=-1;
                coll_project_point_on_segment(vars->unk_2C0,node,(float *)(path+vars->unk_2B6*16),moby->position);
            } else { VecQuad saved_node=*(VecQuad *)node; vars->unk_2B2=1; *(VecQuad *)vars->unk_2C0=saved_node; }
        } else {
            direction[0]=fast_vec_dist(path+index*16,reference);
            direction[1]=fast_vec_dist(path+0x20+vars->unk_2B6*16,reference);
            if (direction[0]<direction[1]) vars->unk_2B2=-1; else vars->unk_2B2=1;
            coll_project_point_on_segment(vars->unk_2C0,node,(float *)(path+0x10+vars->unk_2B2*16),moby->position);
        }
        mothership_project_point_onto_surface(vars->unk_2C0,0.0f);
        goto update;
    }
    case 2: {
        float *path_target=vars->unk_2C0;
        if (fast_vec_dist(moby->position,path_target)<2.0f) { vars->allow_mode=3; goto update; }
        qcopy(destination,path_target);
        goto update;
    }
    case 3: {
        if (fast_vec_dist(vars->unk_300,reference)<20.0f && arrived) { vars->allow_mode=4; goto update; }
        if (fast_vec_dist(moby->position,vars->unk_2C0)<2.0f) {
            next=vars->unk_2B6+vars->unk_2B2;
            if (next<0) path_choose_next_piece((char *)moby,g_path_end_masks[g_path_piece_table[vars->unk_2B4]].first,1,1);
            else {
                path_index=g_path_piece_table[vars->unk_2B4];
                if (next>=*(int *)((u8 *)(g_path_lists[path_index]) + 0)) {
                    path_choose_next_piece((char *)moby,g_path_end_masks[path_index].last,1,1);
                    goto load_path;
                }
                vars->unk_2B6=next;
            }
load_path:
            path=g_path_lists[g_path_piece_table[vars->unk_2B4]];
            qcopy(vars->unk_2C0, (path+0x10+vars->unk_2B6*16));
            mothership_project_point_onto_surface(vars->unk_2C0,0.0f);
        }
        qcopy(destination,vars->unk_2C0);
        goto update;
    }
    case 4: vars->allow_mode=0; goto update;
    default: goto update;
    }
update:
    FastVecSub(node,destination,moby->position);
    vec_scale_to_length(node,node,vars->unk_2A8*0.020000001f);
    moby_check_target_point_from_offset((char *)moby,destination);
    moby_copy_vector_to_child((char *)moby,(VecQuad *)node);
    enemy_snap_to_ground_pal((char *)moby,1);
}
