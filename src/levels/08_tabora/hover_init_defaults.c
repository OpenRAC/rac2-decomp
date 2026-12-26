#include "common.h"
#include "structs/moby.h"
typedef unsigned int Quad __attribute__((mode(TI)));
extern int FloatToInt(float);
extern void moby_update_ground_probe(char *);
extern float coll_point_depth_in_volumes(void *, int, int, int, int);
extern float path_l01_compute_segment_lengths(void *);
extern float coll_find_ground_height_floor(void *, float, float, float);
extern void *puff_spawn_linked_child(void *);
extern void STUB_printf(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern int *g_path_list_table[];
extern char g_str_hover_init_debug[];

/* Fills the 0x68 context with its timing and animation defaults, sets the record's height from
   the sweep below it when the context has none, and updates the shared counters at +0x1F8..+0x200. */
void hover_init_defaults(Moby *moby) {
    float probe[4];
    char *vars = moby->pvars;
    float floor_height;
    *(u8 *)(vars + 0x48) = FloatToInt(40.0f);
    *(u8 *)(vars + 0x4A) = FloatToInt(64.0f);
    *(u8 *)(vars + 0x29) = 1;
    qcopy(vars + 0x170, moby->position);
    *(float *)(vars + 0x208) = moby->rot[2];
    moby_update_ground_probe(moby);
    if (moby->group != 255 && **(int **)(vars + 0x200) != 0x4CB2F) {
        **(int **)(vars + 0x1FC) = 0;
        **(int **)(vars + 0x1F8) = 0;
        **(int **)(vars + 0x200) = 0x4CB2F;
    }
    *(u8 *)(vars + 0x20E) = moby->update_dist;
    *(Quad *)probe = *(Quad *)moby->position;
    floor_height = coll_point_depth_in_volumes(probe, *(int *)(vars + 0x1D0), -1, *(int *)(vars + 0x1D4), -1);
    if (floor_height > 0.0f) moby->update_dist = FloatToInt(floor_height + 2.0f);
    *(u8 *)(vars + 0x20E) = *(u8 *)(vars + 0x20F) = moby->update_dist;
    *(Quad *)probe = *(Quad *)moby->position;
    floor_height = coll_point_depth_in_volumes(probe, *(int *)(vars + 0x1D8), *(int *)(vars + 0x1E0), *(int *)(vars + 0x1DC), -1);
    if (floor_height > 0.0f) *(u8 *)(vars + 0x20E) = FloatToInt(floor_height + 2.0f);
    if (*(int *)(vars + 0x1E4) != -1) path_l01_compute_segment_lengths(g_path_list_table[*(int *)(vars + 0x1E4)]);
    *(u8 *)(vars + 0x60) = 5;
    *(int *)(vars + 0x98) = -1;
    *(u8 *)(vars + 0x61) = 8;
    *(u8 *)(vars + 0x62) = 8;
    *(u8 *)(vars + 0x66) = 10;
    *(u8 *)(vars + 0x67) = 11;
    *(float *)(vars + 0x6C) = 0.38333335518836975f;
    *(float *)(vars + 0x70) = 0.23333334922790527f;
    *(float *)(vars + 0x74) = 0.004166666883975267f;
    *(float *)(vars + 0x78) = 0.008333333767950535f;
    *(float *)(vars + 0x7C) = 0.0027777778450399637f;
    *(float *)(vars + 0x80) = 2.75f;
    *(float *)(vars + 0x84) = 0.0f;
    *(float *)(vars + 0x8C) = 0.4f;
    *(u8 *)(vars + 0xBC) = 7;
    *(u8 *)(vars + 0xBD) = 24;
    *(u8 *)(vars + 0xBE) = 6;
    *(u8 *)(vars + 0xBF) = 13;
    *(u8 *)(vars + 0xC2) = 7;
    *(u8 *)(vars + 0xC3) = 14;
    *(u8 *)(vars + 0xC6) = 1;
    *(u8 *)(vars + 0xC4) = 0;
    *(u8 *)(vars + 0xC5) = 0;
    *(u8 *)(vars + 0xC7) = 1;
    *(int *)(vars + 0xCC) = *(int *)(vars + 0x1E4);
    *(u8 *)(vars + 0x2E) = 3;
    *(u8 *)(vars + 0x28) = 1;
    *(float *)(vars + 0x30) = 0.0f;
    *(float *)(vars + 0x1F0) = 1.0f;
    qzero_nc(vars + 0x190);
    qcopy(vars + 0x180, moby->position);
    qzero_nc(vars + 0x1A0);
    if (*(float *)(vars + 0x1C4) == 0.0f) {
        float height = coll_find_ground_height_floor(moby->position, moby->position[2] + 20.0f, *(float *)(vars + 0x90), *(float *)(vars + 0x90));
        *(float *)(vars + 0x1C4) = height;
        *(float *)(vars + 0x1C8) = height <= *(float *)(vars + 0x178) ? height : *(float *)(vars + 0x178);
    }
    if (*(float *)(vars + 0x1C4) > 0.0f) moby->position[2] = *(float *)(vars + 0x1C4) - 0.5f;
    *(int *)(vars + 0x22C) = puff_spawn_linked_child(moby);
    *(s16 *)(vars + 0x1BE) = 0;
    if (*(u8 *)(vars + 0x20C) == 1 || *(u8 *)(vars + 0x20C) == 4) {
        STUB_printf(g_str_hover_init_debug, moby->uid, *(u8 *)(vars + 0x20C), *(u8 *)(vars + 0x20C) + 1);
        *(u8 *)(vars + 0x20C) += 1;
    }
    qcopy(vars + 0x170, moby->position);
    moby->flags &= 0xEFFF;
    moby_set_state(moby, 1, -1);
    if (moby->next_seq) anim_start_blended(moby, 0, 0, 2);
    moby->collision = 0;
    moby->in_view = 0;
    moby->flags |= 1;
    *(u8 *)(vars + 0x20E) = moby->draw_dist < *(u8 *)(vars + 0x20E) ? *(u8 *)(vars + 0x20E) : moby->draw_dist;
    if (moby->group != 255) {
        if (*(u8 *)(vars + 0x20D) < **(int **)(vars + 0x1FC)) *(u8 *)(vars + 0x20D) = **(u8 **)(vars + 0x1FC);
        **(int **)(vars + 0x1FC) += 1;
    }
}
