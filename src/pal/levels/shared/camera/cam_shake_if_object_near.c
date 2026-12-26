#include "common.h"
#include "structs/moby.h"
#include "structs/camera_view.h"

extern int moby_class_id_to_table_index(int);
extern float g_shot_reach_table __attribute__((sda));
extern int snd_play_from_class_bank(int, int, char *, int);
extern void space_apply_hit_record(char *, char *);
extern float fast_vec_dist(void *, void *);
extern CameraShake g_camera_l05_state;

/* When the camera is within the object's reach and the object is not class 0x956, passes the
 * camera position to func_L05_003CFB90, calls func_002E5DA0 and starts a camera shake (weaker
 * and shorter for class 0x955). The shake stores are the same in both arms; cross-jumping
 * shares them after scheduling. */
void cam_shake_if_object_near_pal(Moby *obj)
{
    float reach = *(float *)((char *)&g_shot_reach_table + 4 * moby_class_id_to_table_index(obj->oclass));

    if (fast_vec_dist(obj->position, g_camera_l05_state.position) <= reach && obj->oclass != 0x956) {
        space_apply_hit_record(obj, (char *)g_camera_l05_state.position);
        snd_play_from_class_bank(7, 0, obj, 0xFBF);
        if (obj->oclass == 0x955) {
            g_camera_l05_state.shake = 0.05f;
            g_camera_l05_state.shake_duration = 0x19;
            g_camera_l05_state.shake_timer = 0;
        } else {
            g_camera_l05_state.shake = 0.15f;
            g_camera_l05_state.shake_duration = 0x32;
            g_camera_l05_state.shake_timer = 0;
        }
    }
}
