#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/vaporizer_bolt.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "structs/hit_info.h"
extern unsigned char g_beam_weapon_index;
typedef struct { char prefix[0x50]; float speed; char gap[0x1c]; float distance; char rest[0x6c]; } Tuning;
extern WeaponRow g_weapon_l00_table[];
extern char g_collision_result[];
/* Partial view of the measured result fields, not an assertion of whole-object size. */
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
    Tuning *settings = (Tuning *)&g_weapon_l00_table[settingsIndex].is_weapon;
    HitInfo request;
    VecQuad position;
    VaporizerBoltVars *state = object->pvars;
    request.flags = 0x10000;
    request.source = object;
    request.has_push = 1;
    request.damage = settings->distance;
    qcopy(&request.push.q,state);
    vec_scale_to_length(&request.push.q,&request.push.q,1.0f);
    request.source_class = (u16)object->oclass;
    *(float *)((char *)&request.push.q + 12) = HIT_PUSH_MARK;
    request.kind = 1;
    request.strength = 1;
    if (state->mode == 1) qcopy(&position,state->last_position);
    else qcopy(&position,object->position);
    if (CollLine(source,&position,0,g_hero.moby,&request) != 0) {
        char *hitPosition = g_collision_result + 0x20;
        CollisionHit *result;
        ApplyAreaHitOrEmitParticles(object,hitPosition);
        result = (CollisionHit *)(hitPosition - 0x20);
        if ((char *)result->moby == 0) return 1;
        if (level_has_pending_inner_flag((char *)result->moby) != 0) return 1;
        if ((char *)result->moby != 0)
            weapon_start_health_drain((char *)result->moby,0x42,(int)object->parent);
    }
    return 0;
}
