#include "common.h"
#include "structs/water_pool.h"
#include "structs/moby.h"


/* caches the table slot the moby's vars selects, then clears the flag at the head of its
   sub-moby */
void water_select_table_slot(Moby *moby, WaterModel *models, s32 *words)
{
    WaterControl *vars = moby->pvars;

    if (vars->is_frozen == 0)
        *(s32 **)&moby->collision = &words[models[vars->model].offsets[0]];
    else
        *(s32 **)&moby->collision = &words[models[vars->model].offsets[1]];
    moby->pclass->collision = 0;
}
