#include "common.h"
#include "structs/camera.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/hero.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"

#include "moby_classes.h"
#include "pvars/therm_water.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/voice.h"

extern CameraSystem g_camera_l06;
extern char g_effect_items[], g_effect_models[], g_effect_data[], g_effect_aux_buffer[], g_effect_more_data[];
extern int g_effect_group_counts[] SDATA(D_L06_001B1858);
extern int g_effect_context_a SDATA(D_L06_001B187C);
extern int g_effect_context_b SDATA(D_L06_001B1880);
extern void effect_pool_clear(void);
extern void water_init_object_pal(void *), water_update_controller_pal(void *);
typedef struct {
    int kind, count; char *items, *models, *data; int *states; char *aux, *more;
    int *a, *b; unsigned char *owner; void (*update)(void), (*callback)(void);
} EffectGroupContext;

/* Runs a group of effect objects for the owner: sets them up, updates each step and hides them when the hero is too close. */
void effect_group_update_pal(Moby *obj)
{
    ThermWaterVars *vars;
    EffectGroupContext context;
    float position[4];
    int count, id, allowed;
    Moby *player = g_hero.ship_moby;
    if (player && player->oclass == MOBY_CLASS_FIGHTER_JET && player->state != MOBY_FREE && player->state != MOBY_DELETED && g_hero.state.current == HERO_STATE_RIDE) return;
    vars = obj->pvars;
    if (!vars) return;
    count = 1;
    if (vars->tile_group != -1) count = g_effect_group_counts[vars->tile_group];
    count += vars->first_tile;
    context.kind = 48; context.count = count;
    context.a = &g_effect_context_a; context.b = &g_effect_context_b;
    context.items = g_effect_items; context.models = g_effect_models; context.data = g_effect_data;
    context.states = g_effect_group_counts; context.aux = g_effect_aux_buffer; context.more = g_effect_more_data;
    context.update = effect_pool_clear; context.callback = gfx_add_draw_callback_third;
    context.owner = obj;
    if (vars->is_frozen == 0 && vars->tile_group != -1) {
        if (g_sound_state.voices[vars->sound].moby != obj || g_sound_state.voices[vars->sound].state == 0)
            vars->sound = snd_start_in_slot(20, 4, obj);
    } else {
        id = vars->sound;
        if (id != -1) {
            if (g_sound_state.voices[id].moby == obj && g_sound_state.voices[id].state) snd_stop_voice(id);
        }
        vars->sound = -1;
    }
    switch (obj->state) {
    case 0:
        water_init_object_pal(&context);
        water_add_splash_entry(obj, vars->splash_height);
        if (vars->cuboid_index != -1) {
            int alpha = 255;

            obj->update_dist = alpha;
        }
        /* fall through */
    case 1:
        water_update_controller_pal(&context);
        break;
    case 2:
        water_advance_controller_state(&context);
        if (math_fabs(obj->position[2] - vars->thawed_z) <= 2 && vars->tile_group != -1)
            math_step_value_toward_target(&obj->position[2], &vars->rise_velocity, vars->thawed_z, 0.0024f, 0.0024f, 0.120000005f);
        break;
    }
    water_update_ripple_patches(&context);
    if (vars->cuboid_index != -1 && !IsPointInCuboid((char *)g_camera_l06.pos, vars->cuboid_index)) {
        allowed = 1;
        if (g_camera_l06.in_water) {
            qcopy(position, g_camera_l06.pos);
            position[2] = vars->high_z;
            if (IsPointInCuboid(position, vars->cuboid_index)) allowed = 0;
        }
        if (allowed) {
            for (id = vars->first_tile; id < context.count; ++id)
                *(short *)(context.items + id * 0x1190 + 0x1E) = 0;
        }
    }
}
