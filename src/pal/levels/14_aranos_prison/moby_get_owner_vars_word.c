#include "common.h"
#include "structs/camera.h"
#include "structs/usage_stat.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/render.h"
#include "globals/billboard_matrix.h"
/* moby_get_owner_vars_word_pal, the PAL copy of moby_get_owner_vars_word: the same C. */
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "pvars/help_prompt.h"

extern void gfx_draw_scrolling_surface_quad(void *);
/* The same entity-base pointer is read both absolutely and through $gp. */

extern void gfx_draw_rotated_billboard(void *, int, int, int, float, float, float);

extern u8 g_saved_mission_flags[];
extern int g_current_map_index __attribute__((sda));

/* Read the word at offset 0x 18 through the pointer stored at owner offset 0x 68. */
unsigned int moby_get_owner_vars_word_pal(Moby *moby)
{
    unsigned int pvars;
    unsigned int value;

    pvars = (unsigned int)moby->pvars;
    value = ((HelpPromptVars *)pvars)->count;
    return value;
}

/* The level's own jump table (the label of the data blob at 0x002AA360). */
/* Dispatches on the owner's animation step and plays the matching bone animation. */

/* The 0x100-byte entity record (PrisonEntity, declared further down), with only the
   fields this function uses. */
extern u8 g_saved_mission_flags[];
extern int g_current_map_index __attribute__((sda));
 /* the parameter is unused */
extern void snd_queue_level_jingle(char *);

/* Queues the level jingle for the owner with the volume its state block asks for. */
void snd_queue_level_jingle(char *a0);

/* The same global as g_moby_pool_start_l14, under a second name: this access is
   $gp-relative, that one absolute. */
/* Walks the 0x7FFF-masked id list at table[index] and flags class 0x112B entries. */
/* Per-object state of the sliding gate (sliding_gate_update_l14). */
/* Gate logic: opens when the player nears, is hit open by linked objects, and
   hands off to the next object when it slides clear. */
float math_wrap_angle_full_turn(float x);

/* Builds a camera-facing quad and rotates its texture coordinates about their center. */
void gfx_draw_rotated_billboard(void *position, int texture, int color, int mode, float scale, float distance, float angle);

/* Distinct no-op entries: the first is called directly, the second by the moby table. */
extern void gfx_draw_scrolling_surface_quad(void *);
