#include "common.h"
#include "pvars/projectile3.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"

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
extern SoundVoices g_sound_state;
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

/* Update for a projectile moby. It flies along its direction, leaves a trail of points, hits things or leaves the map, then removes itself. */
void projectile_l02_update_pal(Moby *moby)
{
    float old_position[4] __attribute__((aligned(16)));
    union {
        VecQuad q;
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
        pvars->fade = 0;
        pvars->sound_id = -1;
        pvars->side = random & 1;
        moby->rot[2] = fast_arc_tan(pvars->velocity_x, pvars->velocity_y);
        moby->rot[1] = -fast_arc_tan(vec_length_xy(pvars), pvars->velocity_z);
        euler_rotation_basis(moby->rot_rows, moby->rot);
        matrix_mul_vec3(&tail_point, &tail_point, moby->rot_rows);
        FastVecAdd(&tail_point, &tail_point, moby->position);
        vec_scale_to_length((char *)&step, (char *)&tail_point, 0.01f);
        qcopy(pvars->last_trail_points, &tail_point);
        for (i = 0; i < 3; i++) {
            FastVecAdd((unsigned char *)pvars + 0x30 + i * 16, ((unsigned char *)pvars->last_trail_points) + i * 16, &step);
        }
        pvars->trail_delay = 2;
    }
    /* Fall through to the first movement update. */
    case 1: {
        VoicePoolRow *sound_slot;
        int sound_id;
        moby->rot[2] = fast_arc_tan(pvars->velocity_x, pvars->velocity_y);
        moby->rot[1] = -fast_arc_tan(vec_length_xy(pvars), pvars->velocity_z);
        pvars->fade -= 0.1f;
        if (pvars->fade <= -8.0f) {
            pvars->fade += 8.0f;
        }
        matrix_mul_vec3(&tail_point, &tail_point, moby->rot_rows);
        FastVecAdd(&tail_point, &tail_point, moby->position);
        qcopy(&old_position, moby->position);
        FastVecAdd(moby->position, moby->position, pvars);
        sound_id = pvars->sound_id;
        sound_slot = VOICE_ROW(sound_id);
        if ((char *)sound_slot->voice.moby != moby || !sound_slot->voice.state) {
            pvars->sound_id = PlayMobySound(0, 4, moby);
        }
        if (CollLine(&old_position, moby->position, 0, (int)moby->parent, 0)) {
            hit_moby = g_hit_l02_result;
            if (hit_moby) {
                make_hit_descriptor(hit_packet, moby, 0x10001, pvars, pvars->damage);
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
            moby_update_effect_by_class_pal(moby);
            moby->state = 2;
            moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        }
        if (fast_dec_word_timer(&pvars->life) ||
            moby->position[0] < 2.0f || moby->position[0] > 1021.0f ||
            moby->position[1] < 2.0f || moby->position[1] > 1021.0f ||
            moby->position[2] < 2.0f || moby->position[2] > 1021.0f) {
            moby->state = 2;
            moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            qcopy(moby->position, &old_position);
            break;
        }
        if (!pvars->spark_delay) {
            FastVecSub((float *)&step, pvars->trail_points, (float *)pvars);
            if (pvars->approach_rate < FastVecLength(&step)) {
                vec_scale_to_length((char *)&step, (char *)&step, pvars->approach_rate);
            } else {
                pvars->spark_delay = 1;
            }
            FastVecAdd(pvars, pvars, &step);
        }
        if (!(unsigned char)pvars->interval) {
            spawn_actor_puff_pal(moby);
            pvars->interval = pvars->start_interval;
        } else {
            pvars->interval--;
        }
        if (!(unsigned char)pvars->trail_delay) {
            for (i = 3; i > 0; i--) {
                qcopy(((unsigned char *)pvars->last_trail_points) + i * 16, ((unsigned char *)pvars->trail_points) + i * 16);
            }
            qcopy(pvars->last_trail_points, &tail_point);
            pvars->trail_delay = 2;
        } else {
            pvars->trail_delay--;
        }
        break;
    }
    case 2: {
        VoicePoolRow *sound_slot;
        int sound_id;
        sound_id = pvars->sound_id;
        if (sound_id != -1) {
            sound_slot = VOICE_ROW(sound_id);
            if ((char *)sound_slot->voice.moby == moby && sound_slot->voice.state) {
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
