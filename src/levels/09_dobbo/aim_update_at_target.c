#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AtTargetVars {
    /* 0x00 */ u8 pad_00[0x140];
    /* 0x140 */ f32 unk_140[4];
    /* 0x150 */ u8 pad_150[0x124];
    /* 0x274 */ f32 angle_274;
    /* 0x278 */ f32 angle_278;
    /* 0x27C */ u8 pad_27C[0xB4];
    /* 0x330 */ f32 unk_330[4];
    /* 0x340 */ u8 pad_340[0x30];
    /* 0x370 */ f32 unk_370[4];
    /* 0x380 */ u8 pad_380[0x2C];
    /* 0x3AC */ void *unk_3AC;
    /* 0x3B0 */ u8 pad_3B0[0x2C];
    /* 0x3DC */ f32 angle_3DC;
    /* 0x3E0 */ f32 angle_3E0;
    /* 0x3E4 */ u8 pad_3E4[0x48];
    /* 0x42C */ s32 unk_42C;
    /* 0x430 */ u8 pad_430[0x4];
    /* 0x434 */ f32 unk_434;
    /* 0x438 */ u8 pad_438[0x14];
    /* 0x44C */ s32 unk_44C;
} AtTargetVars;

extern int fast_bsphere_check(void *, float);
extern float vec_distance_xy(void *, void *);
extern void FastVecSub(float *, const float *, const float *);
extern float vec_length_xy(void *);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern int coll_process_hit(void *, int, void *, void *, float);
extern void moby_transform_joint_point(char *, int, void *);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);
extern void target_marker_draw(void *);
extern unsigned char *g_impact_l09_moby_table[];

/* Unit of its own for -fno-gcse: with gcse, cprop carries the copy's destination into the
   ray call's argument and keeps it in a saved register (548 bytes).

   When the object is within twice its 0x32 range of the sub-object's 0x140 point: refreshes
   the sub-object's 0x340 block, aims its 0x278/0x3DC and 0x274/0x3E0 angles along the
   0x370 to 0x390 direction, copies 0x390 to 0x330, optionally registers func_L09_003FD7D0
   when the 1.4 * 0x434 sphere test hits, and records in 0x3AC/0x44C the last hit whose
   type is 0xCB, 0x76C or 0xEB0. Returns whether it was in range. */
int aim_update_at_target(Moby *moby, int register_overlay) {
    AtTargetVars *vars = moby->pvars;
    float vec[8] __attribute__((aligned(16)));
    int done = 0;
    int count;
    int i;
    unsigned char *hit;

    if (vec_distance_xy(moby->position, vars->unk_140) <
        (float)moby->draw_dist * 2.0f) {
        unsigned char *target_point;
        unsigned char *hit_point;
        float yaw;
        float pitch;
        float angle;

        moby_transform_joint_point((char *)moby, 1, (unsigned char *)vars + 0x340);
        done = 1;
        target_point = (unsigned char *)vars + 0x390;
        FastVecSub(vec, (float *)target_point, vars->unk_370);
        yaw = fast_arc_tan(vec[0], vec[1]);
        pitch = -fast_arc_tan(vec_length_xy(vec), vec[2]);
        angle = fast_subtract_rotations(yaw, moby->rot[2]);
        vars->angle_278 = angle;
        vars->angle_3DC = angle;
        angle = fast_subtract_rotations(pitch, moby->rot[1]);
        vars->angle_274 = angle;
        vars->angle_3E0 = angle;
        qcopy(vars->unk_330, target_point);
        hit_point = vars->unk_330;
        if (register_overlay != 0) {
            qcopy(vec + 4, hit_point);
            vec[7] = vars->unk_434 * 1.4f;
            if (fast_bsphere_check(vec + 4, (float)moby->draw_dist) != -1) {
                gfx_add_draw_callback_third(target_marker_draw, moby);
            }
        }
        count = coll_process_hit(hit_point, 0, 0, 0, vars->unk_434 * 0.9f);
        if (count > 0) {
            for (i = 0; i < count; i++) {
                if (g_impact_l09_moby_table[i] != 0) {
                    if (*(short *)(g_impact_l09_moby_table[i] + 0xAA) == MOBY_CLASS_DECOY ||
                        *(short *)(g_impact_l09_moby_table[i] + 0xAA) == 0x76C /* moby class 1900 */ ||
                        *(short *)(g_impact_l09_moby_table[i] + 0xAA) == MOBY_CLASS_DARK_SHEEP) {
                        hit = g_impact_l09_moby_table[i];
                        vars->unk_3AC = hit;
                        vars->unk_44C = *(short *)(hit + 0xAA);
                    }
                }
            }
        }
        if (register_overlay != 0) {
            vars->unk_42C |= 2;
        }
    }
    return done;
}
