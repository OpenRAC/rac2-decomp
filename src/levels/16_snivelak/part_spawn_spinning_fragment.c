#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/fragment_shockwave.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"


/* Creates a spinning fragment and initializes its lifetime and velocity. */
char *part_spawn_spinning_fragment(s32 owner, char *position, char *velocity, s32 kind, f32 speed, f32 life) {
    Moby *obj = CreateMoby(MOBY_CLASS_FRAGMENT_SHOCKWAVE);
    FragmentShockwaveVars *st;
    if (obj) {
        moby_init_child_from_parent(obj, owner);
        vec_copy(obj->position, position);
        vec_random_direction(obj->rot, -PI, PI);
        euler_rotation_basis(obj->rot_rows, obj->rot);
        st = obj->pvars;
        obj->flags |= MOBY_OWN_MATRIX;
        vec_random_direction(st->side, 1.0f, 1.0f);
        vec_set_direction_with_complement(st->side, st->side, math_random_signed_float_range(180.0f, 360.0f) * DEG(1));
        vec_copy(st->velocity, velocity);
        st->speed = speed;
        st->kind = kind;
        st->life = life;
        obj->scale = obj->pclass->scale * 0.2f;
        moby_set_light_color(obj, 0x800000C0);
        moby_set_state(obj, 0, -1);
    }
    return obj;
}
