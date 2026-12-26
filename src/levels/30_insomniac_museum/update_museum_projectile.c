#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateMuseumProjectileVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0xC];
    /* 0x24 */ s32 unk_24;
} UpdateMuseumProjectileVars;

extern float g_beam_l30_spin_degrees __attribute__((sda));
extern char *g_hit_l30_result NOT_SDA;
extern int coll_sweep_from_object(void *, float, void *, float, int, float, int, int, int);
extern void moby_set_state(void *, int, int);
extern void FastVecAdd(void *, void *, void *);
extern void make_hit_descriptor(void *, void *, int, float, void *);
extern int CollLine(void *, void *, int, void *, void *);
extern int coll_test_point(void *, int, void *, float);
extern void FastVecScale(void *, void *, float);
extern int coll_process_hit(void *, float, int, void *, void *);
extern void vec_clear_128(void *);
extern char *part_create_flash(void *, int, int, int, int, int, int, int, int, float, int);
extern void DeleteMoby(void *);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void gfx_queue_draw_callback(void *, void *);
extern void func_L30_00416FB0(void);
typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
/* Moves the museum projectile each frame, explodes it on a hit or after 4 seconds, and spins its model. */
void UpdateMuseumProjectile(Moby *moby) {
    float pos[4];
    struct Packet { Vec v; void *owner; int mode; unsigned char kind, active; unsigned short id; float distance; int enabled; } packet;
    Vec velocity;
    struct Packet query;
    UpdateMuseumProjectileVars *vars = moby->pvars;
    if (!moby->unk_BC) {
        if (++vars->unk_24 > 240) {
            if (!moby->unk_BC) {
                coll_sweep_from_object(moby, 0.6f, moby->position, vars->unk_14, 0x10003, 0.0f, 0, 1, 0);
                moby_set_state(moby, 1, -1);
            }
        }
        switch (moby->state) {
        case 0: {
            FastVecAdd(pos, moby->position, vars);
            make_hit_descriptor(&packet, moby, 3, vars->unk_14, vars);
            packet.id = (u16)moby->oclass;
            if (CollLine(moby->position, pos, 0, moby, &packet) || coll_test_point(moby->position, 0, moby, 0.3f)) {
                /* Two full copies of the response: cross-jumping merges their tails after reload,
                   and each copy's velocity pointer stays local to its block, in $s0. */
                if (g_hit_l30_result) {
                    if (g_hit_l30_result == vars->unk_10) goto move; /* An owner hit continues normal movement. */
                    qcopy(&velocity, vars);
                    FastVecScale(&velocity, &velocity, 1.5f);
                    velocity.f[2] = 1.0f;
                    velocity.f[3] = 5627.9248046875f;
                    make_hit_descriptor(&query, moby, 0x10003, vars->unk_14, &velocity);
                    query.active = 1;
                    query.id = (u16)moby->oclass;
                    query.kind = 0;
                    coll_process_hit(moby->position, 0.6f, 0, moby, &query);
                    if (!moby->unk_BC) moby_set_state(moby, 1, -1);
                    return;
                }
                qcopy(&velocity, vars);
                FastVecScale(&velocity, &velocity, 3.0f);
                velocity.f[2] = 1.0f;
                velocity.f[3] = 5627.9248046875f;
                make_hit_descriptor(&query, moby, 0x10003, vars->unk_14, &velocity);
                query.active = 1;
                query.id = (u16)moby->oclass;
                query.kind = 0;
                coll_process_hit(moby->position, 0.6f, 0, moby, &query);
                if (!moby->unk_BC) moby_set_state(moby, 1, -1);
                return;
            }
move:
            if (!moby->unk_BC) qcopy(moby->position, pos);
            FastVecScale(&velocity, vars, -0.5f);
            vec_clear_128(&query);
            break;
        }
        case 1:
            part_create_flash(moby->position, 0, 25, 20, 20, 20, 0, 0, 1, 0.25f, 0);
            DeleteMoby(moby);
            return;
        }
    }
    math_apply_axis_rotation_to_quat(moby->rot_rows[2], moby->rot_rows[2], moby->rot_rows[1], g_beam_l30_spin_degrees * 0.01745329424738884f);
    math_apply_axis_rotation_to_quat(moby->rot_rows, moby->rot_rows, moby->rot_rows[1], g_beam_l30_spin_degrees * 0.01745329424738884f);
    gfx_queue_draw_callback(func_L30_00416FB0, moby);
}
