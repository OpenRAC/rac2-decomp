/*
 * target_follower_update_l02_pal, the PAL copy of target_follower_update_l00: the same C at 50 Hz (rates scaled by 6/5), with a
 * saved Z at 0x1FB4 passed to moby_bob where USA v1.01 passes -1.0f, and 7 for 8 in BuildObjectAttachmentTransforms's call.
 */
#include "common.h"
#include "moby_classes.h"
#include "structs/level_chunks.h"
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

/* A target follower that waits for its tutorial point, then bursts into pieces, bolts and sparks and removes its group of tie objects; before that it spins and follows its parent (PAL: 50 Hz rates). */
void target_follower_update_l02_pal(Moby *self)
{
    TargetFollowerState *vars = self->pvars;
    FollowerColorVec cols[2];
    FollowerColorVec here;
    u16 *turn_ref;
    u16 *group_ref;
    u16 *hide_ref;
    u16 *clear_ref;
    u8 *tie_matrix;
    u8 *clear_matrix;
    u8 *tie_record;
    u8 *tie_entry;
    Moby *moby;
    s32 id;
    s32 i;

    if (vars->gate >= 0 && g_level_chunks_l00.current != vars->gate)
        return;
    switch (self->state) {
    case 0:
        if (*(long long *)&vars->group == -1)
            break;
        {
            u8 stamp = 0xFF;
            self->update_dist = stamp;
        }
        if (vars->spawn != 0) {
            moby = CreateMoby(MOBY_CLASS_HIDDEN_TARGET);
            vars->moby = moby;
            if (moby != 0) {
                moby_init_child_from_parent(moby, self);
                vars->moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                vars->moby->flags |= MOBY_IS_TARGET | MOBY_TAKES_HITS;
            }
        }
        BuildObjectAttachmentTransforms(self, vars->track, 100, vars->group_b, vars->group, vars->x18, 7, 0);
        if (g_current_map_index[0] == LEVEL_MAKTAR_NEBULA && vars->group_b != -1) {
            turn_ref = g_moby_group_lists_l00[vars->group_b];
            do {
                id = *turn_ref & 0x7FFF;
                level_set_record_payload_by_key(vars->track, 0, id, ((Moby *)(g_moby_pool_start_l00 + (id << 8)))->pvars + 0x50);
            } while ((s16)*turn_ref++ >= 0);
        }
        if (vars->moby != 0) {
            vec_clear_128(vars->moby->rot);
            vars->target = 0;
            for (group_ref = g_instance_groups[vars->group];
                 group_ref != 0 && ((s16)group_ref[-1] >= 0 || group_ref == g_instance_groups[vars->group]); group_ref++) {
                tie_matrix = g_tie_matrix_table_l00 + ((*group_ref & 0x7FFF) << 6);
                if (tie_matrix == 0)
                    break;
                tie_record = g_tie_table_l00 + ((*group_ref & 0x7FFF) << 5);
                if (g_tie_class_ids[tie_record[0x1D]] == 0xAB6) {
                    vars->target = tie_matrix;
                    break;
                }
            }
        }
        qcopy_nc(vars->home, self->position);
        vars->home[3] = vars->x44;
        vars->base_z = self->position[2];
        self->state = 1;
        break;
    case 1:
        if (vars->moby != 0 && (tie_matrix = vars->target) != 0) {
            qcopy_nc(vars->moby->position, tie_matrix + 0x30);
            vars->moby->rot[2] = fast_arc_tan(*(f32 *)tie_matrix, *(f32 *)(tie_matrix + 4));
            if (moby_get_hit(vars->moby, 0x10000, 0) != 0) {
                vars->moby->scale = vars->moby->pclass->scale * 1.35f;
                euler_rotation_basis(vars->moby->rot_rows, vars->moby->rot);
                if (math_fabs(vars->moby->rot[2]) > 1.6f) {
                    qcopy_nc(cols, g_follower_color_table);
                    qcopy_nc(&cols[1], &g_follower_color_vec);
                } else {
                    qcopy_nc(cols, &g_follower_color_vec);
                    qcopy_nc(&cols[1], g_follower_color_table);
                }
                ScatterObjectPieces_pal(vars->moby, cols, g_follower_scatter_params, g_follower_scatter_params_b, 0, 0, -1, 1, 0xFFFE, 0xFF, 0);
                part_spawn_bolt_pickups_pal(vars->moby, 30, 50, 2, -1, math_random_int_range(3, 5), 0.0f);
                snd_play_from_class_bank(0, 0, vars->moby, 0xE9B);
                here = *(FollowerColorVec *)self->position;
                part_spawn_random_spark_rays(vars->moby, (char *)&here, 1.5f, 0.14000002f);
                SpawnExplosion_pal(vars->moby->position, 0, 25, 20, 20, 20, 45, 0, 0.85f, 20.0f, 1, 0, 0, 0);
                for (hide_ref = g_instance_groups[vars->group];
                     hide_ref != 0 && ((s16)hide_ref[-1] >= 0 || hide_ref == g_instance_groups[vars->group]); hide_ref++) {
                    tie_entry = g_tie_table_l00 + ((*hide_ref & 0x7FFF) << 5);
                    if (tie_entry == 0)
                        break;
                    tie_entry[0x1C] = 0;
                }
                for (clear_ref = g_instance_groups[vars->group];
                     clear_ref != 0 && ((s16)clear_ref[-1] >= 0 || clear_ref == g_instance_groups[vars->group]); clear_ref++) {
                    clear_matrix = g_tie_matrix_table_l00 + ((*clear_ref & 0x7FFF) << 6);
                    if (clear_matrix == 0)
                        break;
                    for (i = 0; i < 3; i++) {
                        qzero_nc(clear_matrix);
                        clear_matrix += 16;
                    }
                }
                PlayMobySound(0, 0, vars->moby);
                DeleteMoby(vars->moby);
                DeleteMoby(self);
                return;
            }
        }
        if (fast_bsphere_check(vars, 500.0f) == -1)
            return;
        if (vars->x34 > 0.0f)
            moby_bob(self, &vars->x20, &vars->x24, vars->x30, vars->x34 * 0.0003490659f, vars->base_z);
        if (vars->x3C > 0.0f)
            moby_wobble(self, &vars->x28, &vars->x2C, vars->x38 * 0.017453294f, vars->x3C * 0.0003490659f,
                          0.0069813184f);
        self->rot[2] = FastAddRotations(self->rot[2], vars->spin * 0.0003490659f);
        vars->angle = FastAddRotations(vars->angle, vars->spin * 0.0003490659f);
        moby_update_attached_transforms(self, vars->track);
        break;
    }
}
