/* glowing_orb_update_pal, the PAL copy of glowing_orb_update: the same C, where 0.00027777778f becomes
 * 0.00040000002f, 60 becomes 50, and g_orb_duration_frames, g_orb_transition_frames and g_effect_lifetime_frames take the 50 Hz scale. */
#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/moby.h"
#include "structs/moby.h"

typedef struct UpdateContext {
    int field0;
    short timer4, timer6, timer8, timerA;
    float rotC, rot10;
    int timer14;
    char pad18[8];
    Vec4 saved, velocity;
} UpdateContext;
extern float g_orb_gravity __attribute__((sda));
extern int g_orb_transition_frames __attribute__((sda));
extern int g_effect_lifetime_frames __attribute__((sda));
extern int g_active_orb __attribute__((sda));
extern int g_orb_duration_frames __attribute__((sda));
extern float g_orb_hit_radius_max __attribute__((sda));
extern float g_orb_hit_radius_min __attribute__((sda));
extern Vec4 g_zero_vector_l00 MACRO_ADDR;
extern CollisionHit g_collision_hit_l00;
extern void gravity_offset_position(void *,void *,void *,float);
extern int FastDecTimer(short *),fast_dec_word_timer(int *);
extern void lerp_vector(void *,void *,void *,float),ref_L00_003B3450_00(void (*)(void *),void *);
extern void coll_object_with_walls(void *),jitter_trail_reset_slots_pal(void *),UpdateJitterTrails(void *),draw_timed_quad_effects_pal(void *),part_l00_spawn_spark_ring_pal(void *),update_timed_events_pal(void *),part_spawn_spark_burst_away_from_camera_pal(void *),blast_broadcast_area_message(void *);
/* Updates the glowing orb weapon: it flies out, slows down, then hovers and pulses with rings and
 * sparks, and finally bursts. It goes away at once if the weapon is no longer held. (PAL: 50 Hz
 * timings) */
void glowing_orb_update_pal(Moby *object)
{
    VecQuad previous;
    UpdateContext *ctx=object->pvars;
    Moby *hero_object=g_hero.items[0].moby;
    float fraction;
    if((!hero_object || hero_object->oclass!=MOBY_CLASS_BOMB_GLOVE) && !object->state) { DeleteMoby(object); return; }
    if(g_hero.vehicle_mode && !object->state) { DeleteMoby(object); return; }
    if((g_hero.hide_hero || g_hero.hide_item) && !object->state) object->flags|=0x41;
    else object->flags&=~0x41;
    switch(object->state) {
    case 1:
        qcopy(&previous,object->position);
        FastVecAdd(object->position,object->position,&ctx->velocity);
        gravity_offset_position(object->position,&ctx->velocity,&ctx->velocity,g_orb_gravity*PAL_ACCEL(PER_SEC_SQ(1)));
        object->rot[0]=FastAddRotations(object->rot[0],ctx->rotC);
        object->rot[1]=FastAddRotations(object->rot[1],ctx->rot10);
        coll_object_with_walls(object);
        if(FastDecTimer(&ctx->timer4)) { DeleteMoby(object); return; }
        if(object->position[0]<2.0f || object->position[0]>1021.0f || object->position[1]<2.0f || object->position[1]>1021.0f || object->position[2]<2.0f || object->position[2]>1021.0f) { DeleteMoby(object); return; }
        if(FastVecDot(g_hero.gravity_dir,&ctx->velocity)>0.0f && FastDecTimer(&ctx->timer6)) {
            object->state=2;
            ctx->timer8 = PAL_FRAMES(g_orb_duration_frames);
            ctx->timerA = PAL_FRAMES(g_orb_transition_frames);
            qcopy(&ctx->saved,&ctx->velocity);
            jitter_trail_reset_slots_pal(object);
        }
        return;
    case 2: {
        float duration;
        fraction=IntToFloat(ctx->timerA);
        duration=IntToFloat(PAL_FRAMES(g_orb_transition_frames));
        fraction/=duration;
        lerp_vector(&ctx->velocity,(float *)&g_zero_vector_l00,&ctx->saved,fraction);
        FastVecAdd(object->position,object->position,&ctx->velocity);
        object->rot[0]=FastAddRotations(object->rot[0],ctx->rotC);
        object->rot[1]=FastAddRotations(object->rot[1],ctx->rot10);
        UpdateJitterTrails(object);
        ref_L00_003B3450_00(draw_timed_quad_effects_pal,object);
        if(coll_test_point(object->position,0,g_hero.moby,0.25f)) qcopy(object->position,&g_collision_hit_l00.pushed.q);
        if(object->position[0]<2.0f || object->position[0]>1021.0f || object->position[1]<2.0f || object->position[1]>1021.0f || object->position[2]<2.0f || object->position[2]>1021.0f) {
        DeleteMoby(object);return;
        }
        if(FastDecTimer(&ctx->timerA) && !g_active_orb) {
            object->state=3;ctx->timer14=PAL_FRAMES(g_effect_lifetime_frames);
            g_active_orb=(int)object;part_l00_spawn_spark_ring_pal(object);
        }
        return;
    }
    case 3:
        object->rot[0]=FastAddRotations(object->rot[0],ctx->rotC);
        object->rot[1]=FastAddRotations(object->rot[1],ctx->rot10);
        UpdateJitterTrails(object);update_timed_events_pal(object);
        if(ctx->timer8>=50) part_spawn_spark_burst_away_from_camera_pal(object);
        ref_L00_003B3450_00(draw_timed_quad_effects_pal,object);
        fast_dec_word_timer(&ctx->timer14);
        if(ctx->timer14) {
            fraction=IntToFloat(ctx->timer14);fraction/=IntToFloat(PAL_FRAMES(g_effect_lifetime_frames));
            if(coll_test_point(object->position,2,g_hero.moby,g_orb_hit_radius_min+(g_orb_hit_radius_max-g_orb_hit_radius_min)*fraction)) qcopy(object->position,&g_collision_hit_l00.pushed.q);
        }
        blast_broadcast_area_message(object);
        if(FastDecTimer(&ctx->timer8)) {
            qzero_nc(&previous);
            SpawnExplosionEffects(object,&previous,object->position,0.0f,0.0f,5,2,4,4.0f,2.0f,9.0f,1.0f,-1,15.0f,1,5,-1,0,0x810001);
            g_active_orb=0;object->state=90;
        }
        return;
    case 90:
        DeleteMoby(object);
    }
}
