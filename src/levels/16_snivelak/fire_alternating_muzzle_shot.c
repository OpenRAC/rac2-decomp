/* FireAlternatingMuzzleShot: own -G8 unit (default game profile by name). */
#include "common.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/pad.h"
#include "pvars/snivelak_turret.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/collision.h"

/* The turret's tuning block at 0x001B1AD0: two muzzle offsets, then the aim offset whose w
   word is the ray radius, the shot speed (units per second), the projectile speed and the
   refire delay. Retail takes the two vectors' addresses $gp-relative (explicit SDATA views)
   and reads the radius as the aim vector's last word through the plain name, which the
   assembler keeps absolute (`lui $at`). */
extern f32 g_turret_vector_table_gp[][4] SDATA(D_L16_001B1AD0);
extern f32 g_turret_aim_params_gp[] SDATA(D_L16_001B1AF0);
extern f32 g_turret_aim_params[] MACRO_ADDR;
extern f32 g_turret_aim_velocity_scale __attribute__((sda));
extern f32 g_turret_aim_speed __attribute__((sda));
extern s32 g_turret_aim_init_word __attribute__((sda));

extern u8 g_extras_unlocked_flag[] __attribute__((sda));
extern CameraSystem g_camera_l16;
extern CollisionHit g_collision_hit_l16;

extern s32 coll_process_hit(char *, f32, s32, char *, s32);

/* Once the refire timer runs out while a fire button is held: places the alternating muzzle
   and the aim point in the turret's frame, aims at the hit of a ray (or the camera-line
   collision point, or the far end of the camera line), spawns the projectile and rearms. */
void FireAlternatingMuzzleShot(Moby *self) {
    char muzzle[16], aim[16], far[16], near[16], velocity[16];
    SnivelakTurretVars *vars = self->pvars;
    f32 speed;

    if (!fast_dec_word_timer(&vars->timer)) return;
    if (!(g_pad_state.held & (PAD_CIRCLE | PAD_SQUARE))) return;
    matrix_mul_vec3(muzzle, g_turret_vector_table_gp[vars->gun_side], self->rot_rows);
    FastVecAdd(muzzle, muzzle, self->position);
    matrix_mul_vec3(aim, g_turret_aim_params_gp, self->rot_rows);
    FastVecAdd(aim, aim, self->position);
    vec_scale_to_length(near, g_camera_l16.matrix[0], 2.0f);
    FastVecAdd(near, near, g_camera_l16.pos);
    vec_scale_to_length(far, g_camera_l16.matrix[0], 120.0f);
    FastVecAdd(far, far, g_camera_l16.pos);
    self->collision = 0;
    if (coll_process_hit(aim, g_turret_aim_params[3], 0, g_hero.moby, 0) && (char *)g_collision_hit_l16.moby)
        FastVecSub(velocity, (char *)g_collision_hit_l16.moby + 0x10, muzzle);
    else if (CollLine(near, far, 0, g_hero.moby, 0))
        FastVecSub(velocity, g_collision_hit_l16.point.i, muzzle);
    else
        FastVecSub(velocity, far, muzzle);
    vec_scale_to_length(velocity, velocity, g_turret_aim_velocity_scale * PER_SEC(1));
    speed = g_turret_aim_speed;
    self->collision = self->pclass->collision;
    if (g_extras_unlocked_flag[0]) speed *= 5.0f;
    SpawnEA7Moby(self, velocity, muzzle, 0, speed);
    vars->timer = g_turret_aim_init_word;
    vars->gun_side = (vars->gun_side + 1) & 1;
}
