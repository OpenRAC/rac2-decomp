#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateImpactProjectileVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0xC];
    /* 0x24 */ s32 unk_24;
} UpdateImpactProjectileVars;

typedef int Quadword __attribute__((mode(TI)));
extern float g_rotation_step_degrees __attribute__((sda));
extern int g_ground_effect_texture_a __attribute__((sda));
extern int g_ground_effect_texture_b __attribute__((sda));
extern char *g_aim_target_moby[];
extern char g_particle_template[] __attribute__((sda));
extern int coll_sweep_from_object(float, float, float, void *, void *, int, int, int, int);
extern void moby_set_state(void *, int, int);
extern void FastVecAdd(void *, void *, void *);
extern void make_hit_descriptor(void *, void *, int, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern int coll_test_point(void *, int, void *, float);
extern void FastVecScale(void *, void *, float);
extern void vec_clear_128(void *);
extern float math_random_float_range(float, float);
extern void *part_spawn_ground_effect(void *, int, int, int, int, void *, float, float, float, int);
extern void DeleteMoby(void *);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);
extern void gfx_draw_two_layered_sprites(void *);

/* Updates the moving object, handles impact/timeout, and emits its death particles. */
/* Moves a flying shot and removes it with a burst when it hits something or times out. */
void UpdateImpactProjectile(Moby *object)
{
    float position[4];
    char collision[48];
    float velocity[4];
    float direction[4];
    UpdateImpactProjectileVars *state = object->pvars;
    float size;
    if (++state->unk_24 > 240) {
        coll_sweep_from_object(0.6f, state->unk_14, 0.0f, object, object->position, 0x10001, 0, 1, 0);
        moby_set_state(object, 1, -1);
    }
    switch (object->state) {
    case 0:
        FastVecAdd(position, object->position, state);
        make_hit_descriptor(collision, object, 1, state, state->unk_14);
        *(unsigned short *)(collision + 26) = (u16)object->oclass;
        if ((CollLine(object->position, position, 0, object, collision) ||
             coll_test_point(object->position, 0, object, 0.3f)) &&
             (g_aim_target_moby[0] == 0 || g_aim_target_moby[0] != state->unk_10)) {
            coll_sweep_from_object(0.6f, state->unk_14, 0.0f, object, object->position, 0x10001, 0, 1, 0);
            moby_set_state(object, 1, -1);
            return;
        }
        *(Quadword *)object->position = *(Quadword *)position;
        FastVecScale(velocity, state, -0.5f);
        vec_clear_128(direction);
        break;
    case 1:
        size = math_random_float_range(8.0f, 10.0f);
        part_spawn_ground_effect(object->position, 15, g_ground_effect_texture_a, 0, 10, g_particle_template, size * 0.3f, size, 0.0f, 0);
        part_spawn_ground_effect(object->position, 15, g_ground_effect_texture_b, 1, -10, g_particle_template, size * 0.04f, size * 0.4f, 0.0f, 0);
        DeleteMoby(object);
        return;
    }
    math_apply_axis_rotation_to_quat(object->rot_rows[2], object->rot_rows[2], object->rot_rows[1], g_rotation_step_degrees * 0.017453294f);
    math_apply_axis_rotation_to_quat(object->rot_rows, object->rot_rows, object->rot_rows[1], g_rotation_step_degrees * 0.017453294f);
    gfx_add_draw_callback_third(gfx_draw_two_layered_sprites, object);
}
