#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HoverVars {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 pad_2A[0x4];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x1];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x14];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x15];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61;
    /* 0x62 */ u8 unk_62;
    /* 0x63 */ u8 pad_63[0x3];
    /* 0x66 */ u8 unk_66;
    /* 0x67 */ u8 unk_67;
    /* 0x68 */ u8 pad_68[0x4];
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 pad_88[0x4];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ u8 pad_94[0x4];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x20];
    /* 0xBC */ u8 unk_BC;
    /* 0xBD */ u8 unk_BD;
    /* 0xBE */ u8 unk_BE;
    /* 0xBF */ u8 unk_BF;
    /* 0xC0 */ u8 pad_C0[0x2];
    /* 0xC2 */ u8 unk_C2;
    /* 0xC3 */ u8 unk_C3;
    /* 0xC4 */ u8 unk_C4;
    /* 0xC5 */ u8 unk_C5;
    /* 0xC6 */ u8 unk_C6;
    /* 0xC7 */ u8 unk_C7;
    /* 0xC8 */ u8 pad_C8[0x4];
    /* 0xCC */ s32 unk_CC;
    /* 0xD0 */ u8 pad_D0[0xA0];
    /* 0x170 */ f32 unk_170[4];
    /* 0x180 */ f32 unk_180[4];
    /* 0x190 */ u8 pad_190[0x2E];
    /* 0x1BE */ s16 unk_1BE;
    /* 0x1C0 */ u8 pad_1C0[0x4];
    /* 0x1C4 */ f32 height;
    /* 0x1C8 */ f32 unk_1C8;
    /* 0x1CC */ u8 pad_1CC[0x4];
    /* 0x1D0 */ s32 plane_list_index_1D0;
    /* 0x1D4 */ s32 face_box_index_1D4;
    /* 0x1D8 */ s32 plane_list_index_1D8;
    /* 0x1DC */ s32 face_box_index_1DC;
    /* 0x1E0 */ s32 corner_box_index;
    /* 0x1E4 */ s32 unk_1E4;
    /* 0x1E8 */ u8 pad_1E8[0x8];
    /* 0x1F0 */ f32 unk_1F0;
    /* 0x1F4 */ u8 pad_1F4[0x4];
    /* 0x1F8 */ s32 *unk_1F8;
    /* 0x1FC */ s32 *unk_1FC;
    /* 0x200 */ s32 *unk_200;
    /* 0x204 */ u8 pad_204[0x4];
    /* 0x208 */ f32 unk_208;
    /* 0x20C */ u8 unk_20C;
    /* 0x20D */ u8 unk_20D;
    /* 0x20E */ u8 unk_20E;
    /* 0x20F */ u8 unk_20F;
    /* 0x210 */ u8 pad_210[0x1C];
    /* 0x22C */ s32 child;
} HoverVars;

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
    HoverVars *vars = moby->pvars;
    float floor_height;
    vars->unk_48 = FloatToInt(40.0f);
    vars->unk_4A = FloatToInt(64.0f);
    vars->unk_29 = 1;
    qcopy(vars->unk_170, moby->position);
    vars->unk_208 = moby->rot[2];
    moby_update_ground_probe(moby);
    if (moby->group != MOBY_NO_GROUP && *((int *)vars->unk_200) != 0x4CB2F) {
        *vars->unk_1FC = 0;
        *vars->unk_1F8 = 0;
        *vars->unk_200 = 0x4CB2F;
    }
    vars->unk_20E = moby->update_dist;
    *(Quad *)probe = *(Quad *)moby->position;
    floor_height = coll_point_depth_in_volumes(probe, vars->plane_list_index_1D0, -1, vars->face_box_index_1D4, -1);
    if (floor_height > 0.0f) moby->update_dist = FloatToInt(floor_height + 2.0f);
    vars->unk_20E = vars->unk_20F = moby->update_dist;
    *(Quad *)probe = *(Quad *)moby->position;
    floor_height = coll_point_depth_in_volumes(probe, vars->plane_list_index_1D8, vars->corner_box_index, vars->face_box_index_1DC, -1);
    if (floor_height > 0.0f) vars->unk_20E = FloatToInt(floor_height + 2.0f);
    if (vars->unk_1E4 != -1) path_l01_compute_segment_lengths(g_path_list_table[vars->unk_1E4]);
    vars->unk_60 = 5;
    vars->unk_98 = -1;
    vars->unk_61 = 8;
    vars->unk_62 = 8;
    vars->unk_66 = 10;
    vars->unk_67 = 11;
    vars->unk_6C = 0.38333335518836975f;
    vars->unk_70 = 0.23333334922790527f;
    vars->unk_74 = 0.004166666883975267f;
    vars->unk_78 = 0.008333333767950535f;
    vars->unk_7C = 0.0027777778450399637f;
    vars->unk_80 = 2.75f;
    vars->unk_84 = 0.0f;
    vars->unk_8C = 0.4f;
    vars->unk_BC = 7;
    vars->unk_BD = 24;
    vars->unk_BE = 6;
    vars->unk_BF = 13;
    vars->unk_C2 = 7;
    vars->unk_C3 = 14;
    vars->unk_C6 = 1;
    vars->unk_C4 = 0;
    vars->unk_C5 = 0;
    vars->unk_C7 = 1;
    vars->unk_CC = vars->unk_1E4;
    vars->unk_2E = 3;
    vars->unk_28 = 1;
    vars->unk_30 = 0.0f;
    vars->unk_1F0 = 1.0f;
    qzero_nc((char *)vars + 0x190);
    qcopy(vars->unk_180, moby->position);
    qzero_nc((char *)vars + 0x1A0);
    if (vars->height == 0.0f) {
        float height = coll_find_ground_height_floor(moby->position, moby->position[2] + 20.0f, vars->unk_90, vars->unk_90);
        vars->height = height;
        vars->unk_1C8 = height <= vars->unk_170[2] ? height : vars->unk_170[2];
    }
    if (vars->height > 0.0f) moby->position[2] = vars->height - 0.5f;
    vars->child = puff_spawn_linked_child(moby);
    vars->unk_1BE = 0;
    if (vars->unk_20C == 1 || vars->unk_20C == 4) {
        STUB_printf(g_str_hover_init_debug, moby->uid, vars->unk_20C, vars->unk_20C + 1);
        vars->unk_20C += 1;
    }
    qcopy(vars->unk_170, moby->position);
    moby->flags &= ~MOBY_IS_TARGET;
    moby_set_state(moby, 1, -1);
    if (moby->next_seq) anim_start_blended(moby, 0, 0, 2);
    moby->collision = 0;
    moby->in_view = 0;
    moby->flags |= MOBY_HIDDEN;
    vars->unk_20E = moby->draw_dist < vars->unk_20E ? vars->unk_20E : moby->draw_dist;
    if (moby->group != MOBY_NO_GROUP) {
        if (vars->unk_20D < *((int *)vars->unk_1FC)) vars->unk_20D = *((u8 *)vars->unk_1FC);
        *vars->unk_1FC += 1;
    }
}
