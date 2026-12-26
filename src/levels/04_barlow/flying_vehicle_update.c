#include "common.h"
#include "pvars/flying_vehicle.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "structs/particle.h"
#include "game/math.h"

typedef struct EntityEntry { char bytes[256]; } EntityEntry;
extern EntityEntry *g_moby_l04_pool MACRO_ADDR;
extern char *g_route_path_table[];
extern float MobySpringTurn(void *, float, void *, float, float, float);
extern void hovering_object_update_motion(void *);
extern char *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, unsigned int, int);
/* Moves a flying vehicle back and forth between two stops, turning to face each one, with sparks trailing behind and a linked rider carried along. */
void flying_vehicle_update(Moby *moby)
{
 FlyingVehicleVars *vars = moby->pvars;
 float oldpos[4], delta[4], oldrot[4], temp[4], temp2[4], velocity[4], pos[4];
 Moby *entry;
 Particle *particle;
 Particle *middle;
 Particle *second;
 int angle;
 qcopy(oldpos, moby->position);
 qcopy(oldrot, moby->rot);
 entry = (char *)&g_moby_l04_pool[vars->pilot];
 switch (moby->state) {
 case 0: {
  vars->blocks.move = ((char *)&vars->move.radius);
  if (vars->cuboid_index_190 == -1) {DeleteMoby(moby); return;}
  vars->move.radius = 0.05f;
  vars->move.clearance = 0.5f;
  vars->move.max_step_up = 100.0f;
  vars->move.max_step_down = 100.0f;
  vars->move.max_slope = 1.6580629348754883f;
  vars->move.walk_angle = 6.283185958862305f;
  vars->move.accel = (vars->extra_accel + vars->extra_accel) * 0.00027777778450399637f;
  vars->move.max_speed = vars->extra_accel * (1.0f / 60.0f);
  vars->move.turn_braking = 0.0001939255016623065f;
  vars->sound = -1;
  *(int *)&vars->move.gravity = 0;
  *(int *)&vars->move.turn_accel = 0;
  *(int *)&vars->move.max_turn_speed = 0;
  moby->rot[2] = fast_arc_tan(*(float *)(g_route_path_table[vars->path] + 0x20) - moby->position[0], *(float *)(g_route_path_table[vars->path] + 0x24) - moby->position[1]);
  vars->angle_1A8 = math_random_angle();
  vars->angle_1AC = math_random_angle();
  vars->angle_1C0 = math_random_angle();
  qcopy(vars->start_position, moby->position);
  if (vars->pilot != -1) moby_set_state(moby, 3, -1);
  else moby_set_state(moby, 1, -1);
  break;
 }
 case 2:
  if (flag_is_third_pending_set(entry)) {PlayMobySound(1, 0, moby); moby_set_state(moby, 6, -1);}
  else {float heading = fast_arc_tan(*(float *)(g_route_path_table[vars->path] + 0x20) - moby->position[0], *(float *)(g_route_path_table[vars->path] + 0x24) - moby->position[1]); moby_step_controller(moby, moby->position, heading);}
  break;
 case 4:
  if (flag_is_third_pending_set(entry)) {PlayMobySound(1, 0, moby); moby_set_state(moby, 5, -1);}
  else if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index_194)) moby_set_state(moby, 5, -1);
  else {float heading = fast_arc_tan(*(float *)(g_route_path_table[vars->path] + 0x10) - moby->position[0], *(float *)(g_route_path_table[vars->path] + 0x14) - moby->position[1]); MobySpringTurn(moby, heading, &vars->turn_velocity, 0.0011635529808700085f, 0.0011635529808700085f, 0.10471977293491364f);}
  break;
 case 3:
  if (flag_is_third_pending_set(entry)) {PlayMobySound(1, 0, moby); moby_set_state(moby, 6, -1);}
  else if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index_190)) moby_set_state(moby, 6, -1);
  else {float heading = fast_arc_tan(*(float *)(g_route_path_table[vars->path] + 0x20) - moby->position[0], *(float *)(g_route_path_table[vars->path] + 0x24) - moby->position[1]); MobySpringTurn(moby, heading, &vars->turn_velocity, 0.0011635529808700085f, 0.0011635529808700085f, 0.10471977293491364f);}
  break;
 case 6:
  qcopy(temp, entry->position);
  if (vec_distance_xy(entry->position, g_hero.motion.pos) < 2.0f && g_hero.ground_moby != moby) break;
  qcopy(moby->position, vars->start_position);
  moby_l01_turn_toward_target(moby, g_route_path_table[vars->path] + 0x20);
  qcopy(vars->start_position, moby->position);
  if (vec_distance_xy(moby->position, g_route_path_table[vars->path] + 0x20) <= 0.5f) {
   moby_set_state(moby, 4, -1);
   path_set_follower_nodes(moby, g_route_path_table[vars->path], 0, 1);
  }
  break;
 case 5:
  qcopy(temp, entry->position);
  if (vec_distance_xy(entry->position, g_hero.motion.pos) < 2.0f && g_hero.ground_moby != moby) break;
  qcopy(moby->position, vars->start_position);
  moby_l01_turn_toward_target(moby, g_route_path_table[vars->path] + 0x10);
  qcopy(vars->start_position, moby->position);
  if (vec_distance_xy(moby->position, g_route_path_table[vars->path] + 0x10) <= 0.5f) {
   moby_set_state(moby, 3, -1);
   PlayMobySound(1, 0, moby);
   moby_set_flag_bit(entry, 0);
   path_set_follower_nodes(moby, g_route_path_table[vars->path], 1, 0);
  }
  break;
 }
 hovering_object_update_motion(moby);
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
 particle = SpawnSpinningSparkParticle(pos, 0.1f, 1.0f, 0.9f, angle, velocity, 630000.0f, 0xDF204080, 0);
 if (particle) {
  char *p = particle->data;
  particle->timer = 15;
  particle->draw_range = FloatToInt(4.0f) + 112;
  *(int *)(p + 4) = 2;
  *(unsigned char *)(p + 0xA) = 0xDF;
  *(unsigned char *)(p + 0xB) = *(unsigned char *)(&particle->timer);
 }
 /* Retail really does write the first particle's header here: only the
  * subrecord belongs to the new particle. */
 middle = SpawnSpinningSparkParticle(pos, 0.1f, 1.0f, 0.9f, angle, velocity, 630000.0f, 0xDF204080, 0);
 if (middle) {
  char *p = middle->data;
  particle->timer = 15;
  particle->draw_range = FloatToInt(4.0f) + 112;
  *(int *)(p + 4) = 2;
  *(unsigned char *)(p + 0xA) = 0xDF;
  *(unsigned char *)(p + 0xB) = *(unsigned char *)(&particle->timer);
 }
 second = SpawnSpinningSparkParticle(pos, 0.05f, 1.0f, 0.97f, 16, velocity, 315000.0f, 0xDFFFFFFF, 0);
 if (second) {
  char *p = second->data;
  int size = FloatToInt(4.0f) + 112;
  second->timer = 25;
  second->draw_range = size;
  second->spin = math_random_int_below(255);
  *(int *)(p + 4) = 2;
  *(unsigned char *)(p + 0xA) = 0xDF;
  *(unsigned char *)(p + 0xB) = *(unsigned char *)(&particle->timer);
 }
}
