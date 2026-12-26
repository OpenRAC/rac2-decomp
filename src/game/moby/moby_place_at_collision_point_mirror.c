#include "common.h"
#include "pvars/falling_chunk.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern unsigned char *g_coll_line_hit_moby[];
extern char g_coll_line_hit_position[];
extern int CollLine(void *, void *, int, void *, int);

/* The twin of func_003286D0 that also mirrors the placed vector into its state block. */
int moby_place_at_collision_point_mirror(Moby *self, void *previous_pos)
{
    FallingChunkVars *state = self->pvars;
    char *current_object;

    if (CollLine(previous_pos, self->position, 0, self, 0) != 0) {
        current_object = (char *)g_coll_line_hit_moby[0];
        if (current_object != 0 && (*(short *)(current_object + 0xAA) == MOBY_CLASS_THERMANATOR || current_object == (char *)g_hero.moby))
            return 0;
        qcopy(self->position, g_coll_line_hit_position);
        qcopy(state->wave_position, self->position);
        return 1;
    }
    return 0;
}
