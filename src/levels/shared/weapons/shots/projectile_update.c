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
extern void moby_update_effect_by_class(char *);
extern void SpawnActorPuff(void *);
extern void part_spawn_trail_at_owner(void *);
extern char *g_hit_l02_result;

/* Update for a projectile moby. It flies along its direction, leaves a trail of points, hits things or leaves the map, then removes itself. */
void projectile_l02_update(Moby *moby)
{
    float old_position[4] __attribute__((aligned(16)));
    union {
        TI128 q;
        float f[4];
    } tail_point;
    float step[4] __attribute__((aligned(16)));
    char hit_packet[48] __attribute__((aligned(16)));
    float impact[4] __attribute__((aligned(16)));
    Projectile3Vars *pvars = moby->pvars;
    char *hit_moby, *info;
    int i;

    tail_point.q = 0;
    tail_point.f[0] = -0.3f;
    tail_point.f[3] = 1.0f;
    switch ((unsigned char)moby->state) {
    case 0: {
        int random;
        moby_set_state(moby, 1, -1);
        random = func_001163B0();
        pvars->unk_60 = 0;
        pvars->sound_id = -1;
        ((unsigned char *)pvars)[0x74] = random & 1;
        moby->rot[2] = fast_arc_tan(*(float *)pvars, pvars->unk_04);
        moby->rot[1] = -fast_arc_tan(vec_length_xy(pvars), pvars->unk_08);
        euler_rotation_basis(moby->rot_rows, moby->rot);
        matrix_mul_vec3(&tail_point, &tail_point, moby->rot_rows);
        FastVecAdd(&tail_point, &tail_point, moby->position);
        vec_scale_to_length((char *)&step, (char *)&tail_point, 0.01f);
        qcopy(pvars->unk_20, &tail_point);
        for (i = 0; i < 3; i++) {
            FastVecAdd((unsigned char *)pvars + 0x30 + i * 16, (unsigned char *)pvars + 0x20 + i * 16, &step);
        }
        ((unsigned char *)pvars)[0x79] = 2;
    }
    /* Fall through to the first movement update. */
    case 1: {
        unsigned char *sound_slot;
        int sound_id;
        moby->rot[2] = fast_arc_tan(*(float *)pvars, pvars->unk_04);
        moby->rot[1] = -fast_arc_tan(vec_length_xy(pvars), pvars->unk_08);
        pvars->unk_60 -= 0.1f;
        if (pvars->unk_60 <= -8.0f) {
            pvars->unk_60 += 8.0f;
        }
        matrix_mul_vec3(&tail_point, &tail_point, moby->rot_rows);
        FastVecAdd(&tail_point, &tail_point, moby->position);
        qcopy(&old_position, moby->position);
        FastVecAdd(moby->position, moby->position, pvars);
        sound_id = pvars->sound_id;
        sound_slot = g_sound_state + sound_id * 0x70;
        if (*(char **)(sound_slot + 0x88) != moby || !sound_slot[0x74]) {
            pvars->sound_id = PlayMobySound(0, 4, moby);
        }
        if (CollLine(&old_position, moby->position, 0, (int)moby->parent, 0)) {
            hit_moby = g_hit_l02_result;
            if (hit_moby) {
                make_hit_descriptor(hit_packet, moby, 0x10001, pvars, pvars->unk_6C);
                hit_packet[0x18] = 5;
                hit_packet[0x19] = 3;
                *(unsigned short *)(hit_packet + 0x1a) = (u16)moby->oclass;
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
            moby->state = 2;
            moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        }
        if (fast_dec_word_timer((unsigned char *)pvars + 0x70) ||
            moby->position[0] < 2.0f || moby->position[0] > 1021.0f ||
            moby->position[1] < 2.0f || moby->position[1] > 1021.0f ||
            moby->position[2] < 2.0f || moby->position[2] > 1021.0f) {
            moby->state = 2;
            moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            qcopy(moby->position, &old_position);
            break;
        }
        if (!((unsigned char *)pvars)[0x7a]) {
            FastVecSub((float *)&step, pvars->unk_10, (float *)pvars);
            if (pvars->unk_64 < FastVecLength(&step)) {
                vec_scale_to_length((char *)&step, (char *)&step, pvars->unk_64);
            } else {
                ((unsigned char *)pvars)[0x7a] = 1;
            }
            FastVecAdd(pvars, pvars, &step);
        }
        if (!(unsigned char)((unsigned char *)pvars)[0x77]) {
            SpawnActorPuff(moby);
            ((unsigned char *)pvars)[0x77] = ((unsigned char *)pvars)[0x78];
        } else {
            ((unsigned char *)pvars)[0x77]--;
        }
        if (!(unsigned char)((unsigned char *)pvars)[0x79]) {
            for (i = 3; i > 0; i--) {
                qcopy((unsigned char *)pvars + 0x20 + i * 16, (unsigned char *)pvars + 0x10 + i * 16);
            }
            qcopy(pvars->unk_20, &tail_point);
            ((unsigned char *)pvars)[0x79] = 2;
        } else {
            ((unsigned char *)pvars)[0x79]--;
        }
        break;
    }
    case 2: {
        unsigned char *sound_slot;
        int sound_id;
        sound_id = pvars->sound_id;
        if (sound_id != -1) {
            sound_slot = g_sound_state + sound_id * 0x70;
            if (*(char **)(sound_slot + 0x88) == moby && sound_slot[0x74]) {
                snd_stop_voice(sound_id);
            }
        }
        pvars->sound_id = -1;
        DeleteMoby(moby);
        return;
    }
    }
    if (moby->state == 1) {
        gfx_add_draw_callback_third(part_spawn_trail_at_owner, moby);
    }
}
