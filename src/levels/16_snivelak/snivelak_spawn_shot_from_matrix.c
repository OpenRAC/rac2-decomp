#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/snivelak_missile.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/animation.h"
#include "game/moby.h"

typedef struct { VecQuad row[4]; } SnivelakMatrix;
extern float math_interpolate_between_limits(s32, s32, float, float);
extern void vec_store_transformed_entry(void *, s32, void *, float, float);
extern void math_approach_target_with_braking(void *, float, float, float, float);
extern u8 *SpawnExplosion(void *, float, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, void *, float);
extern Vec4 g_zero_vector_l16 __attribute__((sda));
extern float g_snivelak_shot_angles __attribute__((sda));
extern float g_snivelak_shot_times __attribute__((sda));
extern float g_snivelak_shot_size_factor __attribute__((sda));

/* Creates a small shot object owned by another object, starting at the given position and facing. */
u8 *snivelak_spawn_shot_from_matrix(u8 *owner, SnivelakMatrix *matrix)
{
    Moby *obj;
    SnivelakMissileVars *state;
    u8 *pos;
    float scale;
    s32 n;
    VecQuad *dst;
    VecQuad *src;
    obj = CreateMoby(MOBY_CLASS_SNIVELAK_MISSILE);
    if (obj) {
        scale = math_interpolate_between_limits(0, 15, 0.125f, 0.3f);
        vec_store_transformed_entry(obj, 0, &g_zero_vector_l16, scale, 0.0f);
        state = obj->pvars;
        state->sound = -1;
        moby_init_child_from_parent(obj, owner);
        pos = obj->position;
        qcopy(pos, matrix->row);
        SpawnExplosion(pos, 2.0f, 0, 0, 0, 0, 20, 45, 1, 1, 0, 0, 0, 20.0f);
        dst = (VecQuad *)state;
        src = matrix->row;
        n = 3;
        do { qcopy(dst, src); src++; dst++; } while (--n >= 0);
        math_approach_target_with_braking(&state->speed, 1.0f, 1.0f,
                      g_snivelak_shot_angles * PER_SEC_SQ(1),
                      g_snivelak_shot_times * PER_SEC(1));
        if (obj->next_seq != 1) anim_start_blended(obj, 1, 0, 1);
        obj->scale = obj->pclass->scale * g_snivelak_shot_size_factor;
    }
    return obj;
}
