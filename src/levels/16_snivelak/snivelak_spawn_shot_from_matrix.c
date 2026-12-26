#include "common.h"
#include "pvars/snivelak_missile.h"
#include "structs/moby.h"
#include "structs/vector.h"
typedef struct { VecQuad row[4]; } SnivelakMatrix;
extern void anim_start_blended(void *, s32, s32, s32);
extern float math_interpolate_between_limits(s32, s32, float, float);
extern void vec_store_transformed_entry(void *, s32, float, float, void *);
extern void moby_init_child_from_parent(void *, void *);
extern void math_approach_target_with_braking(void *, float, float, float, float);
extern u8 *SpawnExplosion(void *, s32, s32, s32, s32, s32, s32, s32, float, float,
                          s32, s32, s32, void *);
extern u8 g_particle_template[] __attribute__((sda));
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
    obj = CreateMoby(0xF4E);
    if (obj) {
        scale = math_interpolate_between_limits(0, 15, 0.125f, 0.3f);
        vec_store_transformed_entry(obj, 0, scale, 0.0f, g_particle_template);
        state = obj->pvars;
        state->unk_68 = -1;
        moby_init_child_from_parent(obj, owner);
        pos = obj->position;
        qcopy(pos, matrix->row);
        SpawnExplosion(pos, 0, 0, 0, 0, 20, 45, 1, 2.0f, 20.0f, 1, 0, 0, 0);
        dst = (VecQuad *)state;
        src = matrix->row;
        n = 3;
        do { qcopy(dst, src); src++; dst++; } while (--n >= 0);
        math_approach_target_with_braking((u8 *)state + 0x50, 1.0f, 1.0f,
                      g_snivelak_shot_angles * 0.00027777778f,
                      g_snivelak_shot_times * 0.016666668f);
        if (obj->next_seq != 1) anim_start_blended(obj, 1, 0, 1);
        obj->scale = obj->pclass->scale * g_snivelak_shot_size_factor;
    }
    return obj;
}
