#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateInterpolatedParticleEmitterVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 sound_slot;
    /* 0x40 */ void *unk_40;
} UpdateInterpolatedParticleEmitterVars;

extern int g_hero_l03_mode;
extern char g_effect_descriptor_default[] __attribute__((sda)), g_collision_start_point[], g_sound_state[];
extern float g_vars_drift_rate_a __attribute__((sda)), g_vars_drift_rate_b __attribute__((sda));
extern void DeleteMoby(void *);
extern int moby_transform_point_and_rotation_by_parent(void *,void *,void *,void *,void *,void *);
extern void FastVecSub(void *,void *,void *),vec_transform_by_object_or_given(void *,void *,void *,int);
extern void lerp_vector(void *,void *,void *,float),FastVecAdd(void *,void *,void *);
extern float ApproachValue(void *,float,float);
extern void matrix_mul_vec3(void *,void *,void *);
extern void moby_set_state(void *,int,int),make_hit_descriptor(void *,void *,int,void *,float);
extern int CollLine(void *,void *,int,void *,void *);
extern float math_random_angle(void),math_random_float_range(float,float),FastCos(float),FastSin(float);
extern void part_spawn_emitter_pair_pal(void *,void *,void *),vec_random_direction(void *,float,float);
extern int math_random_int_below(int),PlayMobySound(int,int,void *),fast_dec_word_timer(void *);
extern void snd_stop_voice(int),gfx_add_draw_callback_first(void *,void *),gfx_l03_draw_glowing_beam(void *);

/* Interpolates the emitter position, keeps it relative to its attachment,
 * emits particles while active, and releases its sound and object after fading. */
void UpdateInterpolatedParticleEmitter_pal(Moby *moby) {
    float offset_step[4], ray_start[4], ray_end[4], hit[12], spawn_vec[4], spawn_vel[4];
    UpdateInterpolatedParticleEmitterVars *vars = moby->pvars;
    char *position, *sound_slot;
    float angle, speed;

    if (g_hero_l03_mode == 2) {
        DeleteMoby(moby);
        return;
    }
    position = moby->position;
    if (vars->unk_40) {
        moby_transform_point_and_rotation_by_parent(moby, vars->unk_40, position, moby->rot, position, moby->rot);
        FastVecSub(position, position, ((char *)vars->unk_40) + 0x10);
        vec_transform_by_object_or_given(vars->unk_40, position, position, 0);
    }
    lerp_vector(offset_step, vars, vars->unk_10, vars->unk_20);
    FastVecAdd(position, position, offset_step);
    ApproachValue(&vars->unk_20, 1.0f, vars->unk_24);
    if (vars->unk_40) {
        matrix_mul_vec3(position, position, ((char *)vars->unk_40) + 0xC0);
        FastVecAdd(position, position, ((char *)vars->unk_40) + 0x10);
    }
    switch ((unsigned char)(s8)moby->state) {
    case 0:
        vars->sound_slot = -1;
        if (vars->unk_20 > 0.5f)
            moby_set_state(moby, 1, -1);
        break;
    case 1:
        qcopy(ray_start, position);
        qcopy(ray_end, position);
        ray_end[2] -= vars->unk_20 * 5.0f;
        make_hit_descriptor(hit, moby, 0x10001, g_effect_descriptor_default, (float)vars->unk_38);
        if (CollLine(ray_start, ray_end, 0, moby, hit) && !vars->unk_40) {
            angle = math_random_angle();
            speed = math_random_float_range(0, 0.5f) * (0.020000001f);
            spawn_vec[0] = FastCos(angle) * speed;
            spawn_vec[1] = FastSin(angle) * speed;
            spawn_vec[2] = 0;
            spawn_vec[2] = math_random_float_range(1, 2) * (0.020000001f);
            part_spawn_emitter_pair_pal(moby, g_collision_start_point, spawn_vec);
        }
        if (!vars->unk_40 && !math_random_int_below(2)) {
            qcopy(spawn_vec, position);
            spawn_vec[2] -= math_random_float_range(0, 5);
            vec_random_direction(spawn_vel, 0, 0.040000003f);
            part_spawn_emitter_pair_pal(moby, spawn_vec, spawn_vel);
        }
        sound_slot = (char *)(vars->sound_slot * 0x70);
        sound_slot = (char *)((int)sound_slot + (int)g_sound_state);
        if (*(char **)((u8 *)sound_slot + 0x88) != moby || !((unsigned char *)sound_slot)[0x74])
            vars->sound_slot = PlayMobySound(0, 4, moby);
        if (vars->unk_34 < 1)
            ApproachValue(&vars->unk_34, 1, 0.080000006f);
        if (fast_dec_word_timer((char *)vars + 0x28))
            moby_set_state(moby, 2, -1);
        break;
    case 2:
        ApproachValue(&vars->unk_34, 0, 0.040000003f);
        if (vars->unk_34 <= 0) {
            int handle = vars->sound_slot;
            if (handle != -1) {
                int offset = handle * 0x70;
                char *slot = g_sound_state + offset;
                if (*(char **)((u8 *)slot + 0x88) == moby && ((unsigned char *)slot)[0x74])
                    snd_stop_voice(handle);
            }
            vars->sound_slot = -1;
            DeleteMoby(moby);
            return;
        }
        break;
    }
    vars->unk_2C += g_vars_drift_rate_a * (0.020000001f);
    if (vars->unk_2C > 1)
        vars->unk_2C -= 1;
    else if (vars->unk_2C < 1)
        vars->unk_2C += 1;
    vars->unk_30 += g_vars_drift_rate_b * (0.020000001f);
    if (vars->unk_30 > 1)
        vars->unk_30 -= 1;
    gfx_add_draw_callback_first(gfx_l03_draw_glowing_beam, moby);
}
