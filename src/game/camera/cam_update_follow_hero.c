#include "common.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
typedef struct {
    Vec4 pos; float z_vel; char pad14[12];
    Vec4 up, target, prev_target; float velocity[4];
    Vec4 prev_pos, delta, side, projection;
    float distance, side_distance, up_distance, yaw[5];
} Follow;
extern CameraSystem g_camera;
/* Tracks the hero position and up direction smoothly so the camera can follow. */
void cam_update_follow_hero(void)
{
    Vec4 dir, projection;
    Follow *follow = (Follow *)g_camera.follow.pos;
    char *hero = g_hero.gravity_dir;
    float d;
    int i;
    vec_scale_to_length(&dir, hero, -1.0f);
    follow->prev_target.q = (VecQuad)follow->target.q;
    follow->target.q = (VecQuad)dir.q;
    if (FastVecDot(&follow->up, &dir) < -0.98f) {
        dir.f[0] += 0.2f;
        dir.f[1] += 0.2f;
        dir.f[2] += 0.2f;
    }
    follow->up.f[0] = math_step_spring_damper_clamped(follow->velocity, follow->up.f[0], dir.f[0], 0.015f, 0.2f, 0.0f);
    follow->up.f[1] = math_step_spring_damper_clamped(&follow->velocity[1], follow->up.f[1], dir.f[1], 0.015f, 0.2f, 0.0f);
    follow->up.f[2] = math_step_spring_damper_clamped(&follow->velocity[2], follow->up.f[2], dir.f[2], 0.015f, 0.2f, 0.0f);
    vec_scale_to_length(&follow->up, &follow->up, 1.0f);
    FastVecSub(&follow->delta, hero - 0x240, &follow->prev_pos);
    follow->distance = FastVecLength(&follow->delta);
    d = FastVecDot(&follow->delta, &dir);
    follow->up_distance = d;
    vec_scale_to_length(&projection, &dir, d);
    follow->projection.q = (VecQuad)projection.q;
    FastVecSub(&follow->side, &follow->delta, &projection);
    follow->side_distance = FastVecLength(&follow->side);
    d = 1.0f / follow->side_distance;
    FastVecScale(&follow->side, &follow->side, d);
    follow->prev_pos.q = *(VecQuad *)(hero - 0x240);
    { Hero *heroState = (Hero *)(hero - 0x2c0);
    if (heroState->camera_id != 0x50 || heroState->state.current == 0x11) {
        follow->pos.f[0] = heroState->motion.pos[0];
        follow->pos.f[1] = heroState->motion.pos[1];
        follow->pos.f[2] = math_step_spring_damper_clamped(&follow->z_vel, follow->pos.f[2], heroState->motion.pos[2], 0.0075f, 0.175f, 0.0f);
        follow->pos.f[3] = heroState->motion.pos[2];
    } else {
        follow->pos.f[0] = heroState->motion.pos[0];
        follow->pos.f[1] = heroState->motion.pos[1];
    }
    }
    for (i = 0; i < 4; i++) follow->yaw[i] = follow->yaw[i + 1];
    follow->yaw[i] = g_hero.motion.rot[2];
}
