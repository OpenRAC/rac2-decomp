#include "common.h"
#include "pvars/siberius_entity_actions.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int fast_dec_word_timer(char *);
extern void value_set_and_smooth_pal(char *, char *, int, int, float);
extern int g_cutscene_l07_active_flag;
extern void RideMobyBelow(char *);
extern void group_sync_counter(char *, char *);
extern void FastVecSub(void *, void *, void *);
extern float FastAddRotations(float, float);
extern void enemy_attach_turn_child_parts_pal(char *, char *, int, void *, float);

/* Clear the two resource slots, step the state counter, refresh the object's
   transform and hand the entity to the shared launcher. */
void entity_finish_update_pal(Moby *moby)
{
    SiberiusEntityActionsVars *vars;
    char *src_pos;
    char *dst_pos;
    VecQuad delta;
    unsigned short frame_count;
    float angle;

    vars = moby->pvars;
    fast_dec_word_timer(&vars->call_delay);
    fast_dec_word_timer(&vars->timer_348);
    frame_count = moby->state_time;
    if (frame_count <= 0xFFFE)
        moby->state_time = frame_count + 1;
    group_sync_counter(moby, &vars->group_glow_time);
    src_pos = moby->position;
    dst_pos = vars->vec_2E0;
    FastVecSub(&delta, src_pos, dst_pos);
    *(VecQuad *)dst_pos = *(VecQuad *)src_pos;
    if (g_cutscene_l07_active_flag != 0)
        RideMobyBelow(moby);
    if (moby->behavior == 2) {
        angle = FastAddRotations(vars->smoothed_angle, 0.25132746f);
        vars->smoothed_angle = angle;
        enemy_attach_turn_child_parts_pal(moby, &vars->first_blade, 1, &delta, angle);
    } else {
        angle = FastAddRotations(vars->smoothed_angle, 0.013962637f);
        vars->smoothed_angle = angle;
        enemy_attach_turn_child_parts_pal(moby, &vars->first_blade, 0, &delta, angle);
    }
    value_set_and_smooth_pal(moby, &vars->joint7_turn, 7, 1, 2.5f);
}
