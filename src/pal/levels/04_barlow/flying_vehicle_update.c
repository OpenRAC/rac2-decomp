#include "include_asm.h"

#include "common.h"
#include "pvars/flying_vehicle.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void DeleteMoby(void *);
extern int IsPointInCuboid(void *, int);
extern SoundVoices g_sound_state;
extern float vec_distance_xy(void *, void *);
extern void FastVecAdd(void *, void *, void *);
typedef struct EntityEntry { char bytes[256]; } EntityEntry;
extern EntityEntry *g_moby_l04_pool MACRO_ADDR;
extern char *g_route_path_table[];
extern float fast_arc_tan(float, float);
extern float math_random_angle(void);
extern void moby_set_state(void *, int, int);
extern int flag_is_third_pending_set(void *);
extern int PlayMobySound(int, int, void *);
extern int moby_step_controller_pal(void *, void *, float);
extern float MobySpringTurn(void *, float, float, float, float, void *);
extern int moby_l01_turn_toward_target_pal(void *, void *);
extern int path_set_follower_nodes(void *, void *, int, int);
extern void moby_set_flag_bit(void *, int);
extern void hovering_object_update_motion_pal(void *);
extern void FastVecSub(void *, void *, void *);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern int math_random_int_below(int);
extern char *part_spawn_spinning_spark_pal(void *, float, float, float, int, void *, float, unsigned int, int);
extern int FloatToInt(float);

/* Moves a flying vehicle back and forth between two stops, turning to face each one, with sparks trailing behind and a linked rider carried along (PAL build). */
void flying_vehicle_update_pal(Moby *moby)
{
 FlyingVehicleVars *state = moby->pvars;
 float oldpos[4], delta[4], oldrot[4], temp[4], temp2[4], velocity[4], pos[4];
 char *entry;
 char *particle;
 char *middle;
 char *second;
 int angle;
 qcopy(oldpos, moby->position);
 qcopy(oldrot, moby->rot);
 entry = (char *)&g_moby_l04_pool[state->unk_180];
 switch (moby->state) {
 case 0: {
  state->blocks.move = ((char *)&state->move.radius);
  if (state->cuboid_index_190 == -1) {DeleteMoby(moby); return;}
  state->move.radius = 0.05f;
  state->move.clearance = 0.5f;
  state->move.max_step_up = 100.0f;
  state->move.max_step_down = 100.0f;
  state->move.max_slope = 1.6580629348754883f;
  state->move.walk_angle = 6.283185958862305f;
  state->move.accel = (state->unk_188 + state->unk_188) * 0.00040000002f;
  state->move.max_speed = state->unk_188 * (0.020000001f);
  state->move.turn_braking = 0.00027925274f;
  state->sound = -1;
  *(int *)&state->move.gravity = 0;
  *(int *)&state->move.turn_accel = 0;
  *(int *)&state->move.max_turn_speed = 0;
  moby->rot[2] = fast_arc_tan(*(float *)(g_route_path_table[state->unk_184] + 0x20) - moby->position[0], *(float *)(g_route_path_table[state->unk_184] + 0x24) - moby->position[1]);
  state->angle_1A8 = math_random_angle();
  state->angle_1AC = math_random_angle();
  state->angle_1C0 = math_random_angle();
  qcopy(state->unk_1B0, moby->position);
  if (state->unk_180 != -1) moby_set_state(moby, 3, -1);
  else moby_set_state(moby, 1, -1);
  break;
 }
 case 2:
  if (flag_is_third_pending_set(entry)) {PlayMobySound(1, 0, moby); moby_set_state(moby, 6, -1);}
  else {float heading = fast_arc_tan(*(float *)(g_route_path_table[state->unk_184] + 0x20) - moby->position[0], *(float *)(g_route_path_table[state->unk_184] + 0x24) - moby->position[1]); moby_step_controller_pal(moby, moby->position, heading);}
  break;
 case 4:
  if (flag_is_third_pending_set(entry)) {PlayMobySound(1, 0, moby); moby_set_state(moby, 5, -1);}
  else if (IsPointInCuboid(&g_hero.motion, state->cuboid_index_194)) moby_set_state(moby, 5, -1);
  else {float heading = fast_arc_tan(*(float *)(g_route_path_table[state->unk_184] + 0x10) - moby->position[0], *(float *)(g_route_path_table[state->unk_184] + 0x14) - moby->position[1]); MobySpringTurn(moby, heading, 0.0016755164f, 0.0016755164f, 0.12566373f, (char *)state + 0x18C);}
  break;
 case 3:
  if (flag_is_third_pending_set(entry)) {PlayMobySound(1, 0, moby); moby_set_state(moby, 6, -1);}
  else if (IsPointInCuboid(&g_hero.motion, state->cuboid_index_190)) moby_set_state(moby, 6, -1);
  else {float heading = fast_arc_tan(*(float *)(g_route_path_table[state->unk_184] + 0x20) - moby->position[0], *(float *)(g_route_path_table[state->unk_184] + 0x24) - moby->position[1]); MobySpringTurn(moby, heading, 0.0016755164f, 0.0016755164f, 0.12566373f, (char *)state + 0x18C);}
  break;
 case 6:
  qcopy(temp, entry + 0x10);
  if (vec_distance_xy(entry + 0x10, g_hero.motion.pos) < 2.0f && g_hero.ground_moby != moby) break;
  qcopy(moby->position, state->unk_1B0);
  moby_l01_turn_toward_target_pal(moby, g_route_path_table[state->unk_184] + 0x20);
  qcopy(state->unk_1B0, moby->position);
  if (vec_distance_xy(moby->position, g_route_path_table[state->unk_184] + 0x20) <= 0.5f) {
   moby_set_state(moby, 4, -1);
   path_set_follower_nodes(moby, g_route_path_table[state->unk_184], 0, 1);
  }
  break;
 case 5:
  qcopy(temp, entry + 0x10);
  if (vec_distance_xy(entry + 0x10, g_hero.motion.pos) < 2.0f && g_hero.ground_moby != moby) break;
  qcopy(moby->position, state->unk_1B0);
  moby_l01_turn_toward_target_pal(moby, g_route_path_table[state->unk_184] + 0x10);
  qcopy(state->unk_1B0, moby->position);
  if (vec_distance_xy(moby->position, g_route_path_table[state->unk_184] + 0x10) <= 0.5f) {
   moby_set_state(moby, 3, -1);
   PlayMobySound(1, 0, moby);
   moby_set_flag_bit(entry, 0);
   path_set_follower_nodes(moby, g_route_path_table[state->unk_184], 1, 0);
  }
  break;
 }
 hovering_object_update_motion_pal(moby);
 {
  VoicePoolRow *sound = VOICE_ROW(state->sound);
  if ((char *)sound->voice.moby != moby || !sound->voice.state) state->sound = PlayMobySound(0, 4, moby);
 }
 FastVecSub(delta, moby->position, oldpos);
 mat_combine_and_store((char *)state + 0x140, delta, oldrot, moby->rot);
 qcopy(entry + 0x10, moby->position);
 vec_scale_to_length(temp, moby->rot_rows, 2.2f);
 FastVecAdd(entry + 0x10, moby->position, temp);
 vec_scale_to_length(temp2, moby->rot_rows[2], 0.5f);
 FastVecAdd(entry + 0x10, entry + 0x10, temp2);
 velocity[0] = 0; velocity[3] = 1.0f; velocity[2] = -0.2f; velocity[1] = 0;
 angle = math_random_int_below(16);
 if (math_random_int_below(2)) angle = -angle;
 qcopy(pos, moby->position);
 pos[2] -= 0.2f;
 particle = part_spawn_spinning_spark_pal(pos, 0.1f, 1.0f, 0.9f, angle, velocity, 630000.0f, 0xDF204080, 0);
 if (particle) {
  char *sub = particle + 0x20;
  *(short *)(particle + 0xA) = 12;
  *(unsigned char *)(particle + 9) = FloatToInt(4.0f) + 112;
  *(int *)(sub + 4) = 2;
  *(unsigned char *)(sub + 0xA) = 0xDF;
  *(unsigned char *)(sub + 0xB) = *(unsigned char *)(particle + 0xA);
 }
 /* Retail really does write the first particle's header here: only the
  * subrecord belongs to the new particle. */
 middle = part_spawn_spinning_spark_pal(pos, 0.1f, 1.0f, 0.9f, angle, velocity, 630000.0f, 0xDF204080, 0);
 if (middle) {
  char *sub = middle + 0x20;
  *(short *)(particle + 0xA) = 12;
  *(unsigned char *)(particle + 9) = FloatToInt(4.0f) + 112;
  *(int *)(sub + 4) = 2;
  *(unsigned char *)(sub + 0xA) = 0xDF;
  *(unsigned char *)(sub + 0xB) = *(unsigned char *)(particle + 0xA);
 }
 second = part_spawn_spinning_spark_pal(pos, 0.05f, 1.0f, 0.97f, 16, velocity, 315000.0f, 0xDFFFFFFF, 0);
 if (second) {
  char *sub = second + 0x20;
  int size = FloatToInt(4.0f) + 112;
  *(short *)(second + 0xA) = 21;
  *(unsigned char *)(second + 9) = size;
  *(unsigned char *)(second + 8) = math_random_int_below(255);
  *(int *)(sub + 4) = 2;
  *(unsigned char *)(sub + 0xA) = 0xDF;
  *(unsigned char *)(sub + 0xB) = *(unsigned char *)(particle + 0xA);
 }
}
