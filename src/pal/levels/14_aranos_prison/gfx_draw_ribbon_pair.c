#include "common.h"
#include "vector_math.h"
/* gfx_draw_ribbon_pair_pal, the PAL copy of gfx_draw_ribbon_pair: the same C, where wrap g_ribbon_scroll_speed (({e}) * 1.2f). */
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AranosGfxDraw2Vars {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad_30[0x8];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ f32 core_width;
    /* 0x44 */ f32 halo_width;
} AranosGfxDraw2Vars;

/* Plays one sound effect derived from the owner's state block and then queues the level jingle. */
/* Scans the four slot words at state+0x20; at the first one that is set and passes IsPointInCuboid,
   makes sure the pool record at state+0x14 exists and writes g_searchlight_effect_x/BC into its first two
   floats. If none passes, frees the record. */
/* The light object: state byte, an update flag, the visibility flags, its state block,
   a frame counter and a word cleared when it shuts down. */
/* Its state block: the beam level, the done flag and the sound slot. */
/* A sound slot as seen from g_sound_state plus 0x70 per slot number. */
extern int g_searchlight_period SDATA(g_searchlight_period);
extern float g_searchlight_level_scale SDATA(g_searchlight_level_scale);
extern float g_searchlight_level_offset SDATA(g_searchlight_level_offset);
extern float g_searchlight_approach_rate SDATA(g_searchlight_approach_rate);
/* A prison searchlight: waits for the alarm, sweeps while it lasts, then fades out. */
/* Resets the moby's scale when its model says so, then lets it fall or die. */
extern float g_ribbon_uv_scroll_l14 __attribute__((sda));
extern float g_ribbon_scroll_speed __attribute__((sda));
extern int g_ribbon_draw_param_a_l14 __attribute__((sda));
extern int g_ribbon_draw_param_b_l14 __attribute__((sda));
extern int g_ribbon_pair_color_a __attribute__((sda));
extern int g_ribbon_pair_color_b __attribute__((sda));
extern float g_ribbon_fade_start __attribute__((sda));
extern float g_ribbon_fade_end __attribute__((sda));
extern float g_ribbon_end_scale __attribute__((sda));
extern float g_ribbon_fade_rate __attribute__((sda));
extern char g_ribbon_row_table_l14[][0x280];
extern void DrawPrisonScrollingRibbonWithHalo(char *, char *, int, int, int, float, float, float);

/* Draws the two scrolling ribbons (a core and a pair) of the effect, scrolling the texture (PAL: 1.2x speed for 50 Hz). */
void gfx_draw_ribbon_pair_pal(Moby *object) {
    AranosGfxDraw2Vars *state = object->pvars;

    g_ribbon_uv_scroll_l14 -= ((g_ribbon_scroll_speed) * 1.2f);
    if (g_ribbon_uv_scroll_l14 <= -8.0f)
        g_ribbon_uv_scroll_l14 += 8.0f;
    DrawPrisonScrollingRibbonWithHalo(object, g_ribbon_row_table_l14[state->unk_38],
        g_ribbon_draw_param_a_l14, g_ribbon_draw_param_b_l14, state->unk_2C - 2,
        state->core_width, state->halo_width, g_ribbon_end_scale);
    DrawPrisonScrollingRibbonWithHalo(object, g_ribbon_row_table_l14[state->unk_38] + 0x140,
        g_ribbon_pair_color_a, g_ribbon_pair_color_b, state->unk_2C,
        g_ribbon_fade_start, g_ribbon_fade_end, g_ribbon_fade_rate);
}

/* Steps the owner's state block, then blends the two colours its state asks for. */
/* The id-list walks below (moby_activate_group_entities, group_marker_update_pulse, group_marker_draw) read
   g_moby_pool_start_l14 as a bare symbol, while the `sda` int above reaches the same word through $gp.
   The assembler takes the last `.extern` size it has seen: the second name's 12 bytes (bare
   `lui`/`lw`) must come after the 4 bytes of the int's, so these functions follow
   pulsing_tint_update. g_moby_group_count_l14 is a plain int: its `.extern` comes last in the file, which
   leaves a load in a branch delay slot on $gp and every other load on `lui`/`lw`. */
/* Sets the flag bit (+0xBE, 4) of every entity in the id list the state's group word names,
   unless the word is -1. */

extern void group_marker_draw(Moby *);
/* Advances the owner's pulse (the angle, then the blend it gives), tints the owner with the
   first colour pair and, when its stamp is not the current one, refreshes every live class-0x112B
   entity of its group (joint 0 position into +0x220, then the stamp) and queues
   group_marker_draw for the owner. */
/* g_group_marker_scale_vec is only used for its address, taken through $gp. g_group_marker_tween_colors is one 8-byte
   object: its first word is loaded in a branch delay slot (so on $gp), its second as a bare
   symbol, which is how retail loads the two colours. */
/* For every live class-0x112B entity in the owner's group, builds the marker's vector from the
   entity's size and stored position and hands it to gfx_draw_billboard_quad_l00 with the second colour
   pair blended by the entity's pulse. */
void group_marker_draw(Moby *self);
