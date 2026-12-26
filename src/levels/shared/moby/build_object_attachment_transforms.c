/* Build object-relative transforms for grouped instances and optional joint attachments. */
#include "common.h"
#include "structs/moby.h"
typedef int Quadword __attribute__((mode(TI)));
typedef union { float f[4]; Quadword q; } B1320Vec;
extern void matrix_from_basis_rows(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void moby_transform_joint_point(void *, int, void *);
extern void euler_rotation_basis(void *, void *);
extern void copy_matrix3x4(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern int coll_find_closest_joint_record(void *, void *, int, void *, void *, void *, void *);
extern int math_random_int_range(int, int);
extern int g_moby_l00_group_count;
extern short *g_turn_state_table[];
extern char *g_moby_array_base;
extern int g_tie_group_count;
extern short **g_level_reloc_record __attribute__((sda));
extern char *g_tie_matrix_table;
extern int g_shrub_group_count __attribute__((sda));
extern short **g_shrub_group_table;
extern char *g_shrub_matrix_table;
typedef struct {
    char transform[48];
    float position[4];
    void *offset;
    void *attachment;
    short index;
    unsigned char end, joint, type, copy_matrix, period, phase;
} AttachmentEntry;
/* Fills the list of mobys, ties and shrubs that follow an object, storing each one's position
   and rotation relative to it (and, when a jointed moby is given, relative to its closest
   joint). A group of -1 is left out; period makes ties update only every few frames, staggered,
   and a negative period never. */
void BuildObjectAttachmentTransforms(char *object, AttachmentEntry *entries, int capacity,
                     int moby_group, int tie_group, int shrub_group,
                     int period, Moby *attachment)
{
    char joints[40][64] __attribute__((aligned(16)));
    char inverse[48] __attribute__((aligned(16)));
    union { char matrix[48]; B1320Vec vectors[3]; } work;
    char transpose[64] __attribute__((aligned(16)));
    int count, i, joint_count, phase;
    if (capacity <= 0) { entries->end = 0; return; }
    if (moby_group == -1 && tie_group == -1 && shrub_group == -1) {
        entries->end = 0; return;
    }
    joint_count = 0;
    if (attachment) {
        char *joint_header = ((char *)attachment->pclass->retarget_table);
        if (joint_header) joint_count = *(int *)joint_header;
        if (!joint_count || joint_count > 40) return;
        for (i = 0; i < joint_count; ++i) moby_transform_joint_point(attachment, i, joints[i]);
        attachment->in_view = 0;
        attachment->flags |= 1;
    }
    euler_rotation_basis(work.matrix, object + 0xF0);
    matrix_from_basis_rows(transpose, work.matrix);
    copy_matrix3x4(inverse, transpose);
    qcopy(work.matrix, object + 0x10);
    count = 0;
    if (moby_group != -1 && moby_group < g_moby_l00_group_count && g_turn_state_table[moby_group]) {
        Moby *moby_item;
        short *moby_ids = g_turn_state_table[moby_group];
        do {
            int id = *moby_ids & 0x7FFF;
            moby_item = g_moby_array_base + id * 256;
            if (count >= capacity) goto finish;
            entries[count].index = id;
            entries[count].end = 2;
            entries[count].type = 0;
            entries[count].offset = 0;
            if (attachment) {
                entries[count].attachment = attachment;
                if (entries[count].joint == 255) {
                    work.vectors[1].q = *(Quadword *)moby_item->position;
                    work.vectors[2].q = *(Quadword *)moby_item->rot_rows;
                    entries[count].joint = coll_find_closest_joint_record(attachment, joints, joint_count, &work.vectors[1], &work.vectors[2], work.matrix, inverse);
                }
            }
            FastVecSub(entries[count].position, moby_item->position, work.matrix);
            matrix_mul_vec3((char *)entries[count].position, (char *)entries[count].position, inverse);
            if (!(int)moby_item->pclass) euler_rotation_basis(moby_item->rot_rows, moby_item->rot);
            multiply_matrix3x3(&entries[count], inverse, moby_item->rot_rows);
            moby_item->flags |= MOBY_NO_BOUNDS | MOBY_OWN_MATRIX;
            ++count;
        } while (*moby_ids++ >= 0);
    }
    if (tie_group != -1) {
        phase = 0;
        if (period > 0) phase = math_random_int_range(0, period);
        if (tie_group < g_tie_group_count && g_level_reloc_record[tie_group]) {
            char *tie_item;
            short *tie_ids = g_level_reloc_record[tie_group];
            do {
                int id = *tie_ids & 0x7FFF;
                tie_item = g_tie_matrix_table + id * 64;
                if (count >= capacity) goto finish;
                entries[count].type = 1;
                entries[count].index = id;
                entries[count].end = 2;
                entries[count].offset = 0;
                if (attachment) {
                    entries[count].attachment = attachment;
                    if (entries[count].joint == 255) {
                        work.vectors[1].q = *(Quadword *)(tie_item + 0x30);
                        work.vectors[2].q = *(Quadword *)(tie_item);
                        entries[count].joint = coll_find_closest_joint_record(attachment, joints, joint_count, &work.vectors[1], &work.vectors[2], work.matrix, inverse);
                    }
                }
                if (period <= 0) {
                    if (period < 0) entries[count].period = 255;
                    else entries[count].period = 0;
                } else {
                    entries[count].period = period + 1;
                    entries[count].phase = phase;
                    phase = (phase + 1) % entries[count].period;
                }
                FastVecSub(entries[count].position, tie_item + 0x30, work.matrix);
                matrix_mul_vec3((char *)entries[count].position, (char *)entries[count].position, inverse);
                multiply_matrix3x3(&entries[count], inverse, tie_item);
                ++count;
            } while (*tie_ids++ >= 0);
        }
    }
    if (shrub_group != -1 && shrub_group < g_shrub_group_count && g_shrub_group_table[shrub_group]) {
        char *shrub_item;
        short *shrub_ids = g_shrub_group_table[shrub_group];
        do {
            int id = *shrub_ids & 0x7FFF;
            shrub_item = g_shrub_matrix_table + id * 64;
            if (count >= capacity) goto finish;
            entries[count].type = 2;
            entries[count].end = 2;
            entries[count].offset = 0;
            entries[count].index = id;
            FastVecSub(entries[count].position, shrub_item + 0x30, work.matrix);
            matrix_mul_vec3((char *)entries[count].position, (char *)entries[count].position, inverse);
            multiply_matrix3x3(&entries[count], inverse, shrub_item);
            ++count;
        } while (*shrub_ids++ >= 0);
    }
finish:
    if (count) entries[count - 1].end = 1;
    else entries->end = 0;
}
