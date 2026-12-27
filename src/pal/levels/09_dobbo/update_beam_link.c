#include "common.h"
#include "structs/collision.h"
#include "structs/level_chunks.h"
#include "units.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "moby_classes.h"
#include "structs/level_floors.h"

#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby.h"
extern void anim_start_blended_pal(unsigned char *, int, int, int);
extern float g_beam_angle_min __attribute__((sda)), g_beam_angle_max __attribute__((sda));
extern float g_beam_blend_rate __attribute__((sda)), g_beam_l09_scale_factor __attribute__((sda));
extern float g_beam_scale_multiplier __attribute__((sda));
extern int g_beam_alpha_min __attribute__((sda)), g_beam_alpha_max __attribute__((sda));
extern unsigned char g_beam_alpha_step __attribute__((sda));
extern char g_normalize_length_vec_l09[] MACRO_ADDR;
extern CollisionHit g_collision_hit_l09 NOT_SDA;
extern int ReleaseRecordSlot(void *);
extern int UpdateBeamLinkRecord(void *, void *);
extern void moby_blend_pos_toward_target(unsigned char *, float);
extern void moby_rescale_vector(unsigned char *);
extern int coll_cast_object_line(void *, void *, void *, int, int, int, int, float, float);
extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);
typedef struct {
    float direction[4];
    float velocity[4];
    Moby *owner;
    Moby *partner;
    float radius;
    float f2c;
    int timer;
    float max_distance;
    float duration_f;
    int hit_timer;
} DobboLinkState;
extern LevelChunks g_level_chunks_l09;

/* Steps a beam link (class 0xD09) once per frame: spins it, runs its state (ramp up, hold, fade
   out and destroy once its owner is gone, too far or past the level limits), damages what the
   beam touches near the player and passes the link's basis to UpdateBeamLinkRecord. */
void UpdateBeamLink_pal(Moby *moby)
{
    DobboLinkState *state;
    Moby *owner;
    Vec4 ray_start, ray_end, basis[4];
    float distance;
    int hit;

    if (g_level_chunks_l09.count) {
        if (moby->position[2] < g_level_chunks_l09.plane_points[0][2] && g_level_chunks_l09.current == 1)
            goto destroy;
        if (g_level_chunks_l09.plane_points[0][2] < moby->position[2] && !g_level_chunks_l09.current)
            goto destroy;
        if (g_level_chunks_l09.count == 2) {
            if (g_level_chunks_l09.plane_points[1][2] < moby->position[2] && g_level_chunks_l09.current == 1)
                goto destroy;
            if (moby->position[2] < g_level_chunks_l09.plane_points[1][2] && g_level_chunks_l09.current == 2)
                goto destroy;
        }
    }
    state = moby->pvars;
    /* each axis draws its own random turn */
    moby->rot[0] = FastAddRotations(moby->rot[0],
        math_random_float_range(g_beam_angle_min * DEG(1), g_beam_angle_max * DEG(1)));
    moby->rot[1] = FastAddRotations(moby->rot[1],
        math_random_float_range(g_beam_angle_min * DEG(1), g_beam_angle_max * DEG(1)));
    moby->rot[2] = FastAddRotations(moby->rot[2],
        math_random_float_range(g_beam_angle_min * DEG(1), g_beam_angle_max * DEG(1)));
    switch (moby->state) {
    case 0:
        moby_set_state((unsigned char *)moby, 1, -1);
        break;
    case 1:
        if (moby->anim_flags & 2) {
            if (moby->next_seq != 1)
                anim_start_blended_pal((unsigned char *)moby, 1, 0, 10);
            moby->anim_speed = 2;
        }
        moby_blend_pos_toward_target((unsigned char *)moby,
            g_beam_l09_scale_factor * math_square(1.0f - IntToFloat(state->timer) / state->duration_f));
        if (fast_dec_word_timer((char *)&state->timer))
            moby_set_state((unsigned char *)moby, 2, -1);
        if (!state->owner || state->owner->state == MOBY_FREE || state->owner->state == MOBY_DELETED)
            moby_set_state((unsigned char *)moby, 3, -1);
        break;
    case 2:
    case 3:
        if (moby->anim_flags & 2) {
            if (moby->next_seq != 1)
                anim_start_blended_pal((unsigned char *)moby, 1, 0, 10);
            moby->anim_speed = 2;
        }
        moby_blend_pos_toward_target((unsigned char *)moby, g_beam_blend_rate);
        moby_rescale_vector((unsigned char *)moby);
        owner = state->owner;
        if (state->max_distance < vec_distance_xy(moby->position, owner->position) || !state->owner ||
            state->owner->state == MOBY_FREE || state->owner->state == MOBY_DELETED)
            moby_set_state((unsigned char *)moby, 3, -1);
        if (moby->state == 3) {
            if (moby->alpha < g_beam_alpha_min) {
            destroy:
                ReleaseRecordSlot(moby);
                DeleteMoby(moby);
                return;
            }
            moby->scale *= g_beam_scale_multiplier;
            moby->alpha -= g_beam_alpha_min;
        }
        break;
    }
    distance = vec_distance_xy(moby->position, g_hero.motion.pos);
    if (distance < state->radius * 2 + 1) {
        owner = state->owner;
        if (owner && owner->oclass == MOBY_CLASS_BEAM_LINK_EMITTER && owner->state != MOBY_FREE && owner->state != MOBY_DELETED) {
            Moby *partner = state->partner;
            if (partner && partner->oclass == MOBY_CLASS_BEAM_LINK && partner->state != MOBY_FREE && partner->state != MOBY_DELETED) {
                hit = 0;
                if (moby->command == 1 && owner->pvars) {
                    qcopy(&ray_start, moby->position);
                    qcopy(&ray_end, partner->position);
                    vec_add_random_offset(&ray_start, 0.1f);
                    vec_add_random_offset(&ray_end, 0.1f);
                    if (coll_cast_object_line(state->owner, &ray_start, &ray_end, 0x210001, 0, 1, 0,
                                          state->f2c, 1)) {
                        if ((Moby *)g_collision_hit_l09.moby == g_hero.moby)
                            hit = 1;
                    }
                }
                if (!math_random_int_below(4) && distance < 2 &&
                    coll_sweep_from_object(state->owner, moby->position, 0x210001, 0, 1, 0,
                                  moby->scale * 0.4f / ((MobyClass *)moby->pclass)->scale, state->f2c, 1)) {
                    if ((Moby *)g_collision_hit_l09.moby == g_hero.moby)
                        hit = 1;
                }
                if (fast_dec_word_timer((char *)&state->hit_timer) && hit)
                    state->hit_timer = 50;
            }
        }
    }
    if (moby->state != 3) {
        moby->alpha += g_beam_alpha_step;
        if (moby->alpha > g_beam_alpha_max)
            moby->alpha = g_beam_alpha_max;
    }
    if (moby->command == 1) {
        Moby *partner = state->partner;
        if (partner && partner->state != MOBY_FREE && partner->state != MOBY_DELETED) {
            FastVecSub(basis[0].f, partner->position, moby->position);
            vec_scale_to_length(basis, basis, 1);
            qcopy(&basis[2], g_normalize_length_vec_l09);
            FastVecCross(&basis[2], basis, &basis[1]);
            qcopy(&basis[3], moby->position);
            UpdateBeamLinkRecord(moby, basis);
        }
    }
}
