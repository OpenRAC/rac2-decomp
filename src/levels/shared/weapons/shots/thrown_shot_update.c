#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ThrownShotVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 timer;
    /* 0x14 */ u8 pad_14[0x8];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 sound;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x10];
    /* 0x38 */ void *hit_object;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
} ThrownShotVars;

typedef struct __attribute__((packed, aligned(4))) { long long a; int b; } QueryParams;
typedef struct { char *target; int zero; } QueryExclude;
typedef struct { char *item; } Candidate;
typedef struct { unsigned char pad[28]; unsigned char entry; } DamageClasses;
typedef struct { char pad[112]; float value; char tail[108]; } DamageClass;
typedef struct { char pad[132]; int value; } SoundRecord;

extern char g_area_hit_targets[];
extern const QueryParams g_thrown_shot_query_params;
extern char g_item_slot_to_record[];
extern char g_hero_l00_position[];
extern char g_sound_state[];
extern char g_weapon_l00_table[];
extern int g_thrown_shot_initialized SDATA(D_L00_001B0134);

extern void vec_transform_or_copy(void *, void *);
extern void part_steer_effect_direction(int, void *, int);
extern void FastVecAdd(void *, void *, void *);
extern s32 snd_set_voice_pitch_bend(int, int);
extern void FastVecScale(void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern void vec_clear_128(void *);
extern void moby_forward_position_call(void *, void *, int);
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
extern void ref_L00_003CA730_00(void *, void *);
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

/* Per-frame update of a thrown shot. It flies forward, sticks to or hits things it touches, explodes to damage nearby enemies, plays its sound and removes itself when its time runs out. */
void thrown_shot_update(Moby *self)
{
    char prev_pos[16] __attribute__((aligned(16)));
    union { char v[16]; QueryParams params; } scratch __attribute__((aligned(16)));
    union {
        char raw[32];
        struct { char *targets[4]; QueryExclude exclude; } query;
    } message __attribute__((aligned(16)));
    int count, i, j, hit_count;
    ThrownShotVars *vars = self->pvars;
    Moby *hit_object;
    char *hit_info;

    vec_transform_or_copy(self->position, self->position);
    switch (self->state) {
    case 0:
        self->state = 1;
        vars->sound = -1;
        vars->unk_24 = -1;
    case 1:
        qcopy(prev_pos, self->position);
        part_steer_effect_direction(vars->unk_44, vars, 0);
        FastVecAdd(self->position, self->position, vars);
        snd_set_voice_pitch_bend(vars->sound, vars->unk_24 + math_random_int_range(-200, 200));
        hit_count = coll_process_hit(self->position, 0, self, 0, 0.45f);
        for (i = 0; i < hit_count; i++) {
            hit_object = ((Candidate *)g_area_hit_targets)[i].item;
            hit_info = moby_get_private_value_0(hit_object);
            if (hit_object->oclass == MOBY_CLASS_PLASMA_COIL || hit_object == g_hero.moby
                || !((s16)hit_object->flags & MOBY_IS_TARGET))
                continue;
            if (hit_info) {
                qcopy(self->position, hit_object->position);
                moby_forward_position_call(hit_object, scratch.v, 1);
                FastVecScale(scratch.v, scratch.v, *(float *)(hit_info + 0x10));
                FastVecAdd(self->position, self->position, scratch.v);
            }
            vars->hit_object = hit_object;
            vars->timer = 15;
            self->state = 2;
            qcopy(scratch.v, vars);
            vec_clear_128(vars);
            vec_scale_to_length(scratch.v, scratch.v, 0.033333335f);
            make_hit_descriptor(message.raw, self, 0x210000, scratch.v,
                          ((DamageClass *)g_weapon_l00_table)[((DamageClasses *)g_item_slot_to_record)->entry].value);
            *(unsigned char *)(message.raw + 24) = 1;
            *(unsigned char *)(message.raw + 25) = 3;
            *(short *)(message.raw + 26) = self->oclass;
            QueueMobyImpact(hit_object, message.raw);
            part_spawn_hit_sparks(self->position, 10, 1);
            StartAttachedEffect(hit_object, 28, (int)self->parent);
            break;
        }
        if (!vars->hit_object) {
            int did_hit;
            if (CollLine(prev_pos, self->position, 2, self, 0))
                did_hit = 1;
            else
                did_hit = coll_test_point(self->position, 2, self, 0.1f) != 0;
            if (did_hit == 1) {
                qcopy(self->position, g_hero_l00_position);
                FastVecScale(scratch.v, g_hero_l00_position + 0x20, 0.0009765625f);
                vec_scale_to_length(scratch.v, scratch.v, 0.1f);
                FastVecAdd(self->position, scratch.v, self->position);
                vars->timer = 15;
                self->state = 2;
                part_spawn_hit_sparks(self->position, 15, 0);
            }
        }
        if (fast_dec_word_timer(&vars->timer)) {
            self->state = 4;
            vars->timer = 161;
        }
        break;
    case 2: {
        char *hit_info;
        if (vars->hit_object) {
            hit_info = moby_get_private_value_0(vars->hit_object);
            if (hit_info) {
                moby_forward_position_call(vars->hit_object, scratch.v, 1);
                FastVecScale(scratch.v, scratch.v, *(float *)(hit_info + 0x10));
                FastVecAdd(self->position, scratch.v, ((char *)vars->hit_object) + 0x10);
            }
        }
        if (fast_dec_word_timer(&vars->timer)) {
            self->state = 4;
            scratch.params = g_thrown_shot_query_params;
            message.query.exclude = (QueryExclude){vars->hit_object, 0};
            SelectBestTargetInCone(self->position, self->rot_rows, 6.2831855f, 6.2831855f, &count,
                          message.query.targets, 3, &message.query.exclude,
                          10.0f, 0.0f, 0.0f, 0, &scratch.params);
            for (i = 0; i < count; i++) {
                for (j = 4; j >= 0; j--)
                    spark_spawn_targeted(self, message.query.targets[i], 10);
                PlayMobySound(1, 0, self);
            }
        }
        break;
    }
    case 3:
        break;
    case 4: {
        char *hit_info;
        if (vars->hit_object) {
            if (!g_thrown_shot_initialized) {
                g_thrown_shot_initialized = 1;
                PlayMobySound(3, 0, self);
            }
            hit_info = moby_get_private_value_0(vars->hit_object);
            if (hit_info) {
                moby_forward_position_call(vars->hit_object, scratch.v, 1);
                FastVecScale(scratch.v, scratch.v, *(float *)(hit_info + 0x10));
                FastVecAdd(self->position, scratch.v, ((char *)vars->hit_object) + 0x10);
            }
        }
        if (!vars->unk_1C) {
            spark_destroy_moby_free_slot(self);
            if (!vars->hit_object) {
                part_spawn_hit_sparks(self->position, 10, 1);
                PlayMobySound(2, 0, self);
            }
        }
    }
    }
    if (self->state != 4) {
        if (!snd_is_voice_playing_for_owner(self, vars->sound))
            vars->sound = PlayMobySound(0, 4, self);
        if (vars->unk_24 == -1) {
            char *sound_entry = g_sound_state + vars->sound * 112;
            vars->unk_24 = ((SoundRecord *)sound_entry)->value;
        }
    } else if (vars->sound != -1) {
        char *sound_entry = g_sound_state + vars->sound * 112;
        if (*(char **)(sound_entry + 0x88) == self && *(unsigned char *)(sound_entry + 0x74))
            snd_stop_voice(vars->sound);
        vars->sound = -1;
    }
    spark_update_targeted(self);
    glow_ring_update_entries(self);
    if (!save_is_record_value(vars->unk_40, vars->unk_3C)) {
        table_clear_entry_flag(vars->unk_44);
        DeleteMoby(self);
    } else {
        ref_L00_003CA730_00((void *)part_spawn_spark_burst, self);
    }
}
