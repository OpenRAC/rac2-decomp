#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef int Quad __attribute__((mode(TI)));
extern char *g_spider_bot_moby __attribute__((sda));
extern int g_spider_bot_effect_slot;
extern void euler_rotation_basis(void *out, void *vector);
extern void func_002A0F48(void *object);
extern int part_alloc_effect_slot(void *object, int mode, float x, float y, float z);

/* Spawns the object of type 0xB58 at position with velocity in its state, quarter size, and registers it as the shared one. */
char *spider_bot_spawn(Quad *position, Quad *velocity)
{
    Moby *object = CreateMoby(MOBY_CLASS_SPIDER_BOT);
    char *state;
    Hero *base;

    if (object != 0) {
        state = object->pvars;
        object->draw_dist = 255;
        object->update_dist = 255;
        *(Quad *)object->position = *position;
        *(Quad *)state = *velocity;
        object->state = 0;
        object->flags |= MOBY_OWN_MATRIX;
        object->scale *= 0.25f;
        base = &g_hero;
        object->rot[0] = base->motion.rot[0];
        object->rot[1] = base->motion.rot[1];
        object->rot[2] = base->motion.rot[2];
        euler_rotation_basis(object->rot_rows, object->rot);
        *(int *)(state + 0x1c) = 0x7f000000;
        g_spider_bot_moby = object;
        func_002A0F48(object);
        g_spider_bot_effect_slot = part_alloc_effect_slot(object, 0, 1.0f, 1.0f, 1.0f);
    }
    return object;
}
