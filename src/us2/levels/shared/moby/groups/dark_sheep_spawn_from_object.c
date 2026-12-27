#include "common.h"
#include "structs/moby_blocks.h"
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

extern void SetDeathBits_us2(void *, int, int);
extern short g_dark_sheep_moby_index_list_l00[] __attribute__((sda));

/* dark_sheep_spawn_from_object_us2, the v2.00 copy of dark_sheep_spawn_from_object: the same C, except that the 0x1000
   flag is read from source, and a link already in mode 2 stays there. Retail rereads link->mode
   after the null test fails, so the second test really has no guard. */
/* Spawns a dark sheep (class 0xEB0) at the source object's position and puts it on the dark sheep list (US2 copy of dark_sheep_spawn_from_object). */
Moby *dark_sheep_spawn_from_object_us2(Moby *source) {
    f32 mtx[16] __attribute__((aligned(16)));
    Moby *dark_sheep;
    Vars *vars;
    TargetInfo *link;
    WeaponRow *weapon;
    f32 rate;

    dark_sheep = CreateMoby(MOBY_CLASS_DARK_SHEEP);
    if (dark_sheep != 0) {
        dark_sheep->update_dist = 0x7F;
        dark_sheep->draw_dist = 0x7F;
        dark_sheep->in_view = 1;
        vars = dark_sheep->pvars;
        dark_sheep->anim_speed = math_random_float_range(0.85f, 1.15f);
        qcopy(dark_sheep->position, source->position);
        if (g_hollow_world_l00[0] != 0 || g_spherical_world_l00[0] != 0) {
            copy_matrix_rotation(mtx, ((float *)source->rot_rows[0]));
            mat_get_euler_angles(mtx, dark_sheep->rot);
        } else {
            vec_clear_128(dark_sheep->rot);
            dark_sheep->rot[2] = fast_arc_tan(dark_sheep->position[0] - g_hero.motion.pos[0], dark_sheep->position[1] - g_hero.motion.pos[1]);
        }
        dark_sheep->state = 1;
        vars->f56 = 0;
        vars->delay = math_random_int_range(0x78, 0x12C);
        vars->f70 = 600;
        vars->f74 = 15;
        vars->f5C = 0;
        vars->f78 = 0;
        dark_sheep->state = 4;
        dark_sheep->collision = ((MobyClass *)dark_sheep->pclass)->collision;
        weapon = (WeaponRow *)&g_weapon_table_l00[g_sheepinator_weapon_index[0]].is_weapon;
        rate = 1.0f;
        if (weapon->level != 0) {
            rate = 4.0f;
        }
        vars->rate = rate;
        vars->f60 = -1;
        if (source->flags & 0x1000) {
            SetDeathBits_us2(source, 0, 3);
        }
        link = moby_get_target_info(source);
        if (((Link *)link != 0 && link->morph == 1) || link->morph == 2) {
            link->morph = 2;
        } else {
            DeleteMoby(source);
        }
        AddMobyToIndexList(dark_sheep, g_dark_sheep_moby_index_list_l00, 31);
        refresh_moby_spatial_bounds(dark_sheep);
    }
    return dark_sheep;
}
