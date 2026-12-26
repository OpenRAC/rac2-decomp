#include "names.h"
/* level_setup_glow_effects_pal, the PAL copy of level_setup_glow_effects: the same C with the callees are PAL's
   level_spawn_glow_object_pal and level_update_glow_objects_pal. */
#include "common.h"
#include "enums/cheat.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "globals/glow_entry.h"

extern unsigned char g_cheats[] __attribute__((sda));
extern float g_glow_angle_a __attribute__((sda));
extern float g_big_head_clank_scale __attribute__((sda));
extern GlowEntry g_big_head_manipulator __attribute__((sda));
extern GlowEntry g_glow_records[];
extern void level_spawn_glow_object_pal(char *);
extern void level_update_glow_objects_pal(char *);

/* Sets the two option-dependent scales, attaches manipulator 24 to the object (scaled 0.92, or
   0.97 of the first scale and the first scale itself) unless object kind 0xF6B, then either
   runs the one-shot spawn or attaches manipulators 22 and 23 at scale 0.01 and runs
   level_update_glow_objects_pal. */
void level_setup_glow_effects_pal(Moby *object, int spawn)
{
    GlowEntry *record;
    int i;

    if (g_cheats[CHEAT_BIG_HEAD_RATCHET])
        g_glow_angle_a = 1.57f;
    else
        g_glow_angle_a = 0.875f;
    if (g_cheats[CHEAT_BIG_HEAD_CLANK])
        g_big_head_clank_scale = 1.8f;
    else
        g_big_head_clank_scale = 1.0f;
    if (g_big_head_manipulator.initialized == 0) {
        AttachManipulator(object, 24, &g_big_head_manipulator);
        if (object->oclass == 0xF6B) {
            g_big_head_manipulator.scale[0] = 0.92f;
            g_big_head_manipulator.scale[1] = 0.92f;
            g_big_head_manipulator.scale[2] = 0.92f;
        } else {
            g_big_head_manipulator.scale[0] = g_glow_angle_a * 0.97f;
            g_big_head_manipulator.scale[1] = g_glow_angle_a * 0.97f;
            g_big_head_manipulator.scale[2] = g_glow_angle_a;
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
