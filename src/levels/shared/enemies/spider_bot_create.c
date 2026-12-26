#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* func_L00_004005B0 is a unit of its own: it needs the opt-in quadword-copy profile and
   its scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which
   give retail's grouped `lq`/`sq` with register addresses and keep the instructions
   around the copy on their own side of it.  The unit is a -G8 one: the body reaches the
   level's globals through $gp. */

typedef int TI128 __attribute__((mode(TI)));

extern void euler_rotation_basis(char *a, char *b);
extern int slot_alloc_for_object(char *a, int b);
extern void vec_clear_128(char *a);
extern int part_alloc_effect_slot(char *a, int b, float x, float y, float z);
extern void func_002A0F48(char *a);
extern char *g_global_object_data __attribute__((sda));
extern int g_object_effect_slot;

/* Looks the actor up, resets its two state fields, copies the two 16-byte vectors it was
   given, then sets the record's vector and flags. */
/* Creates the Turret Spider Bot (moby class 3705) at the given position with the given starting speed, and returns it. */
char *spider_bot_create(char *position, char *velocity)
{
    Moby *obj = CreateMoby(MOBY_CLASS_TURRET_SPIDER_BOT);
    char *rec;
    TI128 tmp;
    int iv;
    unsigned short v;

    if (obj != 0) {
        rec = obj->pvars;

        v = 0xFF;
        obj->draw_dist = v;
        obj->update_dist = v;
        *(TI128 *)obj->position = *(TI128 *)position;
        *(TI128 *)rec = *(TI128 *)velocity;

        obj->scale = obj->scale * 0.25f;
        obj->flags = obj->flags | MOBY_OWN_MATRIX;
        obj->state = 0;

        obj->rot[0] = g_hero.motion.rot[0];
        obj->rot[1] = g_hero.motion.rot[1];
        obj->rot[2] = g_hero.motion.rot[2];
        euler_rotation_basis(obj->rot_rows, obj->rot);

        *(int *)(rec + 0x5C) = 0x7F000000;
        g_global_object_data = obj;
        iv = slot_alloc_for_object(obj, 0);
        *(int *)(rec + 0x6C) = iv;
        *(int *)(rec + 0x70) = slot_alloc_for_object(obj, 4);
        *(int *)(rec + 0x74) = slot_alloc_for_object(obj, 3);

        vec_clear_128(rec + 0x10);
        *(float *)(rec + 0x10) = 1.0f;
        *(TI128 *)(rec + 0x20) = *(TI128 *)(rec + 0x10);

        g_object_effect_slot = part_alloc_effect_slot(obj, 0, 1.0f, 1.0f, 1.0f);
        *(float *)(rec + 0x7C) = 1.75f;
        func_002A0F48(obj);
    }
    return obj;
}
