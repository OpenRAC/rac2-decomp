#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern f32 g_orbit_enemy_start_z __attribute__((sda));
extern f32 g_orbit_enemy_alt_z __attribute__((sda));
extern f32 g_joba_orbit_accel __attribute__((sda));
extern f32 g_joba_orbit_speed_limit __attribute__((sda));
extern f32 g_joba_orbit_radius __attribute__((sda));
extern f32 FastAddRotations(f32,f32);
extern f32 FastCos(f32);
extern f32 FastSin(f32);
extern f32 *arena_get_center_point(s32);
extern void euler_rotation_basis(void *,void *);

/* Moves a Joba enemy around the arena: speeds its orbit angle up or down by its state, places
   it on the orbit circle around the arena centre and turns it to face along the orbit (PAL: 50
   Hz rates). */
void joba_enemy_update_orbit_pal(u8 *moby) {
    Moby *enemy = moby;
    u8 *vars = enemy->pvars;
    f32 speed_limit, orbit_speed, trig_value;
    switch (enemy->seq) {
    case 1:
        orbit_speed = *(f32 *)(vars + 0x254) - g_joba_orbit_accel * 6.981318e-06f;
        speed_limit = g_joba_orbit_speed_limit * 0.0003490659f;
        *(f32 *)(vars + 0x254) = orbit_speed;
        if (orbit_speed > speed_limit) *(f32 *)(vars + 0x254) = speed_limit;
        else if (orbit_speed < -speed_limit) *(f32 *)(vars + 0x254) = -speed_limit;
        *(f32 *)(vars + 0x250) = FastAddRotations(*(f32 *)(vars + 0x250), *(f32 *)(vars + 0x254));
        break;
    case 2:
        orbit_speed = *(f32 *)(vars + 0x254) + g_joba_orbit_accel * 6.981318e-06f;
        speed_limit = g_joba_orbit_speed_limit * 0.0003490659f;
        *(f32 *)(vars + 0x254) = orbit_speed;
        if (orbit_speed > speed_limit) *(f32 *)(vars + 0x254) = speed_limit;
        else if (orbit_speed < -speed_limit) *(f32 *)(vars + 0x254) = -speed_limit;
        *(f32 *)(vars + 0x250) = FastAddRotations(*(f32 *)(vars + 0x250), *(f32 *)(vars + 0x254));
        break;
    case 0: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: break;
    }
    if (enemy->state == 5 || enemy->state == 9) return;
    if ((s32)enemy->parent) {
        trig_value = FastCos(*(f32 *)(vars + 0x250));
        enemy->position[0] = g_joba_orbit_radius * trig_value + arena_get_center_point((s32)enemy->parent)[0];
        trig_value = FastSin(*(f32 *)(vars + 0x250));
        enemy->position[1] = g_joba_orbit_radius * trig_value + arena_get_center_point((s32)enemy->parent)[1];
    }
    if (enemy->behavior == 2) {
        enemy->position[2] = g_orbit_enemy_start_z;
        enemy->rot[1] = -1.5707964897155762f;
        *(s32 *)enemy->rot = 0;
        enemy->rot[2] = *(f32 *)(vars + 0x250);
        euler_rotation_basis(enemy->rot_rows, enemy->rot);
    } else if (enemy->behavior == 1) {
        enemy->position[2] = g_orbit_enemy_alt_z;
        enemy->rot[1] = 1.5707964897155762f;
        *(s32 *)enemy->rot = 0;
        enemy->rot[2] = FastAddRotations(3.1415927410125732f, *(f32 *)(vars + 0x250));
        euler_rotation_basis(enemy->rot_rows, enemy->rot);
    }
}
