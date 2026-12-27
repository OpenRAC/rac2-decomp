#include "common.h"
#include "globals/scene_playback_state.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/mob_list.h"

#include "structs/moby.h"
#include "structs/vector.h"
extern ScenePlaybackState g_scene_playback_state_l02;
extern unsigned short **g_instance_groups_l02 __attribute__((sda));
extern u8 *g_tie_matrix_table_l02 __attribute__((sda));
extern float g_path_quad_vectors[] MACRO_ADDR;

/* Draws a textured quad over the closest path record for two spots in set time ranges of the level (USA v1.01: path_draw_nearest_record_quad). */
void path_draw_nearest_record_quad_us2(Moby *moby) {
    u8 *vars = moby->pvars;
    float target[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float matrix[16] __attribute__((aligned(16)));
    unsigned short *list_entry;
    u8 *entry;
    u8 *record;
    float best_dist;
    float dist;
    int quad_index;
    int best_id;
    int pass;
    int corner;

    for (pass = 0; pass < 2; pass++) {
        quad_index = -1;
        if (pass == 0) {
            if (g_scene_playback_state_l02.frame >= 0x3B6) {
                if (g_scene_playback_state_l02.frame < 0x547) {
                    *(VecQuad *)point = 0;
                    point[0] = 495.0f;
                    point[1] = 587.0f;
                    point[2] = 513.0f;
                    qcopy(target, point);
                    quad_index = 0x3F;
                }
            }
        }
        if (pass == 1) {
            if (g_scene_playback_state_l02.frame >= 0x4B0) {
                if (g_scene_playback_state_l02.frame < 0x5DD) {
                    *(VecQuad *)point = 0;
                    point[0] = 515.0f;
                    point[1] = 596.0f;
                    point[2] = 512.0f;
                    qcopy(target, point);
                    quad_index = 0x40;
                }
            }
        }
        if (quad_index != -1) {
            best_id = -1;
            best_dist = 99999.0f;
            for (list_entry = g_instance_groups_l02[*(int *)vars];
                 list_entry != 0 && ((short)list_entry[-1] >= 0 || list_entry == g_instance_groups_l02[*(int *)vars]) &&
                 (entry = g_tie_matrix_table_l02 + ((*list_entry & 0x7FFF) << 6)) != 0;
                 list_entry++) {
                dist = vec_distance_xy(entry + 0x30, target);
                if (dist < best_dist) {
                    best_dist = dist;
                    best_id = *list_entry & 0x7FFF;
                }
            }
            if (best_id != -1) {
                record = g_tie_matrix_table_l02 + (best_id << 6);
                for (corner = 0; corner < 4; corner++) {
                    matrix_mul_vec3(matrix + corner * 4, g_path_quad_vectors + corner * 4, record);
                    FastVecAdd(matrix + corner * 4, matrix + corner * 4, record + 0x30);
                }
                DrawQuadWithRotatedUVs(matrix, quad_index, 2, 0xFF808080, 0);
            }
        }
    }
}
