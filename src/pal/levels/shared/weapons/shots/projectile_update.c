#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct Projectile3Vars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x30];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ u8 pad_68[0x4];
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ u8 pad_70[0xC];
    /* 0x7C */ s32 sound_id;
} Projectile3Vars;

typedef int TI128 __attribute__((mode(TI)));
extern void moby_set_state(void *, int, int);
extern float fast_arc_tan(float, float);
extern float vec_length_xy(char *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(float *, const float *, const float *);
extern void vec_scale_to_length(char *, char *, float);
extern int PlayMobySound(int, int, char *);
extern void snd_stop_voice(int);
extern int fast_dec_word_timer(void *);
extern void DeleteMoby(void *);
extern void gfx_add_draw_callback_third(void *, void *);
extern unsigned char g_sound_state[];
extern int func_001163B0(void);
extern void euler_rotation_basis(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern float FastVecLength(void *);
extern void FastVecScale(void *, void *, float);
extern int CollLine(void *, void *, int, int, int);
extern void make_hit_descriptor(void *, void *, int, void *, float);
extern void QueueMobyImpact(void *, void *);
extern char *moby_get_private_value_0(void *);
extern void moby_forward_position_call(void *, void *, int);
extern void moby_update_effect_by_class_pal(char *);
extern void spawn_actor_puff_pal(void *);
extern void part_spawn_trail_at_owner(void *);
extern char *g_hit_l02_result;

/* Updates a projectile: flies it forward, plays its sound, hits what it touches, spawns trail puffs and
   removes itself at the map edge (PAL: 50 Hz timings). */
void projectile_l02_update_pal(Moby *obj)
{
    float old[4] __attribute__((aligned(16)));
    union {
        TI128 q;
        float f[4];
    } point;
    float step[4] __attribute__((aligned(16)));
    char packet[48] __attribute__((aligned(16)));
    float impact[4] __attribute__((aligned(16)));
    Projectile3Vars *vars = obj->pvars;
    char *hit, *info;
    int i;

    point.q = 0;
    point.f[0] = -0.3f;
    point.f[3] = 1.0f;
    switch ((unsigned char)obj->state) {
    case 0: {
        int random;
        moby_set_state(obj, 1, -1);
        random = func_001163B0();
        vars->unk_60 = 0;
        vars->sound_id = -1;
        ((unsigned char *)vars)[0x74] = random & 1;
        obj->rot[2] = fast_arc_tan(*(float *)vars, vars->unk_04);
        obj->rot[1] = -fast_arc_tan(vec_length_xy(vars), vars->unk_08);
        euler_rotation_basis(obj->rot_rows, obj->rot);
        matrix_mul_vec3(&point, &point, obj->rot_rows);
        FastVecAdd(&point, &point, obj->position);
        vec_scale_to_length((char *)&step, (char *)&point, 0.01f);
        qcopy(vars->unk_20, &point);
        for (i = 0; i < 3; i++) {
            FastVecAdd((unsigned char *)vars + 0x30 + i * 16, (unsigned char *)vars + 0x20 + i * 16, &step);
        }
        ((unsigned char *)vars)[0x79] = 2;
    }
    /* Fall through to the first movement update. */
    case 1: {
        unsigned char *p;
        int voice_id;
        obj->rot[2] = fast_arc_tan(*(float *)vars, vars->unk_04);
        obj->rot[1] = -fast_arc_tan(vec_length_xy(vars), vars->unk_08);
        vars->unk_60 -= 0.1f;
        if (vars->unk_60 <= -8.0f) {
            vars->unk_60 += 8.0f;
        }
        matrix_mul_vec3(&point, &point, obj->rot_rows);
        FastVecAdd(&point, &point, obj->position);
        qcopy(&old, obj->position);
        FastVecAdd(obj->position, obj->position, vars);
        voice_id = vars->sound_id;
        p = g_sound_state + voice_id * 0x70;
        if (*(char **)(p + 0x88) != obj || !p[0x74]) {
            vars->sound_id = PlayMobySound(0, 4, obj);
        }
        if (CollLine(&old, obj->position, 0, (int)obj->parent, 0)) {
            hit = g_hit_l02_result;
            if (hit) {
                make_hit_descriptor(packet, obj, 0x10001, vars, vars->unk_6C);
                packet[0x18] = 5;
                packet[0x19] = 3;
                *(unsigned short *)(packet + 0x1a) = (u16)obj->oclass;
                QueueMobyImpact(hit, packet);
                PlayMobySound(1, 0, obj);
                info = moby_get_private_value_0(hit);
                if (info) {
                    moby_forward_position_call(hit, &step, 1);
                    FastVecScale(&impact, &step, *(float *)(info + 0x10));
                    FastVecAdd(&impact, &impact, hit + 0x10);
                }
            } else {
                PlayMobySound(1, 0, obj);
            }
            moby_update_effect_by_class_pal(obj);
            obj->state = 2;
            obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        }
        if (fast_dec_word_timer((unsigned char *)vars + 0x70) ||
            obj->position[0] < 2.0f || obj->position[0] > 1021.0f ||
            obj->position[1] < 2.0f || obj->position[1] > 1021.0f ||
            obj->position[2] < 2.0f || obj->position[2] > 1021.0f) {
            obj->state = 2;
            obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            qcopy(obj->position, &old);
            break;
        }
        if (!((unsigned char *)vars)[0x7a]) {
            FastVecSub((float *)&step, vars->unk_10, (float *)vars);
            if (vars->unk_64 < FastVecLength(&step)) {
                vec_scale_to_length((char *)&step, (char *)&step, vars->unk_64);
            } else {
                ((unsigned char *)vars)[0x7a] = 1;
            }
            FastVecAdd(vars, vars, &step);
        }
        if (!(unsigned char)((unsigned char *)vars)[0x77]) {
            spawn_actor_puff_pal(obj);
            ((unsigned char *)vars)[0x77] = ((unsigned char *)vars)[0x78];
        } else {
            ((unsigned char *)vars)[0x77]--;
        }
        if (!(unsigned char)((unsigned char *)vars)[0x79]) {
            for (i = 3; i > 0; i--) {
                qcopy((unsigned char *)vars + 0x20 + i * 16, (unsigned char *)vars + 0x10 + i * 16);
            }
            qcopy(vars->unk_20, &point);
            ((unsigned char *)vars)[0x79] = 2;
        } else {
            ((unsigned char *)vars)[0x79]--;
        }
        break;
    }
    case 2: {
        unsigned char *p;
        int voice_id;
        voice_id = vars->sound_id;
        if (voice_id != -1) {
            p = g_sound_state + voice_id * 0x70;
            if (*(char **)(p + 0x88) == obj && p[0x74]) {
                snd_stop_voice(voice_id);
            }
        }
        vars->sound_id = -1;
        DeleteMoby(obj);
        return;
    }
    }
    if (obj->state == 1) {
        gfx_add_draw_callback_third(part_spawn_trail_at_owner, obj);
    }
}
