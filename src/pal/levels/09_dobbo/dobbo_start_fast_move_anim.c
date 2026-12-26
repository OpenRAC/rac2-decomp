#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/checkpoint.h"
#include "structs/moby.h"

extern CheckpointState g_level_l09_checkpoint;
/* dobbo_start_fast_move_anim_pal, the PAL copy of dobbo_start_slow_move_anim: the same C, where rename-macro anim_start_blended becomes anim_start_blended_pal; scale blend_time; rename func_L08_00316678 becomes anim_start_blended_pal; rename g_dobbo_slow_move_speed becomes g_level_float_scale_a. */
#include "pvars/wandering.h"

extern f32 g_level_float_scale_a __attribute__((sda));
extern void anim_start_blended_pal(char *a, s32 b, s32 c, s32 d);

typedef union {
    u16 h;
    s32 w;
} U16S32;

extern U16S32 g_dobbo_timer_value __attribute__((sda));
/* Sets the fast move speed and starts the fast walk animation if it is not already playing (PAL: 50 Hz speed). */
void dobbo_start_fast_move_anim_pal(char *moby, s32 blend_time) {
    Moby *self = moby;
    f32 speed = g_level_float_scale_a * PAL_SPEED(PER_SEC(1));
    WanderingVars *vars = self->pvars;
    vars->move.max_anim_speed = 3.0f;
    vars->move.anim_base_speed = speed;
    if (self->next_seq == 7) {
        return;
    }
    anim_start_blended_pal(moby, 7, 0, PAL_FRAMES(blend_time));
}

extern f32 g_level_float_scale_b __attribute__((sda));

/* dobbo_start_slow_move_anim_pal, the same C as dobbo_start_fast_move_anim_pal, where state 7 becomes 6, 3.0f becomes
   1.75f and g_level_float_scale_a becomes g_level_float_scale_b. */
/* Sets the slow move speed and starts the slow walk animation if it is not already playing (PAL: 50 Hz speed). */
void dobbo_start_slow_move_anim_pal(char *moby, s32 blend_time) {
    Moby *self = moby;
    f32 speed = g_level_float_scale_b * PAL_SPEED(PER_SEC(1));
    WanderingVars *vars = self->pvars;
    vars->move.max_anim_speed = 1.75f;
    vars->move.anim_base_speed = speed;
    if (self->next_seq == 6) {
        return;
    }
    anim_start_blended_pal(moby, 6, 0, PAL_FRAMES(blend_time));
}

/* Small-data handles: the resident mode word (-0x7600 -> 0x001A79F0), the resident
   release word (-0x5FB0 -> 0x001A9040) and the level's record table (0x386C ->
   0x001B285C), all read with $gp pinned at 0x001AEFF0. */
/* Drops the record the sub-object points at, once, when the resident mode word says 9,
   then rebuilds the sub-object's effect with both blend weights at zero. */
/* The same resident mode word, read here as an ordinary global (lui + lw) rather than
   through $gp: the two references name the same word, one small and one not. */
/* Releases the record the sub-object holds once the resident mode word says 9, then
   rebuilds the sub-object's effect. */
/* The same release as dobbo_update_release_record, with this level's own calls: when the
   resident mode word says 9 the record the sub-object holds is released, then the
   record's update runs with the value moby_apply_damage_to_object returned, and the sub-object's
   effect is rebuilt from the sub-object's own index and position. */
/* The walks below read the group table of id lists absolute. The group count and the entity base
   are plain externs here, which come out as bare `lui`/`lw` pairs in ordinary flow and as $gp
   loads in a branch delay slot; the base takes a second name because g_moby_record_table above is the
   $gp form. */
/* The vector the scaled copy starts from: small data, so its address is a $gp offset. */
/* The colour pair FastTweenColor blends. */
typedef struct {
    s32 a, b;
} ColorPair;

/* The object's blended colour word: a member store, which the scheduler knows cannot alias the
   scalar global g_frame_l09_counter (a plain cast store it must keep in front of that load). */
extern ColorPair g_dobbo_tint_colors[2];

void dobbo_draw_pulsing_glows(u8 *moby);

/* Steps the object's pulse: the angle at +0x348 advances by 2*pi/30 through the resident angle
   blend, its sine is mapped to 0..1 and kept at +0x34C, and the colour pair g_dobbo_tint_colors is
   blended by it into the object's word at +0x78. When the state's stamp (+0x350) differs from
   g_frame_l09_counter, every visible class-0xD90 entity of the object's group that is not in state
   0xFE or 0xFD gets its point refreshed (moby_transform_joint_point, selector 0) into its vector at +0x240
   and the same stamp; then dobbo_draw_pulsing_glows is registered as the object's callback. */
/* Callback of dobbo_update_pulsing_tint for every class-0xD90 entity of the object's group that is not
   hidden (byte 0x31) or in state 0xFE or 0xFD: scales the sub-object's vector by its float at
   +0x344, transforms it by the matrix at +0x240, blends the colour pair by the float at +0x34C
   and hands the result to gfx_l00_draw_billboard_quad with the +0x344 float scaled by 0.2. */
void dobbo_draw_pulsing_glows(u8 *moby);

