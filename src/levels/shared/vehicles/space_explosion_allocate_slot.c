#include "common.h"
#include "moby_classes.h"
#include "pvars/space_explosion.h"
#include "structs/moby.h"
#include "game/moby.h"

extern float g_effect_slot_state __attribute__((sda));
extern char *g_spawned_effect_mobys[] MACRO_ADDR;
extern int g_spawned_effect_times[] MACRO_ADDR;
extern int g_glow_effect_blends[] MACRO_ADDR;
extern int g_level_frame_count_l05 MACRO_ADDR;

/* Spawns a 0x986 object into the first free one of five slots, passing VALUE and its slot in its
   state. The slot table is reset on first use (count -1); when all five are taken and EVICT is
   set, the slot whose spawn frame is oldest is freed first. */
/* Spawns an explosion in the first free of five slots and frees the oldest one if all are used
   and asked to. */
unsigned char *space_explosion_allocate_slot(void *position, int value, int evict)
{
    int i;
    int selected;
    int age;
    int oldest;
    int now;
    Moby *object;
    SpaceExplosionVars *state;

    if (g_effect_slot_state == -1.0f) {
        for (i = 4; i >= 0; i--)
            g_spawned_effect_mobys[i] = 0;
        g_effect_slot_state = 0.0f;
    }
    if (g_effect_slot_state >= 5.0f) {
        if (evict) {
            now = g_level_frame_count_l05;
            oldest = 0;
            selected = -1;
            for (i = 0; i < 5; i++) {
                age = now - g_spawned_effect_times[i];
                if (age > oldest) {
                    oldest = age;
                    selected = i;
                }
            }
            if (selected >= 0) {
                DeleteMoby(g_spawned_effect_mobys[selected]);
                g_spawned_effect_mobys[selected] = 0;
                g_glow_effect_blends[selected] = 0;
                g_effect_slot_state -= 1.0f;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    }
    for (i = 0; i < 5 && g_spawned_effect_mobys[i] != 0; i++) {}
    object = CreateMoby(MOBY_CLASS_SPACE_EXPLOSION);
    if (object) {
        state = object->pvars;
        object->update_dist = 255;
        object->state = 0;
        state->is_done = value;
        state->slot = i;
        qcopy(object->position, position);
        g_spawned_effect_mobys[i] = (char *)object;
        g_spawned_effect_times[i] = g_level_frame_count_l05;
        g_effect_slot_state += 1.0f;
    }
    return object;
}
