#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
/* chainblade_update_chain_throw_pal, the PAL copy of chainblade_update_chain_throw: the same C, where outbound and inbound
   take 0.7142857f and 0.5555555f, the 50 Hz scale (x * 5.0f + 2.0f) * 0.16666667f is applied to outbound
   and outbound + 5.0f in the phase tests and terms, 0.2916667f becomes 0.058333337f, 1.1666667f becomes
   1.4000001f and 1.5000001f becomes 1.8000001f. */
#include "structs/moby.h"
#include "pvars/chainblade.h"
#include "structs/vector.h"

/* The trajectory table has at least the five observed entries; full extent unknown. */
extern float g_chainblade_throw_trajectory[] SDATA(D_L02_001B0190);
extern float g_chainblade_chain_offset_a __attribute__((sda));
extern float g_chainblade_chain_offset_b __attribute__((sda));
extern float g_chainblade_ground_height;
extern void chainblade_free_effect_trail(char *);
extern char *chainblade_spawn_effect_trail(void *, void *, float);
/* NOTE REVIEW: typed int/FP interleaving (AGENTS.md): each bank's order, the stack arguments and the return
 * match spawn_explosion.c. Floats-first is the order the matched callers fragment_shockwave_update.c,
 * shared/seeker_apply_projectile_hit.c, shared/apply_area_hit_or_emit_particles.c and shared/bike_animate_boost_flame_streak.c use; it puts the
 * size move ahead of the integer arguments, as retail schedules it. */
extern char *SpawnExplosion_pal(void *, float, float, int, int, int, int, int, int, int, int, int, int, char *);
extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);

/* Plays the chain throw: five links fly out along the joint and back, and a hit effect fires at the impact point. Returns 1 when the links are out and 2 when the throw is over. */
int chainblade_update_chain_throw_pal(Moby *self, int joint) {
    float origin[4] __attribute__((aligned(16)));
    float end[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float impact[4] __attribute__((aligned(16)));
    float rotation[12] __attribute__((aligned(16)));
    float matrix[16] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    ChainbladeVars *state = self->pvars;
    char **slots;
    float travel;
    float outbound;
    float inbound;
    float phase;
    float time;
    int i;
    int trajectory_offset;
    int rounded;
    int timer;
    int elapsed;
    moby_transform_joint_to_world(self, joint, (char *)origin);
    moby_transform_joint_point(self, joint, (char *)matrix);
    copy_matrix3x4(rotation, matrix);
    mat_normalize_columns(rotation);
    qcopy(direction, rotation);
    travel = (origin[2] - g_chainblade_ground_height) / FastCos(1.15f);
    FastVecScale(impact, direction, travel);
    FastVecAdd(impact, impact, origin);
    travel -= 5.3f;
    outbound = travel * PAL_TO_USA_SPEED(0.8571428f);
    inbound = travel * PAL_TO_USA_SPEED(0.6666666f);
    for (i = 0, slots = (char **)&state->links, trajectory_offset = 0; i < 5; i++, slots++, trajectory_offset += sizeof(float)) {
        if (*slots) {
            moby_copy_joint_transform_to_object(self, *slots, joint, joint != 1 ? 0 : 6);
            time = (float)state->elapsed;
            if (time < (outbound * 5.0f + 2.0f) * 0.16666667f) {
                phase = (time - (outbound * 5.0f + 2.0f) * ((4.0f - (float)i) * 0.16666667f) * 0.25f) * PAL_SPEED(PER_SEC(70));
                if (phase < 0.0f) phase = 0.0f;
            } else if (time < ((outbound + 5.0f) * 5.0f + 2.0f) * 0.16666667f) {
                phase = (outbound * 5.0f + 2.0f) * ((float)i * 0.058333337f);
                if (phase < 0.0f) phase = 0.0f;
            } else {
                phase = (outbound * 5.0f + 2.0f) * ((float)i * 0.058333337f) - (time - ((outbound + 5.0f) * 5.0f + 2.0f) * 0.16666667f) * 1.8000001f;
                if (phase < 0.0f) phase = 0.0f;
            }
            vec_scale_to_length(delta, direction, phase + *(float *)((char *)g_chainblade_throw_trajectory + trajectory_offset));
            FastVecAdd(*slots + 0x10, origin, delta);
            refresh_moby_spatial_bounds_from_basis(*slots);
            if ((void *)state->child) chainblade_free_effect_trail((void *)state->child);
            vec_scale_to_length(offset, rotation + 8, g_chainblade_chain_offset_b);
            FastVecAdd(origin, ((char *)state->links) + 0x10, offset);
            qcopy(end, ((char *)state->unk_2B0) + 0x10);
            vec_scale_to_length(offset, rotation + 4, g_chainblade_chain_offset_a);
            FastVecAdd(origin, origin, offset);
            state->child = chainblade_spawn_effect_trail(origin, end, 0.2f);
        }
    }
    timer = ++state->elapsed;
    rounded = FloatToInt(outbound);
    if (timer > FloatToInt(inbound) + rounded + 7) return 2;
    elapsed = state->elapsed;
    if (elapsed > FloatToInt(outbound) + 6) return 1;
    elapsed = state->elapsed;
    if (elapsed > FloatToInt(outbound) + 1 && state->has_hit == 0) {
        SpawnExplosion_pal(impact, 0.5f, 20.0f, 0, 25, 20, 20, 20, 45, 0, 1, 0, 0, 0);
        coll_sweep_from_object(self, impact, 0x10001, 0, 1, 0, 0.5f, (float)state->info.attack_damage[0], 1.0f);
        state->has_hit = 1;
    }
    return 0;
}
