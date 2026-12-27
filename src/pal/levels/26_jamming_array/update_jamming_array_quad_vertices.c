#include "common.h"
#include "globals/scene_playback_state.h"
#include "game/math.h"
#include "vector_math.h"
#include "enums/level.h"
#include "globals/hero_part_state.h"

#include "structs/moby.h"
extern int g_current_map_index[] __attribute__((sda));
extern ScenePlaybackState g_scene_playback_state_l26;
extern char g_level_scratch_buffer[];
extern float g_hero_vertex_table[4][4] __attribute__((sda));

/* While the hero part state is in mode 0 or 1, builds the four transformed quad vertices of the part into the level scratch buffer, and clears the output at the end of the sequence (PAL: 50 Hz timer). */
void UpdateJammingArrayQuadVertices_pal(void) {
    float matrix[12];
    float rotation[12];
    Moby *child;
    int index;

    float *out;
    float *vertex;
    float scale;
    int count;
    if (g_current_map_index[0] != LEVEL_JAMMING_ARRAY) return;
    child = 0;
    index = -1;
    switch (g_scene_playback_state_l26.selected) {
    case 0:
        child = g_scene_playback_state_l26.objects[2];
        index = 1;
        break;
    case 1:
        index = 1;
        child = g_scene_playback_state_l26.objects[2];
        break;
    }
    if (index != -1 && child != 0 && g_scene_playback_state_l26.objects[index] != 0) {
        g_scene_playback_state_l26.capture = g_level_scratch_buffer;
        out = (float *)(g_level_scratch_buffer + 0x20);
        vertex = g_hero_vertex_table[0];
        vec_fast_to_int_helper(child->cur_frame_data + 0x10, rotation);
        quaternion_to_rotation_basis(rotation, matrix);
        scale = child->scale / child->pclass->scale;
        count = 3;
        do {
            matrix_mul_vec3(out, vertex, matrix);
            vertex += 4;
            FastVecScale(out, out, scale);
            FastVecAdd(out, out, child->position);
            out += 4;
        } while (--count >= 0);
        *(char **)(g_scene_playback_state_l26.capture + 0x68) = g_scene_playback_state_l26.objects[index];
    }
    if (g_scene_playback_state_l26.frame >= 0x4A9) g_scene_playback_state_l26.capture = 0;
}
