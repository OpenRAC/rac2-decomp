#include "structs/lightning_bolt.h"
#include "names.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));

extern char g_zero_l00_vector[];

extern void lerp_vector(void *out, void *from, void *to, float amount);
extern int fast_dec_word_timer(int *timer);

/* Updates an owner's lightning bolts: they start at the hero, shoot out to their targets while their curves twist,
   and are freed a short time after they arrive. */
void part_update_lightning_bolts(char *owner)
{
    float to_target[4];
    int i;
    LightningBolt *pieces = g_lightning_bolts;
    char *origin = g_zero_l00_vector;

    for (i = 0; i < LIGHTNING_BOLT_COUNT; i++) {
        LightningBolt *piece = pieces + i;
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
        piece->start_bend[0] = FastCos(piece->start_angles[0]) * piece->start_radii[0];
        piece->start_bend[1] = FastSin(piece->start_angles[1]) * piece->start_radii[1];
        piece->start_bend[2] = -FastSin(piece->start_angles[2]) * piece->start_radii[2];
        piece->tip_bend[0] = FastCos(piece->tip_angles[0]) * piece->tip_radii[0];
        piece->tip_bend[1] = FastSin(piece->tip_angles[1]) * piece->tip_radii[1];
        piece->tip_bend[2] = -FastSin(piece->tip_angles[2]) * piece->tip_radii[2];

        time_left = IntToFloat(piece->travel_timer);
        time_left /= IntToFloat(piece->travel_time);
        lerp_vector(piece->tip, piece->start, piece->target, 1.0f - time_left);

        if (fast_dec_word_timer(&piece->travel_timer)) {
            if (piece->has_arrived == 0) {
                piece->has_arrived = 1;
            }
            if (fast_dec_word_timer(&piece->hold_timer)) {
                piece->owner = 0;
            }
        }
    }
}
