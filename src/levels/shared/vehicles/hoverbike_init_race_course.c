#include "common.h"
#include "globals/race_challenge_entry.h"
#include "moby_classes.h"
#include "pvars/hoverbike_racer.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/system.h"

typedef struct {
    int v[9];
} InitValues;

extern InitValues g_hoverbike_course_init_values;
/* Retail forms these three addresses as single lui/addiu pairs. */
extern char g_route_frame_origin[] __attribute__((sda));
extern char g_route_frame_delta[] __attribute__((sda));
extern char g_route_frame_forward[] __attribute__((sda));
extern char g_race_ruler_slots[];
extern RaceChallengeEntry g_race_challenge_table[];
extern int g_race_ruler_scroll_offset;
extern int g_current_race_index __attribute__((sda));
extern Moby *g_moby_pool_start_l04[] __attribute__((sda));

/* Reset the controller state, snapshot the object's position and matrix,
 * seed the nine-entry value table, then enable or disable the mobys of two
 * groups and four indexed mobys according to the current record's flags. */
void hoverbike_init_race_course(Moby *obj)
{
    InitValues vals = g_hoverbike_course_init_values;
    HoverbikeRacerVars *data = obj->pvars;
    Moby *moby;
    Moby *other;
    char *matrix;
    int *indices;
    Moby *mobys;
    int j;

    racer_reset_state(obj, 0);
    data->marker_path = -1;
    data->marker_segment = 0;
    data->marker_angle = -1;
    data->marker_x = -1;
    data->marker_y = -1;
    data->marker_turn_speed = 0;
    data->marker_x_speed = 0;
    data->marker_y_speed = 0;
    vec_copy(g_route_frame_origin, obj->position);
    matrix = g_route_frame_delta;
    vec_copy(matrix, obj->rot_rows);
    vec_copy(matrix + 0x10, obj->rot_rows[1]);
    vec_copy(matrix + 0x20, obj->rot_rows[2]);
    FastVecScale(g_route_frame_forward, g_route_frame_forward, -1);
    g_race_ruler_scroll_offset = 0;
    for (j = 0; j < 9; j++) {
        *(int *)(g_race_ruler_slots + j * 8) = 0;
        *(float *)(g_race_ruler_slots + j * 8 + 4) = vals.v[j];
    }
    indices = data->course_mobys;

    if (data->item_box_group != -1) {
        GetFirstMobyInGroup(&moby, data->item_box_group, 0, 0);
        if (moby) do {
            if (moby->oclass == MOBY_CLASS_HOVERBIKE_RACE_ITEM_BOX) {
                if (g_race_challenge_table[g_current_race_index].flags & RACE_HAS_WEAPONS) {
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

    if (data->boost_item_group != -1) {
        GetFirstMobyInGroup(&other, data->boost_item_group, 0, 0);
        if (other) do {
            if (other->oclass == MOBY_CLASS_ROTATING_EFFECT) {
                *((int *)other->pvars) = 0;
                other->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
            }
            GetNextMobyInGroup(&other, other, 0, 0);
        } while (other);
    }

    {
        int record = g_current_race_index;
        int i;

        mobys = g_moby_pool_start_l04[0];
        for (i = 0; i < 4; i++) {
            if (indices[i] != -1) {
                Moby *target = (char *)&mobys->bsphere[(indices[i]) * 64];
                if (target) {
                    if (g_race_challenge_table[record].flags & RACE_LONG_COURSE) {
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
