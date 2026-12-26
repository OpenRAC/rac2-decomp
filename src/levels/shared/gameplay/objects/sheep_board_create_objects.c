#include "common.h"
#include "structs/moby.h"
#include "pvars/goal_controller.h"
#include "structs/vector.h"


extern int math_random_int_below(int);
extern void moby_init_child_from_parent(void *, void *);
extern void anim_start_immediate(signed char *, int, int);
extern void moby_set_light_color(void *, int);

extern Vec4 g_sheep_board_work_vectors[2] __attribute__((sda));
extern Vec4 g_sheep_board_slot_vector __attribute__((sda));
extern float g_shot_scale_table[2] __attribute__((sda));
extern int g_shot_light_colors[2] __attribute__((sda));
extern Vec4 g_sheep_board_basis __attribute__((sda));
extern char *g_sheep_board_tiles[24];

/* Create the two attached objects and the twenty-four optional table entries. */
int sheep_board_create_objects(Moby *owner)
{
    GoalControllerVars *work = (owner->pvars);
    char **slot = (char **)&work->first_part;
    int i = 0, result = 0;
    int j;
    Vec4 *basis;

    (work->random_seed) = math_random_int_below(255);
    do {
        *slot = CreateMoby(MOBY_CLASS_SYNTHENOID);
        moby_init_child_from_parent(*slot, 0);
        anim_start_immediate((signed char *)*slot, 1, 0);
        (*(unsigned short *)((char *)(*slot) + 0x34)) |= 0x4002;
        (*(unsigned char *)((char *)(*slot) + 0xBC)) = i;
        qcopy(*slot + 0xF0, &g_sheep_board_slot_vector);
        qcopy((char *)work + i * 16, &g_sheep_board_work_vectors[i]);
        qzero((char *)work + 0x20 + i * 16);
        (*(float *)((char *)(*slot) + 0x2C)) =
            (*(float *)((char *)((*(char * *)((char *)(*slot) + 0x24))) + 0x24)) * g_shot_scale_table[i];
        moby_set_light_color(*slot, g_shot_light_colors[i]);
        ++i;
        ++slot;
    } while (i < 2);
    (work->unk_74) = 0.5f;
    slot = g_sheep_board_tiles;
    basis = &g_sheep_board_basis;
    j = 23;
    do {
        *slot = CreateMoby(MOBY_CLASS_SHEEP);
        if (*slot) {
            moby_init_child_from_parent(*slot, 0);
            result = math_random_int_below((*(unsigned char *)((char *)((*(char * *)((char *)((*(char * *)((char *)(*slot) + 0x24))) + 0x50))) + 0x10)));
            anim_start_immediate((signed char *)*slot, 2, result);
            (*(unsigned short *)((char *)(*slot) + 0x34)) |= 0x4002;
            qcopy(*slot + 0xF0, basis);
        }
        --j;
        ++slot;
    } while (j >= 0);
    if ((work->first_part) != 0 && (work->second_part) != 0)
        return 1;
    return 0;
}
