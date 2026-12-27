#include "common.h"
#include "structs/moby_blocks.h"
#include "pal_units.h"
#include "structs/tumbling_piece.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
/* tumbling_pieces_update_pal, the PAL copy of tumbling_pieces_update: the same C, where 0.033333335f becomes
   0.040000003f; part_emit_spark_particle_pairs becomes part_emit_spark_particle_pairs_pal. */
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"

#ifndef RAC2_T_NODE16_F23626AD8
typedef struct Node16 Node16;
#endif

#ifndef RAC2_T_NODE104_F23626AD8
typedef struct Node104 Node104;
#endif

#ifndef RAC2_T_NODE24_F23626AD8
typedef struct Node24 Node24;
#endif

struct Node16 {
    short h0;
    unsigned char pad2[2];
    unsigned char b4;
    unsigned char b5;
    unsigned char b6;
};

struct Node104 {
    unsigned char pad0[16];
    Node16 *p16;
};

struct Node24 {
    unsigned char pad0[52];
    unsigned short h52;
    unsigned char pad54[50];
    Node104 *p104;
};

#ifndef RAC2_T_OBJ_F23626AD8
#endif

extern char g_tumbling_piece_records[];
extern void part_emit_spark_particle_pairs_pal(void *, int, int);
/* Moves each of this object's 48 flying pieces toward its target. When a piece arrives it hits the target with damage and sparks, and the piece is freed (PAL: 50 Hz hit speed). */
void tumbling_pieces_update_pal(Moby *moby)
{
    VecQuad offset_vec[1];
    HitInfo hit_event;
    TargetInfo *link_data;
    char *current_pos, *start_pos;
    TumblingPiece *active_record;
    TumblingPiece *record;
    int i;
    float fraction, amount;
    for (i = 0; i < 48; i++) {
        record = g_tumbling_piece_records + i * 0xd0;
        if (record->owner != moby) continue;
        current_pos = record->start;
        qcopy(current_pos, record->start_offset);
        if (record->start_moby) {
            link_data = moby_get_target_info(record->start_moby);
            if (link_data) {
                gravity_get_up_direction(*(char **)(&record->start_moby) + 0x10, offset_vec, 1);
                FastVecScale(offset_vec, offset_vec, link_data->aim_height);
                FastVecAdd(offset_vec, offset_vec, *(char **)(&record->start_moby) + 0x10);
                FastVecAdd(current_pos, offset_vec, current_pos);
            } else qcopy(current_pos, *(char **)(&record->start_moby) + 0x10);
        }
        if (record->time_left) {
            record->angle_a[0] = FastAddRotations(record->angle_a[0], record->turn_a[0] * 100.0f);
            record->angle_a[1] = FastAddRotations(record->angle_a[1], record->turn_a[1] * 100.0f);
            record->angle_a[2] = FastAddRotations(record->angle_a[2], record->turn_a[2] * 100.0f);
            record->angle_b[0] = FastAddRotations(record->angle_b[0], record->turn_b[0] * 100.0f);
            record->angle_b[1] = FastAddRotations(record->angle_b[1], record->turn_b[1] * 100.0f);
            record->angle_b[2] = FastAddRotations(record->angle_b[2], record->turn_b[2] * 100.0f);
        } else {
            record->angle_a[0] = FastAddRotations(record->angle_a[0], record->turn_a[0]);
            record->angle_a[1] = FastAddRotations(record->angle_a[1], record->turn_a[1]);
            record->angle_a[2] = FastAddRotations(record->angle_a[2], record->turn_a[2]);
            record->angle_b[0] = FastAddRotations(record->angle_b[0], record->turn_b[0]);
            record->angle_b[1] = FastAddRotations(record->angle_b[1], record->turn_b[1]);
            record->angle_b[2] = FastAddRotations(record->angle_b[2], record->turn_b[2]);
        }
        record->target_wobble[0] = FastCos(record->angle_a[0]) * record->radius_a[0];
        record->target_wobble[1] = FastSin(record->angle_a[1]) * record->radius_a[1];
        record->target_wobble[2] = -FastSin(record->angle_a[2]) * record->radius_a[2];
        record->start_wobble[0] = FastCos(record->angle_b[0]) * record->radius_b[0];
        record->start_wobble[1] = FastSin(record->angle_b[1]) * record->radius_b[1];
        record->start_wobble[2] = -FastSin(record->angle_b[2]) * record->radius_b[2];
        qcopy(record->position, record->target_offset);
        if (record->target) {
            link_data = moby_get_target_info(record->target);
            if (link_data) {
                gravity_get_up_direction(*(char **)(&record->target) + 0x10, offset_vec, 1);
                FastVecScale(offset_vec, offset_vec, link_data->aim_height);
                FastVecAdd(offset_vec, offset_vec, *(char **)(&record->target) + 0x10);
                FastVecAdd(record->position, offset_vec, record->position);
            } else qcopy(record->position, *(char **)(&record->target) + 0x10);
        }
        current_pos = record->position;
        active_record = record;
        fraction = IntToFloat(active_record->time_left);
        fraction /= IntToFloat(active_record->flight_time);
        start_pos = active_record->start;
        lerp_vector(current_pos, start_pos, current_pos, 1.0f - fraction);
        if (!fast_dec_word_timer(&active_record->time_left)) continue;
        if (*(int *)(*(char **)((char *)active_record + 0xb0) + 0x98) && !active_record->has_hit && active_record->can_hit) {
            FastVecSub(offset_vec, current_pos, start_pos);
            vec_scale_to_length(offset_vec, offset_vec, PAL_SPEED(PER_SEC(2)));
            amount = active_record->damage;
            *(int *)&moby->parent = *(int *)(*(char **)((char *)active_record + 0xcc) + 0x20);
            make_hit_descriptor(&hit_event, moby, 0x210000, offset_vec, amount);
            hit_event.kind = 5;
            hit_event.strength = 3;
            hit_event.source_class = moby->oclass;
            QueueMobyImpact(active_record->target, &hit_event);
            active_record->has_hit = 1;
            part_emit_spark_particle_pairs_pal(current_pos, 10, 1);
        }
        if (fast_dec_word_timer(&active_record->linger)) active_record->owner = 0;
    }
}
