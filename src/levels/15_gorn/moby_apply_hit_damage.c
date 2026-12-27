#include "common.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "structs/moby_blocks.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/particles.h"

#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GornMobyApplyVars {
    /* 0x00 */ void *health;
    /* 0x04 */ u8 pad_04[0xC];
    /* 0x10 */ void *attached_part;
} GornMobyApplyVars;

/* Small-data unit: the bodies whose state lives at $gp-relative offsets. */

/* Publishes the level's frame budget: seeds the counters and points the stage at
   the record the factory returned, then runs the three stage hooks. */
extern int g_feltzin_challenge_data_l15 __attribute__((sda));

/* Copies the four clamped channel bytes into the render block's colour slots. */

/* The effect call is declared as returning int on purpose: its (unused) result
   stays in $v0, which is what keeps the $gp load below out of $v0. */

/* The moby's death timer: it ticks the stored time down and, once it reaches zero,
   fires the object's effect and takes the moby down, which it reports. */
int moby_apply_hit_damage_l15(Moby *obj, int flag)
{
    ColorFade *attached_part;
    float *health_ptr;
    Impact *hit_info;
    GornMobyApplyVars *vars;
    short class_id;
    int ret = 0;

    hit_info = moby_get_hit(obj, 0x230000, 0);
    obj->hit_slot = MOBY_NO_HIT;
    vars = obj->pvars;
    attached_part = vars->attached_part;
    health_ptr = vars->health;
    if (attached_part != 0) {
        gfx_update_color_fade(obj, attached_part);
    }
    if (hit_info != 0) {
        if (attached_part != 0) {
            attached_part->color[0] = 0xFF;
            gfx_start_color_fade(obj, attached_part);
        }
        *health_ptr = *health_ptr - hit_info->damage;
        class_id = obj->oclass;
        if (class_id != MOBY_CLASS_JOBA_SLIDING_DOOR_2) {
            if (class_id == MOBY_CLASS_GORN_SHIP) {
                snd_play_from_class_bank(5, 0, obj, 0x1211);
            } else {
                snd_play_from_class_bank(0xD, 0, obj, 0xFBF);
            }
        }
        if (*health_ptr <= 0.0f) {
            *health_ptr = 0.0f;
            part_spawn_shockwave_burst(obj->position, 0, 0x32, 0x1E, 0x1E, 0x1E, 0x28, 1, 1, 0, 0, 0.75f);
            if (g_feltzin_challenge_data_l15 == 0) {
                space_drop_random_bonus_l05(obj, 1, 0xF);
            } else {
                space_drop_random_bonus_l05(obj, 0, 0xF);
            }
            if (moby_is_in_use(obj)) {
                moby_release_from_group(obj);
            }
            if (flag == 0) {
                space_enemy_reset(obj);
            }
            ret = 1;
        }
    }
    return ret;
}
