/* InitRailGroupMembers: first state of a rail group's controller. Shuffles the group's id list, spaces
   the members evenly along the owner's rail with random speeds, and fills in each member's attachment
   points by model class. */
#include "common.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"


typedef struct Rail {
    int count;
    int unused[3];
    float point[0][4];
} Rail;

typedef struct PrivateData {
    int railIndex;
    float f04, f08;
    int i0c;
    float position, step;
    int i18, i1c;
    float vector20[4];
    float primary[3][4];
    Rail *rail;
    int i64;
    float f68, f6c;
    u16 closed, enabled, u74, u76;
    float scale, spacing, phase, speed;
    int i88;
    char pad8c[0x14];
    float secondary[3][4];
} PrivateData;

extern short *g_entity_group_lists[];
extern Rail *g_route_polygons[];
extern char *g_moby_l02_pool __attribute__((section(".sdata")));
extern int g_current_map_index;
/* Two random ranges, each read as a lower and an upper bound. */
extern int g_spin_time_range[] __attribute__((sda));
extern float g_spin_rate_range[] __attribute__((sda));
extern float g_matrix_template_rows[3][4];
extern float g_vector_pair_template_a[2][4];
extern float g_vector_pair_template_b[2][4];
extern float g_vector_pair_template_c[2][4];
extern float g_vector_pair_template_d[2][4];
extern float g_vector_pair_template_e[2][4];

/* Sets up a group of objects that ride along a rail. It shuffles the group, spaces the members out along the rail with random speeds, and sets their attachment points by model type. */
void InitRailGroupMembers(Moby *owner, int group) {
    float vectors[6][4];
    PrivateData *data;
    Moby *object;
    Rail *rail;
    short *cursor;
    int total, i, j, index;
    float scale;
    float (*source)[4];
    float (*destination)[4];
    float (*scaled)[4];
    float segmentLength, endDistance, spacing, speed, railCount, numerator;

    cursor = g_entity_group_lists[group];
    if (!cursor)
        return;
    data = owner->pvars;
    owner->update_dist = 0xFF;
    rail = g_route_polygons[data->railIndex];
    segmentLength = 1.0f / fast_vec_dist(rail->point[0], rail->point[1]);
    railCount = (float)rail->count;
    endDistance = fast_vec_dist(rail->point[0], rail->point[rail->count - 1]);
    data->closed = endDistance < 5.0f;
    data->rail = rail;
    data->step = data->f08 * (segmentLength * PER_SEC(1));
    cursor = g_entity_group_lists[group];
    i = 0;
    total = 1;
    while (!(cursor[i] & 0x8000)) {
        if (i > 0) {
            short temporary;
            j = math_random_int_below(i);
            temporary = cursor[j];
            cursor[j] = cursor[i];
            cursor[i] = temporary;
        }
        i++;
        total++;
    }
    spacing = ((float)rail->count * 0.4f) / (float)total;
    speed = (data->step * 0.25f) / spacing;
    cursor = g_entity_group_lists[group];
    index = total - 1;
    do {
        object = (Moby *)((char *)g_moby_l02_pool + (*cursor & 0x7FFF) * 256);
        data = object->pvars;
        if (object != owner)
            object->flags |= 2;
        numerator = IntToFloat(index);
        data->position = numerator / IntToFloat(total) * railCount;
        data->spacing = spacing;
        data->speed = speed * math_random_float_range(0.75f, 1.25f);
        data->phase = math_random_angle();
        data->enabled = 1;
        vec_clear_128(data->vector20);
        data->vector20[2] = data->f04 * math_random_signed_float_range(0.5f, 1.0f);
        data->u76 = math_random_int_range(g_spin_time_range[0], g_spin_time_range[1]);
        data->f68 = math_random_angle();
        data->f6c = math_random_signed_float_range(g_spin_rate_range[0], g_spin_rate_range[1]) * DEG_PER_SEC(1);
        scale = object->scale / object->pclass->scale;
        data->i18 = -1;
        data->i1c = 0;
        data->i88 = 0;
        data->scale = scale;
        if (object->oclass == 0x9B0 /* moby class 2480 */) {
            int k;
            *(VecQuad *)vectors[0] = 0;
            *(VecQuad *)vectors[1] = 0;
            *(VecQuad *)vectors[2] = 0;
            vectors[0][0] = -2.1f;
            vectors[0][1] = 0.75f;
            vectors[0][2] = 0.86f;
            vectors[1][0] = -2.1f;
            vectors[1][1] = -0.75f;
            vectors[1][2] = 0.86f;
            vectors[2][0] = -3.0f;
            vectors[2][2] = -0.67f;
            FastVecScale(vectors[0], vectors[0], data->scale);
            qcopy(data->primary[0], vectors[0]);
            FastVecScale(vectors[1], vectors[1], data->scale);
            qcopy(data->primary[1], vectors[1]);
            FastVecScale(vectors[2], vectors[2], data->scale);
            qcopy(data->primary[2], vectors[2]);
            {
                VecQuad copy0, copy1, copy2;
                copy0 = *(VecQuad *)g_matrix_template_rows[0];
                *(VecQuad *)vectors[3] = copy0;
                copy1 = *(VecQuad *)g_matrix_template_rows[1];
                *(VecQuad *)vectors[4] = copy1;
                copy2 = *(VecQuad *)g_matrix_template_rows[2];
                *(VecQuad *)vectors[5] = copy2;
            }
            source = &vectors[3];
            destination = data->secondary;
            for (k = 2; k >= 0; k--) {
                FastVecScale(destination, source, data->scale);
                destination++;
                source++;
            }
        }
        if (object->oclass == MOBY_CLASS_SCENERY_SHIP) {
            int k;
            *(VecQuad *)vectors[0] = 0;
            *(VecQuad *)vectors[1] = 0;
            vectors[0][0] = -3.718f;
            vectors[0][2] = 0.777f;
            vectors[1][0] = -3.718f;
            vectors[1][2] = -0.899f;
            FastVecScale(vectors[0], vectors[0], data->scale);
            qcopy(data->primary[0], vectors[0]);
            FastVecScale(vectors[1], vectors[1], data->scale);
            qcopy(data->primary[1], vectors[1]);
            {
                VecQuad copy0 = *(VecQuad *)g_vector_pair_template_a[0];
                VecQuad copy1 = *(VecQuad *)g_vector_pair_template_a[1];
                *(VecQuad *)vectors[2] = copy0;
                *(VecQuad *)vectors[3] = copy1;
            }
            source = &vectors[2];
            destination = data->secondary;
            for (k = 1; k >= 0; k--) {
                FastVecScale(destination, source, data->scale);
                destination++;
                source++;
            }
        }
        if (object->oclass == 0xB15 /* moby class 2837 */) {
            int k;
            *(VecQuad *)vectors[0] = 0;
            *(VecQuad *)vectors[1] = 0;
            vectors[0][0] = -2.425f;
            vectors[0][1] = 3.3643f;
            vectors[0][2] = 0.93f;
            vectors[0][3] = 1.0f;
            vectors[1][0] = -2.425f;
            vectors[1][1] = -3.005f;
            vectors[1][2] = 0.93f;
            vectors[1][3] = 1.0f;
            FastVecScale(vectors[0], vectors[0], data->scale);
            qcopy(data->primary[0], vectors[0]);
            FastVecScale(vectors[1], vectors[1], data->scale);
            qcopy(data->primary[1], vectors[1]);
            {
                VecQuad copy0 = *(VecQuad *)g_vector_pair_template_b[0];
                VecQuad copy1 = *(VecQuad *)g_vector_pair_template_b[1];
                *(VecQuad *)vectors[2] = copy0;
                *(VecQuad *)vectors[3] = copy1;
            }
            source = &vectors[2];
            destination = data->secondary;
            for (k = 1; k >= 0; k--) {
                FastVecScale(destination, source, data->scale);
                destination++;
                source++;
            }
        }
        if (object->oclass == 0x134B /* moby class 4939 */) {
            int k;
            *(VecQuad *)vectors[0] = 0;
            *(VecQuad *)vectors[1] = 0;
            vectors[0][0] = -0.293f;
            vectors[0][1] = 0.222f;
            vectors[0][2] = -0.149f;
            vectors[0][3] = 1.0f;
            vectors[1][0] = -0.293f;
            vectors[1][1] = -0.222f;
            vectors[1][2] = -0.149f;
            vectors[1][3] = 1.0f;
            FastVecScale(vectors[0], vectors[0], data->scale);
            qcopy(data->primary[0], vectors[0]);
            FastVecScale(vectors[1], vectors[1], data->scale);
            qcopy(data->primary[1], vectors[1]);
            {
                VecQuad copy0 = *(VecQuad *)g_vector_pair_template_c[0];
                VecQuad copy1 = *(VecQuad *)g_vector_pair_template_c[1];
                *(VecQuad *)vectors[2] = copy0;
                *(VecQuad *)vectors[3] = copy1;
            }
            source = &vectors[2];
            destination = data->secondary;
            for (k = 1; k >= 0; k--) {
                FastVecScale(destination, source, data->scale);
                destination++;
                source++;
            }
        }
        if (object->oclass == 0xB13 /* moby class 2835 */) {
            *(VecQuad *)vectors[0] = 0;
            *(VecQuad *)vectors[1] = 0;
            vectors[0][0] = -3.678f;
            vectors[0][1] = 0.808f;
            vectors[0][2] = 0.1f;
            vectors[0][3] = 1.0f;
            vectors[1][0] = -3.678f;
            vectors[1][1] = -0.808f;
            vectors[1][2] = 0.1f;
            vectors[1][3] = 1.0f;
            FastVecScale(vectors[0], vectors[0], data->scale);
            qcopy(data->primary[0], vectors[0]);
            FastVecScale(vectors[1], vectors[1], data->scale);
            qcopy(data->primary[1], vectors[1]);
        }
        if (object->oclass == MOBY_CLASS_TRAIN_WITH_RAIL) {
            *(VecQuad *)vectors[0] = 0;
            *(VecQuad *)vectors[1] = 0;
            vectors[0][0] = -3.678f;
            vectors[0][1] = 0.808f;
            vectors[0][2] = 0.1f;
            vectors[0][3] = 1.0f;
            vectors[1][0] = -3.678f;
            vectors[1][1] = -0.808f;
            vectors[1][2] = 0.1f;
            vectors[1][3] = 1.0f;
            FastVecScale(vectors[0], vectors[0], data->scale);
            qcopy(data->primary[0], vectors[0]);
            FastVecScale(vectors[1], vectors[1], data->scale);
            qcopy(data->primary[1], vectors[1]);
        }
        if (object->oclass == 0x127D /* moby class 4733 */) {
            int k;
            float (*walker)[4];
            *(VecQuad *)vectors[0] = 0;
            *(VecQuad *)vectors[1] = 0;
            vectors[0][0] = -0.165f;
            vectors[0][1] = 0.7f;
            vectors[0][2] = -0.161f;
            vectors[0][3] = 1.0f;
            vectors[1][0] = -0.165f;
            vectors[1][1] = -0.7f;
            vectors[1][2] = -0.161f;
            vectors[1][3] = 1.0f;
            FastVecScale(vectors[0], vectors[0], data->scale);
            qcopy(data->primary[0], vectors[0]);
            FastVecScale(vectors[1], vectors[1], data->scale);
            qcopy(data->primary[1], vectors[1]);
            scaled = &vectors[2];
            walker = scaled;
            k = 0;
            destination = data->secondary;
            for (; k < 2; k++) {
                qcopy(vectors[k + 2], data->primary[k]);
                FastVecScale(destination, walker, data->scale);
                walker++;
                destination++;
            }
        }
        if (object->oclass == 0x128B /* moby class 4747 */) {
            int k;
            *(VecQuad *)vectors[0] = 0;
            *(VecQuad *)vectors[1] = 0;
            vectors[0][0] = -0.003f;
            vectors[0][1] = 0.843f;
            vectors[0][2] = -0.303f;
            vectors[0][3] = 1.0f;
            vectors[1][0] = -0.003f;
            vectors[1][1] = -0.843f;
            vectors[1][2] = -0.303f;
            vectors[1][3] = 1.0f;
            FastVecScale(vectors[0], vectors[0], data->scale);
            qcopy(data->primary[0], vectors[0]);
            FastVecScale(vectors[1], vectors[1], data->scale);
            qcopy(data->primary[1], vectors[1]);
            {
                VecQuad copy0 = *(VecQuad *)g_vector_pair_template_d[0];
                VecQuad copy1 = *(VecQuad *)g_vector_pair_template_d[1];
                *(VecQuad *)vectors[2] = copy0;
                *(VecQuad *)vectors[3] = copy1;
            }
            source = &vectors[2];
            destination = data->secondary;
            for (k = 1; k >= 0; k--) {
                FastVecScale(destination, source, data->scale);
                destination++;
                source++;
            }
        }
        if (object->oclass == 0x1290 /* moby class 4752 */) {
            int k;
            *(VecQuad *)vectors[0] = 0;
            *(VecQuad *)vectors[1] = 0;
            *(VecQuad *)vectors[2] = 0;
            vectors[0][0] = -0.823f;
            vectors[0][1] = 0.698f;
            vectors[0][2] = -0.219f;
            vectors[0][3] = 1.0f;
            vectors[1][0] = -0.823f;
            vectors[1][1] = -0.698f;
            vectors[1][2] = -0.219f;
            vectors[1][3] = 1.0f;
            vectors[2][0] = -1.376f;
            vectors[2][2] = 0.208f;
            vectors[2][3] = 1.0f;
            FastVecScale(vectors[0], vectors[0], data->scale);
            qcopy(data->primary[0], vectors[0]);
            FastVecScale(vectors[1], vectors[1], data->scale);
            qcopy(data->primary[1], vectors[1]);
            FastVecScale(vectors[2], vectors[2], data->scale);
            qcopy(data->primary[2], vectors[2]);
            scaled = &vectors[3];
            source = scaled;
            k = 0;
            destination = data->secondary;
            for (; k < 3; k++) {
                qcopy(vectors[k + 3], data->primary[k]);
                FastVecScale(destination, source, data->scale);
                source++;
                destination++;
            }
        }
        if (object->oclass == 0x1340 /* moby class 4928 */) {
            int k;
            *(VecQuad *)vectors[0] = 0;
            *(VecQuad *)vectors[1] = 0;
            vectors[0][0] = -0.215f;
            vectors[0][1] = 2.132f;
            vectors[0][2] = -0.319f;
            vectors[0][3] = 1.0f;
            vectors[1][0] = -0.215f;
            vectors[1][1] = -2.132f;
            vectors[1][2] = -0.319f;
            vectors[1][3] = 1.0f;
            FastVecScale(vectors[0], vectors[0], data->scale);
            qcopy(data->primary[0], vectors[0]);
            FastVecScale(vectors[1], vectors[1], data->scale);
            qcopy(data->primary[1], vectors[1]);
            {
                VecQuad copy0 = *(VecQuad *)g_vector_pair_template_e[0];
                VecQuad copy1 = *(VecQuad *)g_vector_pair_template_e[1];
                *(VecQuad *)vectors[2] = copy0;
                *(VecQuad *)vectors[3] = copy1;
            }
            source = &vectors[2];
            destination = data->secondary;
            for (k = 1; k >= 0; k--) {
                FastVecScale(destination, source, data->scale);
                destination++;
                source++;
            }
        }
        object->state = 1;
        if (g_current_map_index != LEVEL_ENDAKO)
            object->draw_dist = 0xBE;
        index--;
    } while ((short)*cursor++ >= 0);
}
