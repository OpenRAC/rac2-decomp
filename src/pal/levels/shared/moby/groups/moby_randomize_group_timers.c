#include "common.h"
#include "structs/moby.h"
#include "pal_frames.h"
#include "vector_math.h"

extern Moby *g_moby_pool_start_l02 __attribute__((sda));
extern char *g_moby_group_lists_l02[];
extern int g_moby_group_count_l02 __attribute__((sda));
typedef int L02Word;
extern L02Word g_moby_group_count_l02 __attribute__((sda));
struct L02GroupObject {
    char pad[0x21];
    unsigned char group;
};
struct L02GroupEntityObj {
    char pad[0x378];
    short f378;
};
struct L02GroupEntity {
    char pad[0x68];
    struct L02GroupEntityObj *obj;
};
extern int g_moby_group_count_l02 __attribute__((sda));

/* Gives every entity of the object's group a random timer between 0x1E and 0x5A at +0x378
   of its private block. */
void moby_randomize_group_timers_pal(struct L02GroupObject *owner)
{
    unsigned short *q;
    unsigned short *p;
    struct L02GroupEntity *e;

    if (owner->group == 0xFF)
        return;
    q = (unsigned short *)g_moby_group_lists_l02[owner->group];
    if (q != 0) {
        p = q;
        while (owner->group != 0xFF && owner->group <= g_moby_group_count_l02 && p != 0 &&
               ((p != 0 && (short)p[-1] >= 0) ||
                p == (unsigned short *)g_moby_group_lists_l02[owner->group])) {
            struct L02GroupEntityObj *o;

            e = (struct L02GroupEntity *)&g_moby_pool_start_l02[*p & 0x7FFF];
            if (e == 0)
                break;
            o = e->obj;
            p++;
            o->f378 = PAL_FRAMES(math_random_int_range(0x1E, 0x5A));
        }
    }
}
