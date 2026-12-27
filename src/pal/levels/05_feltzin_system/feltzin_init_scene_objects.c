#include "common.h"
#include "globals/scene_playback_state.h"
#include "pal_units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/moby.h"
#include "globals/scene_objects.h"

/* feltzin_init_scene_objects_pal, the PAL copy of feltzin_init_scene_objects: the same C with the 50 Hz timers and
   speeds rescaled, plus a g_current_map_index != 0x33 guard on the 0xFA0 effect. */

extern void update_equipment_pieces_pal(char *);
extern char *moby_spawn_large_explosion_pal(char *, int, int, int, int, int, int, int, int, int, int, float);
extern char *moby_spawn_shot_effect_pal(char *, char *, char *, int, int, int, int, int, float);

extern ScenePlaybackState g_scene_playback_state_l05;
extern char g_scene_spawn_entries[];
extern int g_current_map_index __attribute__((sda));

/* Sets up the Feltzin System scene objects: flags the scenery, and in the intro plays sparks and spawns effects around the ship (PAL: 50 Hz timings). */
void feltzin_init_scene_objects_pal(void)
{
    float pos[4] __attribute__((aligned(16)));
    union {
        float matrix[12];
        struct { float dest[4], delta[4]; } vectors;
    } scratch __attribute__((aligned(16)));
    int i;
    Moby *moby;
    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l05.count; i++) {
        Moby *current = g_scene_playback_state_l05.objects[i];
        if (current && current->oclass == 0xE29 /* moby class 3625 */)
            current->flags |= 0x800;
        if (current->oclass == 0xD54 /* moby class 3412 */) update_equipment_pieces_pal(current);
        if (current) {
            int effect_class = MOBY_CLASS_TV_SCREENS;
            if (current->oclass == effect_class && g_current_map_index != 0x33) {
                char *state = current->pvars;
                if (state) math_store_angle_update_result(current, state + 0xC, 0x80AAAAD2, 0x80396464, 0.07330384f);
            }
        }
    }
    if (g_current_map_index != LEVEL_FELTZIN_SYSTEM || g_scene_playback_state_l05.selected) return;
    moby = g_scene_playback_state_l05.objects[2];
    if (g_scene_playback_state_l05.frame == 0x52) {
        vec_fast_to_int_helper(moby->cur_frame_data + 0x10, scratch.matrix);
        quaternion_to_rotation_basis(scratch.matrix, moby->rot_rows[0]);
        moby_compute_local_point(moby, pos, 4.0f, 3.0f, 5.0f);
        moby_spawn_large_explosion_pal((char *)pos, 1, 25, 20, 20, 20, 45, 1, 1, 1, 0, 1.5f);
        moby_compute_local_point(moby, pos, 9.0f, 4.0f, 4.0f);
        moby_spawn_large_explosion_pal((char *)pos, 35, 50, 30, 30, 30, 50, 1, 1, 1, 1, 1.0f);
    }
    if ((unsigned int)(g_scene_playback_state_l05.frame - 0x22) < 0x5f && !math_random_int_below(4)) {
        float sign = 1.0f;
        float *entry;
        if (math_random_int_below(2)) sign = -1.0f;
        entry = (float *)(g_scene_spawn_entries + math_random_int_below(3) * 32);
        moby_compute_local_point(moby, pos, entry[0], entry[1], entry[2]);
        moby_compute_local_point(moby, scratch.vectors.dest, entry[4], entry[5], entry[6]);
        scratch.vectors.dest[0] += math_random_signed_float_range(0.5f, 1.5f);
        scratch.vectors.dest[1] += math_random_signed_float_range(0.5f, 1.5f);
        scratch.vectors.dest[2] += math_random_signed_float_range(0.5f, 1.5f);
        FastVecSub(scratch.vectors.delta, scratch.vectors.dest, pos);
        vec_scale_to_length(scratch.vectors.delta, scratch.vectors.delta, PAL_SPEED(PER_SEC(70)));
        moby_spawn_shot_effect_pal(moby, (char *)pos, (char *)scratch.vectors.delta, 0x46BE20, 0x327814, 1, 0, 1, sign);
    }
}
