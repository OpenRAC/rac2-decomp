#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/save.h"
#include "vector_math.h"

#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "structs/moby_blocks.h"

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
extern char g_nearby_mobys_l00[];
extern const QueryParams g_thrown_shot_query_params;
extern CollisionHit g_collision_hit_l00;
extern int g_thrown_shot_initialized SDATA(D_L00_001B0134);
extern void part_spawn_hit_sparks_pal(void *, int, int);
extern int StartAttachedEffect_pal(void *, int, int);
extern void spark_spawn_targeted_pal(void *, void *, int);
extern void part_spawn_spark_burst_pal(void *);
extern void spark_update_targeted_pal(void *);
extern int coll_process_hit(void *, int, void *, int, float);
extern Moby *SelectBestTargetInCone(void *, void *, float, float, int *, void *, int, void *,
                           float, float, float, int, void *);

/* Updates a flying shot. It moves, damages what it touches, bursts into sparks, sets off a blast around it and then goes away (PAL: 50 Hz timings). */
void shot_moby_update_pal(Moby *self)
{
    char previous_position[16] __attribute__((aligned(16)));
    union { char v[16]; QueryParams params; } temp __attribute__((aligned(16)));
    union {
        char raw[32];
        struct { char *targets[4]; QueryExclude exclude; } query;
    } event __attribute__((aligned(16)));
    int target_count, i, j, hit_count;
    ShotMobyVars *state = self->pvars;
    Moby *obj;
    TargetInfo *target_data;

    vec_transform_or_copy(self->position, self->position);
    switch (self->state) {
    case 0:
        self->state = 1;
        state->sound = -1;
        state->unk_24 = -1;
    case 1:
        qcopy(previous_position, self->position);
        part_steer_effect_direction(state->unk_44, state, 0);
        FastVecAdd(self->position, self->position, state);
        snd_set_voice_pitch_bend(state->sound, state->unk_24 + math_random_int_range(-200, 200));
        hit_count = coll_process_hit(self->position, 0, self, 0, 0.45f);
        for (i = 0; i < hit_count; i++) {
            obj = ((Candidate *)g_nearby_mobys_l00)[i].item;
            target_data = moby_get_target_info(obj);
            if (obj->oclass == MOBY_CLASS_PLASMA_COIL || obj == g_hero.moby
                || !((s16)obj->flags & MOBY_IS_TARGET))
                continue;
            if (target_data) {
                qcopy(self->position, obj->position);
                gravity_get_dir_at_object(obj, temp.v, 1);
                FastVecScale(temp.v, temp.v, target_data->aim_height);
                FastVecAdd(self->position, self->position, temp.v);
            }
            state->target = obj;
            state->timer = 12;
            self->state = 2;
            qcopy(temp.v, state);
            vec_clear_128(state);
            vec_scale_to_length(temp.v, temp.v, PAL_SPEED(PER_SEC(2)));
            make_hit_descriptor(event.raw, self, 0x210000, temp.v,
                          (&g_weapon_table_l00[g_item_slot_to_record[ITEM_PLASMA_COIL]])->damage);
            *(unsigned char *)(event.raw + 24) = 1;
            *(unsigned char *)(event.raw + 25) = 3;
            *(short *)(event.raw + 26) = self->oclass;
            QueueMobyImpact(obj, event.raw);
            part_spawn_hit_sparks_pal(self->position, 10, 1);
            StartAttachedEffect_pal(obj, 28, (int)self->parent);
            break;
        }
        if (!state->target) {
            int hit;
            if (CollLine(previous_position, self->position, 2, self, 0))
                hit = 1;
            else
                hit = coll_test_point(self->position, 2, self, 0.1f) != 0;
            if (hit == 1) {
                qcopy(self->position, g_collision_hit_l00.point.i);
                FastVecScale(temp.v, g_collision_hit_l00.normal.i, 0.0009765625f);
                vec_scale_to_length(temp.v, temp.v, 0.1f);
                FastVecAdd(self->position, temp.v, self->position);
                state->timer = 12;
                self->state = 2;
                part_spawn_hit_sparks_pal(self->position, 15, 0);
            }
        }
        if (fast_dec_word_timer(&state->timer)) {
            self->state = 4;
            state->timer = 134;
        }
        break;
    case 2: {
        TargetInfo *info;
        if (state->target) {
            info = moby_get_target_info(state->target);
            if (info) {
                gravity_get_dir_at_object(state->target, temp.v, 1);
                FastVecScale(temp.v, temp.v, info->aim_height);
                FastVecAdd(self->position, temp.v, (state->target) + 0x10);
            }
        }
        if (fast_dec_word_timer(&state->timer)) {
            self->state = 4;
            temp.params = g_thrown_shot_query_params;
            event.query.exclude = (QueryExclude){state->target, 0};
            SelectBestTargetInCone(self->position, self->rot_rows, (2 * PI), (2 * PI), &target_count,
                          event.query.targets, 3, &event.query.exclude,
                          10.0f, 0.0f, 0.0f, 0, &temp.params);
            for (i = 0; i < target_count; i++) {
                for (j = 4; j >= 0; j--)
                    spark_spawn_targeted_pal(self, event.query.targets[i], 10);
                PlayMobySound(1, 0, self);
            }
        }
        break;
    }
    case 3:
        break;
    case 4: {
        TargetInfo *info;
        if (state->target) {
            if (!g_thrown_shot_initialized) {
                g_thrown_shot_initialized = 1;
                PlayMobySound(3, 0, self);
            }
            info = moby_get_target_info(state->target);
            if (info) {
                gravity_get_dir_at_object(state->target, temp.v, 1);
                FastVecScale(temp.v, temp.v, info->aim_height);
                FastVecAdd(self->position, temp.v, (state->target) + 0x10);
            }
        }
        if (!state->unk_1C) {
            spark_destroy_moby_free_slot(self);
            if (!state->target) {
                part_spawn_hit_sparks_pal(self->position, 10, 1);
                PlayMobySound(2, 0, self);
            }
        }
    }
    }
    if (self->state != 4) {
        if (!snd_is_voice_playing_for_owner(self, state->sound))
            state->sound = PlayMobySound(0, 4, self);
        if (state->unk_24 == -1) {
            VoicePoolRow *sound_record = VOICE_ROW(state->sound);
            state->unk_24 = sound_record->voice.pitch_bend;
        }
    } else if (state->sound != -1) {
        VoicePoolRow *sound_record = VOICE_ROW(state->sound);
        if ((char *)sound_record->voice.moby == self && sound_record->voice.state)
            snd_stop_voice(state->sound);
        state->sound = -1;
    }
    spark_update_targeted_pal(self);
    glow_ring_update_entries(self);
    if (!save_is_record_value(state->unk_40, state->unk_3C)) {
        effect_slot_free(state->unk_44);
        DeleteMoby(self);
    } else {
        gfx_register_overlay_draw_callback(part_spawn_spark_burst_pal, self);
    }
}
