#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
typedef union { VecQuad quad; struct { float x, y, z, w; } v; } ProjectileVector;
typedef struct {
    ProjectileVector previous, position, velocity;
    unsigned char *hit_object;
    int *excluded;
    int mode;
    float radius, response, friction;
    int flags0, flags1, enabled, surface, active;
    float tolerance;
} ProjectileQuery;
extern int g_miniturret_counter __attribute__((sda));
extern float g_miniturret_move_speed __attribute__((sda));
extern float g_miniturret_query_response __attribute__((sda));
extern void *g_ripple_param_a __attribute__((sda));
extern int g_ripple_param_b[] __attribute__((sda));
extern unsigned char *g_miniturret_l03_owner_table[] __attribute__((sda));
typedef struct { int row0[64]; int row1[64]; int row2[8]; int count; int flag; int limit; } ProjectilePool;
extern ProjectilePool g_miniturret_projectile_pool __attribute__((nosda));
extern unsigned char *g_miniturret_l03_owner_table_2[] __attribute__((nosda));
extern Vec3f g_miniturret_projectile_offsets[] __attribute__((nosda));
extern unsigned char g_hero_l03_state_block[] __attribute__((nosda));
extern void moby_get_facing_direction(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern float FastSin(float);
extern void FastVecScale(void *, void *, float);
extern float FastCos(float);
extern void quaternion_to_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void part_steer_effect_direction(int, void *, int);
extern void vec_add_object_direction_scaled(float, void *, void *);
extern void vec_transform_or_copy(void *, void *);
extern int CollideSweptSphere(ProjectileQuery *);
extern int weapon_get_group(int);
extern void RippleDisturb(void *, int, int, float, float, float, float);
extern unsigned char *moby_spawn_scaled_effect(float, void *);
extern signed char slot_list_add(void *, void *);
extern void state_l00_apply_shared_reset_words(void);
extern int PlayMobySound(int, int, void *);
extern void anim_start_blended_with_flags(void *, int, int, int, int);
extern void table_clear_entry_flag(int);
extern void FastVecSub(void *, void *, void *);
extern void matrix_from_basis_rows(void *, void *);
extern void transform_vector(void *, void *, void *);
extern float moby_get_anim_value(void *);
extern void projectile_launch_at_target(void *);
extern void miniturret_aim_at_target(void *);
extern void miniturret_fire_shot_pal(void *);
extern signed char part_alloc_effect_slot(float, float, float, void *, int);
extern int slot_alloc_for_object(void *, int);
extern void projectile_l00_move_check_hit_pal(void *);
extern void part_l00_spawn_object_effect_burst_pal(void *);
extern void part_spawn_explosion_with_sparks_pal(float, float, void *, void *, int);
extern void slot_free(int);
extern void slot_list_remove(void *, int);
extern void DeleteMoby(void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void moby_l00_advance_child_blend(void *);
extern int fast_dec_float_timer(void *);
extern int fast_dec_word_timer(void *);
extern void UpdateOwnedParticleTrails(void *);
extern void projectile_check_hit_break(void *);
extern void moby_l00_follow_source_position(void *);
typedef void (*ProjectileDrawCallback)(void *);
extern void gfx_add_draw_callback_third(ProjectileDrawCallback, void *);
extern void projectile_draw_effects(void *);

/* Updates the Miniturret moby (class 4966): moves it, bounces it off what it hits, sticks it to surfaces and blows it up. (PAL) */
void miniturret_update_pal(Moby *object) {
    unsigned char *state = object->pvars;
    unsigned char *attached, *created;
    ProjectileVector old_position;
    int excluded[2];
    ProjectileVector normal, forward, quaternion, cross;
    float matrix[12];
    ProjectileQuery query;
    ProjectileVector relative;
    float inverse[16];
    float half_angle;
    int collision, response, index;
    switch (object->state) {
    case 0:
        object->state = 1;
        { int counter = g_miniturret_counter;
        *(int *)(state + 0x6C) = counter;
        g_miniturret_counter = (counter + 1) % 100; }
        object->collision = 0;
    case 1:
        moby_get_facing_direction(object->position, &normal);
        vec_scale_to_length(&forward, object->rot_rows[2], 1.0f);
        FastVecCross(&cross, &forward, &normal);
        half_angle = FastVecDot(&forward, &normal) * 0.5f;
        FastVecScale(&quaternion, &cross, FastSin(half_angle));
        quaternion.v.w = FastCos(half_angle);
        quaternion_to_rotation_basis(&quaternion, matrix);
        multiply_matrix3x3(object->rot_rows, matrix, object->rot_rows);
        qcopy(&old_position, object->position);
        FastVecAdd(object->position, object->position, state);
        part_steer_effect_direction((signed char)state[0x4F], state, 0);
        vec_add_object_direction_scaled(g_miniturret_move_speed * 0.00040000002f, object->position, state);
        vec_transform_or_copy(object->position, object->position);
        excluded[0] = 0;
        excluded[1] = MOBY_CLASS_MINITURRET_GLOVE;
        qcopy(&query.previous, &old_position);
        qcopy(&query.position, object->position);
        qcopy(&query.velocity, state);
        query.hit_object = object;
        query.excluded = excluded;
        query.mode = 2;
        query.radius = 0.1f;
        query.response = g_miniturret_query_response;
        query.friction = 0.5555555820465088f;
        query.flags0 = 0;
        query.flags1 = 0;
        query.tolerance = 0.07400000095367432f;
        query.active = 1;
        query.enabled = 1;
        collision = CollideSweptSphere(&query);
        qcopy(object->position, &query.position);
        qcopy(state, &query.velocity);
        if (collision == 2) {
            unsigned char *hit = query.hit_object;
            if (!hit || (*(short *)(hit + 0xAA) != MOBY_CLASS_DECOY &&
                *(short *)(hit + 0xAA) != MOBY_CLASS_MINITURRET && *(short *)(hit + 0xAA) != MOBY_CLASS_MEGATURRET)) {
                qzero_nc(state);
                *(unsigned char **)(state + 0x70) = hit;
                if (hit) {
                    *(float *)(state + 0x74) = *(float *)(hit + 0x10);
                    *(float *)(state + 0x78) = *(float *)(hit + 0x14);
                    *(float *)(state + 0x7C) = *(float *)(hit + 0x18);
                }
                response = weapon_get_group(query.surface);
                if (response == 2) {
                    *(float *)(state + 8) = -0.030000001f;
                    object->state = 7;
                    if (!query.surface) {
                        RippleDisturb(g_ripple_param_a, g_ripple_param_b[0], 1, object->position[0], object->position[1], 0.5f, -0.35f);
                        created = moby_spawn_scaled_effect(2.0f, object->position);
                        if (created)
                            created[0x23] = 0x70;
                    }
                } else if (response == 1) {
                    object->state = 8;
                } else {
                    state[0x4E] = slot_list_add(&g_miniturret_projectile_pool, object);
                    state_l00_apply_shared_reset_words();
                    if (g_miniturret_projectile_pool.row1[(signed char)state[0x4E]]) {
                        object->state = 2;
                        PlayMobySound(1, 0, object);
                        anim_start_blended_with_flags(object, 1, 0, 0, 0);
                    } else {
                        object->state = 6;
                    }
                }
                table_clear_entry_flag((signed char)state[0x4F]);
                { unsigned char *owner = g_miniturret_l03_owner_table[0];
                g_miniturret_l03_owner_table_2[*(int *)(state + 0x6C)] = owner;
                if (owner) {
                    FastVecSub(&relative, object->position, owner + 0x10);
                    matrix_from_basis_rows(inverse, g_miniturret_l03_owner_table_2[*(int *)(state + 0x6C)] + 0xC0);
                    transform_vector(&relative, &relative, inverse);
                    { int entry = *(int *)(state + 0x6C) * 12;
                    entry += (int)g_miniturret_projectile_offsets;
                    ((Vec3f *)entry)->x = relative.v.x;
                    ((Vec3f *)entry)->y = relative.v.y;
                    ((Vec3f *)entry)->z = relative.v.z; }
                } }
                object->collision = *(int *)((unsigned char *)object->pclass + 0x10);
            } else {
                FastVecScale(state, state, 1.1f);
            }
        }
        break;
    case 2:
        if (moby_get_anim_value(object) >= 6.0f) {
            anim_start_blended_with_flags(object, 2, 0, 0, 0);
            object->state = 3;
        }
        break;
    case 3:
        projectile_launch_at_target(object);
        goto check_attached;
    case 4:
        miniturret_aim_at_target(object);
        miniturret_fire_shot_pal(object);
check_attached:
        attached = *(unsigned char **)(state + 0x70);
        if (attached) {
            if (attached[0x20] != 0xFE) {
                if (attached[0x20] != 0xFD)
                    break;
            }
            object->collision = 0;
            state[0x4F] = part_alloc_effect_slot(1.0f, 1.0f, 1.0f, object, 0);
            object->state = 1;
            *(unsigned char **)(state + 0x70) = 0;
        }
        break;
    case 5:
        if (moby_get_anim_value(object) <= 1.0f) {
            anim_start_blended_with_flags(object, 0, 0, 0, 0);
            object->anim_speed = 1.0f;
            object->state = 6;
        }
        break;
    case 6:
        if (g_miniturret_projectile_pool.row1[(signed char)state[0x4E]]) {
            object->state = 2;
            PlayMobySound(1, 0, object);
            anim_start_blended_with_flags(object, 1, 0, 0, 0);
            *(int *)(state + 0x48) = slot_alloc_for_object(object, 0);
        }
        break;
    case 7:
        projectile_l00_move_check_hit_pal(object);
        part_l00_spawn_object_effect_burst_pal(object);
        break;
    case 8:
        PlayMobySound(3, 0, object);
        part_spawn_explosion_with_sparks_pal(0.5f, 13.0f, object, object->position, -1);
        object->state = 9;
        object->flags |= 0x41;
        break;
    case 9:
        if (!*(int *)(state + 0x64)) {
            if (*(int *)(state + 0x48) != -1)
                slot_free(*(int *)(state + 0x48));
            if ((signed char)state[0x4E] != -1)
                slot_list_remove(&g_miniturret_projectile_pool, (signed char)state[0x4E]);
            DeleteMoby(object);
            return;
        }
        break;
    }
    if (object->state >= 2 && g_miniturret_l03_owner_table_2[*(int *)(state + 0x6C)]) {
        index = *(int *)(state + 0x6C);
        { int entry = index * 12;
        entry += (int)g_miniturret_projectile_offsets;
        normal.v.x = ((Vec3f *)entry)->x;
        normal.v.y = ((Vec3f *)entry)->y;
        normal.v.z = ((Vec3f *)entry)->z; }
        normal.v.w = 0;
        matrix_mul_vec3(&normal, &normal, g_miniturret_l03_owner_table_2[*(int *)(state + 0x6C)] + 0xC0);
        FastVecAdd(object->position, g_miniturret_l03_owner_table_2[*(int *)(state + 0x6C)] + 0x10, &normal);
    }
    if ((unsigned int)(object->state - 3) < 2)
        moby_l00_advance_child_blend(object);
    fast_dec_float_timer(state + 0x5C);
    if ((fast_dec_word_timer(state + 0x40) || *(int *)(g_hero_l03_state_block + 0x2294) == 0x6F) && object->state != 9)
        object->state = 8;
    UpdateOwnedParticleTrails(object);
    if ((unsigned int)(object->state - 3) < 2) {
        projectile_check_hit_break(object);
        if (!g_miniturret_projectile_pool.row1[(signed char)state[0x4E]]) {
            anim_start_blended_with_flags(object, 1, 9, 0, 0);
            object->state = 5;
            object->anim_speed = -1.0f;
            slot_free(*(int *)(state + 0x48));
            *(int *)(state + 0x48) = -1;
            *(short *)(state + 0x4C) = 1;
            *(int *)(state + 0x50) = 0;
            *(int *)(state + 0x44) = 0;
            *(int *)(state + 0x68) = 0;
            qcopy(state + 0x30, state + 0x10);
            qcopy(state + 0x20, state + 0x10);
        }
    }
    if (object->state < 8 && *(unsigned char **)(state + 0x70))
        moby_l00_follow_source_position(object);
    gfx_add_draw_callback_third(projectile_draw_effects, object);
}
