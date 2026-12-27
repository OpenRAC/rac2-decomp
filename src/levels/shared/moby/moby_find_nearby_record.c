#include "common.h"
#include "pvars/snd_emitter.h"
#include "structs/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"

extern int g_tie_group_count_l02 MACRO_ADDR;
extern unsigned short **g_instance_groups_l02 MACRO_ADDR;
extern char *g_tie_matrix_table_l02[] __attribute__((sda));
/* Looks through the nearby records for one very close to the object and, if found, remembers it and its position relative to the object. */
void moby_find_nearby_record(Moby *object)
{
    struct {
        float inverse[12];
        float rotation[12];
        float transposed[16];
    } frame __attribute__((aligned(16)));
    SndEmitterVars *state = object->pvars;
    int index;
    unsigned short *entry;
    unsigned short *list;
    euler_rotation_basis(frame.rotation, object->rot);
    matrix_from_basis_rows(frame.transposed, frame.rotation);
    copy_matrix3x4(frame.inverse, frame.transposed);
    index = state->target_index;
    if (index != -1 && index < g_tie_group_count_l02) {
        list = g_instance_groups_l02[index];
        if (list) {
            entry = list;
            do {
                int key = *entry & 0x7fff;
                char *record = g_tie_matrix_table_l02[0] + key * 64;
                if (fast_vec_dist(object->position, record + 0x30) < 1.0f) {
                    state->key = key;
                    state->unk_7C = 1;
                    state->unk_7A = 1;
                    state->unk_70 = 0;
                    FastVecSub(state->local_offset, record + 0x30, object->position);
                    matrix_mul_vec3(state->local_offset, state->local_offset, frame.inverse);
                    multiply_matrix3x3((char *)state + 0x30, frame.inverse, record);
                    break;
                }
            } while (*(short *)entry++ >= 0);
        }
    }
}
