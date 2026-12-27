#include "common.h"
#include "units.h"
#include "pvars/exploding_trail_projectile.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/ui.h"

extern void DeleteMoby(void *object);
extern void QueueMobyImpact(struct Moby *moby, struct HitInfo *request);

extern void effect_slot_free(int);
/* The callback dispatcher differs in levels 08, 09, 19 and 30. */
extern void shot_handle_impact(void *,void *),part_spawn_spark_trail_between_points(void *,void *,void *),shot_draw_glow_sparks(char *);
extern int coll_process_hit(void *, float, int, void *, int);
extern Moby *g_nearby_mobys_l00[];
extern char g_item_slot_to_record[],g_weapon_table_l00[],g_point_lights_l00[];
extern void make_hit_descriptor(void *,void *,float,int,void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 pad_10[0x8];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
} UpdateExplodingTrailProjectileEntry;

/* Moves a projectile, applies its explosion hit to nearby objects, and updates
 * its persistent trail record while active. */
/* Updates the shot with moby class 3755: it flies forward leaving a spark trail, and when it blows up it hurts enemies nearby. */
void UpdateExplodingTrailProjectile(Moby *arg)
{
    float old[4],delta[4];
    HitInfo hit __attribute__((aligned(16)));
    ExplodingTrailProjectileVars *ctx=arg->pvars;
    int n, count, boosted;
    char **objects;
    Moby *obj;
    UpdateExplodingTrailProjectileEntry *entry;
    char*power;
    float force;
    switch (arg->state) {
    case 0:
        ctx->light=-1;
        arg->state=1;
        ctx->angle=math_random_angle();
        break;
    case 1:
        qcopy(old,arg->position);
        FastVecAdd(arg->position,(int *)ctx,arg->position);
        vec_transform_or_copy(arg->position,arg->position);
        shop_trigger_current_state_effect(ctx,ctx);
        part_steer_effect_direction(ctx->effect_slot,(int *)ctx,0);
        vec_add_object_direction_scaled(arg->position,ctx,PER_SEC_SQ(3));
        shot_handle_impact(arg,old);
        if (arg->position[0]<2.0f || arg->position[0]>1021.0f ||
            arg->position[1]<2.0f || arg->position[1]>1021.0f ||
            arg->position[2]<2.0f || arg->position[2]>1021.0f) {
            effect_slot_free(ctx->effect_slot);
            DeleteMoby(arg);
            return;
        }
        break;
    case 2:
        explosion_spawn(0.5f, arg->position, 1, 50, 40, 40, 40, 90, 1, 1, 1);
        n=coll_process_hit(arg->position, 3.0f, 0, arg, 0);
        if(n>0) {
            objects=g_nearby_mobys_l00;
            count=n;
            do {
                obj=*objects;
                if (obj->pclass->type==MOBY_TYPE_CREATURE || (obj->flags&MOBY_TAKES_HITS)) {
                    FastVecSub(delta,obj->position,arg->position);
                    vec_scale_to_length(delta,delta,1.0f);
                    vec_scale_to_length(&hit,&hit,1.0f);
                    force=10.0f;
                    power=g_weapon_table_l00+224*(unsigned char)g_item_slot_to_record[ITEM_SPIDERBOT_GLOVE];
                    boosted=*(int *)power && (unsigned char)power[4]==3;
                    if(boosted) force=20.0f;
                    make_hit_descriptor(&hit,arg,force,0x810000,delta);
                    vec_copy((&hit), (delta));
                    hit.push.f[3]=HIT_PUSH_MARK;
                    hit.strength=3; hit.has_push=1; hit.kind=5;
                    hit.source_class=(u16)obj->oclass;
                    QueueMobyImpact(obj,&hit);
                    StartAttachedEffect(obj,78,*(int *)((ctx->target)+184));
                }
                objects++;
            } while(--count);
        }
        if (ctx->light!=-1) gfx_free_point_light(ctx->light);
        ctx->light=-1;
        /* Fall through to the shared teardown. */
    case 3:
        effect_slot_free(ctx->effect_slot);
        DeleteMoby(arg);
        return;
    }
    gfx_register_overlay_draw_callback(shot_draw_glow_sparks,arg);
    vec_copy((delta), arg->position);
    part_spawn_spark_trail_between_points(arg,delta,old);
    FastVecAdd(delta,arg->position,ctx->velocity);
    FastVecAdd(&hit,old,ctx->velocity);
    part_spawn_spark_trail_between_points(arg,delta,&hit);
    if (ctx->light==-1)
        ctx->light=part_alloc_effect_slot_2_l00(arg->position,5.0f,0.0f,1.0f,0.8f,0.25f);
    else {
        entry=g_point_lights_l00+32*ctx->light;
        qcopy((u8 *)entry+16,arg->position);
        entry->unk_18+=1.0f;
        entry->unk_1C=5.0f;
        *(float *)entry=1.0f; entry->unk_04=0.8f;
        entry->unk_08=0.25f; entry->unk_0C=0;
    }
}
