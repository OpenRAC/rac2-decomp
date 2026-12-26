#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"

/* The private data of the object, as far as this file uses it. */
typedef struct Projectile5Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0xC];
    /* 0x24 */ s32 unk_24;
} Projectile5Vars;

typedef struct { int a,b,c,d; } __attribute__((aligned(16))) Quad16;
typedef struct {
    Quad16 vector;
    int owner,flags;
    unsigned char enabled,kind;
    unsigned short id;
    float distance;
    int active;
} CollisionRequest;
typedef struct { VecQuad next; CollisionRequest move; VecQuad direction; CollisionRequest area; } ProjectileWorkspace;
extern int coll_sweep_from_object(void *,float,float *,int,float,float,int,int,int);
extern void moby_set_state(unsigned char *,int,int);
extern void FastVecAdd(void *,void *,void *);
extern void make_hit_descriptor(char *,int,int,float,Quad16 *);
extern int CollLine(void *,void *,int,void *,void *);
extern int coll_test_point(void *,int,void *,float);
extern void FastVecScale(void *,void *,float);
extern int coll_process_hit(void *,int,void *,void *,float);
extern void vec_clear_128(VecQuad *);
extern char *part_create_flash(float,char *,int,int,int,int,int,int,int,int,int);
extern int PlayMobySound(int,int,char *);
extern void DeleteMoby(void *);
extern void math_apply_axis_rotation_to_quat(void *,void *,void *,float);
extern void ref_L16_004051A8_00(void *);
extern void ref_L16_004051A8_01(void (*)(void *),void *);
extern char *g_aim_target_moby __attribute__((nosda));
extern float g_projectile_spin_degrees __attribute__((sda));
/* Projectile update: expires after 240 frames, moves along its velocity and, on a
 * hit, unless the object hit is the one its state records at +0x10, sends a blast
 * request (velocity scaled 1.5, or 3 with no object hit) through func_00277F48.
 * Both blast branches are written out in full; the compiler's cross-jumping merges
 * their common tails, as in retail. */
/* Updates a flying projectile (moby class 3773): it moves, explodes on a hit and disappears after a while. */
void projectile_l16_update(Moby *object)
{
    ProjectileWorkspace local;
    Projectile5Vars *state=object->pvars;
    (state->unk_24)++;
    if (state->unk_24>240) {
        coll_sweep_from_object(object,0.6f,object->position,0x10003,state->unk_14,0.0f,0,1,0);
        moby_set_state((unsigned char *)object,1,-1);
    }
    switch (object->state) {
    case 0:
        FastVecAdd(&local.next,object->position,state);
        make_hit_descriptor((char *)&local.move,(int)object,3,state->unk_14,(Quad16 *)state);
        local.move.id=(u16)object->oclass;
        if (CollLine(object->position,&local.next,0,object,&local.move)!=0 || coll_test_point(object->position,0,object,0.3f)!=0) {
            if (g_aim_target_moby!=0) {
                if (g_aim_target_moby!=state->unk_10) {
                    qcopy(&local.direction,state);
                    FastVecScale(&local.direction,&local.direction,1.5f);
                    ((float *)&local.direction)[2]=1.0f;
                    ((float *)&local.direction)[3]=HIT_PUSH_MARK;
                    make_hit_descriptor((char *)&local.area,(int)object,0x10003,state->unk_14,(Quad16 *)&local.direction);
                    local.area.kind=1;
                    local.area.id=(u16)object->oclass;
                    local.area.enabled=0;
                    coll_process_hit(object->position,0,object,&local.area,0.6f);
                    moby_set_state((unsigned char *)object,1,-1);
                    return;
                }
            } else {
                qcopy(&local.direction,state);
                FastVecScale(&local.direction,&local.direction,3.0f);
                ((float *)&local.direction)[2]=1.0f;
                ((float *)&local.direction)[3]=HIT_PUSH_MARK;
                make_hit_descriptor((char *)&local.area,(int)object,0x10003,state->unk_14,(Quad16 *)&local.direction);
                local.area.kind=1;
                local.area.id=(u16)object->oclass;
                local.area.enabled=0;
                coll_process_hit(object->position,0,object,&local.area,0.6f);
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
    math_apply_axis_rotation_to_quat(object->rot_rows[2],object->rot_rows[2],object->rot_rows[1],g_projectile_spin_degrees*0.017453294f);
    math_apply_axis_rotation_to_quat(object->rot_rows,object->rot_rows,object->rot_rows[1],g_projectile_spin_degrees*0.017453294f);
    ref_L16_004051A8_01(ref_L16_004051A8_00,object);
}
