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
/* Spins the enemy around its anchor point, speeding up in one direction, and turns it to
   face along its orbit. */
void joba_enemy_update_orbit(u8 *moby_arg) {
    Moby *moby = moby_arg;
    u8 *vars = moby->pvars;
    f32 limit, speed, trig;
    switch (moby->seq) {
    case 1:
        speed = *(f32 *)(vars + 0x254) - g_joba_orbit_accel * 0.000004848137447610265f;
        limit = g_joba_orbit_speed_limit * 0.0002908882452175021f;
        *(f32 *)(vars + 0x254) = speed;
        if (speed > limit) *(f32 *)(vars + 0x254) = limit;
        else if (speed < -limit) *(f32 *)(vars + 0x254) = -limit;
        *(f32 *)(vars + 0x250) = FastAddRotations(*(f32 *)(vars + 0x250), *(f32 *)(vars + 0x254));
        break;
    case 2:
        speed = *(f32 *)(vars + 0x254) + g_joba_orbit_accel * 0.000004848137447610265f;
        limit = g_joba_orbit_speed_limit * 0.0002908882452175021f;
        *(f32 *)(vars + 0x254) = speed;
        if (speed > limit) *(f32 *)(vars + 0x254) = limit;
        else if (speed < -limit) *(f32 *)(vars + 0x254) = -limit;
        *(f32 *)(vars + 0x250) = FastAddRotations(*(f32 *)(vars + 0x250), *(f32 *)(vars + 0x254));
        break;
    case 0: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: break;
    }
    if (moby->state == 5 || moby->state == 9) return;
    if ((s32)moby->parent) {
        trig = FastCos(*(f32 *)(vars + 0x250));
        moby->position[0] = g_joba_orbit_radius * trig + arena_get_center_point((s32)moby->parent)[0];
        trig = FastSin(*(f32 *)(vars + 0x250));
        moby->position[1] = g_joba_orbit_radius * trig + arena_get_center_point((s32)moby->parent)[1];
    }
    if (moby->behavior == 2) {
        moby->position[2] = g_orbit_enemy_start_z;
        moby->rot[1] = -1.5707964897155762f;
        *(s32 *)moby->rot = 0;
        moby->rot[2] = *(f32 *)(vars + 0x250);
        euler_rotation_basis(moby->rot_rows, moby->rot);
    } else if (moby->behavior == 1) {
        moby->position[2] = g_orbit_enemy_alt_z;
        moby->rot[1] = 1.5707964897155762f;
        *(s32 *)moby->rot = 0;
        moby->rot[2] = FastAddRotations(3.1415927410125732f, *(f32 *)(vars + 0x250));
        euler_rotation_basis(moby->rot_rows, moby->rot);
    }
}
