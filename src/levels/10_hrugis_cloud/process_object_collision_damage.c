#include "common.h"
#include "structs/impact.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/particles.h"
#include "structs/levels/process_object_collision_damage.h"



/* The moby, as far as ProcessObjectCollisionDamage reads it. */

/* The hit moby_get_hit reports for a moby. */

/* Defined with (object, bonus) in space_drop_random_bonus_l10.c; this call also passes 10. */
extern void space_drop_random_bonus_l10(Moby *moby, s32 bonus, s32 a2);

/* Counted down by fast_dec_word_timer on each hit: class 0xF8E plays its hit sound when it has
   run out, and sets it to 10 to 20 again. */
extern s32 g_collision_effect_timer __attribute__((sda));

/* Hit callback of the Hrugis controller: plays the moby's colour flash, takes the damage
   of the hit it took off its health (class 0xCBE only from a class 0xF93 moby) with a
   sound, and at zero health blows it up and drops a reward; the moby is then retired
   unless keep is set. Returns 1 when the hit destroyed it. */
s32 ProcessObjectCollisionDamage(Moby *moby, s32 keep)
{
    ColorFlash *flash;
    f32 *health;
    Impact *hit;
    s32 destroyed = 0;

    hit = moby_get_hit(moby, 0x230000, 0);
    moby->hit_slot = 0xFF;
    flash = ((TargetVars *)moby->pvars)->flash;
    health = ((TargetVars *)moby->pvars)->health;
    if (flash != 0)
        gfx_update_color_fade(moby, flash);
    if (*health <= 0.0f)
        return 0;

    if ((Moby *)hit != 0) {
        if (moby->oclass == MOBY_CLASS_HRUGIS_BEAM) {
            if (hit->source == 0 || hit->source->oclass != MOBY_CLASS_FLYING_ENEMY_4)
                return 0;
        }
        if (flash != 0) {
            flash->flashColor[0] = 0xFF;
            gfx_start_color_fade(moby, flash);
        }
        *health -= hit->damage;
        if (moby->oclass != MOBY_CLASS_JOBA_SLIDING_DOOR_2 && moby->oclass != MOBY_CLASS_MISSION_TARGET_SHIP)
            snd_play_from_class_bank(0xD, 0, moby, 0xFBF);
        if (fast_dec_word_timer(&g_collision_effect_timer) != 0 && moby->oclass == MOBY_CLASS_MISSION_TARGET_SHIP) {
            snd_play_from_class_bank(3, 0, moby, 0xF8E);
            g_collision_effect_timer = FloatToInt(math_random_float_range(10.0f, 20.0f));
        }
        if (*health <= 0.0f) {
            *health = 0.0f;
            part_spawn_shockwave_burst(moby->position, 0, 0x32, 0x1E, 0x1E, 0x1E, 0x28, 1, 1, 0, 0, 0.5f);
            space_drop_random_bonus_l10(moby, 0, 0xA);
            if (moby_is_in_use(moby) != 0)
                moby_release_from_group(moby);
            if (keep == 0)
                space_enemy_reset(moby);
            destroyed = 1;
        }
    }
    return destroyed;
}
