#include "common.h"
#include "structs/moby_blocks.h"
#include "moby_classes.h"
#include "structs/hero.h"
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

extern s32 g_hollow_world_l00[] __attribute__((sda));
extern s32 g_spherical_world_l00[] __attribute__((sda));
extern u8 g_sheepinator_weapon_index[];

extern void SetDeathBits_pal(void *, int, int);
extern short g_dark_sheep_moby_index_list_l00[] __attribute__((sda));

/* dark_sheep_spawn_from_object_pal, the PAL copy of dark_sheep_spawn_from_object: the timers are scaled for 50 Hz, the flags
   come from self, and a link already in mode 2 is accepted too.

   Spawn class 0xEB0, initialize its timer and weapon-dependent rate,
   transfer the source link state, and add it to the short-index list. */
Moby *dark_sheep_spawn_from_object_pal(Moby *self) {
    f32 mtx[16] __attribute__((aligned(16)));
    Moby *new_moby;
    Vars *vars;
    TargetInfo *link;
    WeaponRow *weapon;
    f32 rate;

    new_moby = CreateMoby(MOBY_CLASS_DARK_SHEEP);
    if (new_moby != 0) {
        new_moby->update_dist = 0x7F;
        new_moby->draw_dist = 0x7F;
        new_moby->in_view = 1;
        vars = new_moby->pvars;
        new_moby->anim_speed = math_random_float_range(0.85f, 1.15f);
        qcopy(new_moby->position, self->position);
        if (g_hollow_world_l00[0] != 0 || g_spherical_world_l00[0] != 0) {
            copy_matrix_rotation(mtx, ((float *)self->rot_rows[0]));
            mat_get_euler_angles(mtx, new_moby->rot);
        } else {
            vec_clear_128(new_moby->rot);
            new_moby->rot[2] = fast_arc_tan(new_moby->position[0] - g_hero.motion.pos[0], new_moby->position[1] - g_hero.motion.pos[1]);
        }
        new_moby->state = 1;
        vars->f56 = 0;
        vars->delay = math_random_int_range(0x64, 0xfa);
        vars->f70 = 500;
        vars->f74 = 12;
        vars->f5C = 0;
        vars->f78 = 0;
        new_moby->state = 4;
        new_moby->collision = ((MobyClass *)new_moby->pclass)->collision;
        weapon = (WeaponRow *)&g_weapon_table_l00[g_sheepinator_weapon_index[0]].is_weapon;
        rate = 1.0f;
        if (weapon->level != 0) {
            rate = 4.0f;
        }
        vars->rate = rate;
        vars->f60 = -1;
        if (self->flags & 0x1000) {
            SetDeathBits_pal(self, 0, 3);
        }
        link = moby_get_target_info(self);
        if (((Link *)link != 0 && link->morph == 1) || link->morph == 2) {
            link->morph = 2;
        } else {
            DeleteMoby(self);
        }
        AddMobyToIndexList(new_moby, g_dark_sheep_moby_index_list_l00, 31);
        refresh_moby_spatial_bounds(new_moby);
    }
    return new_moby;
}
