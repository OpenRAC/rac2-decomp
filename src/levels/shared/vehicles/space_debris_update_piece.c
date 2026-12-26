#include "common.h"
#include "pvars/space_debris.h"
#include "structs/moby.h"

extern void moby_randomize_reach_and_angles(char *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern float g_burst_velocity_scale __attribute__((sda));
extern float g_shot_reach_table[1] __attribute__((sda));
extern int fast_dec_float_timer(void *);
extern void DeleteMoby(char *);
extern float math_fabs(float);
extern int moby_class_id_to_table_index(int);
extern float FastAddRotations(float, float);
extern void cam_shake_if_object_near(char *);
extern int space_debris_emit_on_hit(char *);
extern int snd_play_from_class_bank(int, int, char *, int);
extern int g_current_map_index;
extern unsigned char g_map_event_flag_c[1] NOT_SDA;
extern void space_drop_random_reward(char *, int, int);
/* Moves a flying debris piece, slows it down, and removes it when it hits something or leaves
   the world. */
void space_debris_update_piece(Moby *obj)
{
    SpaceDebrisVars *s = obj->pvars;
    int kind;
    switch ((unsigned char)obj->state) {
    case 0:
        obj->state = 1;
        moby_randomize_reach_and_angles(obj);
    case 2:
    case 3:
        FastVecAdd(obj->position, obj->position, s->velocity);
        FastVecScale(s->velocity, s->velocity, (g_burst_velocity_scale - 1.0f) + 1.0f);
        if ((unsigned char)obj->state != 2) {
            if (fast_dec_float_timer(&s->life) && (unsigned char)obj->in_view == 0) {
                DeleteMoby(obj);
                return;
            }
        } else {
            if (math_fabs(s->velocity[0]) < 0.01f &&
                math_fabs(s->velocity[1]) < 0.01f &&
                math_fabs(s->velocity[2]) < 0.01f)
                obj->state = 1;
        }
    case 1:
        kind = moby_class_id_to_table_index(obj->oclass);
        obj->scale = obj->pclass->scale * g_shot_reach_table[kind];
        obj->rot[0] = FastAddRotations(s->spin_x, obj->rot[0]);
        obj->rot[1] = FastAddRotations(s->spin_y, obj->rot[1]);
        obj->rot[2] = FastAddRotations(s->spin_z, obj->rot[2]);
        cam_shake_if_object_near(obj);
        if (space_debris_emit_on_hit(obj) || obj->position[0] < 2.0f || obj->position[0] > 1021.0f ||
            obj->position[1] < 2.0f || obj->position[1] > 1021.0f ||
            obj->position[2] < 2.0f || obj->position[2] > 1021.0f) {
            if (g_shot_reach_table[kind] >= 5.0f) {
                snd_play_from_class_bank(0, 0, obj, 0x956);
                if (g_current_map_index == 5 && g_map_event_flag_c[0] == 0)
                    space_drop_random_reward(obj, 1, 5);
                else
                    space_drop_random_reward(obj, 0, 5);
            } else {
                if (obj->oclass == 0x954) snd_play_from_class_bank(0, 0, obj, 0x954);
                if (obj->oclass == 0x955) snd_play_from_class_bank(0, 0, obj, 0x955);
            }
            DeleteMoby(obj);
        }
        break;
    }
}
