#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FlyingProjectileVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0xC];
    /* 0x24 */ s32 unk_24;
} FlyingProjectileVars;

typedef int Quad __attribute__((mode(TI)));
extern int coll_sweep_from_object(char *, float, char *, int, float, float, int, int, int);
extern void moby_set_state(char *, int, int);
extern void FastVecAdd(void *, void *, void *);
extern void make_hit_descriptor(void *, char *, int, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern void FastVecScale(void *, void *, float);
extern int coll_process_hit(void *, int, void *, void *, float);
extern void vec_clear_128(void *);
extern char *part_l13_spawn_flash(float, char *, int, int, int, int, int, int, int, int, int);
extern void DeleteMoby(char *);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void ref_L13_0040D930_01(void *, char *);
extern void ref_L13_0040D930_00(void);
extern float g_projectile_spin_speed __attribute__((sda));
typedef struct { char pad[0x18]; char *hit; int flags; Quad normal; } HitResult;
extern HitResult g_collision_l13_result;
/* Updates the flying projectile moby of class 3751: it moves forward, damages what it hits, and disappears after 240 frames or on impact. */
void flying_projectile_update(Moby *obj)
{
    struct { Quad end; char collision[0x30]; Quad scaled; char damage[0x30]; } v;
    FlyingProjectileVars *s = obj->pvars;
    (s->unk_24)++;
    if (s->unk_24 > 240) {
        coll_sweep_from_object(obj, 0.6f, obj->position, 0x10001, s->unk_14, 0.0f, 0, 1, 0);
        moby_set_state(obj, 1, -1);
    }
    switch ((unsigned char)(s8)obj->state) {
    case 0:
        FastVecAdd(&v.end, obj->position, s);
        make_hit_descriptor(v.collision, obj, 1, s, s->unk_14);
        *(unsigned short *)(v.collision + 0x1A) = (u16)obj->oclass;
        if (CollLine(obj->position, &v.end, 0, obj, v.collision)) {
            if (g_collision_l13_result.hit) {
                if (g_collision_l13_result.hit != s->unk_10) {
                    qcopy(&v.scaled, s);
                    FastVecScale(&v.scaled, &v.scaled, 2.0f);
                    ((float *)&v.scaled)[3] = 5627.9248046875f;
                    make_hit_descriptor(v.damage, obj, 0x10001, &v.scaled, s->unk_14);
                    v.damage[0x19] = 1;
                    *(unsigned short *)(v.damage + 0x1A) = (u16)obj->oclass;
                    v.damage[0x18] = 0;
                    coll_process_hit(&g_collision_l13_result.normal, 0, obj, v.damage, 0.3f);
                    moby_set_state(obj, 1, -1);
                    return;
                }
            } else {
                qcopy(&v.scaled, s);
                FastVecScale(&v.scaled, &v.scaled, 3.0f);
                ((float *)&v.scaled)[3] = 5627.9248046875f;
                make_hit_descriptor(v.damage, obj, 0x10001, &v.scaled, s->unk_14);
                v.damage[0x19] = 1;
                *(unsigned short *)(v.damage + 0x1A) = (u16)obj->oclass;
                v.damage[0x18] = 0;
                coll_process_hit(&g_collision_l13_result.normal, 0, obj, v.damage, 0.6f);
                moby_set_state(obj, 1, -1);
                return;
            }
        }
        qcopy(obj->position, &v.end);
        FastVecScale(&v.scaled, s, -0.5f);
        vec_clear_128(v.damage);
        break;
    case 1:
        part_l13_spawn_flash(0.25f, obj->position, 0, 25, 20, 20, 20, 0, 1, 1, 0);
        DeleteMoby(obj);
        return;
    }
    math_apply_axis_rotation_to_quat(obj->rot_rows[2], obj->rot_rows[2], obj->rot_rows[1], g_projectile_spin_speed * 0.01745329424738884f);
    math_apply_axis_rotation_to_quat(obj->rot_rows, obj->rot_rows, obj->rot_rows[1], g_projectile_spin_speed * 0.01745329424738884f);
    ref_L13_0040D930_01(ref_L13_0040D930_00, obj);
}
