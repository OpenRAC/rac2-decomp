#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HoverbikeVars {
    /* 0x00 */ u8 pad_00[0x25C];
    /* 0x25C */ s32 group_25C;
    /* 0x260 */ s32 group_260;
    /* 0x264 */ u8 pad_264[0x230];
    /* 0x494 */ s32 unk_494;
    /* 0x498 */ s32 unk_498;
    /* 0x49C */ s32 unk_49C;
    /* 0x4A0 */ s32 unk_4A0;
    /* 0x4A4 */ f32 unk_4A4;
    /* 0x4A8 */ s32 unk_4A8;
    /* 0x4AC */ s32 unk_4AC;
    /* 0x4B0 */ s32 unk_4B0;
} HoverbikeVars;

typedef unsigned int Quad __attribute__((mode(TI)));

typedef struct {
    int v[9];
} InitValues;

extern InitValues g_hoverbike_course_init_values;
/* Retail forms these three addresses as single lui/addiu pairs. */
extern char g_route_frame_origin[] __attribute__((sda));
extern char g_route_frame_delta[] __attribute__((sda));
extern char g_route_frame_forward[] __attribute__((sda));
extern char g_race_ruler_slots[];
extern char g_race_course_records[];
extern int g_race_ruler_scroll_offset;
extern int g_current_race_index __attribute__((sda));
extern char *g_moby_l04_pool[] __attribute__((sda));
extern void racer_reset_state(void *, int);
extern void InitRaceParticipants(void *);
extern void FastVecScale(void *, void *, float);
extern int GetFirstMobyInGroup(char **, int, int, int);
extern int GetNextMobyInGroup(char **, char *, int, int);

/* Reset the controller state, snapshot the object's position and matrix,
 * seed the nine-entry value table, then enable or disable the mobys of two
 * groups and four indexed mobys according to the current record's flags. */
void hoverbike_init_race_course(Moby *obj)
{
    InitValues vals = g_hoverbike_course_init_values;
    HoverbikeVars *data = obj->pvars;
    Moby *moby;
    Moby *other;
    char *matrix;
    int *indices;
    char *mobys;
    int j;

    racer_reset_state(obj, 0);
    data->unk_494 = -1;
    data->unk_498 = 0;
    data->unk_4A4 = -1;
    data->unk_49C = -1;
    data->unk_4A0 = -1;
    data->unk_4B0 = 0;
    data->unk_4A8 = 0;
    data->unk_4AC = 0;
    *(Quad *)g_route_frame_origin = *(Quad *)obj->position;
    matrix = g_route_frame_delta;
    *(Quad *)matrix = *(Quad *)obj->rot_rows;
    *(Quad *)(matrix + 0x10) = *(Quad *)obj->rot_rows[1];
    *(Quad *)(matrix + 0x20) = *(Quad *)obj->rot_rows[2];
    FastVecScale(g_route_frame_forward, g_route_frame_forward, -1);
    g_race_ruler_scroll_offset = 0;
    for (j = 0; j < 9; j++) {
        *(int *)(g_race_ruler_slots + j * 8) = 0;
        *(float *)(g_race_ruler_slots + j * 8 + 4) = vals.v[j];
    }
    indices = (int *)((char *)data + 0x23C);

    if (data->group_260 != -1) {
        GetFirstMobyInGroup(&moby, data->group_260, 0, 0);
        if (moby) do {
            if (moby->oclass == MOBY_CLASS_HOVERBIKE_RACE_ITEM_BOX) {
                if (*(int *)(g_race_course_records + (g_current_race_index << 6)) & 1) {
                    *((int *)moby->pvars) = 0;
                    moby->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
                    moby->collision = moby->pclass->collision;
                    moby->flags &= ~MOBY_NO_UPDATE;
                } else {
                    moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                    moby->collision = 0;
                    moby->flags |= MOBY_NO_UPDATE;
                }
            }
            GetNextMobyInGroup(&moby, moby, 0, 0);
        } while (moby);
    }

    if (data->group_25C != -1) {
        GetFirstMobyInGroup(&other, data->group_25C, 0, 0);
        if (other) do {
            if (other->oclass == 0xA99 /* moby class 2713 */) {
                *((int *)other->pvars) = 0;
                other->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
            }
            GetNextMobyInGroup(&other, other, 0, 0);
        } while (other);
    }

    {
        int record = g_current_race_index;
        int i;

        mobys = g_moby_l04_pool[0];
        for (i = 0; i < 4; i++) {
            if (indices[i] != -1) {
                Moby *target = mobys + (indices[i] << 8);
                if (target) {
                    if (*(int *)(g_race_course_records + (record << 6)) & 4) {
                        target->collision = 0;
                        target->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                    } else {
                        target->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
                        target->collision = target->pclass->collision;
                    }
                }
            }
        }
    }
    InitRaceParticipants(obj);
}
