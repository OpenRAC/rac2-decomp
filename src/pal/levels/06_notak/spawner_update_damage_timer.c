#include "common.h"
#include "pvars/spawner1885.h"
#include "structs/moby.h"

extern void *moby_get_hit(char *obj, int state, int a2);
extern float moby_update_aim_target_strength(char *obj, int state);
extern void gfx_start_color_fade(char *obj, char *state);
extern void SetDeathBits(char *obj, int state, int a2);
extern void gfx_update_color_fade(char *obj, char *state);

/* runs a moby's timer down and picks the dying or the revived path from what is left */
void spawner_update_damage_timer_pal(Moby *obj, Spawner1885Vars *state)
{
    float strength = moby_update_aim_target_strength(obj, moby_get_hit(obj, 0xC30000, 0));

    if (strength > 0.0f) {
        float left = state->time_left - strength;

        state->time_left = left;
        if (left > 0.0f) {
            state->fade.color[0] = 0x5A;
            gfx_start_color_fade(obj, (char *)state + 0x50);
        } else {
            SetDeathBits(obj, 0, 3);
            obj->state = 2;
            state->fade.color[0] = 0x78;
            gfx_start_color_fade(obj, (char *)state + 0x50);
        }
    }
    obj->hit_slot = MOBY_NO_HIT;
    gfx_update_color_fade(obj, (char *)state + 0x50);
}

