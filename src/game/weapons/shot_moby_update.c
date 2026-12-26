#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ShotMobyVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 timer;
    /* 0x14 */ u8 pad_14[0x8];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 sound;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x10];
    /* 0x38 */ void *target;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
} ShotMobyVars;

typedef struct __attribute__((packed, aligned(4))) { long long a; int b; } QueryParams;
typedef struct { char *target; int zero; } QueryExclude;
typedef struct { char *item; } Candidate;
typedef struct { unsigned char pad[28]; unsigned char entry; } DamageClasses;
typedef struct { char pad[112]; float value; char tail[108]; } DamageClass;
typedef struct { char pad[132]; int value; } SoundRecord;

extern char g_nearby_mobys[];
extern const QueryParams g_shot_query_params;
extern char g_item_slot_to_record[];
extern char g_coll_hit_position[];
extern char g_sound_state[];
extern char g_weapon_table[];
extern int g_shot_moby_initialized SDATA(D_001AFDF4);

extern void vec_transform_or_copy(void *, void *);
extern void part_steer_effect_direction(int, void *, int);
extern void FastVecAdd(void *, void *, void *);
extern s32 snd_set_voice_pitch_bend(int, int);
extern void FastVecScale(void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern void vec_clear_128(void *);
extern void gravity_get_dir_at_object(void *, void *, int);
extern void part_spawn_hit_sparks(void *, int, int);
extern int StartAttachedEffect(void *, int, int);
extern void make_hit_descriptor(void *, void *, int, void *, float);
extern void QueueMobyImpact(void *, void *);
extern void spark_spawn_targeted(void *, void *, int);
extern void part_spawn_spark_burst(void *);
extern void spark_destroy_moby_free_slot(void *);
extern void snd_stop_voice(int);
extern void spark_update_targeted(void *);
extern void glow_ring_update_entries(void *);
extern void table_clear_entry_flag(int);
extern void DeleteMoby(void *);
extern void gfx_register_overlay_draw_callback(void *, void *);
extern int math_random_int_range(int, int);
extern int coll_process_hit(void *, int, void *, int, float);
extern int CollLine(void *, void *, int, void *, int);
extern int coll_test_point(void *, int, void *, float);
extern int fast_dec_word_timer(void *);
extern int PlayMobySound(int, int, void *);
extern int snd_is_voice_playing_for_owner(void *, int);
extern int save_is_record_value(int, int);
extern char *moby_get_private_value_0(void *);
extern char *SelectBestTargetInCone(void *, void *, float, float, int *, void *, int, void *,
                           float, float, float, int, void *);

/* Updates a flying shot. It moves, damages what it touches, bursts into sparks, sets off a blast around it and then goes away. */
void shot_moby_update(Moby *moby)
{
    char previous_position[16] __attribute__((aligned(16)));
    union { char v[16]; QueryParams params; } temp __attribute__((aligned(16)));
    union {
        char raw[32];
        struct { char *targets[4]; QueryExclude exclude; } query;
    } event __attribute__((aligned(16)));
    int target_count, i, j, hit_count;
    ShotMobyVars *pvars = moby->pvars;
    Moby *target;
    char *target_data;

    vec_transform_or_copy(moby->position, moby->position);
    switch (moby->state) {
    case 0:
        moby->state = 1;
        pvars->sound = -1;
        pvars->unk_24 = -1;
    case 1:
        qcopy(previous_position, moby->position);
        part_steer_effect_direction(pvars->unk_44, pvars, 0);
        FastVecAdd(moby->position, moby->position, pvars);
        snd_set_voice_pitch_bend(pvars->sound, pvars->unk_24 + math_random_int_range(-200, 200));
        hit_count = coll_process_hit(moby->position, 0, moby, 0, 0.45f);
        for (i = 0; i < hit_count; i++) {
            target = ((Candidate *)g_nearby_mobys)[i].item;
            target_data = moby_get_private_value_0(target);
            if (target->oclass == MOBY_CLASS_PLASMA_COIL || target == g_hero.moby
                || !((s16)target->flags & 0x1000))
                continue;
            if (target_data) {
                qcopy(moby->position, target->position);
                gravity_get_dir_at_object(target, temp.v, 1);
                FastVecScale(temp.v, temp.v, *(float *)(target_data + 0x10));
                FastVecAdd(moby->position, moby->position, temp.v);
            }
            pvars->target = target;
            pvars->timer = 15;
            moby->state = 2;
            qcopy(temp.v, pvars);
            vec_clear_128(pvars);
            vec_scale_to_length(temp.v, temp.v, 0.033333335f);
            make_hit_descriptor(event.raw, moby, 0x210000, temp.v,
                          ((DamageClass *)g_weapon_table)[((DamageClasses *)g_item_slot_to_record)->entry].value);
            *(unsigned char *)(event.raw + 24) = 1;
            *(unsigned char *)(event.raw + 25) = 3;
            *(short *)(event.raw + 26) = moby->oclass;
            QueueMobyImpact(target, event.raw);
            part_spawn_hit_sparks(moby->position, 10, 1);
            StartAttachedEffect(target, 28, (int)moby->parent);
            break;
        }
        if (!pvars->target) {
            int hit;
            if (CollLine(previous_position, moby->position, 2, moby, 0))
                hit = 1;
            else
                hit = coll_test_point(moby->position, 2, moby, 0.1f) != 0;
            if (hit == 1) {
                qcopy(moby->position, g_coll_hit_position);
                FastVecScale(temp.v, g_coll_hit_position + 0x20, 0.0009765625f);
                vec_scale_to_length(temp.v, temp.v, 0.1f);
                FastVecAdd(moby->position, temp.v, moby->position);
                pvars->timer = 15;
                moby->state = 2;
                part_spawn_hit_sparks(moby->position, 15, 0);
            }
        }
        if (fast_dec_word_timer(&pvars->timer)) {
            moby->state = 4;
            pvars->timer = 161;
        }
        break;
    case 2: {
        char *info;
        if (pvars->target) {
            info = moby_get_private_value_0(pvars->target);
            if (info) {
                gravity_get_dir_at_object(pvars->target, temp.v, 1);
                FastVecScale(temp.v, temp.v, *(float *)(info + 0x10));
                FastVecAdd(moby->position, temp.v, ((char *)pvars->target) + 0x10);
            }
        }
        if (fast_dec_word_timer(&pvars->timer)) {
            moby->state = 4;
            temp.params = g_shot_query_params;
            event.query.exclude = (QueryExclude){pvars->target, 0};
            SelectBestTargetInCone(moby->position, moby->rot_rows, 6.2831855f, 6.2831855f, &target_count,
                          event.query.targets, 3, &event.query.exclude,
                          10.0f, 0.0f, 0.0f, 0, &temp.params);
            for (i = 0; i < target_count; i++) {
                for (j = 4; j >= 0; j--)
                    spark_spawn_targeted(moby, event.query.targets[i], 10);
                PlayMobySound(1, 0, moby);
            }
        }
        break;
    }
    case 3:
        break;
    case 4: {
        char *info;
        if (pvars->target) {
            if (!g_shot_moby_initialized) {
                g_shot_moby_initialized = 1;
                PlayMobySound(3, 0, moby);
            }
            info = moby_get_private_value_0(pvars->target);
            if (info) {
                gravity_get_dir_at_object(pvars->target, temp.v, 1);
                FastVecScale(temp.v, temp.v, *(float *)(info + 0x10));
                FastVecAdd(moby->position, temp.v, ((char *)pvars->target) + 0x10);
            }
        }
        if (!pvars->unk_1C) {
            spark_destroy_moby_free_slot(moby);
            if (!pvars->target) {
                part_spawn_hit_sparks(moby->position, 10, 1);
                PlayMobySound(2, 0, moby);
            }
        }
    }
    }
    if (moby->state != 4) {
        if (!snd_is_voice_playing_for_owner(moby, pvars->sound))
            pvars->sound = PlayMobySound(0, 4, moby);
        if (pvars->unk_24 == -1) {
            char *sound_record = g_sound_state + pvars->sound * 112;
            pvars->unk_24 = ((SoundRecord *)sound_record)->value;
        }
    } else if (pvars->sound != -1) {
        char *sound_record = g_sound_state + pvars->sound * 112;
        if (*(char **)(sound_record + 0x88) == moby && *(unsigned char *)(sound_record + 0x74))
            snd_stop_voice(pvars->sound);
        pvars->sound = -1;
    }
    spark_update_targeted(moby);
    glow_ring_update_entries(moby);
    if (!save_is_record_value(pvars->unk_40, pvars->unk_3C)) {
        table_clear_entry_flag(pvars->unk_44);
        DeleteMoby(moby);
    } else {
        gfx_register_overlay_draw_callback((void *)part_spawn_spark_burst, moby);
    }
}
