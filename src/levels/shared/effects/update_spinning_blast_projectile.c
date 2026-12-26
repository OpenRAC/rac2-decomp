#include "common.h"
#include "structs/moby.h"
#include "structs/hit_info.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateSpinningBlastProjectileVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0xC];
    /* 0x24 */ s32 unk_24;
} UpdateSpinningBlastProjectileVars;

/* func_L12_00429A50 is a unit of its own: -G8 reads the turn rate through $gp, and
   func_L12_00429D60 (L12_003E1CB0-g8.c) is only referenced here. */

typedef struct { int a, b, c, d; } __attribute__((aligned(16))) Quad16;
typedef struct {
    Quad16 vector;
    int owner, flags;
    unsigned char enabled, kind;
    unsigned short id;
    float distance;
    int active;
} CollisionRequest;
typedef struct { Quad16 next; CollisionRequest move; Quad16 direction; CollisionRequest area; } ProjectileWorkspace;
extern int coll_sweep_from_object(void *, float, float *, int, float, float, int, int, int);
extern void func_L12_0031E1D0(void *, int, int);
extern void FastVecAdd(void *, void *, void *);
extern void make_hit_descriptor(char *, int, int, float, Quad16 *);
extern int CollLine(void *, void *, int, void *, void *);
extern int coll_test_point(void *, int, void *, float);
extern void FastVecScale(void *, void *, float);
extern int coll_process_hit(void *, int, void *, void *, float);
extern void vec_clear_128(void *);
extern char *SpawnExplosion(void *, int, int, int, int, int, int, int, int, int, int, int, float, float);
extern void DeleteMoby(void *);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void gfx_add_draw_callback_third(void (*)(void *), void *);
extern void part_spawn_two_flare_effects(void *);
extern char g_hit_l12_result[];   /* collision result; +0x0 the object hit */
extern float g_spin_rotation_degrees __attribute__((sda));

/* Updates a spinning blast projectile: it flies, checks for hits, damages what it touches and blows up after 240 frames or on impact. */
void UpdateSpinningBlastProjectile(Moby *object)
{
    ProjectileWorkspace local;
    UpdateSpinningBlastProjectileVars *state = object->pvars;
    if (!object->unk_BC) {
        (state->unk_24)++;
        if (state->unk_24 > 240 && !object->unk_BC) {
            coll_sweep_from_object(object, 0.6f, object->position, 0x10003, state->unk_14, 0.0f, 0, 1, 0);
            func_L12_0031E1D0(object, 1, -1);
        }
        switch (object->state) {
        case 0:
            FastVecAdd(&local.next, object->position, state);
            make_hit_descriptor((char *)&local.move, (int)object, 3, state->unk_14, (Quad16 *)state);
            local.move.id = (u16)object->oclass;
            if (CollLine(object->position, &local.next, 0, object, &local.move) != 0 || coll_test_point(object->position, 0, object, 0.3f) != 0) {
                if (*(char **)g_hit_l12_result != 0) {
                    if (*(char **)g_hit_l12_result != state->unk_10) {
                        qcopy(&local.direction, state);
                        FastVecScale(&local.direction, &local.direction, 1.5f);
                        ((float *)&local.direction)[2] = 1.0f;
                        ((float *)&local.direction)[3] = HIT_PUSH_MARK;
                        make_hit_descriptor((char *)&local.area, (int)object, 0x10003, state->unk_14, &local.direction);
                        local.area.kind = 1;
                        local.area.id = (u16)object->oclass;
                        local.area.enabled = 0;
                        coll_process_hit(object->position, 0, object, &local.area, 0.6f);
                        if (!object->unk_BC)
                            func_L12_0031E1D0(object, 1, -1);
                        return;
                    }
                } else {
                    qcopy(&local.direction, state);
                    FastVecScale(&local.direction, &local.direction, 3.0f);
                    ((float *)&local.direction)[2] = 1.0f;
                    ((float *)&local.direction)[3] = HIT_PUSH_MARK;
                    make_hit_descriptor((char *)&local.area, (int)object, 0x10003, state->unk_14, &local.direction);
                    local.area.kind = 1;
                    local.area.id = (u16)object->oclass;
                    local.area.enabled = 0;
                    coll_process_hit(object->position, 0, object, &local.area, 0.6f);
                    if (!object->unk_BC)
                        func_L12_0031E1D0(object, 1, -1);
                    return;
                }
            }
            if (!object->unk_BC)
                qcopy(object->position, &local.next);
            FastVecScale(&local.direction, state, -0.5f);
            vec_clear_128(&local.area);
            break;
        case 1:
            SpawnExplosion(object->position, 0, 25, 20, 20, 20, 0, 0, 1, 0, 0, 0, 0.25f, 20.0f);
            DeleteMoby(object);
            return;
        }
    }
    math_apply_axis_rotation_to_quat(object->rot_rows[2], object->rot_rows[2], object->rot_rows[1], g_spin_rotation_degrees * 0.017453294f);
    math_apply_axis_rotation_to_quat(object->rot_rows, object->rot_rows, object->rot_rows[1], g_spin_rotation_degrees * 0.017453294f);
    gfx_add_draw_callback_third(part_spawn_two_flare_effects, object);
}
