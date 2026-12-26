#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/barrier_pieces.h"
#include "game/math.h"

/* sway_start_pal, the PAL copy of sway_start: the same C. */

/* The resident global is an array here on purpose: with a scalar declaration
 * cc1 folds the load and reuses the destination as the address base, while the
 * retail materialises the address in its own register first -- declaring the
 * symbol as an array and indexing it [0] restores the two-instruction form
 * (`lui $v1,%hi; lw $a1,%lo($v1)`). */
/* The four resident words sit at the level-22 addresses; in the other program that carries
 * player_slot_clear_object they are elsewhere, so they take per-program names. */
   /* the level-22 word g_player_slot_flag_hero */

   /* the level-22 word g_charge_voice_player */

   /* the level-22 word g_player_slot_flag_other */

   /* the level-22 word g_charge_voice_other */

/* Drops the resident slot the argument's record selects: the slot word is released and stamped
 * -1, and the object the slot holds is torn down when its id is 0x5F3 and it has not started
 * (the two resident words it owns are cleared first, and its stored index is released when it is
 * not -1). An object with any other id only clears the slot. */
/* sway_start_pal sets up the motion that sway_update_decaying runs: the heading of the
 * object's variables is a coin toss of +/- pi/2 added to the angle of the vector from the
 * object to a level point (after vec_transform_by_object_or_given), the phase step is a rate in degrees per
 * second turned into radians per frame (pi / 180 / 60), and the amplitude is a level
 * value. The point and both values take per-program names.
 */

typedef struct {
    u8 pad[0xB0];
    f32 heading;     /* 0xB0 */
    u8 pad_b4[8];
    f32 amplitude;   /* 0xBC */
    f32 phase_step;  /* 0xC0 */
    f32 phase;       /* 0xC4 */
} SwayVars;

extern char g_sway_heading_target_pos[];
extern f32 g_sway_speed_degrees __attribute__((sda));
extern f32 g_sway_start_amplitude __attribute__((sda));

void sway_start_pal(Moby *obj) {
    BarrierPiecesVars *vars = obj->pvars;
    f32 delta[4];

    FastVecSub(delta, g_sway_heading_target_pos, obj->position);
    vec_transform_by_object_or_given(obj, delta, delta, 0);
    vars->angle = math_random_int_below(2) ? (PI / 2) : -(PI / 2);
    vars->angle = FastAddRotations(vars->angle, fast_arc_tan(delta[0], delta[1]));
    vars->turn_speed = g_sway_speed_degrees * PAL_SPEED(DEG_PER_SEC(1));
    vars->amplitude = g_sway_start_amplitude;
    vars->phase = 0.0f;
}

/* sway_update_decaying is another function of this unit that reaches a level word through
 * $gp; the scale factor it multiplies is at a different address in the other program that
 * carries the function, so it takes a per-program name.
 */
/* Scales the controller of the object: when the controller is idle its position is copied to
 * the object, otherwise the controller's values are scaled and written back.
 */

/* The resident object the point is derived from, the word that picks one of two threshold
   pairs, the four threshold words (read through $gp) and, for the two id lists, the table of
   lists and the base of the 32-byte records each one indexes (read bare: `lui`/`lw` in one
   register). */
/* Switches the object on (+0xCC set) when its position (+0xE0) comes within a threshold of the
   point gravity_get_up_direction derives from g_camera_l22_position (FastVecDot measures it), and off when it
   moves beyond it; the threshold is interpolated between two words by the index at +0x14
   (divided by 14), the pair of words depending on g_game_l22_mode == 4. Only a change does
   anything more: switching off clears bit 2 of byte +0x1E of every record of the id list at
   +0x10 and bit 0 of byte +0x16 of every record of the list at +0x16; switching on sets those
   bits (a list index below zero means no list). */
/* gfx_draw_pulsing_ring: draws a pulsing ring around an object.  The 290-vertex
 * mesh is scaled, transformed by a basis built from the object's axis and
 * written to the shared vertex buffer as three strips; then 32 quads are drawn
 * from the ring's index table, the outer two corners pushed out by a factor. */
extern Vec3f g_ring_vertices[];
