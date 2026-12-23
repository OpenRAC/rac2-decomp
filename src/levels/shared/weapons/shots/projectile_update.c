#include "common.h"

typedef int TI128 __attribute__((mode(TI)));

extern void moby_set_state(void *, int, int);
extern float mat_fast_helper_a(float, float);
extern float vec_length_xy(char *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(float *, const float *, const float *);
extern void vec_scale_to_length(char *, char *, float);
extern int PlayMobySound(int, int, char *);
extern void snd_stop_voice(int);
extern int math_fast_float_d(void *);
extern void moby_mark_spawned(void *);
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
extern void moby_update_effect_by_class(char *);
extern void SpawnActorPuff(void *);
extern void part_spawn_trail_at_owner(void *);
extern char *g_hit_l02_result;

/* Update for a projectile moby. It flies along its direction, leaves a trail of points, hits things or leaves the map, then removes itself. */
void projectile_l02_update(unsigned char *moby)
{
    float old_position[4] __attribute__((aligned(16)));
    union {
        TI128 q;
        float f[4];
    } tail_point;
    float step[4] __attribute__((aligned(16)));
    char hit_packet[48] __attribute__((aligned(16)));
    float impact[4] __attribute__((aligned(16)));
    unsigned char *pvars = *(unsigned char **)(moby + 0x68);
    char *hit_moby, *info;
    int i;

    tail_point.q = 0;
    tail_point.f[0] = -0.3f;
    tail_point.f[3] = 1.0f;
    switch ((unsigned char)moby[0x20]) {
    case 0: {
        int random;
        moby_set_state(moby, 1, -1);
        random = func_001163B0();
        *(int *)(pvars + 0x60) = 0;
        *(int *)(pvars + 0x7c) = -1;
        pvars[0x74] = random & 1;
        *(float *)(moby + 0xf8) = mat_fast_helper_a(*(float *)pvars, *(float *)(pvars + 4));
        *(float *)(moby + 0xf4) = -mat_fast_helper_a(vec_length_xy(pvars), *(float *)(pvars + 8));
        euler_rotation_basis(moby + 0xc0, moby + 0xf0);
        matrix_mul_vec3(&tail_point, &tail_point, moby + 0xc0);
        FastVecAdd(&tail_point, &tail_point, moby + 0x10);
        vec_scale_to_length((char *)&step, (char *)&tail_point, 0.01f);
        qcopy(pvars + 0x20, &tail_point);
        for (i = 0; i < 3; i++) {
            FastVecAdd(pvars + 0x30 + i * 16, pvars + 0x20 + i * 16, &step);
        }
        pvars[0x79] = 2;
    }
    /* Fall through to the first movement update. */
    case 1: {
        unsigned char *sound_slot;
        int sound_id;
        *(float *)(moby + 0xf8) = mat_fast_helper_a(*(float *)pvars, *(float *)(pvars + 4));
        *(float *)(moby + 0xf4) = -mat_fast_helper_a(vec_length_xy(pvars), *(float *)(pvars + 8));
        *(float *)(pvars + 0x60) -= 0.1f;
        if (*(float *)(pvars + 0x60) <= -8.0f) {
            *(float *)(pvars + 0x60) += 8.0f;
        }
        matrix_mul_vec3(&tail_point, &tail_point, moby + 0xc0);
        FastVecAdd(&tail_point, &tail_point, moby + 0x10);
        qcopy(&old_position, moby + 0x10);
        FastVecAdd(moby + 0x10, moby + 0x10, pvars);
        sound_id = *(int *)(pvars + 0x7c);
        sound_slot = g_sound_state + sound_id * 0x70;
        if (*(char **)(sound_slot + 0x88) != moby || !sound_slot[0x74]) {
            *(int *)(pvars + 0x7c) = PlayMobySound(0, 4, moby);
        }
        if (CollLine(&old_position, moby + 0x10, 0, *(int *)(moby + 0xb8), 0)) {
            hit_moby = g_hit_l02_result;
            if (hit_moby) {
                make_hit_descriptor(hit_packet, moby, 0x10001, pvars, *(float *)(pvars + 0x6c));
                hit_packet[0x18] = 5;
                hit_packet[0x19] = 3;
                *(unsigned short *)(hit_packet + 0x1a) = *(unsigned short *)(moby + 0xaa);
                QueueMobyImpact(hit_moby, hit_packet);
                PlayMobySound(1, 0, moby);
                info = moby_get_private_value_0(hit_moby);
                if (info) {
                    moby_forward_position_call(hit_moby, &step, 1);
                    FastVecScale(&impact, &step, *(float *)(info + 0x10));
                    FastVecAdd(&impact, &impact, hit_moby + 0x10);
                }
            } else {
                PlayMobySound(1, 0, moby);
            }
            moby_update_effect_by_class(moby);
            moby[0x20] = 2;
            *(unsigned short *)(moby + 0x34) |= 0x41;
        }
        if (math_fast_float_d(pvars + 0x70) ||
            *(float *)(moby + 0x10) < 2.0f || *(float *)(moby + 0x10) > 1021.0f ||
            *(float *)(moby + 0x14) < 2.0f || *(float *)(moby + 0x14) > 1021.0f ||
            *(float *)(moby + 0x18) < 2.0f || *(float *)(moby + 0x18) > 1021.0f) {
            moby[0x20] = 2;
            *(unsigned short *)(moby + 0x34) |= 0x41;
            qcopy(moby + 0x10, &old_position);
            break;
        }
        if (!pvars[0x7a]) {
            FastVecSub((float *)&step, (float *)(pvars + 0x10), (float *)pvars);
            if (*(float *)(pvars + 0x64) < FastVecLength(&step)) {
                vec_scale_to_length((char *)&step, (char *)&step, *(float *)(pvars + 0x64));
            } else {
                pvars[0x7a] = 1;
            }
            FastVecAdd(pvars, pvars, &step);
        }
        if (!(unsigned char)pvars[0x77]) {
            SpawnActorPuff(moby);
            pvars[0x77] = pvars[0x78];
        } else {
            pvars[0x77]--;
        }
        if (!(unsigned char)pvars[0x79]) {
            for (i = 3; i > 0; i--) {
                qcopy(pvars + 0x20 + i * 16, pvars + 0x10 + i * 16);
            }
            qcopy(pvars + 0x20, &tail_point);
            pvars[0x79] = 2;
        } else {
            pvars[0x79]--;
        }
        break;
    }
    case 2: {
        unsigned char *sound_slot;
        int sound_id;
        sound_id = *(int *)(pvars + 0x7c);
        if (sound_id != -1) {
            sound_slot = g_sound_state + sound_id * 0x70;
            if (*(char **)(sound_slot + 0x88) == moby && sound_slot[0x74]) {
                snd_stop_voice(sound_id);
            }
        }
        *(int *)(pvars + 0x7c) = -1;
        moby_mark_spawned(moby);
        return;
    }
    }
    if (moby[0x20] == 1) {
        gfx_add_draw_callback_third(part_spawn_trail_at_owner, moby);
    }
}
