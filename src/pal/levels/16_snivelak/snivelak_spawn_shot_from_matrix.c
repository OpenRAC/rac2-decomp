#include "common.h"
#include "pal_units.h"
#include "game/moby.h"


#include "moby_classes.h"
#include "pvars/snivelak_missile.h"
#include "structs/moby.h"
#include "structs/vector.h"
typedef struct { VecQuad row[4]; } SnivelakMatrix;
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern float math_interpolate_between_limits(s32, s32, float, float);
extern void vec_store_transformed_entry(void *, s32, float, float, void *);
extern void math_approach_target_with_braking(void *, float, float, float, float);
extern u8 *SpawnExplosion_pal(void *, s32, s32, s32, s32, s32, s32, s32, float, float,
                          s32, s32, s32, void *);
extern Vec4 g_zero_vector_l16 __attribute__((sda));
extern float g_snivelak_shot_angles __attribute__((sda));
extern float g_snivelak_shot_times __attribute__((sda));
extern float g_snivelak_shot_size_factor __attribute__((sda));

/* Creates a small shot object owned by another object, starting at the given position and facing (PAL: 50 Hz rates). */
u8 *snivelak_spawn_shot_from_matrix_pal(u8 *owner, SnivelakMatrix *matrix)
{
    Moby *shot;
    SnivelakMissileVars *state;
    u8 *shot_pos;
    float scale;
    s32 count;
    VecQuad *dest;
    VecQuad *source;
    shot = CreateMoby(MOBY_CLASS_SNIVELAK_MISSILE);
    if (shot) {
        scale = math_interpolate_between_limits(0, 15, 0.125f, 0.3f);
        vec_store_transformed_entry(shot, 0, scale, 0.0f, &g_zero_vector_l16);
        state = shot->pvars;
        state->sound = -1;
        moby_init_child_from_parent(shot, owner);
        shot_pos = shot->position;
        qcopy(shot_pos, matrix->row);
        SpawnExplosion_pal(shot_pos, 0, 0, 0, 0, 20, 45, 1, 2.0f, 20.0f, 1, 0, 0, 0);
        dest = (VecQuad *)state;
        source = matrix->row;
        count = 3;
        do { qcopy(dest, source); source++; dest++; } while (--count >= 0);
        math_approach_target_with_braking(&state->speed, 1.0f, 1.0f,
                      g_snivelak_shot_angles * PAL_ACCEL(PER_SEC_SQ(1)),
                      g_snivelak_shot_times * PAL_SPEED(PER_SEC(1)));
        if (shot->next_seq != 1) anim_start_blended_pal(shot, 1, 0, 1);
        shot->scale = shot->pclass->scale * g_snivelak_shot_size_factor;
    }
    return shot;
}
