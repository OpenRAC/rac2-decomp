#include "common.h"
#include "structs/collision.h"
#include "pvars/sheep_shot.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/render.h"

extern void sheep_shot_resolve_hit_pal(char *arg, void *p);

/* Per-frame update of a flying shot: it moves along its velocity until a timer ends, then removes itself. (PAL: 50 Hz timings) */
void flying_shot_update_l00_pal(Moby *arg)
{
    SheepShotVars *o = arg->pvars;
    unsigned char state = arg->state;
    VecQuad tmp;
    char *p;

    switch (state) {
    case 0:
        arg->state = 1;
    case 1:
        p = arg->position;
        vec_copy(&tmp, p);
        FastVecAdd(p, o, p);
        vec_transform_or_copy(p, p);
        part_steer_effect_direction(o->effect_slot, o, 0);
        sheep_shot_resolve_hit_pal(arg, &tmp);
        if (fast_dec_word_timer((char *)o + 0x10) != 0)
            arg->state = 2;
        break;
    case 2:
        effect_slot_free(o->effect_slot);
        DeleteMoby(arg);
        return;
    default:
        break;
    }
    gfx_register_overlay_draw_callback(smoky_spark_effect_update, arg);
}
