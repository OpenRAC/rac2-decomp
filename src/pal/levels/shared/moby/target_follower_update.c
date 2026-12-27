/* target_follower_update_l00_pal, the PAL copy of target_follower_update_l00: the same C at 50 Hz (rates scaled by 6/5), with a
 * saved Z at 0x1FB4 passed to moby_bob where USA v1.01 passes -1.0f, and 7 for 8 in BuildObjectAttachmentTransforms's call.
 * The same C as target_follower_update_l02_pal.
 */
#include "common.h"
#include "moby_classes.h"
#include "structs/level_chunks.h"
#include "pal_units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "globals/follower_color_vec.h"

typedef struct TargetFollowerState {
    f32 home[4];        /* 0x00 */
    s32 group;          /* 0x10 */
    s32 group_b;        /* 0x14 */
    s32 x18;            /* 0x18 */
    f32 spin;           /* 0x1C */
    f32 x20;            /* 0x20 */
    f32 x24;            /* 0x24 */
    f32 x28;            /* 0x28 */
    f32 x2C;            /* 0x2C */
    f32 x30;            /* 0x30 */
    f32 x34;            /* 0x34 */
    f32 x38;            /* 0x38 */
    f32 x3C;            /* 0x3C */
    s32 gate;           /* 0x40 */
    f32 x44;            /* 0x44 */
    s32 spawn;          /* 0x48 */
    Moby *moby;           /* 0x4C */
    u8 pad50[0x58 - 0x50];
    f32 angle;          /* 0x58 */
    u8 pad5C[0x70 - 0x5C];
    u8 track[0x1FB0 - 0x70];    /* 0x70 */
    u8 *target;         /* 0x1FB0 */
    f32 base_z;         /* 0x1FB4 */
} TargetFollowerState;

extern LevelChunks g_level_chunks_l00 __attribute__((nosda));
extern s32 g_current_map_index[] __attribute__((sda));
extern u16 **g_instance_groups;
extern u16 *g_moby_group_lists_l00[];
extern u8 *g_moby_pool_start_l00;
extern u8 *g_tie_matrix_table_l00;
extern u8 *g_tie_table_l00;
extern s16 g_tie_class_ids[];
extern FollowerColorVec g_follower_color_table[] __attribute__((sda));
extern FollowerColorVec g_follower_color_vec __attribute__((sda));
extern s32 g_follower_scatter_params[2] __attribute__((sda));
extern s32 g_follower_scatter_params_b[2] __attribute__((sda));

extern void level_set_record_payload_by_key(void *, int, int, void *);
extern void ScatterObjectPieces_pal(void *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void part_spawn_bolt_pickups_pal(void *, s32, s32, s32, s32, s32, float);
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);

/* Per-frame update of the moby class 2503 object: it waits for its group, spawns a helper moby,
   then follows the target and blows up when hit (PAL: 50 Hz rates). */
void target_follower_update_l00_pal(Moby *self)
{
    TargetFollowerState *st = self->pvars;
    FollowerColorVec cols[2];
    FollowerColorVec here;
    u16 *moby_ids;
    u16 *scan_id;
    u16 *clear_ids;
    u16 *zero_ids;
    u8 *entry;
    u8 *zero_entry;
    u8 *marker;
    u8 *marker_b;
    Moby *moby;
    s32 moby_id;
    s32 i;

    if (st->gate >= 0 && g_level_chunks_l00.current != st->gate)
        return;
    switch (self->state) {
    case 0:
        if (*(long long *)&st->group == -1)
            break;
        {
            u8 stamp = 0xFF;
            self->update_dist = stamp;
        }
        if (st->spawn != 0) {
            moby = CreateMoby(MOBY_CLASS_HIDDEN_TARGET);
            st->moby = moby;
            if (moby != 0) {
                moby_init_child_from_parent(moby, self);
                st->moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                st->moby->flags |= MOBY_IS_TARGET | MOBY_TAKES_HITS;
            }
        }
        BuildObjectAttachmentTransforms(self, st->track, 100, st->group_b, st->group, st->x18, 7, 0);
        if (g_current_map_index[0] == LEVEL_MAKTAR_NEBULA && st->group_b != -1) {
            moby_ids = g_moby_group_lists_l00[st->group_b];
            do {
                moby_id = *moby_ids & 0x7FFF;
                level_set_record_payload_by_key(st->track, 0, moby_id, ((Moby *)(g_moby_pool_start_l00 + (moby_id << 8)))->pvars + 0x50);
            } while ((s16)*moby_ids++ >= 0);
        }
        if (st->moby != 0) {
            vec_clear_128(st->moby->rot);
            st->target = 0;
            for (scan_id = g_instance_groups[st->group];
                 scan_id != 0 && ((s16)scan_id[-1] >= 0 || scan_id == g_instance_groups[st->group]); scan_id++) {
                entry = g_tie_matrix_table_l00 + ((*scan_id & 0x7FFF) << 6);
                if (entry == 0)
                    break;
                marker = g_tie_table_l00 + ((*scan_id & 0x7FFF) << 5);
                if (g_tie_class_ids[marker[0x1D]] == 0xAB6 /* moby class 2742 */) {
                    st->target = entry;
                    break;
                }
            }
        }
        qcopy_nc(st->home, self->position);
        st->home[3] = st->x44;
        st->base_z = self->position[2];
        self->state = 1;
        break;
    case 1:
        if (st->moby != 0 && (entry = st->target) != 0) {
            qcopy_nc(st->moby->position, entry + 0x30);
            st->moby->rot[2] = fast_arc_tan(*(f32 *)entry, *(f32 *)(entry + 4));
            if (moby_get_hit(st->moby, 0x10000, 0) != 0) {
                st->moby->scale = st->moby->pclass->scale * 1.35f;
                euler_rotation_basis(st->moby->rot_rows, st->moby->rot);
                if (math_fabs(st->moby->rot[2]) > 1.6f) {
                    qcopy_nc(cols, g_follower_color_table);
                    qcopy_nc(&cols[1], &g_follower_color_vec);
                } else {
                    qcopy_nc(cols, &g_follower_color_vec);
                    qcopy_nc(&cols[1], g_follower_color_table);
                }
                ScatterObjectPieces_pal(st->moby, cols, g_follower_scatter_params, g_follower_scatter_params_b, 0, 0, -1, 1, 0xFFFE, 0xFF, 0);
                part_spawn_bolt_pickups_pal(st->moby, 30, 50, 2, -1, math_random_int_range(3, 5), 0.0f);
                snd_play_from_class_bank(0, 0, st->moby, 0xE9B /* moby class 3739 */);
                here = *(FollowerColorVec *)self->position;
                part_spawn_random_spark_rays(st->moby, (char *)&here, 1.5f, PAL_SPEED(PER_SEC(7)));
                SpawnExplosion_pal(st->moby->position, 0, 25, 20, 20, 20, 45, 0, 0.85f, 20.0f, 1, 0, 0, 0);
                for (clear_ids = g_instance_groups[st->group];
                     clear_ids != 0 && ((s16)clear_ids[-1] >= 0 || clear_ids == g_instance_groups[st->group]); clear_ids++) {
                    marker_b = g_tie_table_l00 + ((*clear_ids & 0x7FFF) << 5);
                    if (marker_b == 0)
                        break;
                    marker_b[0x1C] = 0;
                }
                for (zero_ids = g_instance_groups[st->group];
                     zero_ids != 0 && ((s16)zero_ids[-1] >= 0 || zero_ids == g_instance_groups[st->group]); zero_ids++) {
                    zero_entry = g_tie_matrix_table_l00 + ((*zero_ids & 0x7FFF) << 6);
                    if (zero_entry == 0)
                        break;
                    for (i = 0; i < 3; i++) {
                        qzero_nc(zero_entry);
                        zero_entry += 16;
                    }
                }
                PlayMobySound(0, 0, st->moby);
                DeleteMoby(st->moby);
                DeleteMoby(self);
                return;
            }
        }
        if (fast_bsphere_check(st, 500.0f) == -1)
            return;
        if (st->x34 > 0.0f)
            moby_bob(self, &st->x20, &st->x24, st->x30, st->x34 * PAL_SPEED(DEG_PER_SEC(1)), st->base_z);
        if (st->x3C > 0.0f)
            moby_wobble(self, &st->x28, &st->x2C, st->x38 * DEG(1), st->x3C * PAL_SPEED(DEG_PER_SEC(1)),
                          0.0069813184f);
        self->rot[2] = FastAddRotations(self->rot[2], st->spin * PAL_SPEED(DEG_PER_SEC(1)));
        st->angle = FastAddRotations(st->angle, st->spin * PAL_SPEED(DEG_PER_SEC(1)));
        moby_update_attached_transforms(self, st->track);
        break;
    }
}
