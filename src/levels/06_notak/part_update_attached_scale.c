#include "common.h"
#include "structs/moby_blocks.h"
#include "game/moby.h"

extern unsigned char g_cheat_big_head_enemies;

/* The initializer receives all three unchanged integer arguments from this caller. */
/* Starts or stops an attached effect depending on a global switch, and sets its three size values while it is on. */
void part_update_attached_scale(unsigned char *object, unsigned int index,
                       Manipulator *node, float value)
{
    if (g_cheat_big_head_enemies != 0) {
        if ((node->attached) == 0)
            AttachManipulator(object, index, node);
        node->scale.f[0] = value;
        node->scale.f[1] = value;
        node->scale.f[2] = value;
    } else if ((node->attached) != 0) {
        moby_detach_manipulator((char *)object, (char *)node);
    }
}
