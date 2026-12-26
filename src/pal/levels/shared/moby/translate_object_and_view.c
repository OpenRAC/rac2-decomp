#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby.h"

extern void FastVecSub(void *dst, void *a, void *b);
extern void FastVecScale(void *dst, void *src, float scale);
typedef struct {
    char pad0[0x30];
    VecQuad axis;                    
    char pad40[0x40];
    VecQuad v80;                     
    char pad90[0x14];
    float fA4;                     
} CamMove;
typedef struct {
    VecQuad v00;                     
    VecQuad v10;                     
    char pad20[0x10];
    VecQuad v30;                     
    char pad40[0x20];
    VecQuad v60;                     
    char pad70[0x20];
    VecQuad v90;                     
    char padA0[0x58];
    Moby *ground;            
    float ground_height;            
} MoveView;
typedef struct {
    VecQuad v00;                     
    short h10;                     
    char pad12[0x60 - 0x12];
    MoveView view;                 
    char pad160[0x1E0 - 0x160];
    float f1E0;                    
} MoveState;
typedef struct {
    char pad0[0x30];
    VecQuad position;                
    char pad40[0x30];
    MoveState *state;              
} MoveObject;
extern int g_hero_locked_flag[] __attribute__((sda));
extern CamMove g_camera_move_state;
extern int g_coll_grid_limit;
extern void FastVecAdd(void *dst, void *a, void *b);
extern float FastVecDot(void *a, void *b);

/* Moves the object, its state's vectors and the view by the input step. While the hero
   stands on the same moby (hero +0x33C), a rise of that moby's height (+0x18) since the
   last frame raises the step's height. Then the step's component along the axis at
   D_L00_001B8E20 + 0x30 goes to the view's vector at +0x10, and in hero states 11 and 12
   the off-axis part is cancelled again with the vector at +0x80 scaled by +0xA4. */
void TranslateObjectAndView_pal(MoveObject *object, VecQuad *input)
{
    VecQuad delta, projected, correction, remainder;
    VecQuad *step = &delta;
    CamMove *cam = &g_camera_move_state;
    MoveState *state = object->state;
    MoveView *view = &state->view;
    Moby *ground;
    float height, along;

    delta = *input;
    ground = g_hero.ground_moby;
    if (ground != 0) {
        if (g_hero_locked_flag[0] == 0) {
            if (g_hero.magnet_mode == 0) {
                if (ground == view->ground) {
                    height = ground->position[2] - view->ground_height;
                    if (height > 0.0f && ((float *)step)[2] < height)
                        ((float *)step)[2] = height;
                    view->ground_height = (((Moby *)g_hero.ground_moby))->position[2];
                } else {
                    view->ground = ground;
                    view->ground_height = (((Moby *)g_hero.ground_moby))->position[2];
                }
            } else
                view->ground = 0;
        } else
            view->ground = 0;
    } else
        view->ground = 0;

    FastVecAdd(&object->position, step, &object->position);
    FastVecAdd(&view->v60, step, &view->v60);
    FastVecAdd(&view->v00, step, &view->v00);
    FastVecAdd(&view->v90, step, &view->v90);
    FastVecAdd(&view->v30, step, &view->v30);
    FastVecAdd(&state->v00, step, &state->v00);
    along = FastVecDot(step, &cam->axis);
    FastVecScale(&projected, &cam->axis, along);
    FastVecAdd(&view->v10, &view->v10, &projected);
    if (g_hero.magnet_mode == 0 &&
        !(g_hero.ground_moby != 0 && (((Moby *)g_hero.ground_moby))->oclass == 0x22D &&
          g_coll_grid_limit < 26))
        object->state->f1E0 = ((float *)step)[3];
    if ((unsigned int)(g_hero.state.current - 11) < 2) {
        MoveState *next = object->state;

        next->h10 = 0;
        FastVecScale(&correction, &cam->v80, cam->fA4);
        along = FastVecDot(&cam->axis, step);
        FastVecScale(&remainder, &cam->axis, along);
        FastVecSub(&remainder, step, &remainder);
        FastVecSub(&correction, &correction, &remainder);
        FastVecAdd(&object->position, &correction, &object->position);
        FastVecAdd(&view->v60, &correction, &view->v60);
        FastVecAdd(&view->v00, &correction, &view->v00);
        FastVecAdd(&view->v90, &correction, &view->v90);
        FastVecAdd(&next->v00, &correction, &next->v00);
    }
}
