#include "common.h"
#include "pvars/sheep_shot.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void FastVecAdd(char *a, int *b, char *c);
extern void vec_transform_or_copy(char *a, char *b);
extern void part_steer_effect_direction(int a, int *b, int c);
extern int fast_dec_word_timer(char *a);
extern void ref_L00_00403D58_00(void (*f)(char *), char *arg);
extern void smoky_spark_effect_update(char *arg);
extern void sheep_shot_resolve_hit_pal(char *arg, void *p);
extern void table_clear_entry_flag(int a);
extern void DeleteMoby(char *arg);
extern void DeleteMoby(char *arg);
extern VecQuad g_hero_l00_position;

/* Per-frame update of a flying shot: it moves along its velocity until a timer ends, then removes itself. (PAL: 50 Hz timings) */
void flying_l00_shot_update_pal(Moby *moby)
{
    SheepShotVars *vars = moby->pvars;
    unsigned char state = moby->state;
    VecQuad old_position;
    char *position;

    switch (state) {
    case 0:
        moby->state = 1;
    case 1:
        position = moby->position;
        *(VecQuad *)&old_position = *(VecQuad *)position;
        FastVecAdd(position, vars, position);
        vec_transform_or_copy(position, position);
        part_steer_effect_direction(vars->effect_slot, vars, 0);
        sheep_shot_resolve_hit_pal(moby, &old_position);
        if (fast_dec_word_timer((char *)vars + 0x10) != 0)
            moby->state = 2;
        break;
    case 2:
        table_clear_entry_flag(vars->effect_slot);
        DeleteMoby(moby);
        return;
    default:
        break;
    }
    ref_L00_00403D58_00(smoky_spark_effect_update, moby);
}
