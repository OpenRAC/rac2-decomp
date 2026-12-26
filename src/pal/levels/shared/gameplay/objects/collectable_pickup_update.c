#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct CollectablePickupVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 timer;
    /* 0x0C */ f32 unk_0C;
} CollectablePickupVars;

extern u8 g_map_visited_flags[] __attribute__((sda));
extern u8 g_progress_flag __attribute__((sda));
extern int g_game_l06_frame_counter __attribute__((sda));
extern void moby_set_state(void *, int, int);
extern float vec_distance_xy(void *, void *);
extern float FastVecLength(void *);
extern void moby_mark_flag_and_append_to_list(int);
extern float ApproachValue(float *, float, float);
extern void gfx_add_draw_callback_first(void *, void *);
extern void hud_show_pickup_notice(void);
extern int fast_dec_word_timer(int *);
extern void DeleteMoby(void *);
extern void vec_scale_to_length(void *, void *, float);
extern float math_fabs(float);

/* Updates a collectable pickup: it waits for the hero to touch it, gives the item, then shrinks and fades away (PAL: shorter timings). */
void collectable_pickup_update_pal(Moby *moby)
{
    CollectablePickupVars *vars = moby->pvars;
    float scale, inverse;
    switch ((u8)moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        if (!g_map_visited_flags[*(int *)vars]) moby_set_state(moby, 1, -1);
        else DeleteMoby(moby);
        break;
    case 1:
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 2.0f &&
            math_fabs(moby->position[2] - g_hero.motion.pos[2]) < 2.0f) {
            moby_mark_flag_and_append_to_list(*(int *)vars);
            moby_set_state(moby, 2, -1);
            moby->flags |= MOBY_OWN_MATRIX;
            vars->timer = 150;
        }
        if (*(int *)vars == 24 && g_progress_flag) {
            moby_mark_flag_and_append_to_list(24);
            moby_set_state(moby, 2, -1);
            moby->flags |= MOBY_OWN_MATRIX;
            vars->timer = 150;
        }
        break;
    case 2:
        if ((moby->flags ^ 1) & 1) {
            scale = FastVecLength(moby->rot_rows);
            ApproachValue(&scale, 0, 0.080000006f);
            inverse = 2.0f - scale;
            vec_scale_to_length(moby->rot_rows, moby->rot_rows, scale);
            vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], scale);
            vec_scale_to_length(moby->rot_rows[2], moby->rot_rows[2], inverse);
            if (scale <= 0) {
                moby->in_view = 0;
                moby->flags |= MOBY_HIDDEN;
            }
        }
        gfx_add_draw_callback_first(hud_show_pickup_notice, moby);
        if ((g_game_l06_frame_counter ^ 1) & 1) (vars->unk_04)++;
        if (fast_dec_word_timer((int *)&vars->timer)) {
            ApproachValue(&vars->unk_0C, 0, 0.060000002f);
            if (vars->unk_0C <= 0) DeleteMoby(moby);
        } else {
            ApproachValue(&vars->unk_0C, 1, 0.060000002f);
        }
        break;
    }
}
