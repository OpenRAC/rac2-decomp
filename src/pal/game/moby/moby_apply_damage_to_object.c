#include "names.h"
/* func_PAL_002B1A50, the PAL copy of func_002B0ED8: the same C, where rename func_002AB8C0 becomes func_PAL_002AC3C0; rename func_002A96A0 becomes func_PAL_002AA108; rename func_002B3380 becomes func_PAL_002B3F18; rename func_002B1350 becomes func_PAL_002B1EE8; scale timeout. */
#include "common.h"
#include "structs/moby.h"
#include "structs/impact.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"
extern void gfx_update_color_fade_pal(void *,void *);
extern char *moby_get_hit(void *,int,int);
extern int FastDecTimer(void *);
extern float moby_update_aim_target_strength_pal(void *,void *);
extern int part_spawn_damage_debris_pal(void *,void *,void *);
extern char *g_moby_pool_start;
typedef struct { int frame; } DamageClock;
extern DamageClock g_game_time;
extern int D_001B1688_1;
extern u8 g_item_slot_to_record[];
typedef struct { char pad[0x54]; float scale; char tail[0x88]; } DamageClass;
extern DamageClass g_weapon_table[];
extern int subtract_integer_with_clamp(int);
extern float vec_get_horizontal_offset_length(void *,void *,int);
extern void FastVecSub(void *,void *,void *);
extern void vec_transform_and_scale(void *,void *,void *,int,float);
extern void FastVecScale(void *,void *,float);
extern int moby_start_hit_reaction_pal(void *,void *,void *,int);
extern void moby_set_state(void *,int,int);

/* Applies a hit to an object: subtracts the damage from its health, grades the hit from light to fatal and starts the matching hit reaction (PAL: 50 Hz timeout). */
int moby_apply_damage_to_object_pal(Moby *object,HitReaction *state,int special)
{
    float vector[4] __attribute__((aligned(16)));
    TargetInfo *health;
    char *callback;
    Impact *hit;
    float original,damage;
    int result=0,timeout;
    int kind;
    if (!(object->flags&MOBY_HAS_BLOCKS)) return 0;
    health=*(char **)((u8 *)((char *)object->pvars) + 0);
    callback=*(char **)((u8 *)((char *)object->pvars) + 0x1c);
    if (!state || !health) return 0;
    gfx_update_color_fade_pal(object,state);
    original=0.0f;
    hit=moby_get_hit(object,0x10000,0);
    if (!FastDecTimer(&health->hit_timer)) hit=0;
    if (hit) {
        original=hit->damage;
        if (state->own_class_damage!=0.0f && hit->source && object->oclass==hit->source->oclass)
            hit->damage=original*state->own_class_damage;
        if (special) hit->damage*=state->special_damage;
    }
    damage=moby_update_aim_target_strength_pal(object,hit);
    object->hit_slot=MOBY_NO_HIT;
    health->health-=damage;
    if (callback) part_spawn_damage_debris_pal(object,callback,health);
    if (damage==0.0f) return 0;
    state->attacker_slot=-1;
    if (hit && hit->source) state->attacker_slot=((char *)hit->source-g_moby_pool_start)>>8;
    kind=health->hit_kind;
    if (damage*((DamageClass *)(g_item_slot_to_record[kind]*224+(char *)g_weapon_table))->scale>=health->max_health*state->small_hit) timeout=90;
    else timeout=300;
    if (!state->ignores_small && subtract_integer_with_clamp(g_game_time.frame-state->last_time)>(((int)(timeout) * 5 + 2) / 6)) {
        if (damage<health->max_health*state->small_hit) damage=health->max_health*state->small_hit;
    }
    if (health->health<=0.0f) result=4;
    else if (damage>=health->max_health*state->big_hit) result=3;
    else if (damage>=health->max_health*state->small_hit) result=2;
    else if (damage!=0.0f && !state->ignores_small && hit && hit->source && hit->source->oclass==0x47) result=2;
    else if (original!=0.0f) result=1;
    if (special && (unsigned)(result-1)<=2) result=6;
    if (result>=2 && hit && health->hit_kind==10) {
        damage=vec_get_horizontal_offset_length(object,hit->push,0);
        FastVecSub(hit->push,object->position,g_hero.motion.pos);
        vec_transform_and_scale(object,hit->push,hit->push,0,damage);
    }
    if (!result || (state->flags&3)) return 0;
    if (object->behavior==state->behavior && result<4) {
        if (state->no_repeat) return 0;
        if (state->phase<2) return 0;
    }
    if (hit && (hit->has_push&1)) qcopy(vector,hit->push);
    else {
        FastVecScale(vector,object->rot_rows,-1.0f);
        vector[2]=1.0f;
        vector[3]=5627.925f;
    }
    if (moby_start_hit_reaction_pal(object,state,vector,result)) {
        state->last_time=D_001B1688_1;
        if (state->behavior!=-1) moby_set_state(object,state->state,state->behavior);
        else moby_set_state(object,state->state,-1);
        state->phase=0;
    }
    return result;
}
