#include "common.h"
#include "pvars/arachnoid.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/math.h"

/* Puts the object back on its rail: resets the flags, the state block and the
   animation, then places it on the rail point at the current angle. */

typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad1C[0x8];
    u8 *model;
    u8 pad28[0x9];
    u8 b31;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x49];
    u8 b7F;
    u8 pad80[0x18];
    u32 w98;
    u8 pad9C[0x1C];
    s32 slot;
    u8 padBC[0x4];
    u8 mtx[0x30];
    s32 rotW;
    f32 rotX;
    f32 rotZ;
} L11Moby;

extern f32 *arena_get_center_point(Moby *a0);

extern f32 g_joba_orbit_radius __attribute__((sda));
extern f32 g_orbit_enemy_start_z __attribute__((sda));

/* Puts the Joba rail object back on its rail at angle zero and resets its state. */
void joba_rail_reset(Moby *moby_bytes) {
    Moby *moby = moby_bytes;
    ArachnoidVars *vars = moby_bytes->pvars;
    f32 *rail_point;
    f32 trig;
    f32 new_y;
    u32 model_word;

    vars->info.health = (f32)vars->info.max_health;
    model_word = moby->pclass->collision;
    moby->flags &= 0xFFFE;
    moby->in_view = 1;
    moby->collision = model_word;
    vars->info.morph = 1;
    moby->unk_7F = 0;
    moby->flags = (moby->flags & 0xFFB9) | 0x1000;
    *(s32 *)((char *)vars + 0x60) = 0;
    part_spawn_damage_debris(moby, &vars->parts, &vars->info);
    if (vars->hit_info != 0) {
        vars->hit_info = 0;
        set_moby_color(moby, vars->normal_red, vars->normal_green,
                      vars->normal_blue);
        *(s16 *)&vars->pad_072[0] = 1;
    }
    moby_set_state(moby_bytes, 2, 2);
    vars->orbit_angle = 0.0f;
    trig = FastCos(vars->orbit_angle);
    rail_point = arena_get_center_point(moby->parent);
    moby->position[0] = g_joba_orbit_radius * trig + rail_point[0];
    trig = FastSin(vars->orbit_angle);
    rail_point = arena_get_center_point(moby->parent);
    new_y = g_joba_orbit_radius * trig + rail_point[1];
    moby->position[2] = g_orbit_enemy_start_z;
    moby->rot[1] = -DEG(90);
    *(s32 *)moby->rot = 0;
    moby->position[1] = new_y;
    moby->rot[2] = FastAddRotations(PI, vars->orbit_angle);
    euler_rotation_basis(moby->rot_rows[0], moby->rot);
}
