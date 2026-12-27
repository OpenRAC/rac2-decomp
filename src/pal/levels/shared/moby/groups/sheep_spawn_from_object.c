#include "common.h"
#include "structs/moby_blocks.h"
#include "moby_classes.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"

typedef struct {
    u8 pad00[0x54];
    s16 delay;
    s16 f56;
    u8 pad58[4];
    s32 f5C;
    s32 f60;
    u8 pad64[4];
    f32 rate;
    u8 pad6C[4];
    s32 f70;
    s32 f74;
    s32 f78;
} Vars;

typedef struct {
    u8 pad00[0xE];
    u8 mode;
    u8 pad0F[0x17 - 0xF];
    u8 f17;
} Link;

extern s32 g_hollow_world_alt[] __attribute__((sda));
extern s32 g_spherical_world_alt[] __attribute__((sda));
extern u8 g_sheepinator_weapon_index[];

extern void SetDeathBits_pal(void *, int, int);
extern void sheep_add_to_active_list(void *);

/* sheep_spawn_from_object_pal, the PAL copy of sheep_spawn_from_object: the same C, with the delay range and
 * the 0x70/0x74 times scaled to 50 Hz, the flags test on self, and mode 2 accepted as well as 1. */
/* Spawns moby 0xE7D at self's position: random scale, orientation copied from self's matrix or randomised, then starts it in state 4. */
Moby *sheep_spawn_from_object_pal(Moby *self) {
    f32 mtx[16] __attribute__((aligned(16)));
    Moby *new_moby;
    Vars *vars;
    TargetInfo *link;
    WeaponRow *weapon;
    f32 rate;

    new_moby = CreateMoby(MOBY_CLASS_SHEEP);
    if (new_moby != 0) {
        new_moby->update_dist = 0x7F;
        new_moby->draw_dist = 0x7F;
        new_moby->in_view = 1;
        vars = new_moby->pvars;
        new_moby->anim_speed = math_random_float_range(0.85f, 1.15f);
        qcopy(new_moby->position, self->position);
        if (g_hollow_world_alt[0] != 0 || g_spherical_world_alt[0] != 0) {
            copy_matrix_rotation(mtx, ((float *)self->rot_rows[0]));
            mat_get_euler_angles(mtx, new_moby->rot);
        } else {
            vec_clear_128(new_moby->rot);
            new_moby->rot[2] = math_random_angle();
        }
        new_moby->state = 0;
        vars->f56 = 0;
        vars->delay = math_random_int_range(0x64, 0xfa);
        vars->f70 = 500;
        vars->f74 = 25;
        vars->f5C = 0;
        vars->f78 = 0;
        new_moby->state = 4;
        sheep_add_to_active_list(new_moby);
        new_moby->collision = ((MobyClass *)new_moby->pclass)->collision;
        weapon = (WeaponRow *)&g_weapon_table_l00[g_sheepinator_weapon_index[0]].is_weapon;
        rate = 1.0f;
        if (weapon->level != 0) {
            rate = 4.0f;
        }
        vars->rate = rate;
        vars->f60 = -1;
        link = moby_get_target_info(self);
        link->hit_kind = 0x10;
        if (self->flags & 0x1000) {
            SetDeathBits_pal(self, 0, 3);
        }
        if (((Link *)link != 0 && link->morph == 1) || link->morph == 2) {
            link->morph = 2;
        } else {
            DeleteMoby(self);
        }
        refresh_moby_spatial_bounds(new_moby);
    }
    return new_moby;
}
