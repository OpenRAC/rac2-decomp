#include "common.h"
#include "structs/cuboid.h"
#include "structs/moby.h"
#include "vector_math.h"

extern Moby *g_camera_defs_l05 MACRO_ADDR;
extern Moby *g_moby_pool_start_l05 MACRO_ADDR;
extern Cuboid *g_cuboids_l05 MACRO_ADDR;
extern char g_ship_saved_position[] MACRO_ADDR;

extern void UpdateDrivenMobyTransform(char *);
extern void ship_restore_settings(void);

/* Picks the best-scoring of the entity's nine slots (or the runner-up on a random draw), copies
   its transform to the object and to the entity, and resets the object. */
/* Puts the ship back at the best of nine saved spots, or sometimes the second best, and clears its state. */
void ship_respawn_at_best_saved_slot(char *obj)
{
    char *entry = *(char **)((u8 *)g_camera_defs_l05 + *(short *)(obj + 0x84) * 32 + 0x1C);
    Moby *self = &g_moby_pool_start_l05[*(s32 *)(entry + 0x20)];
    char *state = self->pvars;
    s32 best = -1;
    s32 second = -1;
    float next = 0.0f;
    float top = 0.0f;
    s32 i;
    s32 pick;
    Cuboid *rec;

    for (i = 0; i < 9; i++) {
        s32 *slot = (s32 *)(state + 0x21C) + i;
        if (*slot >= 0) {
            float score = fast_vec_dist(self->position, g_cuboids_l05[*slot].position);
            if (top < score) {
                next = top;
                second = best;
                top = score;
                best = *slot;
            } else if (next < score) {
                second = *slot;
                next = score;
            }
        }
    }
    pick = best;
    if (math_random_int_below(2) != 0)
        pick = second >= 0 ? second : pick;
    rec = &g_cuboids_l05[pick];
    qcopy(obj + 0x30, rec->position);
    qcopy(g_ship_saved_position, obj + 0x30);
    qcopy(self->position, obj + 0x30);
    vec_scale_to_length(obj, rec, 1.0f);
    vec_scale_to_length(obj + 0x10, &rec->axes[1][0], 1.0f);
    vec_scale_to_length(obj + 0x20, &rec->axes[2][0], 1.0f);
    qzero(*(char **)(obj + 0x70) + 0xB0);
    UpdateDrivenMobyTransform(obj);
    ship_restore_settings();
}
