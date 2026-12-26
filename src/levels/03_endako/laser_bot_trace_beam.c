#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct LaserBotVars {
    /* 0x00 */ u8 pad_00[0x298];
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ u8 pad_29C[0x98];
    /* 0x334 */ s16 unk_334;
    /* 0x336 */ s16 unk_336;
    /* 0x338 */ u8 pad_338[0x4];
    /* 0x33C */ f32 unk_33C;
} LaserBotVars;

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vector;

extern int g_frame_l03_counter MACRO_ADDR;
extern Vector g_laser_bot_beam_origin __attribute__((sda));
extern Vector g_laser_bot_beam_end __attribute__((sda));
extern u8 g_effect_descriptor_default[] MACRO_ADDR;
extern u8 g_collision_direction[];
extern Vector g_shared_trace_point MACRO_ADDR;
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void make_hit_descriptor(void *, void *, int, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern float vec_length_xy(void *);
extern float fast_arc_tan(float, float);
extern void QueueMobyImpact(void *, void *);
extern void laser_bot_emit_beam_particles(u8 *, Vector *, Vector *, int);

/* Traces the entity's beam, applies hit damage and records its endpoints. */
void laser_bot_trace_beam(Moby *self) {
    Vector from, to;
    u8 hit[0x30];
    LaserBotVars *st = self->pvars;
    int enabled;

    if (g_frame_l03_counter & 1) {
        st->unk_334 = (st->unk_334 + 1) % 4;
        if (st->unk_336 < 3)
            ++st->unk_336;
        g_laser_bot_beam_end.f[0] = st->unk_33C;
        matrix_mul_vec3(&from, &g_laser_bot_beam_origin, self->rot_rows);
        FastVecAdd(&from, &from, self->position);
        enabled = 0;
        matrix_mul_vec3(&to, &g_laser_bot_beam_end, self->rot_rows);
        FastVecAdd(&to, &to, self->position);
        make_hit_descriptor(hit, self, self->behavior == 2 ? 0x10001 : 1,
                     g_effect_descriptor_default, (float)((u8 *)st)[0x34]);
        if (CollLine(&from, &to, 0, self, hit)) {
            u8 *direction = g_collision_direction;
            u8 *ctx = direction - 0x40;
            if (fast_arc_tan(vec_length_xy(direction), *(float *)(ctx + 0x48)) > 1.396263599395752f)
                enabled = 1;
            qcopy(&to, direction - 0x20);
            if (*(u8 **)(ctx + 0x18)) {
                Moby *obj = *(u8 **)(ctx + 0x18);
                int type = obj->oclass;
                if (type < 0x1F4)
                    goto no_damage;
                if (type >= 0x209)
                    goto no_damage;
                {
                    make_hit_descriptor(hit, self, 0x10000, g_effect_descriptor_default, (float)((u8 *)st)[0x34]);
                    QueueMobyImpact(*(u8 **)(ctx + 0x18), hit);
                }
            }
        }
no_damage:
        if (st->unk_336 >= 3)
            laser_bot_emit_beam_particles(self, &to,
                             (Vector *)((((st->unk_334 + 3) % 4) * 32) +
                                        (u32)(u8 *)st + 0x2B0), enabled);
        if (st->unk_298)
            qcopy(&g_shared_trace_point, &to);
        /* The endpoint slots do not overlap the ring index at +0x334. */
        qcopy_nc((u8 *)st + 0x2A0 + st->unk_334 * 32, &from);
        qcopy((u8 *)st + 0x2B0 + st->unk_334 * 32, &to);
    }
}
