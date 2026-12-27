#include "common.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "structs/collision.h"

#include "pvars/minirocket_tube.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/hit_info.h"
extern char *part_spawn_spinning_spark_pal(float, void *, float, float, int, void *, float, unsigned int, int);

/* Emit layered sparks while the object's effect timer remains active. */
void EmitLayeredSparks_pal(Moby *moby)
{
    float position[4], offset[4], velocity[4];
    int count, rotation;
    int style;
    int first_style;
    int first_kind, first_alpha, second_kind, second_alpha;
    float size;
    if (!moby->command)
        return;
    fast_dec_byte_timer(&moby->command);
    first_style = 7;
    first_kind = 2;
    first_alpha = 127;
    FastVecScale(position, moby->rot_rows[1], 0.1f);
    FastVecAdd(position, position, moby->position);
    FastVecScale(offset, moby->rot_rows, 0.275f);
    FastVecAdd(position, position, offset);
    FastVecScale(velocity, moby->rot_rows[1], 0.120000005f);
    for (count = 3; count >= 0; count--) {
        char *particle;
        rotation = math_random_int_below(16);
        if (math_random_int_below(2))
            rotation = -rotation;
        particle = part_spawn_spinning_spark_pal(0.04f, position, 1.0f, 0.9f, rotation, velocity, 52500.0f, 0x7F204080, 0);
        if (particle) {
            char *sub;
            sub = particle + 0x20;
            *(short *)(particle + 0xA) = first_style;
            *(unsigned char *)(particle + 9) = ((moby->draw_dist >> 5) << 4) + FloatToInt(4.0f);
            *(int *)(sub + 4) = first_kind;
            *(unsigned char *)(sub + 0xA) = first_alpha;
            *(unsigned char *)(sub + 0xB) = *(unsigned char *)(particle + 0xA);
        }
    }
    rotation = 16;
    style = 2;
    size = 15750.001f;
    second_kind = 2;
    second_alpha = 127;
    for (count = 2; count >= 0; count--) {
        char *particle = part_spawn_spinning_spark_pal(0.02f, position, 1.0f, 1.0f, rotation, velocity, size, 0x7FFFFFFF, 0);
        if (particle) {
            char *sub;
            int brightness;
            sub = particle + 0x20;
            brightness = ((moby->draw_dist >> 5) << 4) + FloatToInt(4.0f);
            *(short *)(particle + 0xA) = style;
            *(unsigned char *)(particle + 9) = brightness;
            *(unsigned char *)(particle + 8) = math_random_int_below(255);
            *(int *)(sub + 4) = second_kind;
            *(unsigned char *)(sub + 0xA) = second_alpha;
            *(unsigned char *)(sub + 0xB) = *(unsigned char *)(particle + 0xA);
        }
        rotation = -rotation;
        style <<= 1;
        size -= 3150.0f;
    }
}

extern Vec4 g_zero_vector_l00 __attribute__((sda));
extern void *projectile_spawn_targeted(int a, void *b, int c, char *d, float e, float f, float g, float h);

/* Runs one helper over the object and a stack buffer, then builds a second call from the object's field 104 sub-object - its field 24 as a float, the constants 2.0f/5.0f/0.6f and a bound data address - and stores the object into field 184 of the returned pointer when it is non-null. */
void weapon_spawn_muzzle_effect_pal(Moby *moby)
{
    int buf[4];
    MinirocketTubeVars *vars;
    Moby *effect;

    vars = (int)moby->pvars;
    moby_transform_joint_to_world(moby, 0, buf);
    effect = projectile_spawn_targeted(moby, buf, vars->target, &g_zero_vector_l00, vars->turn_rate, 2.0f, 5.0f, 0.6f);
    if (effect != 0) {
        effect->parent = moby;
    }
}

extern char *spark_trail_create_pal(char *, char *, char *, int);
extern int StartAttachedEffect_pal(int, int, char *);
extern unsigned char g_ray_weapon_index;
extern CollisionHit g_collision_hit_l00;

/* Traces a beam from start to end, spawns the impact trail and applies distance-scaled damage to the object it hits. */
int beam_trace_and_apply_damage_pal(char *shooter, char *ray_start, char *ray_end, HitInfo *hit_info)
{
    char local[16];
    float distance;
    float saved;
    int ret;

    FastVecSub(hit_info, ray_end, ray_start);
    vec_scale_to_length(hit_info, hit_info, 1.5f);
    *(float *)((char *)hit_info + 0xC) = HIT_PUSH_MARK;
    if (CollLine(ray_start, ray_end, 0x10, (int)g_hero.moby, 0) != 0) {
        FastVecSub(local, ray_end, ray_start);
        vec_scale_to_length(local, local, 1.0f);
        FastVecSub(local, g_collision_hit_l00.point.f, ray_start);
        spark_trail_create_pal(ray_start, local, (char *)g_collision_hit_l00.point.f, 1);
        if (g_collision_hit_l00.moby != 0) {
            saved = (&g_weapon_table_l00[g_ray_weapon_index])->damage;
            distance = fast_vec_dist(g_collision_hit_l00.point.f, ray_start);
            if (distance < 10.0f) {
                hit_info->damage = saved;
            } else if (distance < 14.0f) {
                hit_info->damage = saved * 0.75f;
            } else if (distance < 20.0f) {
                hit_info->damage = saved * 0.5f;
            } else {
                hit_info->damage = saved * 0.125f;
            }
            QueueMobyImpact(g_collision_hit_l00.moby, hit_info);
            StartAttachedEffect_pal(g_collision_hit_l00.moby, 26, shooter);
        }
        ret = g_collision_hit_l00.moby;
    } else {
    FastVecSub(local, ray_end, ray_start);
    spark_trail_create_pal(ray_start, local, ray_end, 0);
    ret = 0;
    }
    return ret;
}
