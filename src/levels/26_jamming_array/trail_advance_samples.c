#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JammingTrailAdvanceVars {
    /* 0x00 */ u8 pad_00[0x190];
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ s32 unk_194;
    /* 0x198 */ f32 phase;
    /* 0x19C */ s32 unk_19C;
} JammingTrailAdvanceVars;

/* func_L26_003D4930 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give
   retail's grouped `lq`/`sq` with register addresses and keep the instructions around the
   copy on their own side of it. */

typedef int TI128 __attribute__((mode(TI)));

extern int g_trail_group_count __attribute__((sda));

extern u8 *D_L26_001B1C1C_1[3] __attribute__((sda));

extern u16 *g_trail_group_id_lists[];

extern int g_frame_l26_counter;

extern void mat_get_euler_angles(u8 *, u8 *);

extern void mat_build_rotation_from_angles(u8 *, u8 *);

extern void gfx_add_draw_callback_first(void *, u8 *);

extern void part_submit_group_trail_effects(u8 *a0);

/* Every 8th tick of the frame word D_L26_001B1748 the object's ring of eight samples advances; the
   object's rotation angles are refreshed from its matrix, the matrix of the current slot is
   rebuilt from them and the object's position vector is copied into the slot's 16-byte record.
   When the state's stamp (+0x19C) differs from the frame word, every entity of the object's group
   is stamped and the object is registered with func_L26_003D4AE8 first. */
void trail_advance_samples(Moby *moby) {
    JammingTrailAdvanceVars *trail = moby->pvars;
    u16 *member_id;
    u8 *member;
    float phase;

    if (trail->unk_19C != g_frame_l26_counter) {
        for (member_id = g_trail_group_id_lists[moby->group];
             moby->group != MOBY_NO_GROUP && moby->group <= g_trail_group_count && member_id != 0 &&
             ((member_id != 0 && (short)member_id[-1] >= 0) || member_id == g_trail_group_id_lists[moby->group]);
             member_id++) {
            member = D_L26_001B1C1C_1[0] + ((*member_id & 0x7FFF) << 8);
            if (member == 0)
                break;
            *(int *)(*(u8 **)(member + 0x68) + 0x19C) = g_frame_l26_counter;
        }
        gfx_add_draw_callback_first((void *)part_submit_group_trail_effects, moby);
    }
    phase = (float)(g_frame_l26_counter % 8) * 0.125f;
    trail->phase = phase;
    if (phase == 0.0f) {
        trail->unk_194 = (trail->unk_194 + 1) % 8;
        if (trail->unk_190 < 8)
            trail->unk_190 = trail->unk_190 + 1;
    }
    mat_get_euler_angles(moby->rot_rows, moby->rot);
    mat_build_rotation_from_angles((u8 *)trail + 0x100 + trail->unk_194 * 16, moby->rot);
    *(TI128 *)((u8 *)trail + 0x80 + trail->unk_194 * 16) = *(TI128 *)moby->position;
}
