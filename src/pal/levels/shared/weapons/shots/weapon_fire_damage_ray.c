#include "common.h"
#include "structs/hit_info.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "structs/collision.h"

extern char *large_spark_trail_create_pal(char *, char *, char *, int);
extern int StartAttachedEffect_pal(int, int, char *);
extern unsigned char g_ray_weapon_index;
extern CollisionHit g_collision_hit_l00;

/* Fires a shot from the origin toward the target and, if it hits something, damages it. Damage drops with distance. */
int weapon_fire_damage_ray_pal(char *source, char *origin, char *target, HitInfo *result)
{
    char offset[16];
    float distance;
    float saved;
    int hitObject;

    FastVecSub(result, target, origin);
    vec_scale_to_length(result, result, 1.5f);
    result->push.f[3] = 5627.925f;
    if (CollLine(origin, target, 0x10, (int)g_hero.moby, 0) != 0) {
        FastVecSub(offset, target, origin);
        vec_scale_to_length(offset, offset, 1.0f);
        FastVecSub(offset, g_collision_hit_l00.point.f, origin);
        large_spark_trail_create_pal(origin, offset, (char *)g_collision_hit_l00.point.f, 1);
        if (g_collision_hit_l00.moby != 0) {
            saved = (&g_weapon_table_l00[g_ray_weapon_index])->damage;
            distance = fast_vec_dist(g_collision_hit_l00.point.f, origin);
            if (distance < 10.0f) {
                result->damage = saved;
            } else if (distance < 14.0f) {
                result->damage = saved * 0.75f;
            } else if (distance < 20.0f) {
                result->damage = saved * 0.5f;
            } else {
                result->damage = saved * 0.125f;
            }
            QueueMobyImpact(g_collision_hit_l00.moby, result);
            StartAttachedEffect_pal(g_collision_hit_l00.moby, 0x44, source);
        }
        hitObject = g_collision_hit_l00.moby;
    } else {
    FastVecSub(offset, target, origin);
    large_spark_trail_create_pal(origin, offset, target, 0);
    hitObject = 0;
    }
    return hitObject;
}
