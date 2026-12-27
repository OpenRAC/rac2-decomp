#include "common.h"
#include "structs/hit_info.h"
#include "units.h"
#include "pvars/laser_bot.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"

extern int g_level_frame_count_l03 MACRO_ADDR;
extern Vec4 g_laser_bot_beam_origin __attribute__((sda));
extern Vec4 g_laser_bot_beam_end __attribute__((sda));
extern Vec4 g_zero_vector_l03 MACRO_ADDR;
extern u8 g_coll_hit_normal_l03[];
extern Vec4 g_shared_trace_point MACRO_ADDR;
extern void laser_bot_emit_beam_particles(u8 *, Vec4 *, Vec4 *, int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ u8 *unk_18;
    /* 0x1C */ u8 pad_1C[0x2C];
    /* 0x48 */ f32 unk_48;
} LaserBotTraceBeamCtx;

/* Traces the entity's beam, applies hit damage and records its endpoints. */
void laser_bot_trace_beam(Moby *self) {
    Vec4 from, to;
    HitInfo hit;
    LaserBotVars *st = self->pvars;
    int enabled;

    if (g_level_frame_count_l03 & 1) {
        st->trail_slot = (st->trail_slot + 1) % 4;
        if (st->shots < 3)
            ++st->shots;
        g_laser_bot_beam_end.f[0] = st->speed;
        matrix_mul_vec3(&from, &g_laser_bot_beam_origin, self->rot_rows);
        FastVecAdd(&from, &from, self->position);
        enabled = 0;
        matrix_mul_vec3(&to, &g_laser_bot_beam_end, self->rot_rows);
        FastVecAdd(&to, &to, self->position);
        make_hit_descriptor(&hit, self, self->behavior == 2 ? 0x10001 : 1,
                     &g_zero_vector_l03, (float)st->info.damage);
        if (CollLine(&from, &to, 0, self, &hit)) {
            u8 *direction = g_coll_hit_normal_l03;
            LaserBotTraceBeamCtx *ctx = direction - 0x40;
            if (fast_arc_tan(vec_length_xy(direction), ctx->unk_48) > DEG(80))
                enabled = 1;
            qcopy(&to, direction - 0x20);
            if (ctx->unk_18) {
                Moby *obj = ctx->unk_18;
                int type = obj->oclass;
                if (type >= 0x1F4) {
                    if (type < 0x209) {
                        {
                            make_hit_descriptor(&hit, self, 0x10000, &g_zero_vector_l03, (float)st->info.damage);
                            QueueMobyImpact(ctx->unk_18, &hit);
                        }
                    }
                }
            }
        }
        if (st->shots >= 3)
            laser_bot_emit_beam_particles(self, &to,
                             (Vec4 *)((((st->trail_slot + 3) % 4) * 32) +
                                        (u32)(u8 *)st + 0x2B0), enabled);
        if (st->is_group_leader)
            qcopy(&g_shared_trace_point, &to);
        /* The endpoint slots do not overlap the ring index at +0x334. */
        qcopy_nc((u8 *)st + 0x2A0 + st->trail_slot * 32, &from);
        qcopy((u8 *)st + 0x2B0 + st->trail_slot * 32, &to);
    }
}
