#include "common.h"
/* weapon_pick_best_linked_target picks one of the candidates g_area_members[index] lists. It returns 0 when index is
 * outside 0..*(int *)g_areas - 1, when g_level_frame_count is below 2 or when the list is empty. Before
 * that last test it writes the short 10 at +0x0A of the 0x30-byte record 0x30 * (index + 1) of the
 * table g_areas. A list of one gives that candidate's target and stores its value through out;
 * a longer one is rated with weapon_rate_aim_target (against 9999999.0f to begin with) and gives the target
 * and value of the lowest rating.
 *
 * Built with -G8 (the file name says so). g_area_members, g_areas and g_level_frame_count are plain externs
 * of at most 8 bytes: bare symbols for cc1 (`lui $r,%hi ; lw $r,%lo($r)` in ordinary flow), which
 * gas turns into one-instruction $gp accesses wherever the load sits in a branch delay slot, as
 * retail's do. See game_mode_end (game_mode_end.c).
 */
typedef struct {
    char pad_00[0x0A];
    short mark;
    char pad_0C[0x24];
} Record30;

typedef struct {
    char *target;
    unsigned char count;
    unsigned char value;
} Pick8;

extern Record30 *g_areas;
extern Pick8 **g_area_members;
extern int g_level_frame_count;
extern float weapon_rate_aim_target(char *, char *);

/* Picks the best target from the list for the given slot: the only one if there is one, else the one with the lowest aim rating. */
char *weapon_pick_best_linked_target(char *self, int index, int *out)
{
    int i;
    char *result;
    float best;

    if (index < 0 || !(index < *(int *)g_areas) || g_level_frame_count < 2)
        return 0;
    g_areas[index + 1].mark = 10;
    if (g_area_members[index]->count == 0)
        return 0;
    if (g_area_members[index]->count == 1) {
        *out = g_area_members[index]->value;
        return g_area_members[index]->target;
    }
    best = 9999999.0f;
    result = 0;
    for (i = 0; i < g_area_members[index]->count; i++) {
        if (g_area_members[index][i].target != 0) {
            float d = weapon_rate_aim_target(self, g_area_members[index][i].target);
            if (d < best) {
                best = d;
                result = g_area_members[index][i].target;
                *out = g_area_members[index][i].value;
            }
        }
    }
    return result;
}
