#include "common.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
/* shot_update_pal, the PAL copy of space_debris_update_piece: the same C, where rename cam_shake_if_object_near becomes cam_shake_if_object_near_pal; rename space_debris_emit_on_hit becomes shot_spawn_impact_bursts_pal; wrap (g_burst_velocity_scale - 1.0f) (({e}) * 1.2f). */
#include "moby_classes.h"
#include "enums/level.h"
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
extern float g_burst_velocity_scale __attribute__((sda));
extern float g_shot_reach_table[1] __attribute__((sda));
extern void cam_shake_if_object_near_pal(char *);
extern int shot_spawn_impact_bursts_pal(char *);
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
                if (g_current_map_index == LEVEL_FELTZIN_SYSTEM && g_map_event_flag_c[0] == 0)
                    space_drop_random_reward(obj, 1, 5);
                else
                    space_drop_random_reward(obj, 0, 5);
            } else {
                if (obj->oclass == MOBY_CLASS_SPACE_DEBRIS_PIECE) snd_play_from_class_bank(0, 0, obj, 0x954);
                if (obj->oclass == MOBY_CLASS_SPACE_DEBRIS_PIECE_2) snd_play_from_class_bank(0, 0, obj, 0x955);
            }
            DeleteMoby(obj);
        }
        break;
    }
}
