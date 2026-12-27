#include "common.h"
#include "structs/impact.h"
#include "pvars/decaying_enemy.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"

extern void gfx_update_color_fade_pal(char *, char *);
extern f32 moby_update_aim_target_strength_pal(char *, char *);
extern int part_spawn_damage_debris_pal(char *, char *, char *);
extern char *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, int, int, int, int,
                          f32, f32);

/* Updates an enemy that decays: it loses health from its attached effects and explodes when
 * the health runs out (PAL). */
void decaying_enemy_update_pal(char *a0)
{
    Moby *self = a0;
    DecayingEnemyVars *ctl;
    unsigned char state;
    Impact *child;
    Moby *obj;
    f32 vec[4];
    f32 tmp1[4];
    f32 tmp2[4];
    f32 scale;

    ctl = self->pvars;
    state = self->state;
    switch (state) {
    case 0:
        level_list_add_key((Moby *)self);
        self->state = 1;
    case 1:
        gfx_update_color_fade_pal(self, &ctl->reaction.fade.timer);
        child = (char *)moby_get_hit(self, 1, 0);
        if (FastDecTimer(&ctl->info.hit_timer) == 0)
            child = 0;
        if (child != 0) {
            scale = child->damage;
            if (ctl->reaction.own_class_damage != 0.0f) {
                obj = child->source;
                if (obj != 0 && self->oclass == obj->oclass)
                    child->damage = scale * ctl->reaction.own_class_damage;
            }
        } else {
            child = (char *)moby_get_hit(self, 0x10000, 0);
            if (child != 0) {
                scale = child->damage;
                scale *= 0.5f;
                child->damage = scale;
                if (ctl->reaction.own_class_damage != 0.0f) {
                    obj = child->source;
                    if (obj != 0 && self->oclass == obj->oclass)
                        child->damage = scale * ctl->reaction.own_class_damage;
                }
            }
        }
        scale = moby_update_aim_target_strength_pal(self, child);
        self->hit_slot = MOBY_NO_HIT;
        ctl->info.health -= scale;
        part_spawn_damage_debris_pal(self, ctl->parts.thresholds, &ctl->info.health);
        if (ctl->info.health <= 0.0f) {
            {
            f32 *v = vec;
            vec_copy(v, self->position);
            }
            vec_scale_to_length(tmp2, self->rot_rows[1], -2.0f);
            FastVecAdd(vec, tmp2, vec);
            vec_scale_to_length(tmp1, self->rot_rows, 1.5f);
            FastVecAdd(vec, tmp1, vec);
            SpawnExplosion_pal(vec, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1, 0, 0, 0,
                          0.75f, 20.0f);
            DeleteMoby(self);
        }
    }
}
