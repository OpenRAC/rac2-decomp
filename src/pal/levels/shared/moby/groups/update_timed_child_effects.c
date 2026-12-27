#include "common.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/render.h"

#include "structs/moby.h"
#include "pvars/timed_child_effects.h"
extern void spawn_effect_particle_ring_pal(char *);
extern float g_glow_effect_params __attribute__((sda));
extern float g_glow_approach_rate[] __attribute__((sda));

/* Advance the two timers, initialize the effect once, and release four children. */
void UpdateTimedChildEffects_pal(Moby *obj)
{
    char *sub = obj->pvars;
    char **list;
    int count;
    switch (obj->state) {
    case 0:
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (((TimedChildEffectsVars *)sub)->unk_08 < 1.0f) {
            ApproachValue((float *)(sub + 8), 1.0f, g_glow_effect_params * (0.020000001f));
        } else {
            list = (char **)(sub + 0x10);
            if (((TimedChildEffectsVars *)sub)->blend < 1.0f) {
                if (((TimedChildEffectsVars *)sub)->unk_04 == 0) {
                    ((TimedChildEffectsVars *)sub)->unk_04 = 1;
                    spawn_effect_particle_ring_pal(obj);
                }
                moby_position_effect_children(obj);
                ApproachValue((float *)(sub + 12), 1.0f, g_glow_approach_rate[0] * (0.020000001f));
            } else {
                count = 3;
                sub += 0x30;
                do {
                    if (*list) {
                        *(unsigned short *)(*list + 0x34) = *(unsigned short *)(sub - 0x10);
                        moby_set_light_color(*list, *(int *)sub);
                    }
                    sub += 4;
                    count--;
                    list++;
                } while (count >= 0);
                DeleteMoby(obj);
                break;
            }
        }
        gfx_add_draw_callback_first(DrawEffectQuad, obj);
        break;
    }
}
