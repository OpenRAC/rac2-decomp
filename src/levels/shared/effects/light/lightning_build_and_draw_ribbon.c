#include "common.h"
#include "pvars/moving_effect.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/particles.h"

/* The grouped quadword copy: the R5900 lq/sq pair with both addresses in registers. */


extern void ref_L00_003BCE28_00(void *out, void *a, void *b, void *c, void *d, float f);


extern void DrawTaperedTwoLayerRibbon(void *a0, unsigned int a1, void *a2, int a3);

/* Walks eight steps of a state block. Each step adds the block's two constant vectors
   to its two moving ones, then the shared helper builds the step's own vector from the
   four of them, scaled by the step's share of the whole. The block's two counts choose
   the range the block is finally emitted with. */
/* Builds a bendy lightning ribbon from eight points and draws it. The brightness depends on how far along the effect is. */
void lightning_build_and_draw_ribbon(char *moby, char *state)
{
    VecQuad points[8];
    VecQuad controls[3];
    VecQuad *start_control = &controls[1];
    VecQuad *end_control = &controls[2];
    VecQuad *end_offset = (VecQuad *)(state + 0x10);
    char *start_point = state + 0x20;
    char *end_point = state + 0x30;
    int i;
    float fraction;
    int half_duration;
    int progress;

    i = 0;
    do {
        fraction = IntToFloat(i) / IntToFloat(7);
        *start_control = *(VecQuad *)state;
        *end_control = *end_offset;
        FastVecAdd(start_control, start_control, start_point);
        FastVecAdd(end_control, end_control, end_point);
        ref_L00_003BCE28_00(&points[i], start_point, end_point, start_control, end_control, fraction);
        i++;
    } while (i < 8);

    half_duration = *(int *)(state + 0x9C) >> 1;
    progress = *(int *)(state + 0x98);
    if (progress >= half_duration)
        /* The count is 9 although only eight points were built above. */
        DrawTaperedTwoLayerRibbon(moby, math_random_int_range(0x40, 0x80), points, 9);
    else
        DrawTaperedTwoLayerRibbon(moby, math_random_int_range(0, 0x40), points, 9);
}

/* One of the thirty 0xA0-byte records at g_spark_slot_records that effect_update_spark_slots updates for
   its owner. Measured layout; the field roles are inferred from this function alone. */
typedef struct {
    float out0[4];          /* 0x00: ang0 through the two angle helpers, times amp0 */
    float out1[4];          /* 0x10: the same for ang1 */
    VecQuad start;        /* 0x20: copied from the owner's position each frame */
    VecQuad pos;          /* 0x30: follows the target */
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
} Slot;

extern Slot g_spark_slot_records[];


/* Returns the weapon table record at the given index. */
static inline WeaponRow *Class3BBB68At(int index)
{
    return (WeaponRow *)&g_weapon_l00_table[index].is_weapon;
}

/* Steps every record the owner holds: refreshes its start from the owner, advances the two
   angle triples (faster while the approach timer runs), and while it has a target moves its
   position towards it. When the approach timer expires and the target is still live, it
   sends one hit packet (make_hit_descriptor/QueueMobyImpact) and marks the record; when the life
   timer expires the record is released and the owner's count drops. */
/* Updates every spark slot owned by this effect: it spins them, moves them toward the target,
   deals damage when they arrive, and frees them when their time runs out. */
void effect_update_spark_slots(Moby *owner)
{
    float v[4];
    struct {
        char pad_00[0x18];
        unsigned char kind;
        unsigned char mode;
        short id;
        char pad_1c[0x14];
    } packet;
    MovingEffectVars *ctx = owner->pvars;
    Slot *slot;
    char *other;
    float ratio;
    int i;

    for (i = 0; i < 30; i++) {
        if (g_spark_slot_records[i].owner != owner)
            continue;
        slot = &g_spark_slot_records[i];
        slot->start = *(VecQuad *)owner->position;
        if (slot->time) {
            slot->ang0[0] = FastAddRotations(slot->ang0[0], slot->rate0[0] * 100.0f);
            slot->ang0[1] = FastAddRotations(slot->ang0[1], slot->rate0[1] * 100.0f);
            slot->ang0[2] = FastAddRotations(slot->ang0[2], slot->rate0[2] * 100.0f);
            slot->ang1[0] = FastAddRotations(slot->ang1[0], slot->rate1[0] * 100.0f);
            slot->ang1[1] = FastAddRotations(slot->ang1[1], slot->rate1[1] * 100.0f);
            slot->ang1[2] = FastAddRotations(slot->ang1[2], slot->rate1[2] * 100.0f);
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
                moby_forward_position_call(slot->target, v, 1);
                FastVecScale(v, v, *(float *)(other + 0x10));
                FastVecAdd(&slot->pos, v, slot->target + 0x10);
            } else {
                slot->pos = *(VecQuad *)(slot->target + 0x10);
            }
            ratio = IntToFloat(slot->time);
            ratio /= IntToFloat(slot->duration);
            lerp_vector(&slot->pos, &slot->start, &slot->pos, 1.0f - ratio);
        }
        if (!fast_dec_word_timer(&slot->time))
            continue;
        if (*(int *)(slot->target + 0x98) && !slot->hit) {
            FastVecSub((char *)v, (char *)&slot->pos, (char *)&slot->start);
            vec_scale_to_length(v, v, 0.033333335f);
            make_hit_descriptor(&packet, owner, 0x210000, v, Class3BBB68At(g_item_slot_to_record[ITEM_PLASMA_COIL])->damage_more[0]);
            packet.kind = 1;
            packet.mode = 3;
            packet.id = owner->oclass;
            QueueMobyImpact(slot->target, &packet);
            StartAttachedEffect(slot->target, 0x3E, (int)owner->parent);
            PlayMobySound(1, 0, owner);
            vec_scale_to_length(v, v, -1.0f);
            part_l00_spawn_spark_burst_2(&slot->pos, v, 9, 0xFF0000);
            slot->hit = 1;
        }
        if (fast_dec_word_timer(&slot->life)) {
            slot->owner = 0;
            --ctx->delay;
        }
    }
}
