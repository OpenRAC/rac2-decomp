/* goal_controller_update, built with -G8 in a unit of its own. Its data needs three address forms:
 * the D_..._gp views take the plain $gp access, g_goal_trail_flags[1] is the two-word small
 * symbol+offset load, and the NOT_SDA pad words split into %hi/%lo.
 */
#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/save.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "structs/collision.h"
#include "structs/pad.h"
typedef struct { Vec4f rows[4]; } __attribute__((aligned(16))) ControllerMatrix;
typedef struct {
    Vec4f goals[2];
    unsigned char gap20[0x28];
    char *targets[2];
    unsigned char gap50[0x10];
    int scores[2];
} ControllerOwnerState;
extern int g_current_game_mode_l00;
extern int g_game_l00_mode_gp SDATA(D_L00_001A8F00);
extern int g_goal_trail_flags[] __attribute__((sda));
extern int g_goal_trail_flags_gp[2] SDATA(D_L00_001AEDD0);
extern int g_goal_limit_a __attribute__((sda)),g_goal_limit_b __attribute__((sda));
extern float g_goal_local_z_max __attribute__((sda));
extern int g_cinematic_phase_flag MACRO_ADDR;
extern float g_white_fade_l00,g_black_fade_l00;
extern char *g_scene_switch_moby_l00;
extern Vec4 g_zero_vector_l00 MACRO_ADDR;
extern CollisionHit g_collision_hit_l00;
extern CameraSystem g_camera_l00;
extern int sheep_board_create_objects(char *);
extern void DrawThreeObjectCounters(void *);
extern void twin_guns_update_and_fire(void *),sheep_board_update(void *);
/* The retail caller passes the object even though the current callee body does not use it. */
extern void sheep_board_update_same_class(void *),part_l00_spawn_random_burst(void *),sheep_board_destroy_objects(void *);
extern void part_spawn_goal_hit(unsigned char *,void *);
extern int coll_process_hit(void *,float,int,char *,void *);
extern void refresh_moby_spatial_bounds(void *);
extern void part_spawn_goal_score(void *,void *);

/* Update the two-player goal controller and its moving scoring objects. */
void goal_controller_update(Moby *object)
{
    struct { Vec4f local; ControllerMatrix inverse; } workspace;
    ControllerOwnerState *owner;
    char *position;
    int index;
    int phase=object->state;
    switch (phase) {
    case 0:
        {
            int mode=g_game_l00_mode_gp;
            if (g_current_game_mode_l00==GAME_MODE_PLAY) {
                g_goal_trail_flags_gp[0]=0;
                g_goal_trail_flags[1]=0;
                game_mode_begin(GAME_MODE_PUZZLE, GAME_MODE_COMES_BACK,(int)object,3,0);
                mode=g_current_game_mode_l00;
            }
            if (mode==7 && sheep_board_create_objects((char *)object)) {
                set_identity_rotation_rows((ControllerMatrix *)g_camera_l00.matrix[0]);
                moby_set_state(object,1,-1);
            } else {
                unsigned int timer=object->state_time;
                unsigned int old=timer++;
                object->state_time=timer;
                if (old>=6) DeleteMoby(object);
            }
        }
        break;
    case 1:
        {
            float zero=0.0f;
            float step;
            g_cinematic_phase_flag=phase;
            gfx_add_draw_callback_first(DrawThreeObjectCounters,object);
            step=PER_SEC(8);
            ApproachValue(&g_white_fade_l00,zero,step);
            ApproachValue(&g_black_fade_l00,zero,step);
            twin_guns_update_and_fire(object);
            sheep_board_update(object);
            sheep_board_update_same_class(object);
            part_l00_spawn_random_burst(object);
            if (g_current_game_mode_l00!=GAME_MODE_PUZZLE) {
                sheep_board_destroy_objects(object);
                goto destroy;
            }
            if ((g_pad_state.pressed & (PAD_START | PAD_TRIANGLE)) || (g_pad_device_state.pressed & (PAD_START | PAD_TRIANGLE)) ||
                (g_goal_trail_flags_gp[0] && g_goal_trail_flags[1]))
                game_mode_end(0,0);
        }
        break;
    case 2:
        position=object->position;
        FastVecAdd(position,position,object->pvars);
        part_spawn_goal_hit(object,position);
        if (coll_process_hit(position,0.01f,0,object->parent,0) &&
            g_collision_hit_l00.moby) {
            FastVecSub(&workspace.local,position,g_collision_hit_l00.moby+0x10);
            vec_transform_by_object_or_given(g_collision_hit_l00.moby,&workspace.local,&workspace.local,0);
            if (workspace.local.z>=0.0f && workspace.local.z<=g_goal_local_z_max) {
                moby_queue_hit(g_collision_hit_l00.moby,(int)object,0x10000,position,&g_zero_vector_l00,1.0f);
                {
                    ControllerOwnerState *state=*(ControllerOwnerState **)(g_scene_switch_moby_l00+0x68);
                    state->scores[object->command]+=10;
                }
                DeleteMoby(object);
                break;
            }
        }
        if (g_current_game_mode_l00==GAME_MODE_PUZZLE) {
            int limit=g_goal_limit_a;
            int timer=object->state_time;
            int old=timer++;
            object->state_time=timer;
            if (limit<old)
                DeleteMoby(object);
        } else {
destroy:
            DeleteMoby(object);
        }
        break;
    case 3:
        {
            char *motion=object->pvars;
            char *vector=object->position;
            char *goal;
            owner=*(ControllerOwnerState **)(g_scene_switch_moby_l00+0x68);
            object->rot[0]=FastAddRotations(object->rot[0],-PER_SEC(DEG(180)));
            FastVecAdd(vector,vector,motion);
            matrix_from_basis_rows(&workspace.inverse,(ControllerMatrix *)g_camera_l00.matrix[0]);
            FastVecSub(&workspace.local,vector,(Vec4f *)g_camera_l00.pos);
            matrix_mul_vec3(&workspace.local,&workspace.local,&workspace.inverse);
            if (math_fabs(workspace.local.y-0.5f)<0.02f) {
                for (index=0,goal=&owner->goals[0].z;index<2;index++) {
                    if (math_fabs((workspace.local.z-*(float *)goal)-0.045f)<0.05f) {
                        part_spawn_goal_score(object,object->position);
                        g_goal_trail_flags_gp[index]=240;
                        PlayMobySound(2,0,owner->targets[index]);
                        math_step_int_toward_target(&owner->scores[index],0,100);
                        goto destroy;
                    }
                    goal+=0x10;
                }
            }
            refresh_moby_spatial_bounds(object);
            if (g_current_game_mode_l00==GAME_MODE_PUZZLE) {
                int limit=g_goal_limit_b;
                int timer=object->state_time;
                int old=timer++;
                object->state_time=timer;
                if (limit>=old || object->in_view!=0) break;
            }
            DeleteMoby(object);
        }
        break;
    }
}
