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


/* releases the handle of the slot chosen by the key, then the object the slot holds */
/* returns one of the two pinned words, chosen by the measured key */
/* releases both measured handles and clears them */
/* releases the measured handles and seeds the frame */
/* refreshes the two counters around the measured callback */


/* publishes the boot stamp once, seeding the shared state first */
/* the three words at 0x1B17B0 are copied to the stack; the entries picked by the timing tests are chosen by a helper */


/* collects the timing entries that apply and returns one of them at random (-1 when none does) */
/* level words written as bare symbols through $at: each sized past the $gp limit */


/* makes sure the word chosen by the flag holds an object, then moves it to the given position */
extern void moby_set_state(void *, s32, s32);

extern void boss_part_handle_hit(u8 *);

/* the timer the second state copies into the sub-object */
extern float g_mothership_max_health __attribute__((sda));

/* state 0 arms the draw distances and a 2000-tick timer and moves to state 1; state 1 copies the
   shared timer when it is set and moves to state 2; both then run the per-frame handler */
/* Starts the object's life: sets its health, then runs its hit handler every frame. */
void boss_part_init_health_pal(Moby *moby) {
    DamoselOrbitBossPartVars *vars = moby->pvars;
    u8 state = moby->state;

    if (state == 0) {
        moby->draw_dist = 0xFF;
        moby->update_dist = 0xFF;
        moby->flags = moby->flags | 0x100;
        vars->info.health = 2000.0f;
        vars->info.max_health = 2000;
        moby->parts_left = 0x3FF;
        moby_set_state(moby, 1, 0);
        moby->flags = moby->flags | 0x4000;
    } else if (state == 1) {
        float t = g_mothership_max_health;

        if (t != 0.0f) {
            vars->info.health = t;
            vars->info.max_health = (s16)t;
        }
        moby_set_state(moby, 2, 0);
    }
    boss_part_handle_hit(moby);
}


/* draws the record twice: once plain (or with the override word when byte 0x2B is set), once scaled */
