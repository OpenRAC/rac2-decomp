#include "common.h"
#include "pvars/charged_shot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"


/* The resident word the hero's key is read from; an array so the load keeps the
 * two-instruction `lui`/`lw` form instead of reusing the destination as the base. */

/* The two resident slots this object can own; the hero's key selects the lower one.
 * Both addresses differ between the level-22 and level-23 placements, so they are
 * per-placement externals rather than level names. */
extern int g_charged_shot_moby_other __attribute__((sda));

extern int g_charged_shot_moby_player __attribute__((sda));

/* The level block the object arms, written as bare symbols through $at: each is sized past
 * the $gp limit so it keeps the absolute `lui`/`sw` form. */
extern s32 g_keyed_object_color_init[3] __attribute__((sda));

extern s32 g_keyed_object_color_default[3] __attribute__((sda));

extern long long g_keyed_object_command_default[2] __attribute__((sda));

extern long long g_keyed_object_command_init[2] __attribute__((sda));

extern s32 g_charged_shot_active;

extern s32 g_charged_shot_screen_effect;

/* a plain small extern: $gp in the delay slot reorg copies it into, absolute where it stays */
extern s32 g_hero_flag_a;

extern s16 gfx_add_point_light(VecQuad *, s32, float, float);


/* Allocates the object, records it in the word its key selects and fills its fields and the
 * level block; the caller's record is copied in when the level word is set. */
u8 *keyed_object_create(Moby *hero, VecQuad *position) {
    Moby *obj;
    ChargedShotVars *payload;
    s32 *slot;

    obj = CreateMoby(0x5F3 /* moby class 1523 */);
    slot = &g_charged_shot_moby_other;
    if (hero == (u8 *)(u32)g_hero.moby) {
        slot = &g_charged_shot_moby_player;
    }
    if (obj != 0 && *slot == 0) {
        obj->update_dist = 0xFF;
        obj->draw_dist = 0xFF;
        obj->in_view = 1;
        obj->parent = hero;
        obj->state = 0;
        payload = obj->pvars;
        *(VecQuad *)obj->position = *position;
        *slot = (s32)obj;
        g_keyed_object_color_init[0] = 0xFF;
        g_keyed_object_color_default[0] = 0x00FFFFFF;
        g_keyed_object_command_default[0] = 0x1F00000042LL;
        g_keyed_object_command_init[0] = 0;
        g_charged_shot_active = 0;
        g_charged_shot_screen_effect = 0;
        payload->is_other_slot = 0;
        payload->light = gfx_add_point_light(position, 0, 0.0f, 0.0f);
    }
    if (g_hero_flag_a != 0) {
        obj->flags = obj->flags | MOBY_OWN_MATRIX;
        *(VecQuad *)obj->rot_rows = *(VecQuad *)hero->rot_rows;
        *(VecQuad *)obj->rot_rows[1] = *(VecQuad *)hero->rot_rows[1];
        *(VecQuad *)obj->rot_rows[2] = *(VecQuad *)hero->rot_rows[2];
    }
    return obj;
}
