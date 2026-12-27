#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "vector_math.h"

#include "pvars/flying_vehicle.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/particle.h"
#include "pal_frames.h"

extern Moby *g_moby_pool_start_l04 MACRO_ADDR;
extern LevelPath *g_paths_l04[];
extern int moby_step_controller_pal(void *, void *, float);
extern float MobySpringTurn(void *, float, float, float, float, void *);
extern int moby_turn_toward_target_l01_pal(void *, void *);
extern void hovering_object_update_motion_pal(void *);
extern char *SpawnSpinningSparkParticle_pal(void *, float, float, float, int, void *, float, unsigned int, int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
} FlyingVehicleUpdateP;

/* Moves a flying vehicle back and forth between two stops, turning to face each one, with sparks trailing behind and a linked rider carried along (PAL build). */
void flying_vehicle_update_pal(Moby *moby)
{
 FlyingVehicleVars *vars = moby->pvars;
 float oldpos[4], delta[4], oldrot[4], temp[4], temp2[4], velocity[4], pos[4];
 Moby *entry;
 Particle *particle;
 char *middle;
 Particle *second;
 int angle;
 qcopy(oldpos, moby->position);
 qcopy(oldrot, moby->rot);
 entry = &g_moby_pool_start_l04[vars->pilot];
 switch (moby->state) {
 case 0: {
  vars->blocks.move = ((char *)&vars->move.radius);
  if (vars->cuboid_index_190 == -1) {DeleteMoby(moby); return;}
  vars->move.radius = 0.05f;
  vars->move.clearance = 0.5f;
  vars->move.max_step_up = 100.0f;
  vars->move.max_step_down = 100.0f;
  vars->move.max_slope = DEG(95);
  vars->move.walk_angle = DEG(360);
  vars->move.accel = (vars->extra_accel + vars->extra_accel) * PAL_ACCEL(PER_SEC_SQ(1));
  vars->move.max_speed = vars->extra_accel * (0.020000001f);
  vars->move.turn_braking = PAL_ACCEL(DEG_PER_SEC_SQ(40));
  vars->sound = -1;
  vars->move.gravity = 0;
  vars->move.turn_accel = 0;
  vars->move.max_turn_speed = 0;
  moby->rot[2] = fast_arc_tan(g_paths_l04[vars->path]->points[1].x - moby->position[0], g_paths_l04[vars->path]->points[1].y - moby->position[1]);
  vars->angle_1A8 = math_random_angle();
  vars->angle_1AC = math_random_angle();
  vars->angle_1C0 = math_random_angle();
  qcopy(vars->start_position, moby->position);
  if (vars->pilot != -1) moby_set_state(moby, 3, -1);
  else moby_set_state(moby, 1, -1);
  break;
 }
 case 2:
  if (moby_is_switched_on(entry)) {PlayMobySound(1, 0, moby); moby_set_state(moby, 6, -1);}
  else {float heading = fast_arc_tan(g_paths_l04[vars->path]->points[1].x - moby->position[0], g_paths_l04[vars->path]->points[1].y - moby->position[1]); moby_step_controller_pal(moby, moby->position, heading);}
  break;
 case 4:
  if (moby_is_switched_on(entry)) {PlayMobySound(1, 0, moby); moby_set_state(moby, 5, -1);}
  else if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index_194)) moby_set_state(moby, 5, -1);
  else {float heading = fast_arc_tan(g_paths_l04[vars->path]->points[0].x - moby->position[0], g_paths_l04[vars->path]->points[0].y - moby->position[1]); MobySpringTurn(moby, heading, PAL_ACCEL(DEG_PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))), &vars->turn_velocity);}
  break;
 case 3:
  if (moby_is_switched_on(entry)) {PlayMobySound(1, 0, moby); moby_set_state(moby, 6, -1);}
  else if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index_190)) moby_set_state(moby, 6, -1);
  else {float heading = fast_arc_tan(g_paths_l04[vars->path]->points[1].x - moby->position[0], g_paths_l04[vars->path]->points[1].y - moby->position[1]); MobySpringTurn(moby, heading, PAL_ACCEL(DEG_PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))), &vars->turn_velocity);}
  break;
 case 6:
  qcopy(temp, entry->position);
  if (vec_distance_xy(entry->position, g_hero.motion.pos) < 2.0f && g_hero.ground_moby != moby) break;
  qcopy(moby->position, vars->start_position);
  moby_turn_toward_target_l01_pal(moby, (char *)&g_paths_l04[vars->path]->points[1].x);
  qcopy(vars->start_position, moby->position);
  if (vec_distance_xy(moby->position, &g_paths_l04[vars->path]->points[1].x) <= 0.5f) {
   moby_set_state(moby, 4, -1);
   path_set_follower_nodes(moby, g_paths_l04[vars->path], 0, 1);
  }
  break;
 case 5:
  qcopy(temp, entry->position);
  if (vec_distance_xy(entry->position, g_hero.motion.pos) < 2.0f && g_hero.ground_moby != moby) break;
  qcopy(moby->position, vars->start_position);
  moby_turn_toward_target_l01_pal(moby, (char *)g_paths_l04[vars->path]->points);
  qcopy(vars->start_position, moby->position);
  if (vec_distance_xy(moby->position, g_paths_l04[vars->path]->points) <= 0.5f) {
   moby_set_state(moby, 3, -1);
   PlayMobySound(1, 0, moby);
   moby_switch(entry, 0);
   path_set_follower_nodes(moby, g_paths_l04[vars->path], 1, 0);
  }
  break;
 }
 hovering_object_update_motion_pal(moby);
 {
  VoicePoolRow *sound = VOICE_ROW(vars->sound);
  if ((char *)sound->voice.moby != moby || !sound->voice.state) vars->sound = PlayMobySound(0, 4, moby);
 }
 FastVecSub(delta, moby->position, oldpos);
 moby_ride_from_poses(&vars->ride, delta, oldrot, moby->rot);
 qcopy(entry->position, moby->position);
 vec_scale_to_length(temp, moby->rot_rows, 2.2f);
 FastVecAdd(entry->position, moby->position, temp);
 vec_scale_to_length(temp2, moby->rot_rows[2], 0.5f);
 FastVecAdd(entry->position, entry->position, temp2);
 velocity[0] = 0; velocity[3] = 1.0f; velocity[2] = -0.2f; velocity[1] = 0;
 angle = math_random_int_below(16);
 if (math_random_int_below(2)) angle = -angle;
 qcopy(pos, moby->position);
 pos[2] -= 0.2f;
 particle = SpawnSpinningSparkParticle_pal(pos, 0.1f, 1.0f, 0.9f, angle, velocity, 630000.0f, 0xDF204080, 0);
 if (particle) {
  char *p = particle->data;
  particle->timer = PAL_FRAMES(15);
  particle->draw_range = FloatToInt(4.0f) + 112;
  ((FlyingVehicleUpdateP *)p)->unk_04 = 2;
  ((FlyingVehicleUpdateP *)p)->unk_0A = 0xDF;
  ((FlyingVehicleUpdateP *)p)->unk_0B = *(unsigned char *)(&particle->timer);
 }
 /* Retail really does write the first particle's header here: only the
  * subrecord belongs to the new particle. */
 middle = SpawnSpinningSparkParticle_pal(pos, 0.1f, 1.0f, 0.9f, angle, velocity, 630000.0f, 0xDF204080, 0);
 if (middle) {
  char *p = middle + 0x20;
  particle->timer = 12;
  particle->draw_range = FloatToInt(4.0f) + 112;
  ((FlyingVehicleUpdateP *)p)->unk_04 = 2;
  ((FlyingVehicleUpdateP *)p)->unk_0A = 0xDF;
  ((FlyingVehicleUpdateP *)p)->unk_0B = *(unsigned char *)(&particle->timer);
 }
 second = SpawnSpinningSparkParticle_pal(pos, 0.05f, 1.0f, 0.97f, 16, velocity, 315000.0f, 0xDFFFFFFF, 0);
 if (second) {
  char *p = second->data;
  int size = FloatToInt(4.0f) + 112;
  second->timer = PAL_FRAMES(25);
  second->draw_range = size;
  second->spin = math_random_int_below(255);
  ((FlyingVehicleUpdateP *)p)->unk_04 = 2;
  ((FlyingVehicleUpdateP *)p)->unk_0A = 0xDF;
  ((FlyingVehicleUpdateP *)p)->unk_0B = *(unsigned char *)(&particle->timer);
 }
}
