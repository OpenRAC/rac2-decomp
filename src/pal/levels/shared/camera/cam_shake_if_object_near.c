#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"
#include "structs/camera.h"

extern float g_shot_reach_table __attribute__((sda));
extern void space_apply_hit_record(char *, char *);
extern CameraSystem g_camera_l05_state;

/* When the camera is within the object's reach and the object is not class 0x956, passes the
 * camera position to space_apply_hit_record, calls snd_play_from_class_bank and starts a camera shake (weaker
 * and shorter for class 0x955). The shake stores are the same in both arms; cross-jumping
 * shares them after scheduling. */
void cam_shake_if_object_near_pal(Moby *obj)
{
    float reach = *(float *)((char *)&g_shot_reach_table + 4 * moby_class_id_to_table_index(obj->oclass));

    if (fast_vec_dist(obj->position, g_camera_l05_state.pos) <= reach && obj->oclass != 0x956) {
        space_apply_hit_record(obj, (char *)g_camera_l05_state.pos);
        snd_play_from_class_bank(7, 0, obj, 0xFBF);
        if (obj->oclass == 0x955) {
            g_camera_l05_state.shake[0].amplitude = 0.05f;
            g_camera_l05_state.shake[0].frames = 0x19;
            g_camera_l05_state.shake[0].frames_max = 0;
        } else {
            g_camera_l05_state.shake[0].amplitude = 0.15f;
            g_camera_l05_state.shake[0].frames = 0x32;
            g_camera_l05_state.shake[0].frames_max = 0;
        }
    }
}
