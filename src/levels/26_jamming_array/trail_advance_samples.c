#include "common.h"
#include "pvars/orbiting_moby.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/render.h"

/* trail_advance_samples is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give
   retail's grouped `lq`/`sq` with register addresses and keep the instructions around the
   copy on their own side of it. */

extern int g_moby_group_count_l26 __attribute__((sda));

extern Moby *g_entity_base[3] __attribute__((sda));

extern u16 *g_moby_group_lists_l26[];

extern int g_level_frame_count_l26;


extern void part_submit_group_trail_effects(u8 *a0);

/* Every 8th tick of the frame word g_level_frame_count_l26 the object's ring of eight samples advances; the
   object's rotation angles are refreshed from its matrix, the matrix of the current slot is
   rebuilt from them and the object's position vector is copied into the slot's 16-byte record.
   When the state's stamp (+0x19C) differs from the frame word, every entity of the object's group
   is stamped and the object is registered with part_submit_group_trail_effects first. */
void trail_advance_samples(Moby *moby) {
    OrbitingMobyVars *trail = moby->pvars;
    u16 *member_id;
    Moby *member;
    float phase;

    if (trail->last_frame != g_level_frame_count_l26) {
        for (member_id = g_moby_group_lists_l26[moby->group];
             moby->group != MOBY_NO_GROUP && moby->group <= g_moby_group_count_l26 && member_id != 0 &&
             ((member_id != 0 && (short)member_id[-1] >= 0) || member_id == g_moby_group_lists_l26[moby->group]);
             member_id++) {
            member = &g_entity_base[0][*member_id & 0x7FFF];
            if (member == 0)
                break;
            ((OrbitingMobyVars *)member->pvars)->last_frame = g_level_frame_count_l26;
        }
        gfx_add_draw_callback_first(part_submit_group_trail_effects, moby);
    }
    phase = (float)(g_level_frame_count_l26 % 8) * 0.125f;
    trail->phase = phase;
    if (phase == 0.0f) {
        trail->trail_index = (trail->trail_index + 1) % 8;
        if (trail->count < 8)
            trail->count = trail->count + 1;
    }
    mat_get_euler_angles(moby->rot_rows, moby->rot);
    mat_build_rotation_from_angles((u8 *)trail + 0x100 + trail->trail_index * 16, moby->rot);
    vec_copy((u8 *)trail + 0x80 + trail->trail_index * 16, moby->position);
}
