#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/move_query.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/hero.h"
#include "game/collision.h"
#include "game/particles.h"
#include "game/animation.h"
/* projectile_update_pal, the PAL copy of projectile_update: the same C, where 0.0030555557f becomes 0.0044f,
 * both vec_add_random_offset 0.5f become 0.6f, 0.02f becomes 0.024f and the anim_start_blended blend 10 becomes 8. */
#include "structs/moby.h"
#include "structs/vector.h"
#include "pvars/decoy.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ProjectileVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 destination[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x14];
    /* 0x38 */ void *unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
} ProjectileVars;

extern int g_hollow_world MACRO_ADDR;
extern CollisionHit g_collision_hit;
extern u16 g_decoy_moby_index_list[] MACRO_ADDR;
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern void moby_spring_away_from_player_game_pal(char *), moby_apply_hit_damage_game_pal(char *);
/* Retail returns a boolean, despite a legacy caller declaring this helper void. */
/* Steers a moving projectile, resolves its collision, then follows a struck moby. */
void projectile_update_pal(Moby *moby) {
    /* The 96-byte collision query and following attachment transform have
     * disjoint lifetimes and occupy the same measured stack workspace. */
    struct {
        Vec4 old_position, desired, forward, quaternion, axis;
        Vec4 rotation[3];
        int ignore[2];
        union {
            MoveQuery query;
            struct { Vec4 transform[4], angles, adjusted; } attachment;
        } phase;
        Vec4 scatter;
    } scratch;
    ProjectileVars *state = moby->pvars;
    ++state->unk_3C;
    switch (moby->state) {
    case 0:
        moby->state = DECOY_IS_THROWN;
        if (moby->next_seq) anim_start_blended(moby, 0, 0, 0);
        moby->collision = 0;
        /* fall through */
    case DECOY_IS_THROWN: {
        int collision;
        Moby *hit;
        float half_angle;
        short type;
        moby_get_facing_direction(moby->position, scratch.desired.f);
        vec_scale_to_length(&scratch.forward, moby->rot_rows[2], 1.0f);
        FastVecCross(&scratch.axis, &scratch.forward, &scratch.desired);
        half_angle = FastVecDot(&scratch.forward, &scratch.desired) * 0.5f;
        FastVecScale(&scratch.quaternion, &scratch.axis, FastSin(half_angle));
        scratch.quaternion.f[3] = FastCos(half_angle);
        quaternion_to_rotation_basis(&scratch.quaternion, scratch.rotation);
        multiply_matrix3x3(moby->rot_rows, scratch.rotation, moby->rot_rows);
        qcopy(&scratch.old_position, moby->position);
        FastVecAdd(moby->position, moby->position, state->destination);
        part_steer_effect_direction(state->unk_20, state->destination, 0);
        vec_add_object_direction_scaled(moby->position, state->destination, 0.0044f);
        vec_transform_or_copy(moby->position, moby->position);
        shop_trigger_current_state_effect(state->destination, state->destination);
        scratch.ignore[0] = 0; scratch.ignore[1] = 0x232;
        qcopy(&scratch.phase.query.start, &scratch.old_position);
        qcopy(&scratch.phase.query.end, moby->position);
        qcopy(&scratch.phase.query.velocity, state->destination);
        scratch.phase.query.moby = moby; scratch.phase.query.ignored = scratch.ignore; scratch.phase.query.ignored_count = 2;
        scratch.phase.query.radius = 0.2f; scratch.phase.query.friction = 0.45f; scratch.phase.query.bounce = PER_SEC_SQ(2000);
        scratch.phase.query.flags = 0; scratch.phase.query.mask = 0; scratch.phase.query.gravity = 1; scratch.phase.query.response = 1; scratch.phase.query.max_turn = 0.174f;
        collision = CollideSweptSphere(&scratch.phase.query);
        qcopy(moby->position, &scratch.phase.query.end);
        qcopy(state->destination, &scratch.phase.query.velocity);
        if (g_hollow_world && moby->position[2] < 462.43f) {
            vec_add_random_offset(scratch.scatter.f, PAL_SPEED(0.5f));
            SpawnExplosionEffects_pal(moby, &scratch.scatter, 0, 0.0f, 0.0f, 0, 0, 0,
                         4.0f, 3.0f, 9.0f, 1.0f, 2, 12.0f, 1, 1, -1, 0, 0x810001);
            moby->state = DECOY_IS_GONE;
        }
        if (collision != 2) break;
        hit = scratch.phase.query.moby;
        if (hit) {
            type = hit->oclass;
            if (type == MOBY_CLASS_DECOY || type == MOBY_CLASS_MINITURRET || type == MOBY_CLASS_MEGATURRET) goto accelerate;
            state->unk_38 = hit;
        }
        {
            FastVecScale(&scratch.desired, g_collision_hit.normal.i, 0.0009765625f);
            vec_scale_to_length(&scratch.desired, &scratch.desired, 1);
            vec_scale_to_length(&scratch.forward, moby->rot_rows[2], 1);
            FastVecCross(&scratch.axis, &scratch.forward, &scratch.desired);
            half_angle = FastVecDot(&scratch.forward, &scratch.desired) * 0.5f;
            FastVecScale(&scratch.quaternion, &scratch.axis, FastSin(half_angle));
            scratch.quaternion.f[3] = FastCos(half_angle);
            quaternion_to_rotation_basis(&scratch.quaternion, scratch.rotation);
            multiply_matrix3x3(moby->rot_rows, scratch.rotation, moby->rot_rows);
            moby->state = collision;
            if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 8);
            moby->collision = moby->pclass->collision;
        }
        goto response_done;
accelerate:
        FastVecScale(state->destination, state->destination, 1.1f);
response_done:
        if (weapon_get_group(scratch.phase.query.surface)) {
            vec_add_random_offset(scratch.scatter.f, PAL_SPEED(0.5f));
            SpawnExplosionEffects_pal(moby, &scratch.scatter, 0, 0.0f, 0.0f, 0, 0, 0,
                         4.0f, 3.0f, 9.0f, 1.0f, 2, 12.0f, 1, 1, -1, 0, 0x810001);
            moby->state = DECOY_IS_GONE;
        }
        break;
    }
    case DECOY_LANDS: moby->state = DECOY_STANDS; break;
    case DECOY_STANDS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 2) anim_start_blended(moby, 2, 0, 8);
            moby->anim_speed = math_random_float_range(0.7f, 1.05f);
        }
        moby_spring_away_from_player_game_pal(moby); moby_apply_hit_damage_game_pal(moby);
        break;
    case DECOY_STARTS_TO_SHRINK: moby->state = DECOY_SHRINKS; break;
    case DECOY_SHRINKS:
        moby->scale -= moby->scale * 0.024f;
        if (moby->scale < moby->pclass->scale * 0.1f) moby->state = DECOY_IS_GONE;
        break;
    case DECOY_IS_GONE:
        effect_slot_free(state->unk_20);
        if (!state->unk_40) RemoveMobyFromIndexList(moby, g_decoy_moby_index_list);
        DeleteMoby(moby);
        return;
    }
    if ((u32)(moby->state - 2) < 3 && state->unk_38) {
        copy_matrix_rotation(scratch.phase.attachment.transform, moby->rot_rows);
        mat_get_euler_angles((float *)scratch.phase.attachment.transform, scratch.phase.attachment.angles.f);
        if (moby_transform_point_and_rotation_by_parent(moby, state->unk_38, moby->position, &scratch.phase.attachment.angles, moby->position, &scratch.phase.attachment.adjusted))
            euler_rotation_basis(moby->rot_rows, &scratch.phase.attachment.adjusted);
    }
}
