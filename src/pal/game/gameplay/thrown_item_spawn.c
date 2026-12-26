#include "include_asm.h"

#include "common.h"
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
} Vars;
extern void vec_clear_128(void *v);
extern float math_random_float_range(float lo, float hi);
extern int g_game_time;
extern void func_002A0F48(void *moby);

/* Creates a thrown item moby at the position, with random spin speeds (PAL build). */
unsigned char *thrown_item_spawn_pal(int owner, void *pos) {
    Moby *obj = (unsigned char *)CreateMoby(0x81F);
    Vars *data;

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
        data->x38 = math_random_float_range(0.020943955f, 0.062831864f);
        data->x3C = math_random_float_range(0.020943955f, 0.062831864f);
        data->x6C = data->x70 = data->x60 = data->x64 = 0.0f;
        data->x74 = 0;
        data->x5C = g_game_time;
        data->x68 = -1;
        obj->collision = 0;
        func_002A0F48(obj);
    }
    return obj;
}
