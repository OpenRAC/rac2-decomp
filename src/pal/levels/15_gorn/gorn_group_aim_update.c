#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/gorn_group.h"
#include "structs/moby.h"
extern int g_tie_group_count_l15[] __attribute__((sda));
extern unsigned short **g_instance_groups_l15[] __attribute__((sda));
extern unsigned char *g_tie_matrix_table_l15[] __attribute__((sda));
extern unsigned char *g_tie_table_l15[] __attribute__((sda));
extern short g_tie_class_ids_l15[];
extern void level_set_record_payload_by_key(void *, int, int, void *);

/* State 0 looks for the group of the level's id lists that holds the 64-byte record closest to
   the object (first walk, distances below 9999.0; the group index goes to the state's first word
   and the function ends when there is none), sets the object's aim from two random values
   (math_random_float_range, math_random_angle) and the record list at state + 0x40, removes the object when the
   state's byte at +0x8A is zero, and otherwise walks the chosen group's 32-byte records
   (second walk): records of class 0xD34 and 0xD33 get their id written into the record list with
   the payload at state + 0x680 and state + 0x6A0 (level_set_record_payload_by_key).  It then picks two random
   angular speeds (the second gets the sign opposite to the first) and goes to state 1, which
   keeps aiming and turns the two angles at +0x688 and +0x6A8.  Both walks keep the second
   `p != 0` guard before the `p[-1]` read and the second walk has a pointer variable of its own
   (one shared variable swaps two callee-saved registers).  Measured: a0 + 0xC0 and a0 + 0xF0
   formed in locals ahead of the second walk make loop.c hoist the two class constants out of it
   (two more saved registers); written at their use after the walk, as below, they stay in the
   loop.  The sign test is a store followed by a conditional store, which gives retail's
   `bc1f` with the first store in its slot and lets the constant 1 be shared by both stores. */
void gorn_group_aim_update_pal(Moby *moby)
{
    GornGroupVars *vars = moby->pvars;
    unsigned short *p;
    unsigned short *q;
    unsigned char *record;
    int i;
    int best_group;
    short cls;
    float best_distance;
    float distance;
    float spin_b;

    switch (moby->state) {
    case 0:
        best_group = -1;
        best_distance = 9999.0f;
        for (i = 0; i < g_tie_group_count_l15[0]; i++) {
            for (p = g_instance_groups_l15[0][i];
                 p != 0 && ((p != 0 && (short)p[-1] >= 0) || p == g_instance_groups_l15[0][i]);
                 p++) {
                record = g_tie_matrix_table_l15[0] + ((*p & 0x7FFF) << 6);
                if (record == 0)
                    break;
                distance = vec_distance_xy(record + 0x30, moby->position);
                if (distance < best_distance) {
                    best_distance = distance;
                    best_group = i;
                }
            }
        }
        vars->best_group = best_group;
        if (best_group == -1)
            return;
        vars->amplitude = 12.0f;
        vars->wobble_width = math_random_float_range(30.0f, 37.0f);
        vars->angle = math_random_angle();
        vars->wobble = FastSin(vars->angle) * vars->amplitude;
        moby_bob(moby, &vars->angle, &vars->wobble, vars->amplitude,
                      vars->wobble_width * PAL_SPEED(DEG_PER_SEC(1)), -1.0f);
        moby->update_dist = 0xFF;
        BuildObjectAttachmentTransforms(moby, vars->record, 20, vars->moby_group, vars->best_group,
                          vars->shrub_group, 7, 0);
        if (vars->is_locked == 0) {
            DeleteMoby(moby);
            return;
        }
        for (q = g_instance_groups_l15[0][vars->best_group];
             q != 0 && ((q != 0 && (short)q[-1] >= 0) || q == g_instance_groups_l15[0][vars->best_group]);
             q++) {
            record = g_tie_table_l15[0] + ((*q & 0x7FFF) << 5);
            if (record == 0)
                break;
            cls = g_tie_class_ids_l15[record[0x1D]];
            if (cls == 0xD34)
                level_set_record_payload_by_key(vars->record, 1, (short)*q, (unsigned char *)vars + 0x680);
            if (cls == 0xD33)
                level_set_record_payload_by_key(vars->record, 1, (short)*q, (unsigned char *)vars + 0x6A0);
        }
        vars->unk_08D = 1;
        moby->flags |= MOBY_NO_BOUNDS | MOBY_OWN_MATRIX;
        euler_rotation_basis(moby->rot_rows, moby->rot);
        vars->spin_speed = math_random_signed_float_range(27.0f, 52.0f) * PAL_SPEED(DEG_PER_SEC(1));
        spin_b = math_random_signed_float_range(25.0f, 37.0f) * PAL_SPEED(DEG_PER_SEC(1));
        vars->turn_b = spin_b;
        if (0.0f <= vars->spin_speed * spin_b)
            vars->turn_b = -spin_b;
        moby->state = 1;
        break;
    case 1:
        moby_bob(moby, &vars->angle, &vars->wobble, vars->amplitude,
                      vars->wobble_width * PAL_SPEED(DEG_PER_SEC(1)), -1.0f);
        vars->spin = FastAddRotations(vars->spin, vars->spin_speed);
        vars->spin_2 = FastAddRotations(vars->spin_2, vars->turn_b);
        moby_update_attached_transforms(moby, vars->record);
        break;
    }
}
