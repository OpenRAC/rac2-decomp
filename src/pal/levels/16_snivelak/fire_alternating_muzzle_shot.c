#include "common.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/collision.h"

#include "structs/pad.h"
#include "pvars/snivelak_turret.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern f32 g_turret_vector_table_gp[][4] SDATA(D_L16_001B1AD0);
extern f32 g_turret_aim_params_gp[] SDATA(D_L16_001B1AF0);
extern f32 g_turret_aim_params[] MACRO_ADDR;
extern f32 g_turret_aim_velocity_scale __attribute__((sda));
extern f32 g_turret_aim_speed __attribute__((sda));
extern s32 g_turret_aim_init_word __attribute__((sda));
extern u8 g_extras_unlocked_flag[] __attribute__((sda));
extern CameraSystem g_camera_l16;
extern CollisionHit g_collision_hit_l16;
extern s32 coll_process_hit(char *, s32, char *, s32, f32);
extern char *SpawnEA7Moby_pal(char *, char *, char *, s32, f32);

/* Once the refire timer runs out while a fire button is held: places the alternating muzzle
   and the aim point in the turret's frame, aims at the hit of a ray (or the camera-line
   collision point, or the far end of the camera line), spawns the projectile and rearms. */
void FireAlternatingMuzzleShot_pal(Moby *moby) {
    char muzzle[16], aim[16], far[16], near[16], velocity[16];
    SnivelakTurretVars *state = moby->pvars;
    f32 speed;

    if (!fast_dec_word_timer(&state->timer)) return;
    if (!(g_pad_state.held & (PAD_CIRCLE | PAD_SQUARE))) return;
    matrix_mul_vec3(muzzle, g_turret_vector_table_gp[state->gun_side], moby->rot_rows);
    FastVecAdd(muzzle, muzzle, moby->position);
    matrix_mul_vec3(aim, g_turret_aim_params_gp, moby->rot_rows);
    FastVecAdd(aim, aim, moby->position);
    vec_scale_to_length(near, g_camera_l16.matrix[0], 2.0f);
    FastVecAdd(near, near, g_camera_l16.pos);
    vec_scale_to_length(far, g_camera_l16.matrix[0], 120.0f);
    FastVecAdd(far, far, g_camera_l16.pos);
    moby->collision = 0;
    if (coll_process_hit(aim, 0, g_hero.moby, 0, g_turret_aim_params[3]) && (char *)g_collision_hit_l16.moby)
        FastVecSub(velocity, (char *)g_collision_hit_l16.moby + 0x10, muzzle);
    else if (CollLine(near, far, 0, g_hero.moby, 0))
        FastVecSub(velocity, g_collision_hit_l16.point.i, muzzle);
    else
        FastVecSub(velocity, far, muzzle);
    vec_scale_to_length(velocity, velocity, g_turret_aim_velocity_scale * PAL_SPEED(PER_SEC(1)));
    speed = g_turret_aim_speed;
    moby->collision = moby->pclass->collision;
    if (g_extras_unlocked_flag[0]) speed *= 5.0f;
    SpawnEA7Moby_pal(moby, velocity, muzzle, 0, speed);
    state->timer = PAL_FRAMES(g_turret_aim_init_word);
    state->gun_side = (state->gun_side + 1) & 1;
}
