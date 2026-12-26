#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));
typedef struct {
    char pad[0xAA];
    short key;
} ObjectView;
extern void level_list_add_key(ObjectView *);
extern void gfx_update_color_fade_pal(char *, char *);
extern void *moby_get_hit(char *, int, int);
extern int FastDecTimer(void *);
extern f32 moby_update_aim_target_strength_pal(char *, char *);
extern int part_spawn_damage_debris_pal(char *, char *, char *);
extern void vec_scale_to_length(f32 *, char *, f32);
extern void FastVecAdd(f32 *, f32 *, f32 *);
extern void DeleteMoby(char *);
extern char *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, int, int, int, int,
                          f32, f32);

/* Updates an enemy that decays: it loses health from its attached effects and explodes when
 * the health runs out (PAL). */
void decaying_enemy_update_pal(char *moby_arg)
{
    Moby *moby = moby_arg;
    char *vars;
    unsigned char state;
    char *effect;
    Moby *owner;
    f32 pos[4];
    f32 forward[4];
    f32 back[4];
    f32 scale;

    vars = moby->pvars;
    state = moby->state;
    switch (state) {
    case 0:
        level_list_add_key((ObjectView *)moby);
        moby->state = 1;
    case 1:
        gfx_update_color_fade_pal(moby, vars + 0x50);
        effect = (char *)moby_get_hit(moby, 1, 0);
        if (FastDecTimer(vars + 0x26) == 0)
            effect = 0;
        if (effect != 0) {
            scale = *(f32 *)(effect + 0x2C);
            if (*(f32 *)(vars + 0xF8) != 0.0f) {
                owner = *(char **)(effect + 0x20);
                if (owner != 0 && moby->oclass == owner->oclass)
                    *(f32 *)(effect + 0x2C) = scale * *(f32 *)(vars + 0xF8);
            }
        } else {
            effect = (char *)moby_get_hit(moby, 0x10000, 0);
            if (effect != 0) {
                scale = *(f32 *)(effect + 0x2C);
                scale *= 0.5f;
                *(f32 *)(effect + 0x2C) = scale;
                if (*(f32 *)(vars + 0xF8) != 0.0f) {
                    owner = *(char **)(effect + 0x20);
                    if (owner != 0 && moby->oclass == owner->oclass)
                        *(f32 *)(effect + 0x2C) = scale * *(f32 *)(vars + 0xF8);
                }
            }
        }
        scale = moby_update_aim_target_strength_pal(moby, effect);
        moby->hit_slot = MOBY_NO_HIT;
        *(f32 *)(vars + 0x20) -= scale;
        part_spawn_damage_debris_pal(moby, vars + 0x100, vars + 0x20);
        if (*(f32 *)(vars + 0x20) <= 0.0f) {
            {
            f32 *v = pos;
            *(TI128 *)v = *(TI128 *)moby->position;
            }
            vec_scale_to_length(back, moby->rot_rows[1], -2.0f);
            FastVecAdd(pos, back, pos);
            vec_scale_to_length(forward, moby->rot_rows, 1.5f);
            FastVecAdd(pos, forward, pos);
            SpawnExplosion_pal(pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1, 0, 0, 0,
                          0.75f, 20.0f);
            DeleteMoby(moby);
        }
    }
}
