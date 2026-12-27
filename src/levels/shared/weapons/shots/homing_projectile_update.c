#include "common.h"
#include "structs/collision.h"
#include "structs/moby.h"
#include "pvars/homing_projectile.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"

extern void DeleteMoby(void *object);
extern void moby_set_state(struct Moby *moby, int new_state, int sub_state);
typedef struct { int a,b,c,d; } __attribute__((aligned(16))) Quad16;
extern CollisionHit g_collision_hit_l16;
extern int coll_sweep_from_object(void *, float *, float, int, float, float, int, int, int);
extern void make_hit_descriptor(char *, int, int, Quad16 *, float);
extern int coll_process_hit(void *, float, int, void *, void *);
extern char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
extern void ref_L16_00413850_00(void *);
extern void ref_L16_00413850_01(void (*)(void *),void *);
/* Projectile update: expires after 240 frames, rotates its velocity by a half-angle
 * quaternion built from the surface normal under it, moves and, on a hit, unless the
 * object hit is the one its state records at +0x10, sends a blast request (velocity
 * scaled 1.5, or 3 with no object hit). Both blast branches are written out in full;
 * the compiler's cross-jumping merges their common tails, as in retail. */
/* Updates a homing projectile (moby class 3962): it follows the ground, explodes on a hit and expires after a while. */
void homing_l16_projectile_update(Moby *object)
{
    float destination[4],backward[4],normal[4],quaternion[4],inverse[4],rotated[4],start[4],finish[4];
    HitInfo hit;
    float impact[4];
    HitInfo blast;
    HomingProjectileVars *state=object->pvars;
    float savedW,speed,angle;
    state->frames += 1;
    if (state->frames>240) {
        coll_sweep_from_object(object, object->position, 0.6f, 0x10001, state->speed, 0.0f, 0, 1, 0);
        moby_set_state(object,1,-1);
    }
    switch (object->state) {
    case 0: {
        qcopy(backward,object->rot_rows[2]);
        FastVecScale(backward,backward,-1.0f);
        savedW=state->velocity_w;
        state->velocity_w=0.0f;
        speed=FastVecLength(state);
        vec_scale_to_length(start,object->rot_rows[2],0.1f);
        vec_scale_to_length(finish,object->rot_rows[2],-3.0f);
        FastVecAdd(start,start,object->position);
        FastVecAdd(finish,finish,object->position);
        if (CollLine(start,finish,2,object,0)) vec_scale_to_length(normal,g_collision_hit_l16.normal.f,1.0f);
        else vec_scale_to_length(normal,object->rot_rows[2],-1.0f);
        FastVecScale(normal,normal,-1.0f);
        vec_scale_to_length(state,state,1.0f);
        FastVecCross(normal,backward,normal);
        angle=-FastVecDot(backward,normal)*0.5f;
        FastVecScale(quaternion,normal,FastSin(angle));
        quaternion[3]=FastCos(angle);
        inverse[0]=-quaternion[0];
        inverse[1]=-quaternion[1];
        inverse[2]=-quaternion[2];
        inverse[3]=quaternion[3];
        multiply_quaternions(rotated,quaternion,state);
        multiply_quaternions(state,rotated,inverse);
        vec_scale_to_length(state,state,speed);
        state->velocity_w=savedW;
        FastVecScale(normal,normal,-1.0f);
        qcopy(object->rot_rows[2],normal);
        FastVecAdd(destination,object->position,state);
        make_hit_descriptor((char *)&hit, (int)object, 1, (Quad16 *)state, state->speed);
        hit.source_class=(u16)object->oclass;
        if (CollLine(object->position,destination,0,object,&hit) || coll_test_point(object->position,0,object,0.3f)) {
            if ((u8 *)g_collision_hit_l16.moby) {
                if ((u8 *)g_collision_hit_l16.moby != (void *)state->owner) {
                    qcopy(impact,state);
                    FastVecScale(impact,impact,1.5f);
                    impact[2]=1.0f;
                    impact[3]=HIT_PUSH_MARK;
                    make_hit_descriptor((char *)&blast, (int)object, 0x10001, (Quad16 *)impact, state->speed);
                    blast.strength=1;
                    blast.source_class=(u16)object->oclass;
                    blast.kind=0;
                    coll_process_hit(object->position, 0.6f, 0, object, &blast);
                    moby_set_state(object,1,-1);
                    return;
                }
            } else {
                qcopy(impact,state);
                FastVecScale(impact,impact,3.0f);
                impact[2]=1.0f;
                impact[3]=HIT_PUSH_MARK;
                make_hit_descriptor((char *)&blast, (int)object, 0x10001, (Quad16 *)impact, state->speed);
                blast.strength=1;
                blast.source_class=(u16)object->oclass;
                blast.kind=0;
                coll_process_hit(object->position, 0.6f, 0, object, &blast);
                moby_set_state(object,1,-1);
                return;
            }
        }
        qcopy(object->position,destination);
        FastVecScale(impact,state,-0.5f);
    break;
    }
    case 1: {
        SpawnExplosion(object->position, 0.25f, 0, 25, 20, 20, 20, 45, 0, 0, 0, 0, 0, 20.0f);
        DeleteMoby(object);
        return;
    }
    }
    ref_L16_00413850_01(ref_L16_00413850_00,object);
}
