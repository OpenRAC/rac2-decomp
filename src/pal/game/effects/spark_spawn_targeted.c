#include "common.h"
#include "structs/vector.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/collision.h"

#include "pvars/thrown_shot.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "structs/moby_blocks.h"
#include "structs/orbit_spark.h"

typedef struct {
    float out0[4];          /* 0x00: ang0 through the two angle helpers, times amp0 */
    float out1[4];          /* 0x10: the same for ang1 */
    float start[4];         /* 0x20: copied from the owner's position each frame */
    float pos[4];           /* 0x30: follows the target */
    float ang0[3];          /* 0x40 */
    float rate0[3];         /* 0x4C */
    float amp0[3];          /* 0x58 */
    float ang1[3];          /* 0x64 */
    float rate1[3];         /* 0x70 */
    float amp1[3];          /* 0x7C */
    int life;               /* 0x88: timer, frees the record when it expires */
    char *owner;            /* 0x8C */
    char *target;           /* 0x90 */
    int time;               /* 0x94: timer, also counts the approach */
    int duration;           /* 0x98 */
    int hit;                /* 0x9C */
} SparkTargetedSlot;

extern int g_spark_slot_pool MACRO_ADDR;

/* Starts a new spark on a free slot, flying toward the target with random spin and speed. */
void spark_spawn_targeted_pal(Moby *self, char *target, int count)
{
    int pool = g_spark_slot_pool;
    char *position = self->position;
    char *target_position = target + 0x10;
    ThrownShotVars *data = self->pvars;
    OrbitSpark *p;
    TargetInfo *info;
    float v[4];
    int i;
    for (i = 0; i < 12; i++) {
        p = (OrbitSpark *)(pool + i * 0xA0);
        if (p->owner == 0) {
            p->owner = self;
            data->frames++;
            qcopy(p->start, position);
            p->angle_a[0] = math_random_float_range(-3.1415927f, 3.1415927f);
            p->angle_a[1] = math_random_float_range(-3.1415927f, 3.1415927f);
            p->angle_a[2] = math_random_float_range(-3.1415927f, 3.1415927f);
            p->angle_b[0] = math_random_float_range(-3.1415927f, 3.1415927f);
            p->angle_b[1] = math_random_float_range(-3.1415927f, 3.1415927f);
            p->angle_b[2] = math_random_float_range(-3.1415927f, 3.1415927f);
            p->turn_a[0] = math_random_signed_float_range(0.001f, 0.05f);
            p->turn_a[1] = math_random_signed_float_range(0.001f, 0.05f);
            p->turn_a[2] = math_random_signed_float_range(0.001f, 0.05f);
            p->turn_b[0] = math_random_signed_float_range(0.001f, 0.05f);
            p->turn_b[1] = math_random_signed_float_range(0.001f, 0.05f);
            p->turn_b[2] = math_random_signed_float_range(0.001f, 0.05f);
            p->radius_a[0] = math_random_float_range(3.25f, 6.75f);
            p->radius_a[1] = math_random_float_range(3.25f, 6.75f);
            p->radius_a[2] = math_random_float_range(3.25f, 6.75f);
            p->radius_b[0] = math_random_float_range(1.25f, 4.75f);
            p->radius_b[1] = math_random_float_range(1.25f, 4.75f);
            p->radius_b[2] = math_random_float_range(1.25f, 4.75f);
            vec_clear_128(p);
            vec_clear_128(p->start_wobble);
            p->time_left = count;
            p->flight_time = count;
            p->target = target;
            p->has_arrived = 0;
            p->linger = 17;
            info = moby_get_target_info(target);
            if (info) {
                gravity_get_dir_at_object(target, v, 1);
                FastVecScale(v, v, info->aim_height);
                FastVecAdd(p->end, v, target + 0x10);
            } else {
                qcopy(p->end, target_position);
            }
            break;
        }
    }
}

extern void part_spawn_hit_sparks_pal(void *pos, int count, int mode);
extern int StartAttachedEffect_pal(char *target, int kind, int value);
static inline WeaponRow *Class31DEE8At(int index)
{
    return (WeaponRow *)&g_weapon_table[index].is_weapon;
}

/* Steps every record the owner holds: refreshes its start from the owner, advances the two
   angle triples (faster while the approach timer runs), and while it has a target moves its
   position towards it. When the approach timer expires and the target is still live, it
   sends one hit packet (make_hit_descriptor/QueueMobyImpact) and marks the record; when the life
   timer expires the record is released and the owner's count drops. */
void spark_update_targeted_pal(Moby *owner)
{
    float v[4];
    struct {
        char pad_00[0x18];
        unsigned char kind;
        unsigned char mode;
        short id;
        char pad_1c[0x14];
    } packet;
    ThrownShotVars *ctx = owner->pvars;
    SparkTargetedSlot *slot;
    TargetInfo *other;
    float ratio;
    float damage;
    float boost = 100.0f;
    int i;

    for (i = 0; i < 12; i++) {
        if (((SparkTargetedSlot *)g_spark_slot_pool)[i].owner != owner)
            continue;
        slot = &((SparkTargetedSlot *)g_spark_slot_pool)[i];
        qcopy(slot->start, owner->position);
        if (slot->time) {
            slot->ang0[0] = FastAddRotations(slot->ang0[0], slot->rate0[0] * boost);
            slot->ang0[1] = FastAddRotations(slot->ang0[1], slot->rate0[1] * boost);
            slot->ang0[2] = FastAddRotations(slot->ang0[2], slot->rate0[2] * boost);
            slot->ang1[0] = FastAddRotations(slot->ang1[0], slot->rate1[0] * boost);
            slot->ang1[1] = FastAddRotations(slot->ang1[1], slot->rate1[1] * boost);
            slot->ang1[2] = FastAddRotations(slot->ang1[2], slot->rate1[2] * boost);
        } else {
            slot->ang0[0] = FastAddRotations(slot->ang0[0], slot->rate0[0]);
            slot->ang0[1] = FastAddRotations(slot->ang0[1], slot->rate0[1]);
            slot->ang0[2] = FastAddRotations(slot->ang0[2], slot->rate0[2]);
            slot->ang1[0] = FastAddRotations(slot->ang1[0], slot->rate1[0]);
            slot->ang1[1] = FastAddRotations(slot->ang1[1], slot->rate1[1]);
            slot->ang1[2] = FastAddRotations(slot->ang1[2], slot->rate1[2]);
        }
        slot->out0[0] = FastCos(slot->ang0[0]) * slot->amp0[0];
        slot->out0[1] = FastSin(slot->ang0[1]) * slot->amp0[1];
        slot->out0[2] = -FastSin(slot->ang0[2]) * slot->amp0[2];
        slot->out1[0] = FastCos(slot->ang1[0]) * slot->amp1[0];
        slot->out1[1] = FastSin(slot->ang1[1]) * slot->amp1[1];
        slot->out1[2] = -FastSin(slot->ang1[2]) * slot->amp1[2];
        if (slot->target) {
            other = moby_get_target_info(slot->target);
            if (other) {
                gravity_get_dir_at_object(slot->target, v, 1);
                FastVecScale(v, v, other->aim_height);
                FastVecAdd(slot->pos, v, slot->target + 0x10);
            } else {
                qcopy(slot->pos, slot->target + 0x10);
            }
            ratio = IntToFloat(slot->time);
            ratio /= IntToFloat(slot->duration);
            lerp_vector(slot->pos, slot->start, slot->pos, 1.0f - ratio);
        }
        if (!fast_dec_word_timer(&slot->time))
            continue;
        if (*(int *)(slot->target + 0x98) && !slot->hit) {
            FastVecSub(v, slot->pos, slot->start);
            vec_scale_to_length(v, v, PAL_SPEED(PER_SEC(2)));
            damage = Class31DEE8At(g_item_slot_to_record[ITEM_PLASMA_COIL])->damage_more[0];
            make_hit_descriptor(&packet, owner, 0x210000, v, damage);
            packet.kind = 1;
            packet.mode = 3;
            packet.id = owner->oclass;
            QueueMobyImpact(slot->target, &packet);
            slot->hit = 1;
            part_spawn_hit_sparks_pal(slot->pos, 10, 1);
            StartAttachedEffect_pal(slot->target, 28, (int)owner->parent);
        }
        if (fast_dec_word_timer(&slot->life)) {
            slot->owner = 0;
            --ctx->frames;
        }
    }
}
