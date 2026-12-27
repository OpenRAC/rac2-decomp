#include "common.h"
#include "structs/collision.h"
#include "units.h"
#include "pvars/projectile5.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/audio.h"

extern void DeleteMoby(void *object);
extern void moby_set_state(struct Moby *moby, int new_state, int sub_state);

typedef struct { int a,b,c,d; } __attribute__((aligned(16))) Quad16;
typedef struct { VecQuad next; HitInfo move; VecQuad direction; HitInfo area; } ProjectileWorkspace;
extern int coll_sweep_from_object(void *, float *, float, int, float, float, int, int, int);
extern void make_hit_descriptor(char *, int, int, Quad16 *, float);
extern int coll_process_hit(void *, float, int, void *, void *);
extern char *part_create_flash(float,char *,int,int,int,int,int,int,int,int,int);
extern void ref_L16_004051A8_00(void *);
extern void ref_L16_004051A8_01(void (*)(void *),void *);
extern CollisionHit g_collision_hit_l16 __attribute__((nosda));
extern float g_projectile_spin_degrees __attribute__((sda));
/* Projectile update: expires after 240 frames, moves along its velocity and, on a
 * hit, unless the object hit is the one its state records at +0x10, sends a blast
 * request (velocity scaled 1.5, or 3 with no object hit) through coll_process_hit.
 * Both blast branches are written out in full; the compiler's cross-jumping merges
 * their common tails, as in retail. */
/* Updates a flying projectile (moby class 3773): it moves, explodes on a hit and disappears after a while. */
void projectile_l16_update(Moby *object)
{
    ProjectileWorkspace local;
    Projectile5Vars *state=object->pvars;
    state->frames++;
    if (state->frames>240) {
        coll_sweep_from_object(object, object->position, 0.6f, 0x10003, state->speed, 0.0f, 0, 1, 0);
        moby_set_state((unsigned char *)object,1,-1);
    }
    switch (object->state) {
    case 0:
        FastVecAdd(&local.next,object->position,state);
        make_hit_descriptor((char *)&local.move, (int)object, 3, (Quad16 *)state, state->speed);
        local.move.source_class=(u16)object->oclass;
        if (CollLine(object->position,&local.next,0,object,&local.move)!=0 || coll_test_point(object->position,0,object,0.3f)!=0) {
            if ((char *)g_collision_hit_l16.moby!=0) {
                if ((char *)g_collision_hit_l16.moby!=(void *)state->owner) {
                    qcopy(&local.direction,state);
                    FastVecScale(&local.direction,&local.direction,1.5f);
                    ((float *)&local.direction)[2]=1.0f;
                    ((float *)&local.direction)[3]=HIT_PUSH_MARK;
                    make_hit_descriptor((char *)&local.area, (int)object, 0x10003, (Quad16 *)&local.direction, state->speed);
                    local.area.strength=1;
                    local.area.source_class=(u16)object->oclass;
                    local.area.kind=0;
                    coll_process_hit(object->position, 0.6f, 0, object, &local.area);
                    moby_set_state((unsigned char *)object,1,-1);
                    return;
                }
            } else {
                qcopy(&local.direction,state);
                FastVecScale(&local.direction,&local.direction,3.0f);
                ((float *)&local.direction)[2]=1.0f;
                ((float *)&local.direction)[3]=HIT_PUSH_MARK;
                make_hit_descriptor((char *)&local.area, (int)object, 0x10003, (Quad16 *)&local.direction, state->speed);
                local.area.strength=1;
                local.area.source_class=(u16)object->oclass;
                local.area.kind=0;
                coll_process_hit(object->position, 0.6f, 0, object, &local.area);
                moby_set_state((unsigned char *)object,1,-1);
                return;
            }
        }
        qcopy(object->position,&local.next);
        FastVecScale(&local.direction,state,-0.5f);
        vec_clear_128((VecQuad *)&local.area);
        break;
    case 1:
        part_create_flash(0.25f,object->position,0,25,20,20,20,0,0,1,0);
        PlayMobySound(0,0,object);
        DeleteMoby(object);
        return;
    }
    math_apply_axis_rotation_to_quat(object->rot_rows[2],object->rot_rows[2],object->rot_rows[1],g_projectile_spin_degrees*DEG(1));
    math_apply_axis_rotation_to_quat(object->rot_rows,object->rot_rows,object->rot_rows[1],g_projectile_spin_degrees*DEG(1));
    ref_L16_004051A8_01(ref_L16_004051A8_00,object);
}
