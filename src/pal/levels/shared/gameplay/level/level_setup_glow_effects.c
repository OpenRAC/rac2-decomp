/* level_setup_glow_effects_pal, the PAL copy of level_setup_glow_effects: the same C with the callees are PAL's
   level_spawn_glow_object_pal and level_update_glow_objects_pal. */
#include "common.h"
#include "enums/cheat.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"

typedef struct {
    unsigned char pad0;
    unsigned char initialized;
    unsigned char pad2[0x20 - 2];
    float scale[3];
    unsigned char pad2C[0x40 - 0x2C];
} Manipulator4E58;

extern unsigned char g_cheats[] __attribute__((sda));
extern float g_glow_angle_a __attribute__((sda));
extern float g_glow_scale __attribute__((sda));
extern Manipulator4E58 g_glow_manipulator_state __attribute__((sda));
extern Manipulator4E58 g_glow_records[];
extern void level_spawn_glow_object_pal(char *);
extern void level_update_glow_objects_pal(char *);

/* Sets the two option-dependent scales, attaches manipulator 24 to the object (scaled 0.92, or
   0.97 of the first scale and the first scale itself) unless object kind 0xF6B, then either
   runs the one-shot spawn or attaches manipulators 22 and 23 at scale 0.01 and runs
   level_update_glow_objects_pal. */
void level_setup_glow_effects_pal(Moby *object, int spawn)
{
    Manipulator4E58 *record;
    int i;

    if (g_cheats[CHEAT_BIG_HEAD_RATCHET])
        g_glow_angle_a = 1.57f;
    else
        g_glow_angle_a = 0.875f;
    if (g_cheats[CHEAT_BIG_HEAD_CLANK])
        g_glow_scale = 1.8f;
    else
        g_glow_scale = 1.0f;
    if (g_glow_manipulator_state.initialized == 0) {
        AttachManipulator(object, 24, &g_glow_manipulator_state);
        if (object->oclass == 0xF6B) {
            g_glow_manipulator_state.scale[0] = 0.92f;
            g_glow_manipulator_state.scale[1] = 0.92f;
            g_glow_manipulator_state.scale[2] = 0.92f;
        } else {
            g_glow_manipulator_state.scale[0] = g_glow_angle_a * 0.97f;
            g_glow_manipulator_state.scale[1] = g_glow_angle_a * 0.97f;
            g_glow_manipulator_state.scale[2] = g_glow_angle_a;
        }
    }
    if (object->oclass == 0xF6B)
        return;
    if (spawn) {
        level_spawn_glow_object_pal(object);
        return;
    }
    if ((int)g_hero.items[1].moby) {
        record = g_glow_records;
        for (i = 0; i < 2; i++, record++) {
            if (record->initialized == 0) {
                AttachManipulator(object, i + 22, record);
                record->scale[0] = 0.01f;
                record->scale[1] = 0.01f;
                record->scale[2] = 0.01f;
            }
        }
    }
    level_update_glow_objects_pal(object);
}
