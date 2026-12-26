/* enemy_aim_at_group_entity_in_cone_short_pal, the PAL copy of enemy_aim_at_group_entity_in_cone_short: the same C, where moby_l01_turn_toward_target
   becomes moby_l01_turn_toward_target_pal. */
#include "common.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "pvars/joba_enemy3.h"


typedef struct {
    u8 pad00[0x10];
    float position[4];
    u8 pad20[0xE0];
} Entity;

typedef struct {
    u8 pad000[0x134];
    float turn_rate;
    u8 pad138[0x278 - 0x138];
    s32 group;
} AimState;


extern u16 *g_group_id_lists[];
extern Entity *g_moby_l11_table[] __attribute__((sda));
extern s32 g_tribe_group_limit __attribute__((sda));

extern float g_enemy_aim_max_distance __attribute__((sda));
extern float g_enemy_l11_aim_cone_degrees __attribute__((sda));
extern float g_enemy_aim_turn_degrees __attribute__((sda));

extern int moby_l01_turn_toward_target_pal(void *, void *);

/* Looks for an entity of the object's group that is in range and inside its view cone, and if
   found turns the object toward it and runs the follow-up call with a tiny turn rate. */
s32 enemy_aim_at_group_entity_in_cone_short_pal(Moby *obj)
{
    JobaEnemy3Vars *state = obj->pvars;
    float copy[4];
    float vec[4];
    u16 *ids;
    Entity *entity;
    float saved_turn_rate;
    float angle;
    float turn;

    *(VecQuad *)vec = 0;
    vec[0] = obj->position[0];
    vec[1] = obj->position[1];
    vec[2] = obj->position[2];
    vec[3] = 2.0f;
    *(VecQuad *)copy = *(VecQuad *)vec;
    if (fast_bsphere_check(copy, 128.0f) <= 0)
        return 0;
    if (state->group == -1)
        return 0;

    for (ids = g_group_id_lists[state->group];
         (state->group & 0xFF) != 0xFF && state->group <= g_tribe_group_limit && ids != 0 &&
         ((ids != 0 && (s16)ids[-1] >= 0) || ids == g_group_id_lists[state->group]);
         ids++) {
        entity = g_moby_l11_table[0] + (*ids & 0x7FFF);
        if (entity == 0)
            return 0;
        if (!moby_get_busy_flag(entity))
            continue;
        if (!(vec_distance_xy(obj->position, entity->position) < g_enemy_aim_max_distance))
            continue;

        angle = fast_arc_tan(entity->position[0] - obj->position[0],
                              entity->position[1] - obj->position[1]);
        if (!(FastDiffRots(obj->rot[2], angle) < g_enemy_l11_aim_cone_degrees * 0.017453294f))
            continue;
        if (ids == 0)
            return 0;

        FastVecSub(vec, obj->position, entity->position);
        turn = g_enemy_aim_turn_degrees * 0.017453294f;
        angle = fast_arc_tan(entity->position[0] - obj->position[0],
                              entity->position[1] - obj->position[1]);
        math_apply_axis_rotation_to_quat(vec, vec, obj->rot_rows[2],
                      fast_subtract_rotations(obj->rot[2], angle) >= 0.0f ? -turn : turn);
        FastVecAdd(vec, vec, entity->position);

        saved_turn_rate = state->move.arrive_distance;
        state->move.arrive_distance = 0.0001f;
        moby_l01_turn_toward_target_pal(obj, vec);
        state->move.arrive_distance = saved_turn_rate;
        return 1;
    }
    return 0;
}
