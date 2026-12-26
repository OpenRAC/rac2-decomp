#include "common.h"
#include "structs/usage_stat.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/render.h"
/* moby_get_owner_vars_word_pal, the PAL copy of moby_get_owner_vars_word: the same C. */
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern void gfx_draw_scrolling_surface_quad(void *);
extern char g_tether_l14_origin_vec[];
/* The same entity-base pointer is read both absolutely and through $gp. */
extern char *D_L14_001B259C_direct __asm__("D_L14_001B259C") __attribute__((sda));

typedef struct { VecQuad v[4]; } PrisonMatrix;
extern PrisonMatrix g_billboard_matrix;

extern void gfx_draw_rotated_billboard(void *, int, int, int, float, float, float);
extern int prisonStartSound(int, int, void *) __asm__("func_002E5CF8");


extern UsageStat g_subtitle_history[];
extern u8 g_moby_group_flags[];
extern WeaponRow g_weapon_l14_table[];
extern int g_current_map_index __attribute__((sda));
/* True once the gadget in slot 10 has been upgraded. */

/* Shows help message MSG unless its history entry IDX says it was shown in the last 18 seconds. */

/* The first time only records history entry IDX as seen in this level; later times show MSG. */

/* Drives the prison's help prompts: links the target moby, plays the hints at the trigger zones
   and records which help messages were already shown. */
/* Read the word at offset 0x 18 through the pointer stored at owner offset 0x 68. */
unsigned int moby_get_owner_vars_word_pal(Moby *moby)
{
    unsigned int vars;
    unsigned int value;

    vars = (unsigned int)moby->pvars;
    value = *(unsigned int *)(vars + 0x18);
    return value;
}

/* Normalises and combines two temporary vectors from a state block, dispatches on the combined result and conditionally scales the output vector. */
/* Looks up the graph nodes of first and second and, when they differ, sets (or with clear,
   clears) bit 7 of the link between them in both nodes' four link bytes. The links of node 0
   serve as the base for both scans, and both scans read the two ids from their stack slots. */
/* The level's own jump table (the label of the data blob at 0x002AA360). */
/* Dispatches on the owner's animation step and plays the matching bone animation. */
extern char g_tether_l14_origin_vec[];

/* Restarts the owner's animation: two timed fades, the counter, then the panic state. */
/* The 0x100-byte entity record (PrisonEntity, declared further down), with only the
   fields this function uses. */
extern u8 g_moby_group_flags[];
extern int g_current_map_index __attribute__((sda));
 /* the parameter is unused */
extern void snd_queue_level_jingle(char *);

/* Queues the level jingle for the owner with the volume its state block asks for. */
void snd_queue_level_jingle(char *a0);

/* The same global as g_moby_l14_pool, under a second name: this access is
   $gp-relative, that one absolute. */
/* Walks the 0x7FFF-masked id list at table[index] and flags class 0x112B entries. */
/* Fills the owner's screen slot with the width the display state reports. */
/* Per-object state of the sliding gate (sliding_l14_gate_update). */
/* A 0x100-byte entity record. */
/* Gate logic: opens when the player nears, is hit open by linked objects, and
   hands off to the next object when it slides clear. */
float math_wrap_angle_full_turn(float x);

/* Builds a camera-facing quad and rotates its texture coordinates about their center. */
void gfx_draw_rotated_billboard(void *position, int texture, int color, int mode, float scale, float distance, float angle);


/* Distinct no-op entries: the first is called directly, the second by the moby table. */
extern void gfx_draw_scrolling_surface_quad(void *);
