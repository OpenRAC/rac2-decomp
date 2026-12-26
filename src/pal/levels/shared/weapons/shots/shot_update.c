#include "names.h"
/* func_PAL_L05_003D2D78, the PAL copy of func_L05_003CF040: the same C, where rename func_L05_003CFAB8 becomes func_PAL_L05_003D3800; rename func_L05_003CF350 becomes func_PAL_L05_003D3098; wrap (D_L05_001AFBE4 - 1.0f) (({e}) * 1.2f). */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ShotUpdateVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10[4];
} ShotUpdateVars;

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
extern void cam_shake_if_object_near_pal(char *);
extern int shot_spawn_impact_bursts_pal(char *);
extern int snd_play_from_class_bank(int, int, char *, int);
extern int g_current_map_index;
extern unsigned char g_map_event_flag_c[1] NOT_SDA;
extern void space_drop_random_reward(char *, int, int);
void shot_update_pal(Moby *obj)
{
    ShotUpdateVars *vars = obj->pvars;
    int kind;
    switch ((unsigned char)obj->state) {
    case 0:
        obj->state = 1;
        moby_randomize_reach_and_angles(obj);
    case 2:
    case 3:
        FastVecAdd(obj->position, obj->position, vars->unk_10);
        FastVecScale(vars->unk_10, vars->unk_10, (((g_burst_velocity_scale - 1.0f)) * 1.2f) + 1.0f);
        if ((unsigned char)obj->state != 2) {
            if (fast_dec_float_timer((char *)vars + 0xC) && (unsigned char)obj->in_view == 0) {
                DeleteMoby(obj);
                return;
            }
        } else {
            if (math_fabs(vars->unk_10[0]) < 0.01f &&
                math_fabs(vars->unk_10[1]) < 0.01f &&
                math_fabs(vars->unk_10[2]) < 0.01f)
                obj->state = 1;
        }
    case 1:
        kind = moby_class_id_to_table_index(obj->oclass);
        obj->scale = obj->pclass->scale * g_shot_reach_table[kind];
        obj->rot[0] = FastAddRotations(*(float *)vars, obj->rot[0]);
        obj->rot[1] = FastAddRotations(vars->unk_04, obj->rot[1]);
        obj->rot[2] = FastAddRotations(vars->unk_08, obj->rot[2]);
        cam_shake_if_object_near_pal(obj);
        if (shot_spawn_impact_bursts_pal(obj) || obj->position[0] < 2.0f || obj->position[0] > 1021.0f ||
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
