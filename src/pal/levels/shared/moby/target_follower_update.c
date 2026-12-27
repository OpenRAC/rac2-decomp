/* target_l00_follower_update_pal, the PAL copy of target_l00_follower_update: the same C at 50 Hz (rates scaled by 6/5), with a
 * saved Z at 0x1FB4 passed to moby_bob where USA v1.01 passes -1.0f, and 7 for 8 in BuildObjectAttachmentTransforms's call.
 * The same C as target_l02_follower_update_pal.
 */
#include "common.h"
#include "structs/level_chunks.h"
#include "pal_units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "globals/follower_color_vec.h"

typedef struct State {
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
    u8 *moby;           /* 0x4C */
    u8 pad50[0x58 - 0x50];
    f32 angle;          /* 0x58 */
    u8 pad5C[0x70 - 0x5C];
    u8 track[0x1FB0 - 0x70];    /* 0x70 */
    u8 *target;         /* 0x1FB0 */
    f32 base_z;         /* 0x1FB4 */
} State;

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
extern void part_spawn_random_spark_rays(char *, char *, float, float);
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);

/* Per-frame update of the moby class 2503 object: it waits for its group, spawns a helper moby,
   then follows the target and blows up when hit (PAL: 50 Hz rates). */
void target_l00_follower_update_pal(Moby *self)
{
    State *state = self->pvars;
    FollowerColorVec cols[2];
    FollowerColorVec here;
    u16 *id_ptr;
    u16 *find_ptr;
    u16 *clear_ptr;
    u16 *zero_ptr;
    u8 *tie_matrix;
    u8 *zero_matrix;
    u8 *tie_rec;
    u8 *spot;
    Moby *moby;
    s32 id;
    s32 i;

    if (state->gate >= 0 && g_level_chunks_l00.current != state->gate)
        return;
    switch (self->state) {
    case 0:
        if (*(long long *)&state->group == -1)
            break;
        {
            u8 stamp = 0xFF;
            self->update_dist = stamp;
        }
        if (state->spawn != 0) {
            moby = CreateMoby(0xE9B);
            state->moby = moby;
            if (moby != 0) {
                moby_init_child_from_parent(moby, self);
                *(u16 *)(state->moby + 0x34) |= 0x41;
                *(u16 *)(state->moby + 0x34) |= 0x5000;
            }
        }
        BuildObjectAttachmentTransforms(self, state->track, 100, state->group_b, state->group, state->x18, 7, 0);
        if (g_current_map_index[0] == LEVEL_MAKTAR_NEBULA && state->group_b != -1) {
            id_ptr = g_moby_group_lists_l00[state->group_b];
            do {
                id = *id_ptr & 0x7FFF;
                level_set_record_payload_by_key(state->track, 0, id, *(u8 **)(g_moby_pool_start_l00 + (id << 8) + 0x68) + 0x50);
            } while ((s16)*id_ptr++ >= 0);
        }
        if (state->moby != 0) {
            vec_clear_128(state->moby + 0xF0);
            state->target = 0;
            for (find_ptr = g_instance_groups[state->group];
                 find_ptr != 0 && ((s16)find_ptr[-1] >= 0 || find_ptr == g_instance_groups[state->group]); find_ptr++) {
                tie_matrix = g_tie_matrix_table_l00 + ((*find_ptr & 0x7FFF) << 6);
                if (tie_matrix == 0)
                    break;
                tie_rec = g_tie_table_l00 + ((*find_ptr & 0x7FFF) << 5);
                if (g_tie_class_ids[tie_rec[0x1D]] == 0xAB6) {
                    state->target = tie_matrix;
                    break;
                }
            }
        }
        qcopy_nc(state->home, self->position);
        state->home[3] = state->x44;
        state->base_z = self->position[2];
        self->state = 1;
        break;
    case 1:
        if (state->moby != 0 && (tie_matrix = state->target) != 0) {
            qcopy_nc(state->moby + 0x10, tie_matrix + 0x30);
            *(f32 *)(state->moby + 0xF8) = fast_arc_tan(*(f32 *)tie_matrix, *(f32 *)(tie_matrix + 4));
            if (moby_get_hit(state->moby, 0x10000, 0) != 0) {
                *(f32 *)(state->moby + 0x2C) = *(f32 *)(*(u8 **)(state->moby + 0x24) + 0x24) * 1.35f;
                euler_rotation_basis(state->moby + 0xC0, state->moby + 0xF0);
                if (math_fabs(*(f32 *)(state->moby + 0xF8)) > 1.6f) {
                    qcopy_nc(cols, g_follower_color_table);
                    qcopy_nc(&cols[1], &g_follower_color_vec);
                } else {
                    qcopy_nc(cols, &g_follower_color_vec);
                    qcopy_nc(&cols[1], g_follower_color_table);
                }
                ScatterObjectPieces_pal(state->moby, cols, g_follower_scatter_params, g_follower_scatter_params_b, 0, 0, -1, 1, 0xFFFE, 0xFF, 0);
                part_spawn_bolt_pickups_pal(state->moby, 30, 50, 2, -1, math_random_int_range(3, 5), 0.0f);
                snd_play_from_class_bank(0, 0, state->moby, 0xE9B);
                here = *(FollowerColorVec *)self->position;
                part_spawn_random_spark_rays(state->moby, (char *)&here, 1.5f, PAL_SPEED(PER_SEC(7)));
                SpawnExplosion_pal(state->moby + 0x10, 0, 25, 20, 20, 20, 45, 0, 0.85f, 20.0f, 1, 0, 0, 0);
                for (clear_ptr = g_instance_groups[state->group];
                     clear_ptr != 0 && ((s16)clear_ptr[-1] >= 0 || clear_ptr == g_instance_groups[state->group]); clear_ptr++) {
                    spot = g_tie_table_l00 + ((*clear_ptr & 0x7FFF) << 5);
                    if (spot == 0)
                        break;
                    spot[0x1C] = 0;
                }
                for (zero_ptr = g_instance_groups[state->group];
                     zero_ptr != 0 && ((s16)zero_ptr[-1] >= 0 || zero_ptr == g_instance_groups[state->group]); zero_ptr++) {
                    zero_matrix = g_tie_matrix_table_l00 + ((*zero_ptr & 0x7FFF) << 6);
                    if (zero_matrix == 0)
                        break;
                    for (i = 0; i < 3; i++) {
                        qzero_nc(zero_matrix);
                        zero_matrix += 16;
                    }
                }
                PlayMobySound(0, 0, state->moby);
                DeleteMoby(state->moby);
                DeleteMoby(self);
                return;
            }
        }
        if (fast_bsphere_check(state, 500.0f) == -1)
            return;
        if (state->x34 > 0.0f)
            moby_bob(self, &state->x20, &state->x24, state->x30, state->x34 * PAL_SPEED(DEG_PER_SEC(1)), state->base_z);
        if (state->x3C > 0.0f)
            moby_wobble(self, &state->x28, &state->x2C, state->x38 * DEG(1), state->x3C * PAL_SPEED(DEG_PER_SEC(1)),
                          0.0069813184f);
        self->rot[2] = FastAddRotations(self->rot[2], state->spin * PAL_SPEED(DEG_PER_SEC(1)));
        state->angle = FastAddRotations(state->angle, state->spin * PAL_SPEED(DEG_PER_SEC(1)));
        moby_update_attached_transforms(self, state->track);
        break;
    }
}
