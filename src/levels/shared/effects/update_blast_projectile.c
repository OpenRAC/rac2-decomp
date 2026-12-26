#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateBlastProjectileVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0xC];
    /* 0x24 */ s32 unk_24;
} UpdateBlastProjectileVars;

/* func_L12_00407DE8 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt). */

typedef int Quadword __attribute__((mode(TI)));
extern int coll_sweep_from_object(void *, float, void *, int, float, float, int, int, int);
extern void func_L12_0031E1D0(void *, int, int);
extern void FastVecAdd(void *, void *, void *);
extern void make_hit_descriptor(void *, void *, int, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern void FastVecScale(void *, void *, float);
extern int coll_process_hit(void *, int, void *, void *, float);
extern char *SpawnExplosion(void *, int, int, int, int, int, int, int, int, int, int, int, float, float);
extern void DeleteMoby(void *);
extern void ref_L12_00407DE8_00(void *, void *);
extern void blast_projectile_draw_glow(void *);
extern char g_hit_l12_result[];   /* collision result; +0x0 the object hit */
typedef struct { u8 pad[24]; u8 mode; u8 active; u16 owner; u8 rest[20]; } Query __attribute__((aligned(16)));
/* Projectile update (the func_L16_004051A8 family): expires after 240 frames, moves along its
 * velocity and, on a hit, unless the object hit is the one its state records at +0x10, sends a
 * blast request (velocity scaled 1.5, or 3 with no object hit) through func_00277F48. Both blast
 * branches are written out in full; cross-jumping merges their common tails, as in retail. */
/* Updates a flying blast shot: it moves, hits things, damages them and disappears after a short time. */
void UpdateBlastProjectile(Moby *obj) {
    UpdateBlastProjectileVars *state=obj->pvars;
    float next[4];
    Query hit;
    float impact[4];
    Query hit2;
    if (++state->unk_24>240) {
        coll_sweep_from_object(obj,0.6f,obj->position,0x10001,state->unk_14,0.0f,0,1,0);
        func_L12_0031E1D0(obj,1,-1);
    }
    switch(obj->state) {
    case 0:
        FastVecAdd(next,obj->position,state);
        make_hit_descriptor(&hit,obj,1,state,state->unk_14);
        hit.owner=(u16)obj->oclass;
        if (CollLine(obj->position,next,0,obj,&hit)) {
            if (*(void **)g_hit_l12_result) {
                if (*(void **)g_hit_l12_result!=state->unk_10) {
                    *(Quadword *)impact=*(Quadword *)state;
                    FastVecScale(impact,impact,1.5f);
                    impact[2]=1.0f;
                    impact[3]=5627.9248046875f;
                    make_hit_descriptor(&hit2,obj,0x10001,impact,state->unk_14);
                    hit2.active=1;
                    hit2.owner=(u16)obj->oclass;
                    hit2.mode=0;
                    coll_process_hit(obj->position,0,obj,&hit2,0.6f);
                    func_L12_0031E1D0(obj,1,-1);
                    return;
                }
            } else {
                *(Quadword *)impact=*(Quadword *)state;
                FastVecScale(impact,impact,3.0f);
                impact[2]=1.0f;
                impact[3]=5627.9248046875f;
                make_hit_descriptor(&hit2,obj,0x10001,impact,state->unk_14);
                hit2.active=1;
                hit2.owner=(u16)obj->oclass;
                hit2.mode=0;
                coll_process_hit(obj->position,0,obj,&hit2,0.6f);
                func_L12_0031E1D0(obj,1,-1);
                return;
            }
        }
        *(Quadword *)obj->position=*(Quadword *)next;
        FastVecScale(impact,state,-0.5f);
        break;
    case 1:
        SpawnExplosion(obj->position,0,3,3,3,3,3,0,0,0,0,0,0.75f,20.0f);
        DeleteMoby(obj);
        return;
    }
    ref_L12_00407DE8_00(blast_projectile_draw_glow,obj);
}
