#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"

/* thrown_item_spawn - 292 bytes, 28 places.  Needs -mno-split-addresses (the
 * absolute load of g_level_frame_count reuses $v1) and -frac2-qcopy (register-address
 * lq/sq for the position copy).  The chained zero keeps one $f1 for the four
 * float clears; the store order below is what sched1 turns into retail's. */

typedef struct {
    char pad0[0x30];
    int owner;
    short pad34;
    short x36;
    float x38;
    float x3C;
    char pad40[0x1C];
    int x5C;
    float x60;
    float x64;
    int x68;
    float x6C;
    float x70;
    int x74;
    int x78;
} ThrownItemVars;

extern int g_level_frame_count;

/* Creates the object the hero throws, at the given spot, owned by the thrower and with a small random spin. */
unsigned char *thrown_item_spawn(int owner, void *pos) {
    Moby *obj = (unsigned char *)CreateMoby(MOBY_CLASS_HELD_BOT);
    ThrownItemVars *data;

    if (obj) {
        obj->scale *= 0.5f;
        data = obj->pvars;
        obj->update_dist = 255;
        obj->draw_dist = 127;
        obj->in_view = 1;
        obj->state = 1;
        data->owner = owner;
        data->x36 = 0;
        data->x78 = 0;
        qcopy(obj->position, pos);
        vec_clear_128(data);
        data->x38 = math_random_float_range(PER_SEC(DEG(60)), PER_SEC(DEG(180)));
        data->x3C = math_random_float_range(PER_SEC(DEG(60)), PER_SEC(DEG(180)));
        data->x6C = data->x70 = data->x60 = data->x64 = 0.0f;
        data->x74 = 0;
        data->x5C = g_level_frame_count;
        data->x68 = -1;
        obj->collision = 0;
        refresh_moby_spatial_bounds(obj);
    }
    return obj;
}
