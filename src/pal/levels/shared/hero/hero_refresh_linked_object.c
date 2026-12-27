#include "common.h"
#include "structs/camera.h"
#include "vector_math.h"

#include "structs/hero.h"
#include "game/camera.h"
extern float g_hero_linked_object_values __attribute__((sda));
extern CameraSystem g_camera_l00;
extern int g_control_mode_option;
extern float g_cam_rotation_param;
extern int g_spherical_world_l00;
extern void TranslateObjectAndView_pal(char *, float *);
extern void cam_follow_update_pal(char *);
extern void cam_follow_run_frame_pal(int);
extern void weapon_reset_view_state_pal(char *);

/* Builds the hero's 16-byte block from the hero record and the parameter block, stores the
   table's current blend weight in the global, refines the block's last float with the
   parameter block's own float (the hero's own float only when the global allows it) and
   hands the block to the object's own refresh, which then runs the five owner helpers.
   The retail reaches the blend table through $gp, so this body needs the small-data
   profile (-G8, from this file's name). */
void hero_refresh_linked_object_pal(char *camera)
{
    char movement[16];
    char *velocity = g_hero.motion.platform_carry;
    char *self = camera;
    char *extra_movement = (char *)((&g_camera_l00)->unk_3C0);
    float rotation_param = (&g_hero_linked_object_values)[g_control_mode_option];
    float yaw_step;

    g_cam_rotation_param = rotation_param;
    FastVecAdd(movement, velocity, extra_movement);
    yaw_step = *(float *)(velocity + 0xC);
    if (g_spherical_world_l00 != 0) {
        yaw_step = 0.0f;
    }
    *(float *)(movement + 0xC) = FastAddRotations(yaw_step, *(float *)(extra_movement + 0xC));
    TranslateObjectAndView_pal(self, (float *)movement);
    cam_follow_update_pal(self);
    cam_follow_update_collision(self);
    cam_follow_run_frame_pal((int)self);
    weapon_reset_view_state_pal(self);
}
