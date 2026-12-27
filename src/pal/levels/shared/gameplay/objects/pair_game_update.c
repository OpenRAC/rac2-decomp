#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "pvars/pair_game.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/save.h"

/* pair_game_update_pal: the PAL copy of pair_game_update (src/levels/shared/gameplay/objects/pair_game_update.c),
   with its rates and frame counts for 50 Hz: a 60 Hz count n becomes PAL_FRAMES(n) (the
   >= 91 test is >= 76, and the closing limit is converted), and the 1/15 and 1/3600 rates
   are 0.08 and 0.0004.

   The closing test compares a copy of the frame counter, old, made after the incremented counter
   is stored. Retail allocates the counter as if that copy were kept and tied to it: the counter
   takes $v1 ahead of the divisor 6 and the limit. Built with -frac2-keep-user-copies, which keeps
   the copy through cse and combine (tools/compiler/transformers/keep_user_copies.py); the copy
   then costs no instruction. sliding_l09_door_update_pal has the same counter copy. */

/* Measured camera prefix: its position precedes the three-row basis. */
typedef struct {
    float position[4];
    u8 reserved10[0x220];
    float basis[3][4];
} CameraBasisPrefix;
typedef struct NODE NODE;
typedef void (*DrawCallback_r002E6CF0)(void *);
extern int g_current_game_mode_l00 MACRO_ADDR;
extern int mode_gp SDATA(D_L00_001A8F00);
extern int g_cinematic_phase_flag MACRO_ADDR;
extern float g_black_fade_l00;
extern CameraBasisPrefix g_camera_eye_l00;
extern float g_pair_game_update_pull __attribute__((sda));
extern int g_pair_game_timer_limit __attribute__((sda));
extern int InitializePairedObjects(void *);
extern void UpdatePairedObjects(void *),moby_update_same_class(void *),part_spawn_camera_sparkles(void *),pair_game_spawn_background_particles(void *);
extern void pair_game_draw_scores(void *),pair_game_destroy_objects(NODE *);
extern void pair_game_wrap_coordinates(float *,float *),pair_game_apply_centre_pull(float,float,float,float *,float *);
extern void part_spawn_two_colored_sparkles(unsigned char *,void *);
extern int coll_sweep_from_object(void *,float *,float,int,float,float,int,int,int);
/* Runs the two-ship minigame object and its shots. It starts the game, updates the scene, and moves
 * each shot until it hits the middle or times out. (PAL: 50 Hz timings) */
void pair_game_update_pal(Moby *object)
{
    Vec4 point;
    /* 00283698 reads three source rows and writes all four destination rows. */
    float inverse[4][4];
    Vec4 velocity,spawn,offset;
    PairGameVars *context=object->pvars;
    int mode;
    switch(object->state) { case 0: {
        if(!g_current_game_mode_l00) {game_mode_begin(GAME_MODE_PUZZLE, GAME_MODE_COMES_BACK,(int)object,2,0);return;}
        if(g_current_game_mode_l00==GAME_MODE_PUZZLE && InitializePairedObjects(object)) {
            point.q=0;point.f[1]=(PI / 2);
            euler_rotation_basis(g_camera_eye_l00.basis,point.f);
            moby_set_state(object,1,-1);return;
        }
        { unsigned timer=object->state_time,old=timer++;
          object->state_time=timer; if(old<6)return; }
        DeleteMoby(object);return;
    break; } case 1: {
        g_cinematic_phase_flag=1;
        UpdatePairedObjects(object);
        moby_update_same_class(object);
        part_spawn_camera_sparkles(object);
        pair_game_spawn_background_particles(object);
        gfx_add_draw_callback_first(pair_game_draw_scores,object);
        if(context->is_counting && context->frames++>=76) {
            ApproachValue(&g_black_fade_l00,1.0f,PAL_SPEED(PER_SEC(4)));
            mode=mode_gp;
            if(g_black_fade_l00>=1.0f) {
                pair_game_destroy_objects((NODE *)object);
                InitializePairedObjects(object);
                context->frames=0; context->is_counting=0;
                mode=g_current_game_mode_l00;
            }
        } else {
            ApproachValue(&g_black_fade_l00,0.0f,PAL_SPEED(PER_SEC(4)));
            mode=g_current_game_mode_l00;
        }
        if(mode!=7) {
            pair_game_destroy_objects((NODE *)object);
            DeleteMoby(object);return;
        } else {
            if(!(g_pad_state.pressed&PAD_TRIANGLE))return;
            game_mode_end(1,0);return;
        }
    break; } case 2: {
        matrix_from_basis_rows(inverse,g_camera_eye_l00.basis);
        FastVecSub(&point,object->position,g_camera_eye_l00.position);
        matrix_mul_vec3(&point,&point,inverse);
        matrix_mul_vec3(&velocity,context,inverse);
        pair_game_wrap_coordinates(point.f+1,point.f+2);
        pair_game_apply_centre_pull(point.f[1],point.f[2],g_pair_game_update_pull*PAL_ACCEL(PER_SEC_SQ(1)),velocity.f+1,velocity.f+2);
        velocity.f[0]=0.0f;
        FastVecAdd(&point,&point,&velocity);
        matrix_mul_vec3(object->position,&point,g_camera_eye_l00.basis);
        FastVecAdd(object->position,object->position,g_camera_eye_l00.position);
        matrix_mul_vec3(context,&velocity,g_camera_eye_l00.basis);
        if(point.f[1]*point.f[1]+point.f[2]*point.f[2]<0.09f) {DeleteMoby(object);return;} else {
            part_spawn_two_colored_sparkles(object,object->position);
            vec_scale_to_length(&offset,g_camera_eye_l00.basis,-0.1f);
            FastVecAdd(&spawn,object->position,&offset);
            coll_sweep_from_object(object->parent,spawn.f,0.1f,0x10000,1.0f,1.0f,0,1,0);
            FastVecSub(&spawn,object->position,&offset);
            coll_sweep_from_object(object->parent,spawn.f,0.1f,0x10000,1.0f,1.0f,0,1,0);
            FastVecSub(&spawn,object->position,&offset);
            coll_sweep_from_object(object->parent,spawn.f,0.1f,0x10000,1.0f,1.0f,0,1,0);
            if(g_current_game_mode_l00==GAME_MODE_PUZZLE) {int limit=g_pair_game_timer_limit; unsigned timer=object->state_time,old;
              object->state_time=timer+1; old=timer; if((int)old<=PAL_FRAMES(limit))return;}
        }
    }
    break; default: return; }
    DeleteMoby(object);
}
