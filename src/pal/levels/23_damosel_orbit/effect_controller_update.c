#include "common.h"
#include "pvars/charged_projectile_effects.h"
#include "pvars/effect.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/damosel_orbit_boss_part.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselTrailDrawVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 outer_color;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ f32 width;
    /* 0x14 */ f32 extend;
    /* 0x18 */ f32 unk_18;
} DamoselTrailDrawVars;


/* the same word read through an absolute access */
extern u8 *D_L23_001B1484_2;


extern s16 g_effect_sound_handle_a __attribute__((sda));

extern s16 g_effect_sound_handle_b __attribute__((sda));

extern void gfx_free_point_light(s32);

extern void gfx_add_draw_callback_first(void *, void *);


extern void effect_controller_init_link_table(void *);

extern void effect_controller_count_frame(void *);

extern void hero_spawn_trail_effect(void *);

extern void gfx_draw_spinning_star_quads(void *);

extern void hero_draw_trail_ribbons(void *);

extern s32 mothership_is_held(void);

extern s32 mothership_is_blast_timer_running(void);

extern s32 mothership_is_blast_cooling_down(void);

extern float g_trail_ribbon_phase __attribute__((sda));


/* releases the handle of the slot chosen by the key, then the object the slot holds */
/* returns one of the two pinned words, chosen by the measured key */
/* releases both measured handles and clears them */
/* releases the measured handles and seeds the frame */
/* Per-frame update of the effect controller object. It sets up on the first frame, runs
   the active effect, and stops the looping sounds when they are no longer needed. */
void effect_controller_update_pal(Moby *moby) {
    EffectVars *payload = moby->pvars;

    effect_controller_init_link_table(moby);
    if (D_L23_001B1484_2 != 0) {
        if (mothership_is_held() != 0) {
            gfx_add_draw_callback_first((void *)gfx_draw_spinning_star_quads, moby);
        } else if (mothership_is_blast_timer_running() != 0) {
            gfx_add_draw_callback_first((void *)hero_draw_trail_ribbons, moby);
        } else if (mothership_is_blast_cooling_down() != 0) {
            hero_spawn_trail_effect(moby);
        } else {
            payload->unk_04 = 0;
        }
        if (mothership_is_blast_timer_running() == 0) {
            s16 handle = g_effect_sound_handle_a;

            if (handle != -1) {
                g_trail_ribbon_phase = 0.02f;
                gfx_free_point_light(handle);
                g_effect_sound_handle_a = -1;
            }
        }
        if (mothership_is_blast_cooling_down() == 0) {
            s16 handle = g_effect_sound_handle_b;

            if (handle != -1) {
                gfx_free_point_light(handle);
                g_effect_sound_handle_b = -1;
            }
        }
    }
    effect_controller_count_frame(moby);
}


/* publishes the boot stamp once, seeding the shared state first */
/* the three words at 0x1B17B0 are copied to the stack; the entries picked by the timing tests are chosen by a helper */


/* collects the timing entries that apply and returns one of them at random (-1 when none does) */
/* level words written as bare symbols through $at: each sized past the $gp limit */


/* draws the record twice: once plain (or with the override word when byte 0x2B is set), once scaled */
