#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"

#include "moby_classes.h"
#include "structs/moby.h"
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

/* Creates a thrown item moby at the position, with random spin speeds (PAL build). */
unsigned char *thrown_item_spawn_pal(int owner, void *pos) {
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
        data->x38 = math_random_float_range(0.020943955f, PAL_SPEED(PER_SEC(DEG(180))));
        data->x3C = math_random_float_range(0.020943955f, PAL_SPEED(PER_SEC(DEG(180))));
        data->x6C = data->x70 = data->x60 = data->x64 = 0.0f;
        data->x74 = 0;
        data->x5C = g_level_frame_count;
        data->x68 = -1;
        obj->collision = 0;
        refresh_moby_spatial_bounds(obj);
    }
    return obj;
}
