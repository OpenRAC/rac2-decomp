#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));
typedef union { u8 b[0x2600]; short h[0x1300]; int i[0x980]; float f[0x980]; void *ptr[0x980]; TI128 q[0x260]; } Hero;

extern char g_hero_state[];
extern void moby_init_child_from_parent(void *, void *);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern void value_set_and_smooth(void *, void *, int, int, float);
extern void anim_start_blended(void *, int, int, int);

/* Keeps a helper object attached to the boss and points it at the hero. */
void endako_boss_update_attachment(Moby *entity) {
    char *state = entity->pvars;
    Moby *obj = *(char **)(state + 0x2C4);

    if (obj == 0) {
        char *made = CreateMoby(0xC49 /* moby class 3145 */);
        *(char **)(state + 0x2C4) = made;
        if (made != 0) {
            moby_init_child_from_parent(made, 0);
        }
        return;
    }
    *(TI128 *)obj->position = *(TI128 *)entity->position;
    *(TI128 *)obj->rot = *(TI128 *)entity->rot;
    if (entity->flags & 1) {
        obj->flags |= 1;
        (*(char **)(state + 0x2C4))[0x31] = 0;
    } else {
        char *cur;
        obj->flags &= 0xFFFE;
        (*(char **)(state + 0x2C4))[0x31] = 1;
        cur = *(char **)(state + 0x2C4);
        *(float *)(state + 0x278) = fast_subtract_rotations(
            fast_arc_tan(((Hero *)g_hero_state)->f[0x80 / 4] - *(float *)(cur + 0x10),
                          ((Hero *)g_hero_state)->f[0x84 / 4] - *(float *)(cur + 0x14)),
            entity->rot[2]);
        moby_update_eased_node(*(char **)(state + 0x2C4), state + 0x210, 0, 0.03f, 0.3f);
        value_set_and_smooth(*(char **)(state + 0x2C4), state + 0x210, 0, 1, 2.5f);
    }
    {
        u8 *last = *(u8 **)(state + 0x2C4);
        if ((last[0x60] & 2) && last[0x43] == 1) {
            anim_start_blended(last, 0, 0, 10);
        }
    }
}
