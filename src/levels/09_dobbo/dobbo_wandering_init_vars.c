#include "common.h"
#include "pvars/wandering.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/animation.h"

extern float g_dobbo_slow_move_speed __attribute__((sda));


/* Runs on the object's first update: copies its position into the record, rolls its size and
   timings and fills in the record's defaults. */
void dobbo_wandering_init_vars(Moby *obj)
{
    WanderingVars *rec = obj->pvars;
    float size, spin;
    int count;

    qcopy((char *)rec + 0x300, obj->position);
    size = math_random_float_range(1.0f, 1.333f);
    rec->unk_344 = size;
    obj->scale = obj->pclass->scale * size;
    rec->info.look_range = FloatToInt(15.0f);
    rec->info.look_height = FloatToInt(4.0f);
    count = 3;
    rec->reaction.behavior = count;
    rec->reaction.bounce = 0.4f;
    rec->reaction.state = 0xB;
    rec->info.aim_height = 0.333f;
    rec->info.radius = 2;
    rec->reaction.height = rec->reaction.radius = 0.2f;
    rec->info.weight = count;
    rec->move.arrive_distance = 0.05f;
    rec->move.clearance = rec->unk_344 * 0.1f;
    rec->move.max_slope = DEG(10);
    rec->move.walk_angle = DEG(30);
    rec->move.radius = rec->unk_344 * 0.3f;
    rec->move.max_step_down = rec->move.max_step_up = 0.1f;
    rec->move.flags |= 0x80;
    spin = math_random_signed_float_range(18.0f, 22.0f);
    rec->move.walk_anim = 7;
    rec->move.run_anim = 6;
    rec->move.weave_angle = spin * DEG(1);
    rec->move.weave_min_frames = 0x78;
    rec->move.weave_max_frames = 0xB4;
    rec->move.area_path = rec->path;
    rec->move.max_anim_speed = 1.75f;
    rec->move.anim_base_speed = g_dobbo_slow_move_speed * PER_SEC(1);
    rec->angle = math_random_angle();
    moby_set_state(obj, WANDERING_STANDS, WANDERING_IS_CALM);
    if (obj->next_seq != 0)
        anim_start_blended(obj, 0, 0, 0);
    obj->ray_collision = 0xC;
    obj->flags |= MOBY_IS_TARGET;
}
