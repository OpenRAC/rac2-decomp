/* ship_update_turn_animation_pal, the PAL copy of ship_update_turn_animation: the same C, with the turn time scaled for 50 Hz. */
#include "common.h"
#include "structs/ship_flight.h"
#include "units.h"
#include "pal_frames.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
extern int g_ship_turn_anim_early __attribute__((sda)), g_ship_turn_anim_default __attribute__((sda));
/* Runs the ship's turn animation: when it is facing upside down it starts a timed blend of the ship's basis, returning 1 while it plays (PAL: 50 Hz). */
int ship_update_turn_animation_pal(Camera *object)
{
 Vec4 up, first, second, third, result;
 ShipSteering *state = &((ShipCamState *)object->state_buf)->steering;
 up.q=0;up.f[2]=1.0f;up.f[3]=1.0f;
 {
 float angle = FastVecDot(&up,object->basis[2]);
 if (state->turn_mode==SHIP_TURN_AROUND && state->turn_frames==0) {
 state->turn_angle=1.5707964f-FastArcSin(angle);
 if (state->turn_angle<DEG(90)) state->turn_frames=PAL_FRAMES(g_ship_turn_anim_early);
 else state->turn_frames=PAL_FRAMES(g_ship_turn_anim_default);
 state->turn_rate=1.0f/IntToFloat(state->turn_frames);
 }
 }
 if (state->turn_frames) {
 mat_transform_via_copy(state->turn_from,object);
 qcopy(&first,object);
 FastVecCross(&second,&first,&up);
 vec_scale_to_length(&second,&second,1.0f);
 FastVecCross(&third,&second,&first);
 mat_transform_via_copy(state->turn_to,&first);
 if (FastDecTimer(&state->turn_frames)) {state->turn_mode=SHIP_TURN_NONE;return 1;}
 else if (math_fabs(FastVecDot(&up,object))>=0.75f) {state->turn_mode=SHIP_TURN_NONE;return 1;}
 else {
 float amount=math_cosine_blend(0.0f,1.0f,IntToFloat(state->turn_frames)* state->turn_rate);
 quaternion_nlerp(&result,state->turn_to,state->turn_from,amount);
 quaternion_to_rotation_basis(&result,object);
 }
 return 1;
 }
 return 0;
}
