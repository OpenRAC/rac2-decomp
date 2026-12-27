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
    unsigned short *group_list;
    unsigned short *cursor;
    struct L02GroupEntity *entity;

    if (owner->group == MOBY_NO_GROUP)
        return;
    group_list = (unsigned short *)g_moby_group_lists_l02[owner->group];
    if (group_list != 0) {
        cursor = group_list;
        while (owner->group != MOBY_NO_GROUP && owner->group <= g_moby_group_count_l02 && cursor != 0 &&
               ((cursor != 0 && (short)cursor[-1] >= 0) ||
                cursor == (unsigned short *)g_moby_group_lists_l02[owner->group])) {
            struct L02GroupEntityObj *o;

            entity = (struct L02GroupEntity *)&g_moby_pool_start_l02[*cursor & 0x7FFF];
            if (entity == 0)
                break;
            o = entity->obj;
            cursor++;
            o->f378 = PAL_FRAMES(math_random_int_range(0x1E, 0x5A));
        }
    }
}
