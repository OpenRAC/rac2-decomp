#include "names.h"
/* Picks the nearest path record during two timed windows and draws its four transformed corners. */
#include "common.h"
#include "globals/scene_playback_state.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/mob_list.h"

extern ScenePlaybackState g_scene_playback_state_l02;

extern unsigned short **g_instance_groups_l02 __attribute__((sda));
extern u8 *g_tie_matrix_table_l02 __attribute__((sda));
extern float g_path_quad_vectors[] MACRO_ADDR;
/* Draws a glowing quad on the nearest path record while two timed windows are active, using a fixed target point for each window. */
void path_draw_nearest_record_quad(Moby *moby) {
    int *vars = moby->pvars;
    float target_pos[4] __attribute__((aligned(16)));
    float temp_vec[4] __attribute__((aligned(16)));
    float matrix[16] __attribute__((aligned(16)));
    unsigned short *entry;
    u8 *record;
    u8 *best_record;
    float best_dist;
    float dist;
    int effect_id;
    int best_index;
    int window;
    int row;

    for (window = 0; window < 2; window++) {
        effect_id = -1;
        if (window == 0) {
            if (g_scene_playback_state_l02.frame >= 0x3B6) {
                if (g_scene_playback_state_l02.frame < 0x547) {
                    *(VecQuad *)temp_vec = 0;
                    temp_vec[0] = 495.0f;
                    temp_vec[1] = 587.0f;
                    temp_vec[2] = 513.0f;
                    qcopy(target_pos, temp_vec);
                    effect_id = 0x3F;
                }
            }
        }
        if (window == 1) {
            if (g_scene_playback_state_l02.frame >= 0x4E2) {
                if (g_scene_playback_state_l02.frame < 0x5DD) {
                    *(VecQuad *)temp_vec = 0;
                    temp_vec[0] = 515.0f;
                    temp_vec[1] = 596.0f;
                    temp_vec[2] = 512.0f;
                    qcopy(target_pos, temp_vec);
                    effect_id = 0x40;
                }
            }
        }
        if (effect_id != -1) {
            best_index = -1;
            best_dist = 99999.0f;
            for (entry = g_instance_groups_l02[*vars];
                 entry != 0 && ((short)entry[-1] >= 0 || entry == g_instance_groups_l02[*vars]) &&
                 (record = g_tie_matrix_table_l02 + ((*entry & 0x7FFF) << 6)) != 0;
                 entry++) {
                dist = vec_distance_xy(record + 0x30, target_pos);
                if (dist < best_dist) {
                    best_dist = dist;
                    best_index = *entry & 0x7FFF;
                }
            }
            if (best_index != -1) {
                best_record = g_tie_matrix_table_l02 + (best_index << 6);
                for (row = 0; row < 4; row++) {
                    matrix_mul_vec3(matrix + row * 4, g_path_quad_vectors + row * 4, best_record);
                    FastVecAdd(matrix + row * 4, matrix + row * 4, best_record + 0x30);
                }
                DrawQuadWithRotatedUVs(matrix, effect_id, 2, 0xFF808080, 0);
            }
        }
    }
}
