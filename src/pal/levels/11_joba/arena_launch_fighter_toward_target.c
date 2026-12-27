#include "common.h"
#include "structs/cuboid.h"
#include "units.h"
#include "game/math.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern u8 *g_moby_group_lists_l11[];
extern Moby *g_moby_pool_start_l11 __attribute__((section(".sdata")));
typedef struct {
    u8 pad0[0xC0];
    int group;
} GroupVars;
extern Moby *g_moby_pool_start_alt3 __attribute__((sda));
extern unsigned short *g_moby_group_lists_alt2[];
extern void enemy_init_state_pal(void *, int, int);
extern u8 *g_moby_group_lists_l11[];
extern Moby *g_moby_pool_start_l11;

/* Launches the first free fighter of the object's group toward target: hands it to the object, puts
   it at target facing the arena centre and starts it (PAL: 50 Hz timings). */
int arena_launch_fighter_toward_target_pal(Moby *object, float *target)
{
    Moby *member;
    unsigned short *list;
    unsigned short *cursor;
    int group;
    float dx;

    group = ((GroupVars *)(object->pvars))->group;
    if (group == 0xFF)
        return 0;
    list = g_moby_group_lists_alt2[group];
    if (list == 0)
        return 0;
    cursor = list;
    do {
        member = &g_moby_pool_start_alt3[*cursor & 0x7FFF];
        if (member != 0 && member->state != MOBY_FREE && member->state != MOBY_DELETED &&
            member->oclass == MOBY_CLASS_FLYING_ENEMY_2 && member->state == 1) {
            member->parent = object;
            qcopy(member->position, target);
            member->rot[0] = 0.0f;
            member->rot[1] = -DEG(90);
            dx = target[0] - ((float *)arena_get_center_point(object))[0];
            member->rot[2] = fast_arc_tan(dx, target[1] - ((float *)arena_get_center_point(object))[1]);
            euler_rotation_basis(((float *)member->rot_rows[0]), member->rot);
            enemy_init_state_pal(member, 0, 1);
            return 1;
        }
    } while ((short)*cursor++ >= 0);
    return 0;
}
