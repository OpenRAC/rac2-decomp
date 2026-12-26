#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"


/* steers the object along the ground normal the terrain query returns */
/* moby_tilt_to_ground_slope uses its dedicated compiler profile. */

/* Read and return the float at linked offset 0x 34 through the pointer stored at owner+0x 68. */
float moby_get_linked_float(Moby *owner)
{
    const unsigned char *linked = owner->pvars;
    return *(const float *)(linked + 0x34);
}

extern int func_002DA3C8(void *v, int a1, char *object, int a3, float f);
extern char *g_blocker_moby_table[];

/* reports whether the first live marker in the run still carries the kind byte it looks for */
/* moby_is_spot_free_of_blockers uses its dedicated compiler profile. */


/* bouncing_l16_debris_update uses its dedicated compiler profile. */

/* bouncing_debris_create uses its dedicated compiler profile. */


extern char *g_beam_definition_table __attribute__((sda));
extern char *g_moby_instance_table __attribute__((sda));

/* copies the 16-byte record the object's two indices pick out of the chosen table into dst */

extern char *g_linked_node_state_ptr;

/* pushes the two axis values onto the linked node, unless the node is inert or a value is zero */
void moby_push_axis_to_linked_node(float x, float y)
{
    char *st = g_linked_node_state_ptr;
    char *p;

    if (*(s16 *)(st + 0x86) != 0)
        return;
    p = *(char **)(st + 0x70) + 0x20;
    if (x != 0.0f)
        *(float *)(p + 0x1C) = x;
    if (y != 0.0f)
        *(float *)(p + 0x20) = y;
}

extern void cam_update_zone_control(void);

/* runs the level's one-shot start-up; the caller uses this only for its side effects */
int level_run_startup(void)
{
    cam_update_zone_control();
    return 0;
}
