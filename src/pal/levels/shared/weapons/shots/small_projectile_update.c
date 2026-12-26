/* func_PAL_L00_003E3968, the PAL copy of func_L00_003DF710: the same C, where func_002ABBB8
   becomes func_PAL_002AC718. */
#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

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


extern struct BFPlayer { char pad[0xbf8]; char *target; } g_hero NOT_SDA;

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
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float, int,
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
void small_projectile_update_pal(Moby *object)
{
    float scale[4];
    float next[4];
    char query[48];
    float velocity[4];
    float zero[4];
    float pos[4];
    SmallProjectileVars *data = object->pvars;
    float size0, size1, size2, spread;

    switch (object->state) {
    case 0:
        data->unk_18 = FastAddRotations(data->unk_18, data->unk_1C);
        vec_clear_128(scale);
        scale[1] = data->unk_18 * 0.25f;
        scale[0] = data->unk_18 * 0.5f;
        scale[2] = data->unk_18;
        euler_rotation_basis(object->rot_rows, scale);
        FastVecAdd(next, object->position, data);
        make_hit_descriptor(query, data->owner, 1, data, data->unk_14);
        *(unsigned short *)(query + 0x1a) = (u16)object->oclass;
        if (CollLine(object->position, next, 0, object, query) || coll_test_point(object->position, 0, object, 0.3f)) {
            if (g_hit_l00_result) {
                if (g_hit_l00_result != data->owner) {
                    coll_sweep_from_object(data->owner, 0.3f, object->position, 0x10001, data->unk_14, 0, 0, 1, 0);
                    moby_set_state(object, 1, -1);
                    return;
                }
            } else {
                coll_sweep_from_object(data->owner, 0.3f, object->position, 0x10001, data->unk_14, 0, 0, 1, 0);
                moby_set_state(object, 1, -1);
                return;
            }
        }
        qcopy(object->position, next);
        FastVecScale(velocity, data, -0.5f);
        vec_clear_128(zero);
        if (data->platform) {
            moby_transform_point_by_attachment(object, data->platform, object->position, pos);
            FastVecAdd(velocity, velocity, pos);
        }
        size0 = math_random_float_range(1.0f, 1.5f) * (data->unk_20 * 210000.0f);
        spread = math_random_float_range(0.2f, 0.4f);
        part_spawn_gravity_fade(object->position, velocity, 5, g_small_projectile_particle_color, 3, 0x4f, 0, size0,
                      spread * (data->unk_20 * 210000.0f), 0.0f, 0);
        qcopy(pos, object->position);
        pos[0] += math_random_signed_float_range(0.0f, 0.15f);
        pos[1] += math_random_signed_float_range(0.0f, 0.15f);
        pos[2] += math_random_signed_float_range(0.0f, 0.15f);
        size1 = math_random_float_range(1.0f, 1.5f) * (data->unk_20 * 210000.0f);
        spread = math_random_float_range(0.1f, 0.3f);
        part_spawn_gravity_fade(pos, velocity, 5, g_small_projectile_particle_color, 7, 0x5f, 0, size1,
                      spread * (data->unk_20 * 210000.0f), 0.0f, 0);
        pos[0] += math_random_signed_float_range(0.0f, 0.15f);
        pos[1] += math_random_signed_float_range(0.0f, 0.15f);
        pos[2] += math_random_signed_float_range(0.0f, 0.15f);
        size2 = math_random_float_range(1.0f, 1.5f) * (data->unk_20 * 210000.0f);
        spread = math_random_float_range(0.2f, 0.4f);
        part_spawn_gravity_fade(pos, velocity, 5, g_small_projectile_particle_color, 12, 0x7f, 0, size2,
                      spread * (data->unk_20 * 210000.0f), 0.0f, 0);
        if (data->platform) {
            moby_transform_point_and_rotation_by_parent(object, data->platform, object->position, object->rot, object->position, object->rot);
            moby_get_parent_transformed_point(object, data->platform, data, data);
        }
        break;
    case 1:
        SpawnExplosionEffects_pal(object, g_default_vector, object->position, 0.0f, 0.0f, 10, 0, 16, 0.0f, 0.0f, 9.0f, 1.0f, -1,
                      15.0f, 0, 9, -1, 0, 0x810001);
        DeleteMoby(object);
        return;
    }
    if (data->unk_20 < 1.0f)
        data->unk_20 += 0.025f;
    object->scale = math_random_float_range(0.01f, 0.0125f) * data->unk_20;
    gfx_add_draw_callback_third(part_spawn_bursts_at_moby, object);
}
