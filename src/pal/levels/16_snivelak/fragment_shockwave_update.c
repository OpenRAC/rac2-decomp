#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/render.h"
#include "game/collision.h"

#include "pvars/fragment_shockwave.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern CollisionHit g_collision_hit_l16;
extern f32 g_shockwave_growth_rate __attribute__((sda));
extern f32 g_shockwave_radius_limit __attribute__((sda));
extern void part_spawn_spinning_fragment_pal(char *);
extern char *SpawnExplosion_pal(char *, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern int coll_sweep_from_object(char *, char *, f32, f32, u32, s32, s32, s32, f32);
extern void SweepAndDrawRibbonRing(char *);

/* Moves a fragment until impact and runs its fading shock-wave effect. */
void fragment_shockwave_update_pal(Moby *self) {
    VecQuad previous;
    FragmentShockwaveVars *vars = self->pvars;

    switch (self->state) {
    case 0: {
        char *old = (char *)&previous;
        char *position = self->position;
        qcopy(old,position);
        FastVecAdd(position, position, vars);
        vars->velocity[2] -= vars->speed;
        part_spawn_spinning_fragment_pal(self);
        if (CollLine(old, position, 0, (s32)self->parent, 0)) {
            qcopy(position ,(char *)g_collision_hit_l16.point.i);
            if (vars->kind) moby_set_state(self, 2, -1);
            else moby_set_state(self, 1, -1);
        }
        break;
    }
    case 1: {
        char *position = self->position;
        SpawnExplosion_pal(position, 1.0f, 20.0f, 0, 25, 20, 20, 20, 45, 1, 1, 0, 0, 0);
        coll_sweep_from_object(self, position, 2.0f, 6.0f, 0x10001, 0, 1, 0, 1.0f);
        DeleteMoby(self);
        break;
    }
    case 2:
        if (flag_set_first_pending(self)) {
            SpawnExplosion_pal(self->position, 0.666f, 20.0f, 0, 20, 15, 15, 15, 35, 1, 1, 0, 0, 0);
            self->collision = 0;
            self->flags = (self->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            self->position[2] += 0.5f;
            vars->alpha = 1.0f;
        }
        vars->scroll += PAL_SPEED(PER_SEC(4));
        if (vars->scroll > 1.0f) vars->scroll -= 1.0f;
        { f32 radius = vars->radius;
          f32 growth = g_shockwave_growth_rate * PAL_SPEED(PER_SEC(1));
          f32 limit = g_shockwave_radius_limit;
          radius += growth;
          vars->radius = radius;
        if (radius >= limit) ApproachValue(&vars->alpha, 0.0f, PAL_SPEED(PER_SEC(4)));
        }
        if (vars->alpha <= 0.0f) DeleteMoby(self);
        else gfx_add_draw_callback_first(SweepAndDrawRibbonRing, self);
        break;
    }
}
