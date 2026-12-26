#include "common.h"
#include "pvars/hopping_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/moby.h"

extern void SetDeathBits_pal(void *, int, int);
extern void part_spawn_explosion_with_sparks_pal(void *, void *, int, float, float);
extern void vec_transform_and_set_height(void *, void *, void *, int, float);
extern void part_spawn_masked_debris_pal(void *, int, void *, int, float, float, float, float);
extern s32 g_moby_list_start __attribute__((sda));
extern s32 g_hero_l12_lock_flag __attribute__((sda));

/* Plays the death blast of the hopping enemy: sound, sparks and a puff of smoke, then removes it. */
void hopping_enemy_play_death_blast_pal(Moby *obj) {
    char pos[16];
    union { VecQuad q; float f[4]; } offset;
    char dir[16];
    int color;
    if (((HoppingEnemyVars *)obj->pvars)->on_sphere)
        mat_get_euler_angles(obj->rot_rows, obj->rot);
    SetDeathBits_pal(obj, 0, 3);
    PlayMobySound(1, 0, obj);
    offset.q = 0;
    offset.f[2] = 0.75f;
    matrix_mul_vec3(pos, &offset, obj->rot_rows);
    FastVecAdd(pos, pos, obj->position);
    part_spawn_explosion_with_sparks_pal(obj, pos, -1, 0.3330000042915344f, 0.0f);
    FastVecSub(dir, obj->position, g_hero.motion.pos);
    vec_transform_and_set_height(obj, dir, dir, 0, 0.0f);
    vec_scale_to_length(dir, dir, 0.120000005f);
    color = g_hero_l12_lock_flag ? math_random_int_below(0xFF) : 0xFF;
    part_spawn_masked_debris_pal(obj, color & 0x1F, dir, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
    DeleteMoby(obj);
}


