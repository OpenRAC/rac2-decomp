#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));

typedef struct {
    char pad[0xAA];
    short key;
} ObjectView;

extern void level_list_add_key(ObjectView *);

extern void gfx_update_color_fade(char *, char *);

extern void *moby_get_hit(char *, int, int);

extern int FastDecTimer(void *);

extern f32 moby_update_aim_target_strength(char *, char *);

extern int part_spawn_damage_debris(char *, char *, char *);

extern void vec_scale_to_length(f32 *, char *, f32);

extern void FastVecAdd(f32 *, f32 *, f32 *);

extern void DeleteMoby(char *);

extern char *SpawnExplosion(void *, int, int, int, int, int, int, int, int, int, int, int,
                          f32, f32);

/* Updates an enemy that loses health over time, and makes a small explosion and removes it when its health runs out. */
void decaying_enemy_update(char *a0)
{
    Moby *self = a0;
    char *ctl;
    unsigned char state;
    char *child;
    Moby *obj;
    f32 vec[4];
    f32 tmp1[4];
    f32 tmp2[4];
    f32 scale;

    ctl = self->pvars;
    state = self->state;
    switch (state) {
    case 0:
        level_list_add_key((ObjectView *)self);
        self->state = 1;
    case 1:
        gfx_update_color_fade(self, ctl + 0x50);
        child = (char *)moby_get_hit(self, 1, 0);
        if (FastDecTimer(ctl + 0x26) == 0)
            child = 0;
        if (child != 0) {
            scale = *(f32 *)(child + 0x2C);
            if (*(f32 *)(ctl + 0xF8) != 0.0f) {
                obj = *(char **)(child + 0x20);
                if (obj != 0 && self->oclass == obj->oclass)
                    *(f32 *)(child + 0x2C) = scale * *(f32 *)(ctl + 0xF8);
            }
        } else {
            child = (char *)moby_get_hit(self, 0x10000, 0);
            if (child != 0) {
                scale = *(f32 *)(child + 0x2C);
                scale *= 0.5f;
                *(f32 *)(child + 0x2C) = scale;
                if (*(f32 *)(ctl + 0xF8) != 0.0f) {
                    obj = *(char **)(child + 0x20);
                    if (obj != 0 && self->oclass == obj->oclass)
                        *(f32 *)(child + 0x2C) = scale * *(f32 *)(ctl + 0xF8);
                }
            }
        }
        scale = moby_update_aim_target_strength(self, child);
        self->hit_slot = MOBY_NO_HIT;
        *(f32 *)(ctl + 0x20) -= scale;
        part_spawn_damage_debris(self, ctl + 0x100, ctl + 0x20);
        if (*(f32 *)(ctl + 0x20) <= 0.0f) {
            {
            f32 *v = vec;
            *(TI128 *)v = *(TI128 *)self->position;
            }
            vec_scale_to_length(tmp2, self->rot_rows[1], -2.0f);
            FastVecAdd(vec, tmp2, vec);
            vec_scale_to_length(tmp1, self->rot_rows, 1.5f);
            FastVecAdd(vec, tmp1, vec);
            SpawnExplosion(vec, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1, 0, 0, 0,
                          0.75f, 20.0f);
            DeleteMoby(self);
        }
    }
}
