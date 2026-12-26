#include "include_asm.h"





#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern int fast_dec_byte_timer(void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int math_random_int_below(int);
extern char *part_spawn_spinning_spark_pal(float, void *, float, float, int, void *, float, unsigned int, int);
extern int FloatToInt(float);

/* func_L00_003A2C60 is defined in L00_003A2C60-g8.c. */

/* func_L00_003A2EE0 is defined in L00_003A2EE0-g8.c. */



/* Emit layered sparks while the object's effect timer remains active. */
void EmitLayeredSparks_pal(Moby *moby)
{
    float position[4], offset[4], velocity[4];
    int count, rotation;
    int style;
    int first_style;
    int first_kind, first_alpha, second_kind, second_alpha;
    float size;
    if (!moby->unk_BC)
        return;
    fast_dec_byte_timer(&moby->unk_BC);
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
            *(short *)(particle + 10) = first_style;
            *(unsigned char *)(particle + 9) = ((moby->draw_dist >> 5) << 4) + FloatToInt(4.0f);
            *(int *)(sub + 4) = first_kind;
            *(unsigned char *)(sub + 10) = first_alpha;
            *(unsigned char *)(sub + 11) = *(unsigned char *)(particle + 10);
        }
    }
    rotation = 16;
    style = 2;
    size = 15750.0009765625f;
    second_kind = 2;
    second_alpha = 127;
    for (count = 2; count >= 0; count--) {
        char *particle = part_spawn_spinning_spark_pal(0.02f, position, 1.0f, 1.0f, rotation, velocity, size, 0x7FFFFFFF, 0);
        if (particle) {
            char *sub;
            int brightness;
            sub = particle + 0x20;
            brightness = ((moby->draw_dist >> 5) << 4) + FloatToInt(4.0f);
            *(short *)(particle + 10) = style;
            *(unsigned char *)(particle + 9) = brightness;
            *(unsigned char *)(particle + 8) = math_random_int_below(255);
            *(int *)(sub + 4) = second_kind;
            *(unsigned char *)(sub + 10) = second_alpha;
            *(unsigned char *)(sub + 11) = *(unsigned char *)(particle + 10);
        }
        rotation = -rotation;
        style <<= 1;
        size -= 3150.0f;
    }
}




extern char g_default_vector[] __attribute__((sda));
extern void func_0029FCC0_1(int a, int b, void *c);
extern void *projectile_spawn_targeted(int a, void *b, int c, char *d, float e, float f, float g, float h);

/* Runs one helper over the object and a stack buffer, then builds a second call from the object's field 104 sub-object - its field 24 as a float, the constants 2.0f/5.0f/0.6f and a bound data address - and stores the object into field 184 of the returned pointer when it is non-null. */
void weapon_spawn_muzzle_effect_pal(int moby)
{
    int buf[4];
    int vars;
    int effect;

    vars = *(int *)(moby + 104);
    func_0029FCC0_1(moby, 0, buf);
    effect = projectile_spawn_targeted(moby, buf, *(int *)(vars + 16), g_default_vector, *(float *)(vars + 24), 2.0f, 5.0f, 0.6f);
    if (effect != 0) {
        *(int *)(effect + 184) = moby;
    }
}


typedef struct {
    unsigned char pad_000[0x18];
    int object_18;
    unsigned char pad_01C[4];
    float vector_20[4];
} L00AimState;
typedef struct {
    unsigned char pad_000[0x70];
    float value_70;
    unsigned char pad_074[0x6C];
} L00AimEntry;
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern int CollLine(void *,void *,int,void *,void *);
extern float fast_vec_dist(void *, void *);
extern char *spark_trail_create_pal(char *, char *, char *, int);
extern void QueueMobyImpact(int, void *);
extern int StartAttachedEffect_pal(int, int, char *);
extern unsigned char g_ray_weapon_index;
extern L00AimState g_collision_result;
extern L00AimEntry g_weapon_l00_table[];

/* Traces a beam from start to end, spawns the impact trail and applies distance-scaled damage to the object it hits. */
int beam_trace_and_apply_damage_pal(char *shooter, char *ray_start, char *ray_end, char *hit_info)
{
    char local[16];
    float distance;
    float saved;
    int ret;

    FastVecSub(hit_info, ray_end, ray_start);
    vec_scale_to_length(hit_info, hit_info, 1.5f);
    *(float *)(hit_info + 0xC) = 5627.9248046875f;
    if (CollLine(ray_start, ray_end, 0x10, (int)g_hero.moby, 0) != 0) {
        FastVecSub(local, ray_end, ray_start);
        vec_scale_to_length(local, local, 1.0f);
        FastVecSub(local, (char *)g_collision_result.vector_20, ray_start);
        spark_trail_create_pal(ray_start, local, (char *)g_collision_result.vector_20, 1);
        if (g_collision_result.object_18 != 0) {
            saved = (g_weapon_l00_table + g_ray_weapon_index)->value_70;
            distance = fast_vec_dist((char *)g_collision_result.vector_20, ray_start);
            if (distance < 10.0f) {
                *(float *)(hit_info + 0x1C) = saved;
            } else if (distance < 14.0f) {
                *(float *)(hit_info + 0x1C) = saved * 0.75f;
            } else if (distance < 20.0f) {
                *(float *)(hit_info + 0x1C) = saved * 0.5f;
            } else {
                *(float *)(hit_info + 0x1C) = saved * 0.125f;
            }
            QueueMobyImpact(g_collision_result.object_18, hit_info);
            StartAttachedEffect_pal(g_collision_result.object_18, 26, shooter);
        }
        ret = g_collision_result.object_18;
    } else {
    FastVecSub(local, ray_end, ray_start);
    spark_trail_create_pal(ray_start, local, ray_end, 0);
    ret = 0;
    }
    return ret;
}


