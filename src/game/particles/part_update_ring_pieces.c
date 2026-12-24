#include "common.h"
#include "vector_math.h"

/* One lightning bolt: a curve from start to tip. */
typedef struct {
    /* 0x00 */ f32 start_bend[4]; /* the curve's control point, from start */
    /* 0x10 */ f32 tip_bend[4]; /* the same, from tip */
    /* 0x20 */ f32 start[4];
    /* 0x30 */ f32 tip[4]; /* goes from start to target */
    /* 0x40 */ f32 target[4];
    /* 0x50 */ f32 start_angles[3];
    /* 0x5C */ f32 start_turns[3]; /* added to the angles each frame, times 50 or 100 */
    /* 0x68 */ f32 start_radii[3];
    /* 0x74 */ f32 tip_angles[3];
    /* 0x80 */ f32 tip_turns[3];
    /* 0x8C */ f32 tip_radii[3];
    /* 0x98 */ s32 hold_timer; /* frames left once the tip is at the target */
    /* 0x9C */ char *owner; /* 0: the slot is free */
    /* 0xA0 */ s32 travel_timer; /* frames until the tip is at the target */
    /* 0xA4 */ s32 travel_time; /* what travel_timer started with */
    /* 0xA8 */ s32 has_arrived;
    /* 0xAC */ u8 unk_AC[4];
} RingPiece;

#define RING_PIECE_COUNT 12

typedef int Quad __attribute__((mode(TI)));

extern RingPiece g_ring_pieces[];
extern char g_zero_l00_vector[];

extern float math_fast_sin_or_cos_a(float);
extern float math_fast_sin_or_cos_b(float);
extern void lerp_vector(void *out, void *from, void *to, float amount);
extern int math_fast_float_d(int *timer);

/* Updates an owner's lightning bolts: they start at the hero, shoot out to their targets while their curves twist,
   and are freed a short time after they arrive. */
void part_update_ring_pieces(char *owner)
{
    float to_target[4];
    int i;
    RingPiece *pieces = g_ring_pieces;
    char *origin = g_zero_l00_vector;

    for (i = 0; i < RING_PIECE_COUNT; i++) {
        RingPiece *piece = pieces + i;
        float time_left;

        if (piece->owner != owner) {
            continue;
        }

        /* The whole bolt moves along with its start. */
        FastVecSub(to_target, piece->target, piece->start);
        *(Quad *)piece->start = *(Quad *)origin;
        FastVecAdd(piece->target, piece->start, to_target);

        /* It twists twice as fast while the tip is on its way. */
        if (piece->travel_timer) {
            piece->start_angles[0] = FastAddRotations(piece->start_angles[0], piece->start_turns[0] * 100.0f);
            piece->start_angles[1] = FastAddRotations(piece->start_angles[1], piece->start_turns[1] * 100.0f);
            piece->start_angles[2] = FastAddRotations(piece->start_angles[2], piece->start_turns[2] * 100.0f);
            piece->tip_angles[0] = FastAddRotations(piece->tip_angles[0], piece->tip_turns[0] * 100.0f);
            piece->tip_angles[1] = FastAddRotations(piece->tip_angles[1], piece->tip_turns[1] * 100.0f);
            piece->tip_angles[2] = FastAddRotations(piece->tip_angles[2], piece->tip_turns[2] * 100.0f);
        } else {
            piece->start_angles[0] = FastAddRotations(piece->start_angles[0], piece->start_turns[0] * 50.0f);
            piece->start_angles[1] = FastAddRotations(piece->start_angles[1], piece->start_turns[1] * 50.0f);
            piece->start_angles[2] = FastAddRotations(piece->start_angles[2], piece->start_turns[2] * 50.0f);
            piece->tip_angles[0] = FastAddRotations(piece->tip_angles[0], piece->tip_turns[0] * 50.0f);
            piece->tip_angles[1] = FastAddRotations(piece->tip_angles[1], piece->tip_turns[1] * 50.0f);
            piece->tip_angles[2] = FastAddRotations(piece->tip_angles[2], piece->tip_turns[2] * 50.0f);
        }
        piece->start_bend[0] = math_fast_sin_or_cos_a(piece->start_angles[0]) * piece->start_radii[0];
        piece->start_bend[1] = math_fast_sin_or_cos_b(piece->start_angles[1]) * piece->start_radii[1];
        piece->start_bend[2] = -math_fast_sin_or_cos_b(piece->start_angles[2]) * piece->start_radii[2];
        piece->tip_bend[0] = math_fast_sin_or_cos_a(piece->tip_angles[0]) * piece->tip_radii[0];
        piece->tip_bend[1] = math_fast_sin_or_cos_b(piece->tip_angles[1]) * piece->tip_radii[1];
        piece->tip_bend[2] = -math_fast_sin_or_cos_b(piece->tip_angles[2]) * piece->tip_radii[2];

        time_left = IntToFloat(piece->travel_timer);
        time_left /= IntToFloat(piece->travel_time);
        lerp_vector(piece->tip, piece->start, piece->target, 1.0f - time_left);

        if (math_fast_float_d(&piece->travel_timer)) {
            if (piece->has_arrived == 0) {
                piece->has_arrived = 1;
            }
            if (math_fast_float_d(&piece->hold_timer)) {
                piece->owner = 0;
            }
        }
    }
}
