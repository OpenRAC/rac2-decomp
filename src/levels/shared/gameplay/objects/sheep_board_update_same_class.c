#include "common.h"
#include "structs/moby.h"
#include "moby_classes.h"
extern Moby *g_moby_pool_last_l00[] __attribute__((sda));
extern unsigned char *g_scene_switch_moby_l00[] __attribute__((sda));
extern Moby *g_moby_pool_end_l00[] __attribute__((sda));
extern void goal_controller_update(void *);


/* goal_controller_update passes its object in a0; this handler does not read it. */
/* Runs the update function of every live object of the same kind as the first one, plus every hover bomb. */
void sheep_board_update_same_class(void *self)
{
    unsigned char *object=g_moby_pool_end_l00[0];
    short classId=*(short *)(g_scene_switch_moby_l00[0]+0xAA);
    while ((unsigned int)object < (unsigned int)g_moby_pool_last_l00[0]) {
        if (object && ((Moby *)object)->oclass==classId && object[0x20]!=0xFE && object[0x20]!=0xFD && object!=g_scene_switch_moby_l00[0])
            (*(void (**)(void *))(object+0x64))(object);
        else if (object && ((Moby *)object)->oclass==MOBY_CLASS_HOVERBOMB_PROJECTILE && object[0x20]!=0xFE && object[0x20]!=0xFD && *(void (**)(void *))(object+0x64)==goal_controller_update)
            (*(void (**)(void *))(object+0x64))(object);
        object+=0x100;
    }
}
