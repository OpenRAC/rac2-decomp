#include "common.h"
#include "pvars/snd_emitter.h"
#include "structs/moby.h"

extern void euler_rotation_basis(void *, void *);
extern void matrix_from_basis_rows(void *, void *);
extern void copy_matrix3x4(void *, void *);
extern float fast_vec_dist(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern int g_record_list_count MACRO_ADDR;
extern unsigned short **g_record_lists MACRO_ADDR;
extern char *g_record_table[] __attribute__((sda));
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
    if (index != -1 && index < g_record_list_count) {
        list = g_record_lists[index];
        if (list) {
            entry = list;
            do {
                int key = *entry & 0x7fff;
                char *record = g_record_table[0] + key * 64;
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
