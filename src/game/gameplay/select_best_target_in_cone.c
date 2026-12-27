#include "common.h"
#include "structs/moby_blocks.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
#include "structs/collision.h"

extern int game_is_id_in_list(int);

extern int g_spherical_world __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern CollisionHit g_collision_hit;
extern char *g_target_moby_list[];

/* Walks the object list, rejects entries by type, range and the two angle limits around
   `direction`, and returns the entry with the lowest score. Accepted entries go to `out`
   with the best one moved to the front. */
Moby *SelectBestTargetInCone(float *origin, float *direction, float angle, float vertical, int *count, char **out,
                    int capacity, char **exclude, float range, float verticalMin, float angleMin,
                    int allowSpecial, int *types)
{
    float pos[4], offset[4], delta[4], axis[4], projection[4], side[4], component[4], other[4], combined[4];
    Moby *best = 0;
    Moby *node;
    float bestScore = 999999.0f;
    int index;
    int special;
    int i;
    int j;
    int k;
    TargetInfo *info;
    float lenCombined, scaled, dot2, dist, fraction, horizontal, elevation, limit, dot, lenSide, lenOther, score, temp;

    *count = 0;
    if (angle == 0.0f || vertical == 0.0f || range == 0.0f)
        return 0;
    index = 0;
    node = g_target_moby_list[0];
    for (; node; node = g_target_moby_list[++index]) {
        if (!((unsigned char *)node)[0x31])
            continue;
        special = moby_is_in_special_class_range(node);
        if (special && !allowSpecial)
            continue;
        info = (float *)moby_get_target_info(node);
        if (!info || (info->health <= 0.0f && !special)) continue;
        if (!(node && node->pclass && node->pclass->type == MOBY_TYPE_CREATURE) && !special)
            continue;
        if (exclude) {
            for (k = 0; exclude[k] && node != exclude[k]; k++)
                ;
            if (exclude[k])
                continue;
        }
        if (types) {
            for (j = 0; types[j] != -1 && node->oclass != types[j]; j++)
                ;
            if (types[j] != -1)
                continue;
        }
        vec_copy(pos, node->position);
        if (g_spherical_world || g_hero.magnet_mode) {
            FastVecScale(offset, node->rot_rows[2], info->aim_height);
            FastVecAdd(pos, pos, offset);
        } else {
            pos[2] += info->aim_height;
        }
        FastVecSub(delta, pos, origin);
        dist = FastVecLength(delta);
        if (range < dist || dist < 0.1f)
            continue;
        fraction = cubic_hermite_scalar(-2.0f, 0.0f, 1.0f, 0.0f, dist / range);
        horizontal = 0.0f;
        elevation = horizontal;
        if (angle < DEG(180) || vertical < DEG(180)) {
            if (!g_spherical_world) {
                temp = fast_arc_tan(delta[0], delta[1]);
                horizontal = FastDiffRots(temp, fast_arc_tan(direction[0], direction[1]));
                limit = angle;
                if (0.0f < angleMin)
                    limit = angleMin + (angle - angleMin) * fraction;
                if (limit <= horizontal)
                    continue;
                temp = fast_arc_tan(vec_length_xy(delta), delta[2]);
                elevation = FastDiffRots(temp, fast_arc_tan(vec_length_xy(direction), direction[2]));
                limit = vertical;
                if (0.0f < verticalMin)
                    limit = verticalMin + (vertical - verticalMin) * fraction;
                if (limit <= elevation)
                    continue;
            } else {
                gravity_get_up_direction(origin, axis, 1);
                FastVecScale(projection, axis, FastVecDot(axis, delta));
                FastVecSub(side, delta, projection);
                temp = FastVecDot(axis, direction);
                FastVecScale(component, axis, temp);
                FastVecSub(other, direction, component);
                dot = FastVecDot(other, side);
                if (dot < 0.0f)
                    continue;
                lenSide = FastVecLength(side);
                if (lenSide == 0.0f)
                    continue;
                lenOther = FastVecLength(other);
                if (lenOther == 0.0f)
                    continue;
                horizontal = (PI / 2) - FastArcSin(dot / (lenSide * lenOther));
                limit = angle;
                if (0.0f < angleMin)
                    limit = angleMin + (angle - angleMin) * fraction;
                if (limit <= horizontal)
                    continue;
                FastVecScale(combined, side, lenOther / lenSide);
                FastVecAdd(combined, combined, component);
                lenCombined = FastVecLength(combined);
                dot2 = FastVecDot(combined, delta);
                elevation = (PI / 2) - FastArcSin(dot2 / (lenCombined * dist));
                limit = vertical;
                if (0.0f < verticalMin)
                    limit = verticalMin + (vertical - verticalMin) * fraction;
                if (limit <= elevation)
                    continue;
            }
        }
        score = horizontal * 3.0f + elevation * 0.2f * dist + dist * 0.1f;
        if (special) {
            scaled = score * 0.8f;
            score = scaled * range;
        }
        if (score < bestScore) {
            if (!CollLine(origin, pos, 18, node, 0))
                goto found;
            if (g_current_map_index == LEVEL_JOBA) {
                Moby *target = g_collision_hit.moby;
                if (!target)
                    continue;
                if (target->oclass == MOBY_CLASS_TURRET)
                    goto found;
            }
            {
                Moby *target = g_collision_hit.moby;
                if (!target || !game_is_id_in_list(target->oclass)) continue;
            }
        found:
            bestScore = score;
            best = node;
        }
        if (out && *count < capacity)
            out[(*count)++] = node;
    }
    if (out) {
        if (best) {
            for (i = 0; i < capacity; i++) {
                if (out[i] == (char *)best) {
                    if (i != 0) {
                        char *first = out[0];
                        out[0] = (char *)best;
                        out[i] = first;
                    }
                    break;
                }
            }
            if (i == capacity)
                out[0] = (char *)best;
        }
        if (*count < capacity)
            out[*count] = 0;
    }
    return best;
}
