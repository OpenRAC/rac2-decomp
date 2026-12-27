#include "common.h"
#include "vector_math.h"
#include "game/render.h"
/* moby_spawn_shot_effect_pal, the PAL copy of moby_spawn_shot_effect: the same C, where expr 0.016666668f becomes 0.020000001f. */
#include "moby_classes.h"
#include "pvars/feltzin_projectile.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float g_shot_base_speed __attribute__((sda));
extern float g_shot_speed_scale_l05 __attribute__((sda));
extern float g_shot_life_distance __attribute__((sda));
extern float g_shot_effect_start __attribute__((sda));
extern float g_shot_effect_end __attribute__((sda));

/* Creates a flying shot effect (class 4090) with its speed, lifetime and colors (PAL: 50 Hz speed). */
char *moby_spawn_shot_effect_pal(Moby *owner, void *pos, void *dir, int color1, int color2, int orient, int kind, int value, float scale)
{
    Moby *effect = CreateMoby(MOBY_CLASS_FELTZIN_PROJECTILE);
    float up[4];
    FeltzinProjectileVars *vars;
    float speed;
    *(VecQuad *)up = 0;
    up[2] = 1.0f;
    if (effect) {
        float initial = g_shot_base_speed;
        int life;
        float start, end;
        vars = effect->pvars;
        vars->kind = kind;
        speed = initial * (0.020000001f);
        if (kind) speed = g_shot_speed_scale_l05 * (0.020000001f);
        effect->state = 0;
        effect->update_dist = 0xFF;
        life = FloatToInt(g_shot_life_distance / speed);
        end = g_shot_effect_end;
        start = g_shot_effect_start;
        vars->owner = owner;
        vars->life = life;
        vars->speed = start;
        vars->acceleration = (end-start)/(float)life;
        vars->angle = math_random_angle();
        vars->scale = scale;
        vars->owner_kind = value;
        if (vars->kind) {
            vars->color_20=0x00FF2020;
            vars->color_24=0x7FEF2020;
            vars->frames=0;
        } else {
            vars->color_20=color1;
            vars->color_24=color2 | 0x7F000000;
        }
        if (!orient) {
            qcopy(effect->rot_rows,owner->rot_rows[0]);
            qcopy(effect->rot_rows[1],owner->rot_rows[1]);
            qcopy(effect->rot_rows[2],owner->rot_rows[2]);
            vec_scale_to_length(vars->velocity,dir,speed);
        } else {
            vec_scale_to_length(effect->rot_rows,dir,1.0f);
            FastVecCross(effect->rot_rows[1],effect->rot_rows,up);
            vec_scale_to_length(effect->rot_rows[1],effect->rot_rows[1],1.0f);
            FastVecCross(effect->rot_rows[2],effect->rot_rows[1],effect->rot_rows);
            qcopy(vars->velocity,dir);
        }
        qcopy(effect->position,pos);
        gfx_add_draw_callback_third(gfx_draw_energy_blast,effect);
    }
    return effect;
}
