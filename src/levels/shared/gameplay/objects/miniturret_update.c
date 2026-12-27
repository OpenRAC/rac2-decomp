#include "common.h"
#include "enums/hero_state.h"
#include "structs/hero.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/miniturret.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/weapons.h"
#include "globals/miniturret_projectile_pool.h"
#include "globals/hero_state_block_data.h"

typedef union { VecQuad quad; struct { float x, y, z, w; } v; } ProjectileVector;
typedef struct {
    ProjectileVector previous, position, velocity;
    unsigned char *hitObject;
    int *excluded;
    int mode;
    float radius, response, friction;
    int flags0, flags1, enabled, surface, active;
    float tolerance;
} ProjectileQuery;
extern int g_megaturret_slot_counter_l03 __attribute__((sda));
extern float g_miniturret_move_speed __attribute__((sda));
extern float g_miniturret_query_response __attribute__((sda));
extern void *g_ripple_surfaces_l03 __attribute__((sda));
extern int g_ripple_surface_count_l03[] __attribute__((sda));
extern unsigned char *g_turret_target_moby_l03[] __attribute__((sda));
extern MiniturretProjectilePool g_miniturret_projectile_pool __attribute__((nosda));
extern unsigned char *g_miniturret_owner_table_2_l03[] __attribute__((nosda));
extern Vec3f g_miniturret_projectile_offsets[] __attribute__((nosda));
typedef void (*ProjectileDrawCallback)(void *);

/* Updates the Miniturret moby (class 4966): moves it, bounces it off what it hits, sticks it to surfaces and blows it up. */
void miniturret_update(Moby *object) {
    MiniturretVars *state = object->pvars;
    unsigned char *attached, *created;
    ProjectileVector oldPosition;
    int excluded[2];
    ProjectileVector normal, forward, quaternion, cross;
    float matrix[12];
    ProjectileQuery query;
    ProjectileVector relative;
    float inverse[16];
    float halfAngle;
    int collision, response, index;
    switch (object->state) {
    case 0:
        object->state = MINITURRET_IS_THROWN;
        { int counter = g_megaturret_slot_counter_l03;
        state->counter = counter;
        g_megaturret_slot_counter_l03 = (counter + 1) % 100; }
        object->collision = 0;
    case MINITURRET_IS_THROWN:
        moby_get_facing_direction(object->position, &normal);
        vec_scale_to_length(&forward, object->rot_rows[2], 1.0f);
        FastVecCross(&cross, &forward, &normal);
        halfAngle = FastVecDot(&forward, &normal) * 0.5f;
        FastVecScale(&quaternion, &cross, FastSin(halfAngle));
        quaternion.v.w = FastCos(halfAngle);
        quaternion_to_rotation_basis(&quaternion, matrix);
        multiply_matrix3x3(object->rot_rows, matrix, object->rot_rows);
        qcopy(&oldPosition, object->position);
        FastVecAdd(object->position, object->position, state);
        part_steer_effect_direction((signed char)state->effect_slot, state, 0);
        vec_add_object_direction_scaled(object->position, state, g_miniturret_move_speed * PER_SEC_SQ(1));
        vec_transform_or_copy(object->position, object->position);
        excluded[0] = 0;
        excluded[1] = 0xC5A; /* Miniturret Glove */
        qcopy(&query.previous, &oldPosition);
        qcopy(&query.position, object->position);
        qcopy(&query.velocity, state);
        query.hitObject = object;
        query.excluded = excluded;
        query.mode = 2;
        query.radius = 0.1f;
        query.response = g_miniturret_query_response;
        query.friction = PER_SEC_SQ(2000);
        query.flags0 = 0;
        query.flags1 = 0;
        query.tolerance = 0.074f;
        query.active = 1;
        query.enabled = 1;
        collision = CollideSweptSphere(&query);
        qcopy(object->position, &query.position);
        qcopy(state, &query.velocity);
        if (collision == 2) {
            Moby *hit = query.hitObject;
            if (!hit || (hit->oclass != MOBY_CLASS_DECOY &&
                hit->oclass != MOBY_CLASS_MINITURRET && hit->oclass != MOBY_CLASS_MEGATURRET)) {
                qzero_nc(state);
                state->attached = hit;
                if (hit) {
                    state->last_x = hit->position[0];
                    state->last_y = hit->position[1];
                    state->last_z = hit->position[2];
                }
                response = weapon_get_group(query.surface);
                if (response == 2) {
                    state->unk_08 = -PER_SEC(1.5f);
                    object->state = MINITURRET_SINKS;
                    if (!query.surface) {
                        RippleDisturb(g_ripple_surfaces_l03, g_ripple_surface_count_l03[0], 1, object->position[0], object->position[1], 0.5f, -0.35f);
                        created = moby_spawn_scaled_effect(object->position, 2.0f);
                        if (created)
                            created[0x23] = 0x70;
                    }
                } else if (response == 1) {
                    object->state = MINITURRET_EXPLODES;
                } else {
                    state->list_slot = slot_list_add(&g_miniturret_projectile_pool, object);
                    state_apply_shared_reset_words_l00();
                    if (g_miniturret_projectile_pool.row1[(signed char)state->list_slot]) {
                        object->state = MINITURRET_OPENS;
                        PlayMobySound(1, 0, object);
                        anim_start_blended_with_flags(object, 1, 0, 0, 0);
                    } else {
                        object->state = MINITURRET_WAITS;
                    }
                }
                effect_slot_free((signed char)state->effect_slot);
                { unsigned char *owner = g_turret_target_moby_l03[0];
                g_miniturret_owner_table_2_l03[state->counter] = owner;
                if (owner) {
                    FastVecSub(&relative, object->position, owner + 0x10);
                    matrix_from_basis_rows(inverse, g_miniturret_owner_table_2_l03[state->counter] + 0xC0);
                    transform_vector(&relative, &relative, inverse);
                    { int entry = state->counter * 12;
                    entry += (int)g_miniturret_projectile_offsets;
                    ((Vec3f *)entry)->x = relative.v.x;
                    ((Vec3f *)entry)->y = relative.v.y;
                    ((Vec3f *)entry)->z = relative.v.z; }
                } }
                object->collision = object->pclass->collision;
            } else {
                FastVecScale(state, state, 1.1f);
            }
        }
        break;
    case MINITURRET_OPENS:
        if (moby_get_anim_value(object) >= 6.0f) {
            anim_start_blended_with_flags(object, 2, 0, 0, 0);
            object->state = MINITURRET_AIMS;
        }
        break;
    case MINITURRET_AIMS:
        projectile_launch_at_target(object);
        goto checkAttached;
    case MINITURRET_SHOOTS:
        miniturret_aim_at_target(object);
        miniturret_fire_shot(object);
checkAttached:
        attached = state->attached;
        if (attached) {
            if (attached[0x20] != 0xFE) {
                if (attached[0x20] != 0xFD)
                    break;
            }
            object->collision = 0;
            state->effect_slot = part_alloc_effect_slot(object, 0, 1.0f, 1.0f, 1.0f);
            object->state = MINITURRET_IS_THROWN;
            state->attached = 0;
        }
        break;
    case MINITURRET_CLOSES:
        if (moby_get_anim_value(object) <= 1.0f) {
            anim_start_blended_with_flags(object, 0, 0, 0, 0);
            object->anim_speed = 1.0f;
            object->state = MINITURRET_WAITS;
        }
        break;
    case MINITURRET_WAITS:
        if (g_miniturret_projectile_pool.row1[(signed char)state->list_slot]) {
            object->state = MINITURRET_OPENS;
            PlayMobySound(1, 0, object);
            anim_start_blended_with_flags(object, 1, 0, 0, 0);
            state->slot = slot_alloc_for_object(object, 0);
        }
        break;
    case MINITURRET_SINKS:
        projectile_move_check_hit_l00(object);
        part_spawn_object_effect_burst_l00(object);
        break;
    case MINITURRET_EXPLODES:
        PlayMobySound(3, 0, object);
        part_spawn_explosion_with_sparks(object, object->position, -1, 0.5f, 13.0f);
        object->state = MINITURRET_IS_GONE;
        object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        break;
    case MINITURRET_IS_GONE:
        if (!state->shots) {
            if (state->slot != -1)
                manipulator_free(state->slot);
            if ((signed char)state->list_slot != -1)
                slot_list_remove(&g_miniturret_projectile_pool, (signed char)state->list_slot);
            DeleteMoby(object);
            return;
        }
        break;
    }
    if (object->state >= MINITURRET_OPENS && g_miniturret_owner_table_2_l03[state->counter]) {
        index = state->counter;
        { int entry = index * 12;
        entry += (int)g_miniturret_projectile_offsets;
        normal.v.x = ((Vec3f *)entry)->x;
        normal.v.y = ((Vec3f *)entry)->y;
        normal.v.z = ((Vec3f *)entry)->z; }
        normal.v.w = 0;
        matrix_mul_vec3(&normal, &normal, g_miniturret_owner_table_2_l03[state->counter] + 0xC0);
        FastVecAdd(object->position, g_miniturret_owner_table_2_l03[state->counter] + 0x10, &normal);
    }
    if ((unsigned int)(object->state - 3) < 2)
        moby_advance_child_blend_l00(object);
    fast_dec_float_timer(&state->timer_5C);
    if ((fast_dec_word_timer(&state->timer_40) || g_hero.state.current == HERO_STATE_STAND_STILL) && object->state != MINITURRET_IS_GONE)
        object->state = MINITURRET_EXPLODES;
    UpdateOwnedParticleTrails(object);
    if ((unsigned int)(object->state - 3) < 2) {
        projectile_check_hit_break(object);
        if (!g_miniturret_projectile_pool.row1[(signed char)state->list_slot]) {
            anim_start_blended_with_flags(object, 1, 9, 0, 0);
            object->state = MINITURRET_CLOSES;
            object->anim_speed = -1.0f;
            manipulator_free(state->slot);
            state->slot = -1;
            state->trigger = 1;
            state->recoil_frames = 0;
            state->unk_44 = 0;
            state->target = 0;
            qcopy(state->ground_normal, state->normal);
            qcopy(&state->velocity, state->normal);
        }
    }
    if (object->state < MINITURRET_EXPLODES && state->attached)
        moby_follow_source_position_l00(object);
    gfx_add_draw_callback_third(projectile_draw_effects, object);
}
