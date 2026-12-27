#include "common.h"
#include "game/particles.h"
typedef struct SUB {
    char pad0[0x17];
    unsigned char f17;
} SUB;

typedef struct NodeFreeEffectObject {
    long f0;
    char pad0[0x20 - 8];
    SUB s20;
} NodeFreeEffectObject;

extern char g_effect_path_node_table[];


/* Removes the effect object tied to a trail point if it still belongs to that point. */
void node_free_effect_object(int idx)
{
    unsigned char index = idx;
    char *base = g_effect_path_node_table;
    char *at = base + 0x10;
    char *slot = at + (unsigned char)idx * 0x1C;
    NodeFreeEffectObject *obj = *(NodeFreeEffectObject **)slot;

    if (obj != 0) {
        SUB *extra = &obj->s20;

        if ((obj->f0 & 0x80FF) == 0x51)
            if (extra->f17 == index) {
                part_kill(obj);
                *(NodeFreeEffectObject **)slot = 0;
            }
    }
}
