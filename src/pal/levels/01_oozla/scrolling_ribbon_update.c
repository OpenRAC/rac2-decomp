#include "include_asm.h"

#include "common.h"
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
    char *vars = moby->pvars;
    float blend = 0.0f;
    switch (moby->state) {
    case 0:
        *(int *)(vars + 0x90) = -1;
        *(int *)(vars + 0x5C) |= 4;
        *(float *)(vars + 0x70) = 0.0f;
        *(int *)(vars + 0x6C) = 0;
        *(float *)(vars + 0x74) = 0.0f;
        moby->collision = 0;
        qcopy(vars + 0x80, moby->position);
        *(float *)(vars + 0x98) = fast_vec_dist(g_swamp_patrol_positions[*(int *)(vars + 0x94)].position);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby->unk_BC) {
            moby->collision = *(int *)(moby->pclass + 0x10);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        *(float *)(vars + 0x70) += 1.0f / *(float *)(vars + 0x60);
        if (*(float *)(vars + 0x70) > 1.0f) *(float *)(vars + 0x70) = 1.0f;
        else if (*(float *)(vars + 0x70) < 0.0f) *(float *)(vars + 0x70) = 0.0f;
        blend = (1.0f - FastCos(*(float *)(vars + 0x70) * 3.1415927f)) * 0.5f;
        if (*(int *)(vars + 0x94) == -1) {
            vec_scale_to_length(vec, moby->rot_rows, blend * 10.0f);
            FastVecSub(moby->position, vars + 0x80, vec);
        } else {
            FastVecSub(vec, g_swamp_patrol_positions[*(int *)(vars + 0x94)].position, vars + 0x80);
            vec_scale_to_length(vec, vec, *(float *)(vars + 0x98) * blend);
            FastVecAdd(moby->position, vars + 0x80, vec);
        }
        if (*(float *)(vars + 0x70) >= 1.0f) {
            *(int *)(vars + 0x6C) = *(int *)(vars + 0x64);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        blend = 1.0f;
        if (fast_dec_word_timer(vars + 0x6C)) moby_set_state(moby, 4, -1);
        break;
    case 4:
        *(float *)(vars + 0x70) -= 1.0f / *(float *)(vars + 0x60);
        if (*(float *)(vars + 0x70) > 1.0f) *(float *)(vars + 0x70) = 1.0f;
        else if (*(float *)(vars + 0x70) < 0.0f) *(float *)(vars + 0x70) = 0.0f;
        blend = (1.0f - FastCos(*(float *)(vars + 0x70) * 3.1415927f)) * 0.5f;
        if (*(int *)(vars + 0x94) == -1) {
            vec_scale_to_length(vec, moby->rot_rows, blend * 10.0f);
            FastVecSub(moby->position, vars + 0x80, vec);
        } else {
            FastVecSub(vec, g_swamp_patrol_positions[*(int *)(vars + 0x94)].position, vars + 0x80);
            vec_scale_to_length(vec, vec, *(float *)(vars + 0x98) * blend);
            FastVecAdd(moby->position, vars + 0x80, vec);
        }
        if (*(float *)(vars + 0x70) <= 0.0f) {
            moby->collision = 0;
            moby_set_byte_on_group(moby->group, 0);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    moby->unk_BC = 0;
    if ((unsigned int)(moby->state - 2) < 3) {
        gfx_add_draw_callback_first(DrawFiveLayerScrollingRibbons, moby);
        vec_scale_to_length(vec, moby->rot_rows, *(float *)(vars + 0x68) * ((float)*(int *)(vars + 0x7C) * 0.020000001f));
        mat_combine_and_store(vars + 0x20, vec, moby->rot, moby->rot);
    }
    qcopy(vec, moby->position);
    vec[3] = 10.0f;
    if (moby->state >= 2 && (moby->in_view || fast_bsphere_check(vec, 255.0f) != -1)) {
        if (*(int *)(vars + 0x90) == -1) {
            *(int *)(vars + 0x90) = part_l00_alloc_effect_slot_2(vars + 0x80, 10.0f, 0.0f, blend * 0.8f, blend * 0.9f, blend * 1.1f);
        } else {
            char *light = g_dynamic_light_table + *(int *)(vars + 0x90) * 32;
            *(float *)(light + 0) = blend * 0.8f;
            *(float *)(light + 4) = blend * 0.9f;
            *(float *)(light + 8) = blend * 1.1f;
        }
    } else if (*(int *)(vars + 0x90) != -1) {
        gfx_free_point_light(*(int *)(vars + 0x90));
        *(int *)(vars + 0x90) = -1;
    }
}
