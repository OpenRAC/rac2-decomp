#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/animation.h"

/* hoverbike_update_route_steering_pal, the PAL copy of hoverbike_update_route_steering: the same C, where the 60 Hz lateral timer
 * x * 60.0f becomes (x * 300.0f + 2.0f) * 0.16666667f. */
typedef struct {
 int count; char pad4[12]; float points[0][4];
} Route1006;
typedef struct {
 char pad0[0x310]; float progress;
 int path_index, point_index;
 char pad31c[0x654-0x31c]; int route_index;
 float lateral; int lateral_timer;
 char pad660[0x6a0-0x660]; float route_pos[4];
 char pad6b0[0x6d0-0x6b0]; Route1006 *route;
 int fraction; float distance;
} RouteState1006;


extern int g_race_bike_mode __attribute__((sda));
extern int g_current_lap;
/* Route selection takes the object only; it reads its own state pointer. */
extern void update_linked_route_selection_pal(void *);
extern float UpdateNearestRoutePoint(void *,void *,void *,void *,int,int);

/* Advance the sampled route and update its bounded lateral offset. */
void hoverbike_update_route_steering_pal(Moby *bike,RouteState1006 *state) {
 int old_route_index,i; float gap,angle; float v[4] __attribute__((aligned(16))); float out[4] __attribute__((aligned(16)));
 update_linked_route_selection_pal(bike);
 state->progress=UpdateNearestRoutePoint(bike,state,&state->path_index,&state->point_index,g_current_lap,g_race_bike_mode);
 old_route_index=state->route_index;
 gap=vec_distance_xy(state->route_pos,bike->position);
 if (g_race_bike_mode ? gap<20.0f : gap<5.0f) {
  state->distance+=(g_race_bike_mode ? 20.0f:5.0f)-gap;
  if (state->distance>state->route->points[0][3]*IntToFloat(state->route->count))
   state->distance-=state->route->points[0][3]*IntToFloat(state->route->count);
  anim_sample_key_track(state->distance,state->route->points[0][3],state->route,&state->route_index,&state->fraction,state->route_pos);
 } else {
  anim_sample_key_track(state->distance,state->route->points[0][3],state->route,&state->route_index,&state->fraction,state->route_pos);
 }
 {
  angle=fast_arc_tan(state->route_pos[0]-bike->position[0],state->route_pos[1]-bike->position[1]);
  if(FastDiffRots(bike->rot[2],angle)>DEG(60)) {
   angle=IntToFloat(FindNearestRoutePointIndex(bike,state->route,0))*state->route->points[0][3];
   state->distance=angle+(g_race_bike_mode?20.0f:5.0f);
   anim_sample_key_track(state->distance,state->route->points[0][3],state->route,&state->route_index,&state->fraction,state->route_pos);
  }
 }
 for(i=old_route_index;i<=state->route_index;i++) {
  float knot=state->route->points[i][3];
  if(knot>=1000.0f) {
   state->lateral+=math_random_float_range(-0.25f,0.25f);
   if(state->lateral>1.5f) state->lateral=1.5f;
   if(state->lateral<-1.5f) state->lateral=-1.5f;
   state->lateral_timer=FloatToInt((math_random_float_range(3.0f,6.0f)*300.0f+2.0f)*0.16666667f);
  } else if(knot<=-1000.0f) { state->lateral=0; state->lateral_timer=-1000; }
 }
 if(state->lateral_timer>0 && --state->lateral_timer==-1) {
  state->lateral+=math_random_float_range(-0.25f,0.25f);
  if(state->lateral>1.5f) state->lateral=1.5f;
  if(state->lateral<-1.5f) state->lateral=-1.5f;
  state->lateral_timer=FloatToInt((math_random_float_range(3.0f,6.0f)*300.0f+2.0f)*0.16666667f);
 }
 v[0]=FastCos(FastAddRotations(bike->rot[2],DEG(90)))*state->lateral*0.15f;
 v[1]=FastSin(FastAddRotations(bike->rot[2],DEG(90)))*state->lateral*0.15f;
 v[2]=0;
 add_vectors(out,state->route_pos,v);
}
