#include "common.h"
#include "units.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "pvars/pair_game.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/save.h"
#include "game/render.h"

/* Measured camera prefix: its position precedes the three-row basis. */
typedef struct {
    float position[4];
    u8 reserved10[0x220];
    float basis[3][4];
} CameraBasisPrefix;
typedef struct NODE NODE;
typedef void (*DrawCallback_r002E6CF0)(void *);
extern int g_game_l00_mode MACRO_ADDR;
extern int mode_gp SDATA(D_L00_001A8F00);
extern int g_cinematic_phase_flag MACRO_ADDR;
extern float g_level_black_fade;
extern CameraBasisPrefix g_camera_l00_position;
extern float g_pair_game_update_pull __attribute__((sda));
extern int g_pair_game_timer_limit __attribute__((sda));
extern int InitializePairedObjects(void *);
extern void UpdatePairedObjects(void *),moby_update_same_class(void *),part_spawn_camera_sparkles(void *),pair_game_spawn_background_particles(void *);
extern void pair_game_draw_scores(void *),pair_game_destroy_objects(NODE *);
extern void pair_game_wrap_coordinates(float *,float *),pair_game_apply_centre_pull(float,float,float,float *,float *);
extern void part_spawn_two_colored_sparkles(unsigned char *,void *);
extern int coll_sweep_from_object(void *,float *,float,int,float,float,int,int,int);
/* Runs the two-ship minigame object and its shots. It starts the game, updates the scene, and moves each shot until it hits the middle or times out. */
void pair_game_update(Moby *object)
{
    Vec4 point;
    /* 00283698 reads three source rows and writes all four destination rows. */
    float inverse[4][4];
    Vec4 velocity,spawn,offset;
    PairGameVars *context=object->pvars;
    int mode;
    switch(object->state) { case 0: {
        if(!g_game_l00_mode) {game_mode_begin(GAME_MODE_PUZZLE, GAME_MODE_COMES_BACK,(int)object,2,0);return;}
        if(g_game_l00_mode==GAME_MODE_PUZZLE && InitializePairedObjects(object)) {
            point.q=0;point.f[1]=(PI / 2);
            euler_rotation_basis(g_camera_l00_position.basis,point.f);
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
        if(context->is_counting && context->frames++>=91) {
            ApproachValue(&g_level_black_fade,1.0f,PER_SEC(4));
            mode=mode_gp;
            if(g_level_black_fade>=1.0f) {
                pair_game_destroy_objects((NODE *)object);
                InitializePairedObjects(object);
                context->frames=0; context->is_counting=0;
                mode=g_game_l00_mode;
            }
        } else {
            ApproachValue(&g_level_black_fade,0.0f,PER_SEC(4));
            mode=g_game_l00_mode;
        }
        if(mode!=7) {
            pair_game_destroy_objects((NODE *)object);
            DeleteMoby(object);return;
        } else {
            if(!(g_pad_state.pressed&PAD_TRIANGLE))return;
            game_mode_end(1,0);return;
        }
    break; } case 2: {
        matrix_from_basis_rows(inverse,g_camera_l00_position.basis);
        FastVecSub(&point,object->position,g_camera_l00_position.position);
        matrix_mul_vec3(&point,&point,inverse);
        matrix_mul_vec3(&velocity,context,inverse);
        pair_game_wrap_coordinates(point.f+1,point.f+2);
        pair_game_apply_centre_pull(point.f[1],point.f[2],g_pair_game_update_pull*PER_SEC_SQ(1),velocity.f+1,velocity.f+2);
        velocity.f[0]=0.0f;
        FastVecAdd(&point,&point,&velocity);
        matrix_mul_vec3(object->position,&point,g_camera_l00_position.basis);
        FastVecAdd(object->position,object->position,g_camera_l00_position.position);
        matrix_mul_vec3(context,&velocity,g_camera_l00_position.basis);
        if(point.f[1]*point.f[1]+point.f[2]*point.f[2]<0.09f) {DeleteMoby(object);return;} else {
            part_spawn_two_colored_sparkles(object,object->position);
            vec_scale_to_length(&offset,g_camera_l00_position.basis,-0.1f);
            FastVecAdd(&spawn,object->position,&offset);
            coll_sweep_from_object(object->parent,spawn.f,0.1f,0x10000,1.0f,1.0f,0,1,0);
            FastVecSub(&spawn,object->position,&offset);
            coll_sweep_from_object(object->parent,spawn.f,0.1f,0x10000,1.0f,1.0f,0,1,0);
            FastVecSub(&spawn,object->position,&offset);
            coll_sweep_from_object(object->parent,spawn.f,0.1f,0x10000,1.0f,1.0f,0,1,0);
            if(g_game_l00_mode==GAME_MODE_PUZZLE) {int limit=g_pair_game_timer_limit; unsigned timer=object->state_time,old=timer++;
              object->state_time=timer; if((int)old<=limit)return;}
        }
    }
    break; default: return; }
    DeleteMoby(object);
}
