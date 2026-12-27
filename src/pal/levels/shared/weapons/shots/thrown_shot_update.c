#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/collision.h"
#include "game/save.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/thrown_shot.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "structs/moby_blocks.h"
#include "pal_frames.h"

typedef struct __attribute__((packed, aligned(4))) { long long a; int b; } QueryParams;

typedef struct { char *target; int zero; } QueryExclude;

typedef struct { char *item; } Candidate;

extern char g_nearby_mobys_l00[];
extern const QueryParams g_thrown_shot_query_params;
extern CollisionHit g_collision_hit_l00;
extern int g_thrown_shot_initialized SDATA(D_L00_001B0134);
extern void part_spawn_hit_sparks_pal(void *, int, int);
extern int StartAttachedEffect_pal(void *, int, Moby *);
extern void spark_spawn_targeted_pal(void *, void *, int);
extern void part_spawn_spark_burst_pal(void *);
extern void spark_update_targeted_pal(void *);
extern int coll_process_hit(void *, int, void *, int, float);
extern Moby *SelectBestTargetInCone(void *, void *, float, float, int *, void *, int, void *,
                           float, float, float, int, void *);

/* Per-frame update of a thrown shot. It flies forward, sticks to or hits things it touches, explodes to damage nearby enemies, plays its sound and removes itself when its time runs out (PAL: 50 Hz). */
void thrown_shot_update_pal(Moby *self)
{
    char prev_pos[16] __attribute__((aligned(16)));
    union { char v[16]; QueryParams params; } temp __attribute__((aligned(16)));
    union {
        char raw[32];
        struct { char *targets[4]; QueryExclude exclude; } query;
    } event __attribute__((aligned(16)));
    int count, i, j, hit_count;
    ThrownShotVars *vars = self->pvars;
    Moby *hit_moby;
    TargetInfo *hit_info;

    vec_transform_or_copy(self->position, self->position);
    switch (self->state) {
    case 0:
        self->state = 1;
        vars->sound = -1;
        vars->start_pitch = -1;
    case 1:
        qcopy(prev_pos, self->position);
        part_steer_effect_direction(vars->effect_slot, vars, 0);
        FastVecAdd(self->position, self->position, vars);
        snd_set_voice_pitch_bend(vars->sound, vars->start_pitch + math_random_int_range(-200, 200));
        hit_count = coll_process_hit(self->position, 0, self, 0, 0.45f);
        for (i = 0; i < hit_count; i++) {
            hit_moby = ((Candidate *)g_nearby_mobys_l00)[i].item;
            hit_info = moby_get_target_info(hit_moby);
            if (hit_moby->oclass == MOBY_CLASS_PLASMA_COIL || hit_moby == g_hero.moby
                || !((s16)hit_moby->flags & MOBY_IS_TARGET))
                continue;
            if (hit_info) {
                qcopy(self->position, hit_moby->position);
                moby_forward_position_call(hit_moby, temp.v, 1);
                FastVecScale(temp.v, temp.v, hit_info->aim_height);
                FastVecAdd(self->position, self->position, temp.v);
            }
            vars->hit_object = hit_moby;
            vars->timer = 12;
            self->state = 2;
            qcopy(temp.v, vars);
            vec_clear_128(vars);
            vec_scale_to_length(temp.v, temp.v, PAL_SPEED(PER_SEC(2)));
            make_hit_descriptor(event.raw, self, 0x210000, temp.v,
                          (&g_weapon_table_l00[g_item_slot_to_record[ITEM_PLASMA_COIL]])->damage);
            *(unsigned char *)(event.raw + 24) = 1;
            *(unsigned char *)(event.raw + 25) = 3;
            *(short *)(event.raw + 26) = self->oclass;
            QueueMobyImpact(hit_moby, event.raw);
            part_spawn_hit_sparks_pal(self->position, 10, 1);
            StartAttachedEffect_pal(hit_moby, 28, self->parent);
            break;
        }
        if (!vars->hit_object) {
            int did_hit;
            if (CollLine(prev_pos, self->position, 2, self, 0))
                did_hit = 1;
            else
                did_hit = coll_test_point(self->position, 2, self, 0.1f) != 0;
            if (did_hit == 1) {
                qcopy(self->position, g_collision_hit_l00.point.i);
                FastVecScale(temp.v, g_collision_hit_l00.normal.i, 0.0009765625f);
                vec_scale_to_length(temp.v, temp.v, 0.1f);
                FastVecAdd(self->position, temp.v, self->position);
                vars->timer = 12;
                self->state = 2;
                part_spawn_hit_sparks_pal(self->position, 15, 0);
            }
        }
        if (fast_dec_word_timer(&vars->timer)) {
            self->state = 4;
            vars->timer = PAL_FRAMES(161);
        }
        break;
    case 2: {
        TargetInfo *info;
        if (vars->hit_object) {
            info = moby_get_target_info(vars->hit_object);
            if (info) {
                moby_forward_position_call(vars->hit_object, temp.v, 1);
                FastVecScale(temp.v, temp.v, info->aim_height);
                FastVecAdd(self->position, temp.v, vars->hit_object->position);
            }
        }
        if (fast_dec_word_timer(&vars->timer)) {
            self->state = 4;
            temp.params = g_thrown_shot_query_params;
            event.query.exclude = (QueryExclude){vars->hit_object, 0};
            SelectBestTargetInCone(self->position, self->rot_rows, (2 * PI), (2 * PI), &count,
                          event.query.targets, 3, &event.query.exclude,
                          10.0f, 0.0f, 0.0f, 0, &temp.params);
            for (i = 0; i < count; i++) {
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
        if (vars->hit_object) {
            if (!g_thrown_shot_initialized) {
                g_thrown_shot_initialized = 1;
                PlayMobySound(3, 0, self);
            }
            info = moby_get_target_info(vars->hit_object);
            if (info) {
                moby_forward_position_call(vars->hit_object, temp.v, 1);
                FastVecScale(temp.v, temp.v, info->aim_height);
                FastVecAdd(self->position, temp.v, vars->hit_object->position);
            }
        }
        if (!vars->frames) {
            spark_destroy_moby_free_slot(self);
            if (!vars->hit_object) {
                part_spawn_hit_sparks_pal(self->position, 10, 1);
                PlayMobySound(2, 0, self);
            }
        }
    }
    }
    if (self->state != 4) {
        if (!snd_is_voice_playing_for_owner(self, vars->sound))
            vars->sound = PlayMobySound(0, 4, self);
        if (vars->start_pitch == -1) {
            VoicePoolRow *sound_entry = VOICE_ROW(vars->sound);
            vars->start_pitch = sound_entry->voice.pitch_bend;
        }
    } else if (vars->sound != -1) {
        VoicePoolRow *sound_entry = VOICE_ROW(vars->sound);
        if ((char *)sound_entry->voice.moby == self && sound_entry->voice.state)
            snd_stop_voice(vars->sound);
        vars->sound = -1;
    }
    spark_update_targeted_pal(self);
    glow_ring_update_entries(self);
    if (!save_is_record_value(vars->weapon_class, vars->weapon_slot)) {
        effect_slot_free(vars->effect_slot);
        DeleteMoby(self);
    } else {
        gfx_register_overlay_draw_callback(part_spawn_spark_burst_pal, self);
    }
}
