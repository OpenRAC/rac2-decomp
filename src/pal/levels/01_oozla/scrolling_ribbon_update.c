#include "include_asm.h"

#include "common.h"
#include "pvars/scrolling_ribbon.h"
#include "structs/moby.h"

extern void vec_scale_to_length(void *, void *, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern float FastCos(float);
extern int fast_dec_word_timer(void *);
extern void moby_set_byte_on_group(int, int);
extern void gfx_free_point_light(int);
typedef struct { char pad[0x30]; float position[4]; char rest[0x40]; } Path;
extern Path *g_swamp_patrol_positions;
extern char g_dynamic_light_table[];
extern float fast_vec_dist(void *);
extern void moby_set_state(void *, int, int);
extern int fast_bsphere_check(void *, float);
extern int part_l00_alloc_effect_slot_2(void *, float, float, float, float, float);
extern void gfx_add_draw_callback_first(void *, void *);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern void DrawFiveLayerScrollingRibbons(void *);

/* Updates the scrolling ribbon moby. It fades in, stays for a while, fades out, and lights up its surroundings while it is visible (PAL). */
void scrolling_ribbon_update_pal(Moby *moby)
{
    float vec[4];
    ScrollingRibbonVars *vars = moby->pvars;
    float blend = 0.0f;
    switch (moby->state) {
    case 0:
        vars->light = -1;
        vars->ride.flags |= 4;
        vars->blend = 0.0f;
        vars->timer = 0;
        vars->unk_74 = 0.0f;
        moby->collision = 0;
        qcopy(vars->last_position, moby->position);
        vars->goal_distance = fast_vec_dist(g_swamp_patrol_positions[vars->goal_index].position);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby->command) {
            moby->collision = moby->pclass->collision;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        vars->blend += 1.0f / vars->fade_frames;
        if (vars->blend > 1.0f) vars->blend = 1.0f;
        else if (vars->blend < 0.0f) vars->blend = 0.0f;
        blend = (1.0f - FastCos(vars->blend * 3.1415927f)) * 0.5f;
        if (vars->goal_index == -1) {
            vec_scale_to_length(vec, moby->rot_rows, blend * 10.0f);
            FastVecSub(moby->position, vars->last_position, vec);
        } else {
            FastVecSub(vec, g_swamp_patrol_positions[vars->goal_index].position, vars->last_position);
            vec_scale_to_length(vec, vec, vars->goal_distance * blend);
            FastVecAdd(moby->position, vars->last_position, vec);
        }
        if (vars->blend >= 1.0f) {
            vars->timer = vars->start_timer;
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        blend = 1.0f;
        if (fast_dec_word_timer(&vars->timer)) moby_set_state(moby, 4, -1);
        break;
    case 4:
        vars->blend -= 1.0f / vars->fade_frames;
        if (vars->blend > 1.0f) vars->blend = 1.0f;
        else if (vars->blend < 0.0f) vars->blend = 0.0f;
        blend = (1.0f - FastCos(vars->blend * 3.1415927f)) * 0.5f;
        if (vars->goal_index == -1) {
            vec_scale_to_length(vec, moby->rot_rows, blend * 10.0f);
            FastVecSub(moby->position, vars->last_position, vec);
        } else {
            FastVecSub(vec, g_swamp_patrol_positions[vars->goal_index].position, vars->last_position);
            vec_scale_to_length(vec, vec, vars->goal_distance * blend);
            FastVecAdd(moby->position, vars->last_position, vec);
        }
        if (vars->blend <= 0.0f) {
            moby->collision = 0;
            moby_set_byte_on_group(moby->group, 0);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    moby->command = 0;
    if ((unsigned int)(moby->state - 2) < 3) {
        gfx_add_draw_callback_first(DrawFiveLayerScrollingRibbons, moby);
        vec_scale_to_length(vec, moby->rot_rows, vars->speed * ((float)vars->frames * 0.020000001f));
        mat_combine_and_store(&vars->ride, vec, moby->rot, moby->rot);
    }
    qcopy(vec, moby->position);
    vec[3] = 10.0f;
    if (moby->state >= 2 && (moby->in_view || fast_bsphere_check(vec, 255.0f) != -1)) {
        if (vars->light == -1) {
            vars->light = part_l00_alloc_effect_slot_2(vars->last_position, 10.0f, 0.0f, blend * 0.8f, blend * 0.9f, blend * 1.1f);
        } else {
            char *light = g_dynamic_light_table + vars->light * 32;
            *(float *)(light + 0) = blend * 0.8f;
            *(float *)(light + 4) = blend * 0.9f;
            *(float *)(light + 8) = blend * 1.1f;
        }
    } else if (vars->light != -1) {
        gfx_free_point_light(vars->light);
        vars->light = -1;
    }
}
