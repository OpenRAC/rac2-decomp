#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ProjectileSpawnVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ void *unk_08;
} ProjectileSpawnVars;

/* The private data of the object, as far as this file uses it. */
typedef struct SmallProjectileVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 owner;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 platform;
} SmallProjectileVars;

/* func_L00_003DC2D0 is matched in its own unit, src/levels/shared/effects/effect_clear_finished_entry.c (default flags). */

extern int g_spider_bot_moby __attribute__((sda));

extern int g_tracked_moby_flag __attribute__((sda));

/* Returns 1 when the tracked object exists and is in one of its three active states (5 to 7). */
int tracked_moby_is_active(void)
{
    char *tracked = (char *)g_spider_bot_moby;

    if (tracked == 0)
        return 0;
    return (unsigned int)((unsigned char)tracked[0x20] - 5) < 3;
}

/* Returns the tracked object's flag value, or 0 when there is no tracked object. */
int tracked_moby_get_flag(void)
{
    if (g_spider_bot_moby == 0)
        return 0;
    return g_tracked_moby_flag;
}

extern void helper_set_active_flag(void);

/* Writes the object's state byte (7 when arg0 is zero, 5 otherwise), lets the shared
 * updater run, then writes the caller's value in the object's slot - 10 when it is -1. */
void tracked_moby_set_state(int use_first_state, int slot_value)
{
    char *tracked = (char *)g_spider_bot_moby;
    int value = slot_value;
    char *vars;

    if (tracked == 0)
        return;
    vars = *(char **)(tracked + 0x68);
    if (use_first_state != 0)
        tracked[0x20] = 5;
    else
        tracked[0x20] = 7;
    helper_set_active_flag();
    if (value != -1)
        *(int *)(vars + 0x20) = value;
    else
        *(int *)(vars + 0x20) = 10;
}

extern int g_frame_l00_counter[] __attribute__((sda));

extern char *g_moby_l00_list_head[] __attribute__((sda));

extern float g_same_kind_min_distance __attribute__((sda));

extern float func_002EE2B0(char *a, char *b);

extern void func_00381F80(char *a, char *b);

/* walks the object list once the shared flag is set, stopping at either tracked state and
   otherwise acting on the entries whose handle reports type 0x13 */
/* Looks for other objects of the same kind that are close to the target and passes them to a helper. */
void moby_find_nearby_same_kind(char *target)
{
    char *entry;

    if ((g_frame_l00_counter[0] & 1) == 0)
        return;

    for (entry = g_moby_l00_list_head[0]; entry != 0; entry = *(char **)(entry + 40)) {
        unsigned char state = *(unsigned char *)(entry + 32);

        if (state == 0xFE)
            return;
        if (state == 0xFD)
            return;
        if (entry == 0 || *(int *)(entry + 36) == 0 || *(short *)(*(int *)(entry + 36) + 70) != 0x13)
            continue;
        if (func_002EE2B0(entry + 16, target + 16) < g_same_kind_min_distance)
            func_00381F80(entry, target);
    }
}

/* A moby's update distance (0x30) and draw distance (0x32), as in RAC1's moby layout. */
typedef struct BFObject {
    char pad[0x30];
    unsigned char field_30;
    unsigned char field_31;
    unsigned short field_32;
} BFObject;

extern char *ref_L00_003DBF50_00(int);
extern float ref_L00_003DBF50_01(void);
extern float ref_L00_003DBF50_02(float, float);
extern int g_projectile_buffers_ready SDATA(ref_L00_003DBF50_03);
extern char *g_projectile_effect_buffer_a;
extern char *g_projectile_effect_buffer_b;
extern char *g_projectile_effect_buffer_c;
extern char *ref_L00_003DBF50_07(char *);
extern void ref_L00_003DBF50_08(void);
/* The resident block at 0x189E20 (hero position at +0x80, hero moby at +0x2290). */
extern struct BFPlayer { char pad[0xbf8]; char *target; } g_hero NOT_SDA;
extern float ref_L00_003DBF50_10(char *);
extern void ref_L00_003DBF50_11(char *, char *, char *, float);
extern void ref_L00_003DBF50_12(char *, char *);
extern float g_projectile_speed_min SDATA(ref_L00_003DBF50_13);
extern float g_projectile_speed_max SDATA(ref_L00_003DBF50_14);
extern void ref_L00_003DBF50_15(void *, void *, float);
extern int ref_L00_003DBF50_16(char *, float, float, float, int);

/* Spawns moby class 0xB2E at pos for parent and sets its state up (the three shared buffers
 * on first use), hands dir to the target record at g_hero + 0xBF8 when there is one,
 * and passes dir with a random spread and a random speed through ref_L00_003DBF50_15. */
/* Creates a small projectile for the parent, aimed with a little random spread. */
char *projectile_spawn_small(Moby *parent, int arg, char *pos, char *dir)
{
    float velocity[4];
    Moby *object = ref_L00_003DBF50_00(0xb2e /* moby class 2862 */);
    char *state;
    float length;

    if (object) {
        object->state = 0;
        state = object->pvars;
        ((BFObject *)object)->field_30 = 255;
        ((BFObject *)object)->field_32 = 255;
        *(float *)(state + 0x64) = ref_L00_003DBF50_01();
        *(float *)(state + 0x68) = ref_L00_003DBF50_02(0.3723369836807251f, 0.6283186078071594f);
        *(int *)(state + 0x74) = parent->oclass;
        *(int *)(state + 0x7c) = 0;
        qcopy(object->position, pos);
        object->scale = ref_L00_003DBF50_02(0.01f, 0.0125f);
        object->flags |= MOBY_OWN_MATRIX;
        object->glow_color = 0x7f4080ff;
        *(int *)(state + 0x70) = arg;
        {
            ProjectileSpawnVars *parentState = parent->pvars;

            if (!g_projectile_buffers_ready) {
                char *buffer = parentState->unk_08;

                g_projectile_effect_buffer_a = buffer;
                buffer = ref_L00_003DBF50_07(buffer + 0x100);
                g_projectile_effect_buffer_b = buffer;
                buffer = ref_L00_003DBF50_07(buffer + 0x4b00);
                g_projectile_effect_buffer_c = buffer;
                ref_L00_003DBF50_07(buffer + 0xa0);
                ref_L00_003DBF50_08();
                g_projectile_buffers_ready = 1;
            }
        }
        if (g_hero.target) {
            length = ref_L00_003DBF50_10(dir);
            if (length == 0.0f)
                length = 1.0f;
            ref_L00_003DBF50_11(g_hero.target, pos, dir, length);
            qcopy(state, dir);
        } else {
            ref_L00_003DBF50_12(object, state);
        }
        qcopy(velocity, dir);
        velocity[0] += ref_L00_003DBF50_02(-0.15f, 0.15f);
        velocity[1] += ref_L00_003DBF50_02(-0.15f, 0.15f);
        length = ref_L00_003DBF50_02(g_projectile_speed_min * (1.0f / 60.0f),
                                     g_projectile_speed_max * (1.0f / 60.0f));
        ref_L00_003DBF50_15(velocity, velocity, length * 0.5f);
        *(int *)(state + 0x6c) = 96;
        *(int *)(state + 0x60) = 680;
        *(int *)(state + 0x78) = ref_L00_003DBF50_16(object, 1.0f, 1.0f, 1.0f, 0);
    }
    return object;
}


extern float FastAddRotations(float, float);
extern void vec_clear_128(void *);
extern void euler_rotation_basis(void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void make_hit_descriptor(void *, int, int, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern int coll_test_point(void *, int, void *, float);
extern int coll_sweep_from_object(int, float, void *, int, float, float, int, int, int);
extern void moby_set_state(void *, int, int);
extern int moby_transform_point_by_attachment(void *, int, void *, void *);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern void *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);
extern int moby_transform_point_and_rotation_by_parent(void *, int, void *, void *, void *, void *);
extern int moby_get_parent_transformed_point(void *, int, void *, void *);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float, float, float, int,
                          float, int, int, int, int, int);
extern void DeleteMoby(void *);
extern void gfx_add_draw_callback_third(void *, void *);
extern void part_spawn_bursts_at_moby(void *);
extern int g_hit_l00_result NOT_SDA;
extern int g_small_projectile_particle_color __attribute__((sda));
extern char g_default_vector[] MACRO_ADDR;

/* state 0: advances the object by its data's velocity; a collision deals damage and destroys it unless
   D_L00_001BF218 equals the data's type, otherwise it spawns three trail particles and grows its scale
   factor; state 1: spawns an explosion and deletes the object */
/* Per-frame update of a small flying projectile. It moves, damages what it hits, leaves a smoke trail, and explodes when it hits something. */
void small_projectile_update(Moby *object)
{
    float scale[4];
    float next[4];
    char query[48];
    float velocity[4];
    float zero[4];
    float pos[4];
    SmallProjectileVars *vars = object->pvars;
    float size0, size1, size2, spread;

    switch (object->state) {
    case 0:
        vars->unk_18 = FastAddRotations(vars->unk_18, vars->unk_1C);
        vec_clear_128(scale);
        scale[1] = vars->unk_18 * 0.25f;
        scale[0] = vars->unk_18 * 0.5f;
        scale[2] = vars->unk_18;
        euler_rotation_basis(object->rot_rows, scale);
        FastVecAdd(next, object->position, vars);
        make_hit_descriptor(query, vars->owner, 1, vars, vars->unk_14);
        *(unsigned short *)(query + 0x1a) = (u16)object->oclass;
        if (CollLine(object->position, next, 0, object, query) || coll_test_point(object->position, 0, object, 0.3f)) {
            if (g_hit_l00_result) {
                if (g_hit_l00_result != vars->owner) {
                    coll_sweep_from_object(vars->owner, 0.3f, object->position, 0x10001, vars->unk_14, 0, 0, 1, 0);
                    moby_set_state(object, 1, -1);
                    return;
                }
            } else {
                coll_sweep_from_object(vars->owner, 0.3f, object->position, 0x10001, vars->unk_14, 0, 0, 1, 0);
                moby_set_state(object, 1, -1);
                return;
            }
        }
        qcopy(object->position, next);
        FastVecScale(velocity, vars, -0.5f);
        vec_clear_128(zero);
        if (vars->platform) {
            moby_transform_point_by_attachment(object, vars->platform, object->position, pos);
            FastVecAdd(velocity, velocity, pos);
        }
        size0 = math_random_float_range(1.0f, 1.5f) * (vars->unk_20 * 210000.0f);
        spread = math_random_float_range(0.2f, 0.4f);
        part_spawn_gravity_fade(object->position, velocity, 5, g_small_projectile_particle_color, 3, 0x4f, 0, size0,
                      spread * (vars->unk_20 * 210000.0f), 0.0f, 0);
        qcopy(pos, object->position);
        pos[0] += math_random_signed_float_range(0.0f, 0.15f);
        pos[1] += math_random_signed_float_range(0.0f, 0.15f);
        pos[2] += math_random_signed_float_range(0.0f, 0.15f);
        size1 = math_random_float_range(1.0f, 1.5f) * (vars->unk_20 * 210000.0f);
        spread = math_random_float_range(0.1f, 0.3f);
        part_spawn_gravity_fade(pos, velocity, 5, g_small_projectile_particle_color, 7, 0x5f, 0, size1,
                      spread * (vars->unk_20 * 210000.0f), 0.0f, 0);
        pos[0] += math_random_signed_float_range(0.0f, 0.15f);
        pos[1] += math_random_signed_float_range(0.0f, 0.15f);
        pos[2] += math_random_signed_float_range(0.0f, 0.15f);
        size2 = math_random_float_range(1.0f, 1.5f) * (vars->unk_20 * 210000.0f);
        spread = math_random_float_range(0.2f, 0.4f);
        part_spawn_gravity_fade(pos, velocity, 5, g_small_projectile_particle_color, 12, 0x7f, 0, size2,
                      spread * (vars->unk_20 * 210000.0f), 0.0f, 0);
        if (vars->platform) {
            moby_transform_point_and_rotation_by_parent(object, vars->platform, object->position, object->rot, object->position, object->rot);
            moby_get_parent_transformed_point(object, vars->platform, vars, vars);
        }
        break;
    case 1:
        SpawnExplosionEffects(object, g_default_vector, object->position, 0.0f, 0.0f, 10, 0, 16, 0.0f, 0.0f, 9.0f, 1.0f, -1,
                      15.0f, 0, 9, -1, 0, 0x810001);
        DeleteMoby(object);
        return;
    }
    if (vars->unk_20 < 1.0f)
        vars->unk_20 += 0.025f;
    object->scale = math_random_float_range(0.01f, 0.0125f) * vars->unk_20;
    gfx_add_draw_callback_third(part_spawn_bursts_at_moby, object);
}
