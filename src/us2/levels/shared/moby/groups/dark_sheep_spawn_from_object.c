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
} DarkSheepObjectVars;

typedef struct {
    u8 pad00[0xE];
    u8 mode;
    u8 pad0F[0x17 - 0xF];
    u8 f17;
} DarkSheepObjectLink;

extern s32 g_hollow_world_l00[] __attribute__((sda));
extern s32 g_spherical_world_l00[] __attribute__((sda));
extern u8 g_sheepinator_weapon_index[];

extern void SetDeathBits_us2(void *, int, int);
extern short g_dark_sheep_moby_index_list_l00[] __attribute__((sda));

/* dark_sheep_spawn_from_object_us2, the v2.00 copy of dark_sheep_spawn_from_object: the same C, except that the 0x1000
   flag is read from source, and a link already in mode 2 stays there. Retail rereads link->mode
   after the null test fails, so the second test really has no guard. */
/* Spawns a dark sheep (class 0xEB0) at the source object's position and puts it on the dark sheep list (US2 copy of dark_sheep_spawn_from_object). */
Moby *dark_sheep_spawn_from_object_us2(Moby *self) {
    f32 mtx[16] __attribute__((aligned(16)));
    Moby *m;
    DarkSheepObjectVars *vars;
    TargetInfo *link;
    WeaponRow *w;
    f32 rate;

    m = CreateMoby(MOBY_CLASS_DARK_SHEEP);
    if (m != 0) {
        m->update_dist = 0x7F;
        m->draw_dist = 0x7F;
        m->in_view = 1;
        vars = m->pvars;
        m->anim_speed = math_random_float_range(0.85f, 1.15f);
        qcopy(m->position, self->position);
        if (g_hollow_world_l00[0] != 0 || g_spherical_world_l00[0] != 0) {
            copy_matrix_rotation(mtx, ((float *)self->rot_rows[0]));
            mat_get_euler_angles(mtx, m->rot);
        } else {
            vec_clear_128(m->rot);
            m->rot[2] = fast_arc_tan(m->position[0] - g_hero.motion.pos[0], m->position[1] - g_hero.motion.pos[1]);
        }
        m->state = 1;
        vars->f56 = 0;
        vars->delay = math_random_int_range(0x78, 0x12C);
        vars->f70 = 600;
        vars->f74 = 15;
        vars->f5C = 0;
        vars->f78 = 0;
        m->state = 4;
        m->collision = ((MobyClass *)m->pclass)->collision;
        w = (WeaponRow *)&g_weapon_table_l00[g_sheepinator_weapon_index[0]].is_weapon;
        rate = 1.0f;
        if (w->level != 0) {
            rate = 4.0f;
        }
        vars->rate = rate;
        vars->f60 = -1;
        if (self->flags & MOBY_IS_TARGET) {
            SetDeathBits_us2(self, 0, 3);
        }
        link = moby_get_target_info(self);
        if (((DarkSheepObjectLink *)link != 0 && link->morph == 1) || link->morph == 2) {
            link->morph = 2;
        } else {
            DeleteMoby(self);
        }
        AddMobyToIndexList(m, g_dark_sheep_moby_index_list_l00, 31);
        refresh_moby_spatial_bounds(m);
    }
    return m;
}
