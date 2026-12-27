#include "common.h"
#include "moby_classes.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/particles.h"
#include "globals/scene_marker_state.h"

/* hrugis_update_scene_effects_us2, the v2.00 copy of hrugis_update_scene_effects, written as its Feltzin sibling
   feltzin_init_scene_objects_us2: the same C, with a new test of g_current_map_index against 0x33 before the
   class 0xFA0 update. class_id holds its constant before the load, so loop.c's lifetime test
   hoists it in the first pass, ahead of the array giv. */

extern void ship_update_parts_us2(char *);

extern ScenePlaybackState g_scene_playback_state_l10;
extern char g_scene_spark_table[];
extern int g_current_map_index __attribute__((sda));

void hrugis_update_scene_effects_us2(void)
{
    float pos[4] __attribute__((aligned(16)));
    union {
        float matrix[12];
        struct { float dest[4], delta[4]; } vectors;
    } scratch __attribute__((aligned(16)));
    int i;
    Moby *boss;
    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l10.count; i++) {
        Moby *object = g_scene_playback_state_l10.objects[i];
        if (object && object->oclass == MOBY_CLASS_SCENE_ACTOR)
            object->flags |= 0x800;
        if (object->oclass == MOBY_CLASS_PLAYER_SHIP) ship_update_parts_us2(object);
        if (object) {
            int class_id = MOBY_CLASS_TV_SCREENS;
            if (object->oclass == class_id && g_current_map_index != 0x33) {
                char *state = object->pvars;
                if (state) moby_pulse_glow(object, state + 0xC, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
            }
        }
    }
    if (g_current_map_index != LEVEL_HRUGIS_CLOUD || g_scene_playback_state_l10.selected) return;
    boss = g_scene_playback_state_l10.objects[2];
    if (g_scene_playback_state_l10.frame == 0x195) {
        vec_fast_to_int_helper(boss->cur_frame_data + 0x10, scratch.matrix);
        quaternion_to_rotation_basis(scratch.matrix, boss->rot_rows);
        moby_compute_local_point(boss, pos, 4.0f, 3.0f, 5.0f);
        part_spawn_shockwave_burst(pos, 1, 25, 20, 20, 20, 45, 1, 1, 1, 0, 1.5f);
        moby_compute_local_point(boss, pos, 9.0f, 4.0f, 4.0f);
        part_spawn_shockwave_burst(pos, 35, 50, 30, 30, 30, 50, 1, 1, 1, 1, 1.0f);
    }
    if (((unsigned int)(g_scene_playback_state_l10.frame - 0x187) < 0x79 || g_scene_playback_state_l10.frame >= 0x327) && !math_random_int_below(4)) {
        float side = 1.0f;
        float *entry;
        if (math_random_int_below(2)) side = -1.0f;
        entry = (float *)(g_scene_spark_table + math_random_int_below(3) * 32);
        moby_compute_local_point(boss, pos, entry[0], entry[1], entry[2]);
        moby_compute_local_point(boss, scratch.vectors.dest, entry[4], entry[5], entry[6]);
        scratch.vectors.dest[0] += math_random_signed_float_range(0.5f, 1.5f);
        scratch.vectors.dest[1] += math_random_signed_float_range(0.5f, 1.5f);
        scratch.vectors.dest[2] += math_random_signed_float_range(0.5f, 1.5f);
        FastVecSub(scratch.vectors.delta, scratch.vectors.dest, pos);
        vec_scale_to_length(scratch.vectors.delta, scratch.vectors.delta, PER_SEC(70));
        moby_spawn_shot_effect(boss, pos, scratch.vectors.delta, 0x46BE20, 0x327814, 1, 0, 1, side);
    }
}
