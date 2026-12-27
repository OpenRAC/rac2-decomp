#include "common.h"
#include "structs/collision.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/collision.h"

#include "pvars/blast_projectile.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"

extern int coll_sweep_from_object(void *, float, void *, int, float, float, int, int, int);
extern int coll_process_hit(void *, int, void *, void *, float);
extern char *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, int, int, int, int, float, float);
extern void ref_L12_00407DE8_00(void *, void *);
extern void blast_projectile_draw_glow(void *);
extern CollisionHit g_collision_hit_l12;

/* Projectile update (the projectile_l16_update family): expires after 240 frames, moves along its
 * velocity and, on a hit, unless the object hit is the one its state records at +0x10, sends a
 * blast request (velocity scaled 1.5, or 3 with no object hit) through coll_process_hit. Both blast
 * branches are written out in full; cross-jumping merges their common tails, as in retail. */
void UpdateBlastProjectile_pal(Moby *obj) {
    BlastProjectileVars *state=obj->pvars;
    float next[4];
    HitInfo hit;
    float impact[4];
    HitInfo hit2;
    if (++state->frames>240) {
        coll_sweep_from_object(obj,0.6f,obj->position,0x10001,state->speed,0.0f,0,1,0);
        moby_set_state(obj,1,-1);
    }
    switch(obj->state) {
    case 0:
        FastVecAdd(next,obj->position,state);
        make_hit_descriptor(&hit,obj,1,state,state->speed);
        hit.source_class=(u16)obj->oclass;
        if (CollLine(obj->position,next,0,obj,&hit)) {
            if ((void *)g_collision_hit_l12.moby) {
                if ((void *)g_collision_hit_l12.moby!=state->owner) {
                    vec_copy(impact, state->velocity);
                    FastVecScale(impact,impact,1.5f);
                    impact[2]=1.0f;
                    impact[3]=HIT_PUSH_MARK;
                    make_hit_descriptor(&hit2,obj,0x10001,impact,state->speed);
                    hit2.strength=1;
                    hit2.source_class=(u16)obj->oclass;
                    hit2.kind=0;
                    coll_process_hit(obj->position,0,obj,&hit2,0.6f);
                    moby_set_state(obj,1,-1);
                    return;
                }
            } else {
                vec_copy(impact, state->velocity);
                FastVecScale(impact,impact,3.0f);
                impact[2]=1.0f;
                impact[3]=HIT_PUSH_MARK;
                make_hit_descriptor(&hit2,obj,0x10001,impact,state->speed);
                hit2.strength=1;
                hit2.source_class=(u16)obj->oclass;
                hit2.kind=0;
                coll_process_hit(obj->position,0,obj,&hit2,0.6f);
                moby_set_state(obj,1,-1);
                return;
            }
        }
        vec_copy(obj->position, next);
        FastVecScale(impact,state,-0.5f);
        break;
    case 1:
        SpawnExplosion_pal(obj->position,0,3,3,3,3,3,0,0,0,0,0,0.75f,20.0f);
        DeleteMoby(obj);
        return;
    }
    ref_L12_00407DE8_00(blast_projectile_draw_glow,obj);
}
