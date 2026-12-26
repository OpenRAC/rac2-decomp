#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/vaporizer_bolt.h"
typedef int TI128 __attribute__((mode(TI)));
typedef struct {
    TI128 direction;
    char *owner;
    int flags;
    unsigned char enabled,kind;
    unsigned short id;
    float scale;
    int active;
    char pad[12];
} CollisionRequest5238;
extern unsigned char g_beam_weapon_index;
typedef struct { char prefix[0x50]; float speed; char gap[0x1c]; float distance; char rest[0x6c]; } Tuning;
extern Tuning g_weapon_l00_table[];
extern char g_collision_result[];
/* Partial view of the measured result fields, not an assertion of whole-object size. */
typedef struct { char prefix[0x18]; char *object; char gap[4]; TI128 position; } HitResultView;
extern void vec_scale_to_length(void *,void *,float);
extern int CollLine(char *,void *,int,char *,void *);
extern void ApplyAreaHitOrEmitParticles(char *,char *);
extern int level_has_pending_inner_flag(char *);
extern int weapon_start_health_drain(char *,int,int);
/* Checks whether the bolt hit anything during its last step. If so it applies the hit effect
   and damage. Returns 1 when the bolt should stop. */
int vaporizer_bolt_test_hit(Moby *object,char *source)
{
    unsigned int settingsIndex = g_beam_weapon_index;
    Tuning *settings = g_weapon_l00_table + settingsIndex;
    CollisionRequest5238 request;
    TI128 position;
    VaporizerBoltVars *state = object->pvars;
    request.flags = 0x10000;
    request.owner = object;
    request.active = 1;
    request.scale = settings->distance;
    qcopy(&request.direction,state);
    vec_scale_to_length(&request.direction,&request.direction,1.0f);
    request.id = (u16)object->oclass;
    *(float *)((char *)&request.direction + 12) = 5627.9248f;
    request.enabled = 1;
    request.kind = 1;
    if (state->unk_28 == 1) qcopy(&position,state->unk_40);
    else qcopy(&position,object->position);
    if (CollLine(source,&position,0,g_hero.moby,&request) != 0) {
        char *hitPosition = g_collision_result + 0x20;
        HitResultView *result;
        ApplyAreaHitOrEmitParticles(object,hitPosition);
        result = (HitResultView *)(hitPosition - 0x20);
        if (result->object == 0) return 1;
        if (level_has_pending_inner_flag(result->object) != 0) return 1;
        if (result->object != 0)
            weapon_start_health_drain(result->object,0x42,(int)object->parent);
    }
    return 0;
}
