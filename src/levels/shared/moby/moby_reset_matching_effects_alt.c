#include "common.h"
#include "globals/scene_playback_state.h"
#include "structs/camera.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/render.h"
#include "globals/conversation_entry_list.h"

/* Projects the object into the screen, and while its position is inside the
   view asks the level's cursor helper to follow it. */

/* Integer and float arguments take separate registers, so the interleaving below changes no
   register, only the order the caller loads them in; this is the measured order. */

extern s32 g_current_game_mode_l04;
extern u8 g_cheats;
extern u8 g_cutscene_scratch_d_l04;
extern u8 g_effect_reset_byte_b;
extern f32 g_effect_match_values_l04;
extern f32 g_effect_scale_y;
extern f32 g_effect_scale_z;

/* barlow_linked_fade_out_update reads g_current_map_index through $gp; it is in
   src/levels/04_barlow/barlow_linked_fade_out_update.c. */

extern ScenePlaybackState g_scene_playback_state_l04;

/* Walks the level's list of objects and, for the one with the object's own id, asks the
   level's helper to clear it and sets the level's three timers. */
/* Same body as conversation_clear_target_on_talk, with this function's own callees. */
void moby_reset_matching_effects_alt(Moby *moby) {
    u32 *elem;
    s32 i;

    if (g_current_game_mode_l04 == GAME_MODE_CUTSCENE) {
        if (g_cheats != 0) {
            for (i = 0; i < g_scene_playback_state_l04.count; i++) {
                elem = (u32 *)g_scene_playback_state_l04.objects[i];
                if (*(s16 *)((u8 *)elem + 0xAA) == moby->oclass) {
                    if (g_effect_reset_byte_b == 0) {
                        AttachManipulator(elem, 0, &g_cutscene_scratch_d_l04);
                        g_effect_match_values_l04 = 2.75f;
                        g_effect_scale_y = 2.75f;
                        g_effect_scale_z = 2.75f;
                    }
                }
            }
        }
    }
}
