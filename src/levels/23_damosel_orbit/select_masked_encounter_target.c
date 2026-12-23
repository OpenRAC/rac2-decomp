#include "common.h"
typedef int TI128 __attribute__((mode(TI)));

/* The level state fields the target picker reads. */
typedef struct {
    char pad0[0x230];
    int path_ids[0x58];
    char pad390[2];
    short direction;
    unsigned short current_piece;
    short point_index;
    char pad398[0x3E0 - 0x398];
    float origin[4];
    float target[4];
    float *ref;
    char pad404[0x410 - 0x404];
    char frame[0x40];
} PickState;

typedef struct {
    char pad0[0x10];
    float pos[4];
    char pad20[0x68 - 0x20];
    PickState *state;
    char pad6C[0xE0 - 0x6C];
    TI128 up;
} PickMoby;

/* 16-byte rows: the key tested for a hit, then the key tested for a miss. */
typedef struct {
    u64 hit;
    u64 miss;
} PickKeys;

extern PickKeys g_path_end_masks[];

extern float (*g_path_lists[])[4];

extern char g_hero_position[];

extern int mothership_collect_masked_path_indices(PickMoby *, u64, int *, int);

extern int mothership_test_path_end_mask(PickMoby *, int, short);

extern void mothership_push_path_history();

extern int mothership_is_single_rejected_bit(u64);

extern int math_random_int_below(int);

extern float fast_vec_dist(float *, float *);

extern float FastVecDot(float *, float *);

extern void FastVecCross(float *, float *, float *);

extern void vec_negate_and_forward(void *, void *, void *);

extern void FastVecSub(float *, float *, float *);

extern void vec_scale_to_length(float *, float *, float);

extern float math_fabs(float);

/* Picks one of the targets whose bits are set in the mask: at random, or the one nearest,
   farthest or best aligned, and latches its side and result in the state. */
void SelectMaskedEncounterTarget(PickMoby *moby, u64 mask, int mode, int check) {
    PickState *pvars = moby->state;
    int candidates[4];
    float *exit_points[4];
    int entry_points[4];
    u64 *exit_masks[4];
    float ref_vec[4] __attribute__((aligned(16)));
    float exit_vec[4] __attribute__((aligned(16)));
    float n1[4] __attribute__((aligned(16)));
    float n2[4] __attribute__((aligned(16)));
    float a[4] __attribute__((aligned(16)));
    float c1[4] __attribute__((aligned(16)));
    float up1[4] __attribute__((aligned(16)));
    float b[4] __attribute__((aligned(16)));
    float c2[4] __attribute__((aligned(16)));
    float up2[4] __attribute__((aligned(16)));
    int candidate_count;
    int i;
    int piece;
    int best;

    candidate_count = mothership_collect_masked_path_indices(moby, mask, candidates, check);
    if (candidate_count == 0) {
        pvars->direction *= -1;
        return;
    }
    if (mode == 0) {
        int piece;
        int entry;

        piece = candidates[math_random_int_below(candidate_count)];
        entry = mothership_test_path_end_mask(moby, piece, pvars->current_piece);

        pvars->direction = entry == 0 ? 1 : -1;
        pvars->point_index = entry;
        mothership_push_path_history(moby, piece);
        return;
    }
    for (i = 0; i < candidate_count; i++) {
        int entry;
        float (*e)[4];
        piece = candidates[i];
        entry = mothership_test_path_end_mask(moby, piece, pvars->current_piece);

        entry_points[i] = entry;
        e = g_path_lists[pvars->path_ids[piece]];
        if (entry == 0) {
            exit_points[i] = e[*(int *)e];
            exit_masks[i] = &g_path_end_masks[pvars->path_ids[piece]].miss;
        } else {
            exit_points[i] = e[1];
            exit_masks[i] = &g_path_end_masks[pvars->path_ids[piece]].hit;
        }
    }
    best = 0;
    switch (mode) {
    case 1: {
        float best_score = 30000.0f;
        int j;

        for (j = 0; j < candidate_count; j++) {
            int ok = 0;
            float d;

            if (check != 0)
                ok = mothership_is_single_rejected_bit(*exit_masks[j]);
            d = fast_vec_dist(exit_points[j], pvars->ref);
            if ((d < best_score && ok == 0) || candidate_count == 1) {
                best = j;
                best_score = d;
            }
        }
        break;
    }
    case 3: {
        float best_score = -30000.0f;
        int j;

        for (j = 0; j < candidate_count; j++) {
            int ok = 0;
            float d;

            if (check != 0)
                ok = mothership_is_single_rejected_bit(*exit_masks[j]);
            FastVecSub(ref_vec, (float *)g_hero_position, moby->pos);
            FastVecSub(exit_vec, exit_points[j], moby->pos);
            d = FastVecDot(ref_vec, exit_vec);
            if ((best_score < d && ok == 0) || candidate_count == 1) {
                best = j;
                best_score = d;
            }
        }
        break;
    }
    case 2:
    default:
        if (pvars->current_piece >= 0x22 && pvars->current_piece <= 0x25) {
            float best_score = 30000.0f;
            int j;

            for (j = 0; j < candidate_count; j++) {
                int ok = 0;
                float d;

                if (check != 0)
                    ok = mothership_is_single_rejected_bit(*exit_masks[j]);
                FastVecSub(ref_vec, (float *)g_hero_position, moby->pos);
                FastVecSub(exit_vec, exit_points[j], moby->pos);
                d = FastVecDot(ref_vec, exit_vec);
                if ((d < best_score && ok == 0) || candidate_count == 1) {
                    best = j;
                    best_score = d;
                }
            }
        } else {
            float wanted_cosine = -0.35f;
            float best_score = 30000.0f;
            int j;

            for (j = 0; j < candidate_count; j++) {
                int ok = 0;
                float d;

                if (check != 0)
                    ok = mothership_is_single_rejected_bit(*exit_masks[j]);
                FastVecSub(ref_vec, pvars->target, pvars->origin);
                FastVecSub(exit_vec, exit_points[j], pvars->origin);
                vec_scale_to_length(n1, ref_vec, 1.0f);
                vec_scale_to_length(n2, exit_vec, 1.0f);
                qcopy(a ,n1);
                qcopy(b ,n2);
                qcopy(up1,&moby->up);
                qcopy(up2,&moby->up);
                FastVecCross(c1, up1, a);
                FastVecCross(c2, up2, b);
                vec_negate_and_forward(a, pvars->frame, 0);
                vec_negate_and_forward(b, pvars->frame, 0);
                d = math_fabs(FastVecDot(a, b) - wanted_cosine);
                if ((d < best_score && ok == 0) || candidate_count == 1) {
                    best = j;
                    best_score = d;
                }
            }
        }
        break;
    }
    if (entry_points[best] == 0) {
        piece = candidates[best];
        pvars->direction = 1;
    } else {
        piece = candidates[best];
        pvars->direction = -1;
    }
    pvars->point_index = entry_points[best];
    mothership_push_path_history(moby, piece);
}
