#include "common.h"
#include "structs/camera.h"
#include "pvars/brawler_legs.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"

/* boss_draw_joint_four_glow_facing_cam is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it. */


extern float g_boss_four_glow_cam_size_a __attribute__((sda));
extern float g_boss_four_glow_cam_size_b __attribute__((sda));
extern int g_boss_four_glow_cam_offset __attribute__((sda));
extern float g_boss_four_glow_cam_threshold __attribute__((sda));
extern CameraSystem g_camera_l02;


/* Draws a glow at joint 4 of the boss, brighter when it faces the camera. */
void boss_draw_joint_four_glow_facing_cam(Moby *moby) {
    float jointPos[4];
    float jointPosCopy[4];
    float jointMatrix[16];
    float localOffset[4];
    float toCamera[4];
    float axisCopy[4];
    float alignment;
    unsigned int color;
    BrawlerLegsVars *vars = moby->parent->pvars;

    moby_transform_joint_to_world(moby, 4, jointPos);
    vec_copy(jointPosCopy, jointPos);
    moby_transform_joint_point(moby, 4, jointMatrix);
    transform_vector(localOffset, &g_boss_four_glow_cam_offset, jointMatrix);
    FastVecAdd(jointPos, jointPos, localOffset);
    FastVecSub(toCamera, g_camera_l02.pos, jointPos);
    vec_scale_to_length(toCamera, toCamera, 1.0f);
    vec_copy(axisCopy, jointMatrix);
    alignment = FastVecDot(toCamera, axisCopy);
    if (g_boss_four_glow_cam_threshold < alignment) {
        color = vars->glow_color;
        alignment = alignment * alignment;
        gfx_l00_draw_billboard_quad(jointPos, (color & 0xFFFFFF) | ((int)(alignment * (float)(int)(color >> 24)) << 24),
                          g_boss_four_glow_cam_size_b, g_boss_four_glow_cam_size_a);
    }
}
