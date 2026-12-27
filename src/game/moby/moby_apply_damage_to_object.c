#include "common.h"
#include "moby_classes.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/impact.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/render.h"

extern float vec_get_horizontal_offset_length(void *object, void *vector, void *matrix);
extern char *g_moby_pool_start;
typedef struct { int frame; } DamageClock;
extern DamageClock g_level_frame_count;
extern int D_001B1688_1;
extern void vec_transform_and_scale(void *, void *, void *, float, int);

/* Applies a hit to an object: takes health, decides how strong the reaction is, and starts it. */
int moby_apply_damage_to_object(Moby *object,HitReaction *state,int special)
{
    float vector[4] __attribute__((aligned(16)));
    TargetInfo *health;
    BreakableParts *callback;
    Impact *hit;
    float original,damage;
    int result=0,timeout;
    int kind;
    if (!(object->flags&MOBY_HAS_BLOCKS)) return 0;
    health=((MobyBlocks *)object->pvars)->info;
    callback=((MobyBlocks *)object->pvars)->parts;
    if (!state || !health) return 0;
    gfx_update_color_fade(object,state);
    original=0.0f;
    hit=moby_get_hit(object,0x10000,0);
    if (!FastDecTimer(&health->hit_timer)) hit=0;
    if (hit) {
        original=hit->damage;
        if (state->own_class_damage!=0.0f && hit->source && object->oclass==hit->source->oclass)
            hit->damage=original*state->own_class_damage;
        if (special) hit->damage*=state->special_damage;
    }
    damage=moby_update_aim_target_strength(object,hit);
    object->hit_slot=MOBY_NO_HIT;
    health->health-=damage;
    if (callback) part_spawn_damage_debris(object,callback,health);
    if (damage==0.0f) return 0;
    state->attacker_slot=-1;
    if (hit && hit->source) state->attacker_slot=((char *)hit->source-g_moby_pool_start)>>8;
    kind=health->hit_kind;
    if (damage*(&g_weapon_table[g_item_slot_to_record[kind]])->shots_per_second>=health->max_health*state->small_hit) timeout=90;
    else timeout=300;
    if (!state->ignores_small && subtract_integer_with_clamp(g_level_frame_count.frame-state->last_time)>timeout) {
        if (damage<health->max_health*state->small_hit) damage=health->max_health*state->small_hit;
    }
    if (health->health<=0.0f) result=4;
    else if (damage>=health->max_health*state->big_hit) result=3;
    else if (damage>=health->max_health*state->small_hit) result=2;
    else if (damage!=0.0f && !state->ignores_small && hit && hit->source && hit->source->oclass==MOBY_CLASS_WRENCH) result=2;
    else if (original!=0.0f) result=1;
    if (special && (unsigned)(result-1)<=2) result=6;
    if (result>=2 && hit && health->hit_kind==10) {
        damage=vec_get_horizontal_offset_length(object,hit->push,0);
        FastVecSub(hit->push,object->position,g_hero.motion.pos);
        vec_transform_and_scale(object, hit->push, hit->push, damage, 0);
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
        vector[3]=HIT_PUSH_MARK;
    }
    if (ApplyObjectReaction(object,state,vector,result)) {
        state->last_time=D_001B1688_1;
        if (state->behavior!=-1) moby_set_state(object,state->state,state->behavior);
        else moby_set_state(object,state->state,-1);
        state->phase=0;
    }
    return result;
}
