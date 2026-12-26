#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
typedef int TI128 __attribute__((mode(TI)));
extern f32 math_random_signed_float_range(f32 low, f32 high);
extern f32 g_default_effect_vector[] __attribute__((sda));
typedef struct {
    TI128 position;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
} State;
extern int part_alloc_effect_slot(void *obj, f32 x, f32 y, f32 z, void *src);
extern void FastVecCross(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void gravity_get_up_direction(void *, void *, int);
extern void vec_scale_to_length(void *, void *, float);
typedef int L_34730TI __attribute__((mode(TI)));
extern L_34730TI hero_copy_vector_to_out(int, L_34730TI *);
typedef int TI __attribute__((mode(TI)));
extern TI hero_copy_vector_to_out(int, TI *);

/* Spawns a directed projectile moby (class 0xEAA) at the position, aimed along the direction, and
 * returns it (PAL version). */
char *moby_spawn_directed_pal(void *owner, void *position, void *direction)
{
    TI128 view_dir;
    TI128 unit_dir;
    Moby *object;
    State *state;
    int effect_slot;

    gravity_get_up_direction(position, &view_dir, 1);
    object = CreateMoby(0xEAA);
    if (object != 0) {
        state = object->pvars;
        state->f10 = 0x43;
        object->update_dist = 0xFF;
        object->draw_dist = 0xFF;
        object->state = 0;
        qcopy(object->position, position);
        qcopy(state, direction);
        state->f18 = 0;
        state->f14 = 0;
        vec_scale_to_length(&unit_dir, direction, 1.0f);
        qcopy(object->rot_rows, &unit_dir);
        FastVecCross(object->rot_rows[1], object->rot_rows, &view_dir);
        vec_scale_to_length(object->rot_rows[1], object->rot_rows[1], 1.0f);
        FastVecCross(object->rot_rows[2], object->rot_rows[1], object->rot_rows);
        object->rot_rows[0][3] = object->rot_rows[1][3] = object->rot_rows[2][3] = 0.0f;
        effect_slot = part_alloc_effect_slot(object, 1.0f, 1.0f, 1.0f, 0);
        state->f1C = effect_slot;
        state->f20 = (int)owner;
    }
    return object;
}

