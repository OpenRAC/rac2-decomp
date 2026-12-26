#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SiberiusEntityFinishVars {
    /* 0x00 */ u8 pad_00[0x2DC];
    /* 0x2DC */ f32 smoothed_angle;
} SiberiusEntityFinishVars;

typedef int TI128 __attribute__((mode(TI)));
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
    SiberiusEntityFinishVars *vars;
    char *src_pos;
    char *dst_pos;
    TI128 delta;
    unsigned short frame_count;
    float angle;

    vars = moby->pvars;
    fast_dec_word_timer((char *)vars + 0x344);
    fast_dec_word_timer((char *)vars + 0x348);
    frame_count = moby->state_time;
    if (frame_count <= 0xFFFE)
        moby->state_time = frame_count + 1;
    group_sync_counter(moby, (char *)vars + 0x340);
    src_pos = moby->position;
    dst_pos = (char *)vars + 0x2E0;
    FastVecSub(&delta, src_pos, dst_pos);
    *(TI128 *)dst_pos = *(TI128 *)src_pos;
    if (g_cutscene_l07_active_flag != 0)
        RideMobyBelow(moby);
    if (moby->behavior == 2) {
        angle = FastAddRotations(vars->smoothed_angle, 0.25132746f);
        vars->smoothed_angle = angle;
        enemy_attach_turn_child_parts_pal(moby, (char *)vars + 0x330, 1, &delta, angle);
    } else {
        angle = FastAddRotations(vars->smoothed_angle, 0.013962637f);
        vars->smoothed_angle = angle;
        enemy_attach_turn_child_parts_pal(moby, (char *)vars + 0x330, 0, &delta, angle);
    }
    value_set_and_smooth_pal(moby, (char *)vars + 0x230, 7, 1, 2.5f);
}
