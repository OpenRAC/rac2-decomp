/* func_L00_003EE920 in its own unit (flags in config/cflags.txt: -O2 -G8 -ffunction-sections). */
#include "common.h"
#include "structs/moby.h"
#include "pvars/gravity_bomb.h"

typedef int BounceWord128 __attribute__((mode(TI)));
typedef union { BounceWord128 word; float f[4]; } BounceVector;
typedef struct {
    BounceVector previous, position, velocity;
    unsigned char *hit;
    int *excluded;
    int mode;
    float radius, response, friction;
    int flags0, flags1, enabled, surface, active;
    float tolerance;
} BounceQuery;
extern void gravity_get_up_direction(char *, char *, int);
extern void FastVecAdd(void *, void *, void *);
extern void vec_transform_or_copy(void *, void *);
extern void shop_trigger_current_state_effect(int, int);
extern void part_steer_effect_direction(int, void *, int);
extern void vec_add_object_direction_scaled(void *, float *, float);
extern int CollideSweptSphere(BounceQuery *);
extern char *moby_get_private_value_0(unsigned char *);
extern void moby_get_facing_direction(void *, float *);
extern void FastVecScale(void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern int PlayMobySound(int, int, char *);
extern char *blast_spawn(BounceWord128 *, BounceWord128 *);
extern void table_clear_entry_flag(int);
extern void DeleteMoby(void *);
extern float FastAddRotations(float, float);
extern void part_queue_ground_shadow(void *, float);
extern float g_gravity_bomb_speed;
extern float g_gravity_bomb_query_response __attribute__((sda));
extern float g_gravity_bomb_query_friction __attribute__((sda));
/* Retail forms the normal address from the same result base plus 32 bytes.
   Keep the overall extent unknown while retaining both complete vector views. */
extern unsigned char g_hero_l00_position[] __attribute__((nosda));

/* Full transient query workspace. The exclusion list and vector members have
   the storage and natural alignment observed in the retail stack layout. */
typedef struct {
    BounceVector previous;
    int excluded[2];
    BounceVector aim;
    BounceQuery query;
    BounceVector point, normal, offset;
} BounceWorkspace;

/* Updates a flying Gravity Bomb: it moves and bounces, sticks or explodes on a hit, and removes itself when it leaves the level. */
void gravity_bomb_projectile_update(Moby *object) {
    GravityBombVars *state = object->pvars;
    BounceWorkspace work;
    int collision;
    char *info, *spawn;
    short category;
    switch (object->state) {
    case 0:
        object->state = 1;
    case 1:
        qcopy(&work.previous, object->position);
        gravity_get_up_direction((char *)&work.previous, (char *)&work.aim, 1);
        FastVecAdd(object->position, object->position, state);
        vec_transform_or_copy(object->position, object->position);
        shop_trigger_current_state_effect((int)state, (int)state);
        part_steer_effect_direction(state->unk_34, state, 0);
        vec_add_object_direction_scaled(object->position, (float *)state, g_gravity_bomb_speed * 0.00027777778f);
        work.excluded[0] = 0;
        work.excluded[1] = MOBY_CLASS_GRAVITY_BOMB;
        qcopy(&work.query.previous, &work.previous);
        qcopy(&work.query.position, object->position);
        qcopy(&work.query.velocity, state);
        work.query.hit = object;
        work.query.excluded = work.excluded;
        work.query.mode = 2;
        work.query.radius = 0.25f;
        work.query.response = g_gravity_bomb_query_response;
        work.query.friction = g_gravity_bomb_query_friction;
        work.query.flags0 = 0;
        work.query.flags1 = 0;
        work.query.active = 0;
        collision = CollideSweptSphere(&work.query);
        qcopy(object->position, &work.query.position);
        qcopy(state, &work.query.velocity);
        qcopy(&state->timer, &work.query.previous);
        if (collision == 2)
            object->state = 2;
        if (work.query.hit) {
            category = *(short *)(*(char **)(work.query.hit + 0x24) + 0x46);
            if (category == 5 || category == 9 || (*(unsigned short *)(work.query.hit + 0x34) & 0x4000)) {
                info = (char *)moby_get_private_value_0(work.query.hit);
                moby_get_facing_direction(work.query.hit + 0x10, work.normal.f);
                qcopy(&work.point, object->position);
                if (info) {
                    FastVecScale(&work.offset, &work.normal, *(float *)(info + 0x10));
                    FastVecAdd(&work.point, &work.point, &work.offset);
                }
                FastVecScale(&work.normal, &work.normal, -3.0f);
                FastVecAdd(&work.normal, &work.normal, &work.point);
                object->state = 2;
                qcopy(object->position, g_hero_l00_position);
                qcopy(&state->timer, g_hero_l00_position + 0x20);
                vec_scale_to_length(&state->timer, &state->timer, 1.0f);
                if (CollLine(&work.point, &work.normal, 6, work.query.hit, 0)) {
                    qcopy(object->position, g_hero_l00_position);
                    qcopy(&state->timer, g_hero_l00_position + 0x20);
                    vec_scale_to_length(&state->timer, &state->timer, 1.0f);
                }
            }
        }
        break;
    case 2:
        PlayMobySound(0, 0, (char *)object);
        spawn = blast_spawn((BounceWord128 *)object->position, (BounceWord128 *)&state->timer);
        *(int *)(spawn + 0xB8) = state->unk_30;
        table_clear_entry_flag(state->unk_34);
        DeleteMoby(object);
        return;
    }
    object->rot[0] = FastAddRotations(object->rot[0], state->normal[0]);
    object->rot[1] = FastAddRotations(object->rot[1], state->normal[1]);
    part_queue_ground_shadow(object, 0.2f);
    if (object->position[0] < 2.0f || object->position[0] > 1021.0f ||
        object->position[1] < 2.0f || object->position[1] > 1021.0f ||
        object->position[2] < 2.0f || object->position[2] > 1021.0f) {
        table_clear_entry_flag(state->unk_34);
        DeleteMoby(object);
    }
}
