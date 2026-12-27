#include "common.h"
#include "enums/cheat.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "globals/glow_entry.h"

extern unsigned char g_cheats[] __attribute__((sda));
extern float g_big_head_scale_l00 __attribute__((sda));
extern float g_hero_float_param_l00 __attribute__((sda));
extern GlowEntry g_big_head_manipulator_l00 __attribute__((sda));
extern GlowEntry g_glow_records_l00[];
extern void level_spawn_glow_object(char *);
extern void level_update_glow_objects(char *);

/* Sets the two option-dependent scales, attaches manipulator 24 to the object (scaled 0.92, or
   0.97 of the first scale and the first scale itself) unless object kind 0xF6B, then either
   runs the one-shot spawn or attaches manipulators 22 and 23 at scale 0.01 and runs
   level_update_glow_objects. */
/* Sets up the glow effects on a level object, either spawning the glow object or attaching the glow records and running the level update. */
void level_setup_glow_effects(Moby *object, int spawn)
{
    GlowEntry *glow_record;
    int i;

    if (g_cheats[CHEAT_BIG_HEAD_RATCHET])
        g_big_head_scale_l00 = 1.57f;
    else
        g_big_head_scale_l00 = 0.875f;
    if (g_cheats[CHEAT_BIG_HEAD_CLANK])
        g_hero_float_param_l00 = 1.8f;
    else
        g_hero_float_param_l00 = 1.0f;
    if (g_big_head_manipulator_l00.initialized == 0) {
        AttachManipulator(object, 24, &g_big_head_manipulator_l00);
        if (object->oclass == 0xF6B /* moby class 3947 */) {
            g_big_head_manipulator_l00.scale[0] = 0.92f;
            g_big_head_manipulator_l00.scale[1] = 0.92f;
            g_big_head_manipulator_l00.scale[2] = 0.92f;
        } else {
            g_big_head_manipulator_l00.scale[0] = g_big_head_scale_l00 * 0.97f;
            g_big_head_manipulator_l00.scale[1] = g_big_head_scale_l00 * 0.97f;
            g_big_head_manipulator_l00.scale[2] = g_big_head_scale_l00;
        }
    }
    if (object->oclass == 0xF6B /* moby class 3947 */)
        return;
    if (spawn) {
        level_spawn_glow_object(object);
        return;
    }
    if ((int)g_hero.items[1].moby) {
        glow_record = g_glow_records_l00;
        for (i = 0; i < 2; i++, glow_record++) {
            if (glow_record->initialized == 0) {
                AttachManipulator(object, i + 22, glow_record);
                glow_record->scale[0] = 0.01f;
                glow_record->scale[1] = 0.01f;
                glow_record->scale[2] = 0.01f;
            }
        }
    }
    level_update_glow_objects(object);
}
