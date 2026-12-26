#include "common.h"
#include "pvars/decaying_enemy.h"
#include "structs/moby.h"
#include "structs/vector.h"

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
    DecayingEnemyVars *vars;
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
        gfx_update_color_fade_pal(moby, &vars->reaction.fade.timer);
        effect = (char *)moby_get_hit(moby, 1, 0);
        if (FastDecTimer(&vars->info.hit_timer) == 0)
            effect = 0;
        if (effect != 0) {
            scale = *(f32 *)(effect + 0x2C);
            if (vars->reaction.own_class_damage != 0.0f) {
                owner = *(char **)(effect + 0x20);
                if (owner != 0 && moby->oclass == owner->oclass)
                    *(f32 *)(effect + 0x2C) = scale * vars->reaction.own_class_damage;
            }
        } else {
            effect = (char *)moby_get_hit(moby, 0x10000, 0);
            if (effect != 0) {
                scale = *(f32 *)(effect + 0x2C);
                scale *= 0.5f;
                *(f32 *)(effect + 0x2C) = scale;
                if (vars->reaction.own_class_damage != 0.0f) {
                    owner = *(char **)(effect + 0x20);
                    if (owner != 0 && moby->oclass == owner->oclass)
                        *(f32 *)(effect + 0x2C) = scale * vars->reaction.own_class_damage;
                }
            }
        }
        scale = moby_update_aim_target_strength_pal(moby, effect);
        moby->hit_slot = MOBY_NO_HIT;
        vars->info.health -= scale;
        part_spawn_damage_debris_pal(moby, vars->parts.thresholds, &vars->info.health);
        if (vars->info.health <= 0.0f) {
            {
            f32 *v = pos;
            *(VecQuad *)v = *(VecQuad *)moby->position;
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
