#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PairGameUpdateVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
} PairGameUpdateVars;

/* func_PAL_L00_003B9E80: the PAL copy of func_L00_003B63D8 (src/levels/shared/gameplay/objects/pair_update.c),
   with its rates and frame counts for 50 Hz: a 60 Hz count n becomes (n * 5 + 2) / 6 (the
   >= 91 test is >= 76, and the closing limit is converted), and the 1/15 and 1/3600 rates
   are 0.08 and 0.0004.

   The closing test compares a copy of the frame counter, old, made after the incremented counter
   is stored. Retail allocates the counter as if that copy were kept and tied to it: the counter
   takes $v1 ahead of the divisor 6 and the limit. Built with -frac2-keep-user-copies, which keeps
   the copy through cse and combine (tools/compiler/transformers/keep_user_copies.py); the copy
   then costs no instruction. func_PAL_L09_0040FD68 has the same counter copy. */
typedef unsigned int TI128 __attribute__((mode(TI)));
typedef union {TI128 q;float v[4];} Vector;

/* Measured camera prefix: its position precedes the three-row basis. */
typedef struct {
    float position[4];
    u8 reserved10[0x220];
    float basis[3][4];
} CameraBasisPrefix;
typedef struct NODE NODE;
typedef void (*DrawCallback_r002E6CF0)(void *);
extern unsigned int g_pad_held_flags[];
extern int g_game_l00_mode MACRO_ADDR;
extern int mode_gp SDATA(D_L00_001A8F00);
extern int g_cinematic_phase_flag MACRO_ADDR;
extern float g_hero_scalar_transition_value;
extern CameraBasisPrefix g_camera_l00_position;
extern float g_pair_game_update_pull __attribute__((sda));
extern int g_pair_game_timer_limit __attribute__((sda));
extern void moby_set_state(unsigned char *,unsigned char,int),DeleteMoby(void *);
extern int request_begin_slot(int,int,int,int,unsigned char *),request_end_slot(int,int);
extern int InitializePairedObjects(void *);
extern void UpdatePairedObjects(void *),moby_update_same_class(void *),part_spawn_camera_sparkles(void *),pair_game_spawn_background_particles(void *);
extern void pair_game_draw_scores(void *),gfx_add_draw_callback_first(DrawCallback_r002E6CF0,void *),pair_game_destroy_objects(NODE *);
extern float ApproachValue(float *,float,float);
extern void euler_rotation_basis(float *,float *),matrix_from_basis_rows(void *,void *),FastVecSub(void *,void *,void *),matrix_mul_vec3(void *,void *,void *);
extern void pair_game_wrap_coordinates(float *,float *),pair_game_apply_centre_pull(float,float,float,float *,float *),FastVecAdd(void *,void *,void *),vec_scale_to_length(void *,void *,float);
extern void part_spawn_two_colored_sparkles(unsigned char *,void *);
extern int coll_sweep_from_object(void *,float *,float,int,float,float,int,int,int);
/* Runs the two-ship minigame object and its shots. It starts the game, updates the scene, and moves
 * each shot until it hits the middle or times out. (PAL: 50 Hz timings) */
void pair_game_update_pal(Moby *object)
{
    Vector point;
    /* 00283698 reads three source rows and writes all four destination rows. */
    float inverse[4][4];
    Vector velocity,spawn,offset;
    PairGameUpdateVars *context=object->pvars;
    int mode;
    switch(object->state) { case 0: {
        if(!g_game_l00_mode) {request_begin_slot(7,1,(int)object,2,0);return;}
        if(g_game_l00_mode==7 && InitializePairedObjects(object)) {
            point.q=0;point.v[1]=1.5707964f;
            euler_rotation_basis(g_camera_l00_position.basis,point.v);
            moby_set_state(object,1,-1);return;
        }
        { unsigned timer=*(unsigned short *)((u8 *)object + 0x96),old=timer++;
          *(unsigned short *)((u8 *)object + 0x96)=timer; if(old<6)return; }
        DeleteMoby(object);return;
    break; } case 1: {
        g_cinematic_phase_flag=1;
        UpdatePairedObjects(object);
        moby_update_same_class(object);
        part_spawn_camera_sparkles(object);
        pair_game_spawn_background_particles(object);
        gfx_add_draw_callback_first(pair_game_draw_scores,object);
        if(context->unk_60 && context->unk_64++>=76) {
            ApproachValue(&g_hero_scalar_transition_value,1.0f,0.080000006f);
            mode=mode_gp;
            if(g_hero_scalar_transition_value>=1.0f) {
                pair_game_destroy_objects((NODE *)object);
                InitializePairedObjects(object);
                context->unk_64=0; context->unk_60=0;
                mode=g_game_l00_mode;
            }
        } else {
            ApproachValue(&g_hero_scalar_transition_value,0.0f,0.080000006f);
            mode=g_game_l00_mode;
        }
        if(mode!=7) {
            pair_game_destroy_objects((NODE *)object);
            DeleteMoby(object);return;
        } else {
            if(!(g_pad_held_flags[0]&0x10))return;
            request_end_slot(1,0);return;
        }
    break; } case 2: {
        matrix_from_basis_rows(inverse,g_camera_l00_position.basis);
        FastVecSub(&point,object->position,g_camera_l00_position.position);
        matrix_mul_vec3(&point,&point,inverse);
        matrix_mul_vec3(&velocity,context,inverse);
        pair_game_wrap_coordinates(point.v+1,point.v+2);
        pair_game_apply_centre_pull(point.v[1],point.v[2],g_pair_game_update_pull*0.00040000002f,velocity.v+1,velocity.v+2);
        velocity.v[0]=0.0f;
        FastVecAdd(&point,&point,&velocity);
        matrix_mul_vec3(object->position,&point,g_camera_l00_position.basis);
        FastVecAdd(object->position,object->position,g_camera_l00_position.position);
        matrix_mul_vec3(context,&velocity,g_camera_l00_position.basis);
        if(point.v[1]*point.v[1]+point.v[2]*point.v[2]<0.09f) {DeleteMoby(object);return;} else {
            part_spawn_two_colored_sparkles(object,object->position);
            vec_scale_to_length(&offset,g_camera_l00_position.basis,-0.1f);
            FastVecAdd(&spawn,object->position,&offset);
            coll_sweep_from_object(object->parent,spawn.v,0.1f,0x10000,1.0f,1.0f,0,1,0);
            FastVecSub(&spawn,object->position,&offset);
            coll_sweep_from_object(object->parent,spawn.v,0.1f,0x10000,1.0f,1.0f,0,1,0);
            FastVecSub(&spawn,object->position,&offset);
            coll_sweep_from_object(object->parent,spawn.v,0.1f,0x10000,1.0f,1.0f,0,1,0);
            if(g_game_l00_mode==7) {int limit=g_pair_game_timer_limit; unsigned timer=*(unsigned short *)((u8 *)object + 0x96),old;
              *(unsigned short *)((u8 *)object + 0x96)=timer+1; old=timer; if((int)old<=(limit*5+2)/6)return;}
        }
    }
    break; default: return; }
    DeleteMoby(object);
}
