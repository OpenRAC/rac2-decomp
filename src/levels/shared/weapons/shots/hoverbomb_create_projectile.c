#include "common.h"
#include "structs/moby.h"

typedef int Q128 __attribute__((mode(TI)));

extern void moby_set_light_color(void *a0, int a1);
extern void moby_set_state(char *, int, int);
extern void goal_controller_update(void *);
extern int g_hoverbomb_light_color __attribute__((sda));
extern float g_hoverbomb_scale __attribute__((sda));

/* Creates a Hoverbomb Projectile at a position, flying with the given velocity. */
char *hoverbomb_create_projectile(char *owner, void *pos, void *vel)
{
    Moby *moby = CreateMoby(MOBY_CLASS_HOVERBOMB_PROJECTILE);

    if (moby != 0) {
        char *vars = moby->pvars;

        moby_set_light_color(moby, g_hoverbomb_light_color);
        moby->update_dist = 0xFF;
        moby->parent = owner;
        moby->draw_dist = 0xFF;
        moby->scale = *(float *)(moby->pclass + 0x24) * g_hoverbomb_scale;
        *(void (**)(void *))&moby->update = goal_controller_update;
        *(Q128 *)moby->position = *(Q128 *)pos;
        *(Q128 *)vars = *(Q128 *)vel;
        moby_set_state(moby, 3, -1);
    }
    return moby;
}
