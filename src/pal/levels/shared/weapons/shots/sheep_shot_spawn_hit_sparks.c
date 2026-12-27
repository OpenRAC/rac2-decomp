#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/ui.h"

extern void DeleteMoby(void *object);
extern void QueueMobyImpact(struct Moby *moby, struct HitInfo *request);

#include "pvars/exploding_trail_projectile.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"

extern char *blue_explosion_spawn_pal(void *pos, int a, int b, int c, int d, int e, int f, int g, int h,
                              int k, float scale);
extern void *part_spawn_spinning_particle_pal(void *pos, void *velocity, float speed, float size,
                              unsigned int colour, unsigned int colour2, int life, int a, int b,
                              int c, int d);
extern CameraSystem g_camera_l00;

/* one blue_explosion_spawn_pal effect at pos, then two part_spawn_spinning_particle_pal particles with random
   velocities; before each, pos moves 0.3 of the way towards g_camera_eye_l00 (FastVecSub,
   scale, FastVecAdd) */
void sheep_shot_spawn_hit_sparks_pal(float *pos, int unused, int mode)
{
    float velocity[4], offset[4], point[4];
    float pitch, heading, speed;
    int i;

    blue_explosion_spawn_pal(pos, 0, 15, 10, 0, 20, 0, 0, 1, 0, 0.1f);
    for (i = 0; i < 2; i++) {
        pitch = math_random_float_range(-DEG(55), -DEG(80));
        heading = math_random_angle();
        speed = math_random_float_range(0.0f, 0.5f);
        vec_build_spherical_offset(velocity, speed * PAL_SPEED(PER_SEC(1)), heading, pitch);
        FastVecSub(offset, g_camera_l00.pos, pos);
        vec_scale_to_length(offset, offset, 0.3f);
        FastVecAdd(pos, pos, offset);
        speed = math_random_float_range(25000.0f, 50000.0f);
        point[0] = pos[0] + math_random_signed_float_range(0.0f, 0.02f);
        point[1] = pos[1] + math_random_signed_float_range(0.0f, 0.02f);
        point[2] = pos[2] + math_random_signed_float_range(0.0f, 0.02f);
        if (mode)
            part_spawn_spinning_particle_pal(point, velocity, speed, 0.1f, 0x78ffffff, 0x101e1e1e,
                              math_random_int_range(8, 17), 1, 1, -1, 1);
        else
            part_spawn_spinning_particle_pal(point, velocity, speed, 0.1f, 0x78ffffff, 0x101e1e1e,
                              math_random_int_range(21, 50), 1, 1, -1, 1);
    }
}

extern void effect_slot_free(int);
extern void shot_handle_impact(void *,void *),part_spawn_spark_trail_between_points_pal(void *,void *,void *),shot_draw_glow_sparks(char *);
extern char *explosion_spawn_pal(void *,float,int,int,int,int,int,int,int,int,int);
extern int coll_process_hit(void *,int,void *,int,float);
extern Moby *g_nearby_mobys_l00[];
extern char g_item_slot_to_record[],g_weapon_table_l00[],g_point_lights_l00[];
extern void make_hit_descriptor(void *,void *,float,int,void *);
extern int StartAttachedEffect_pal(void *,int,int);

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
void UpdateExplodingTrailProjectile_pal(Moby *arg)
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
        vec_add_object_direction_scaled(arg->position,ctx,PAL_ACCEL(PER_SEC_SQ(3)));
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
        explosion_spawn_pal(arg->position,0.5f,1,50,40,40,40,90,1,1,1);
        n=coll_process_hit(arg->position,0,arg,0,3.0f);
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
                    StartAttachedEffect_pal(obj,78,*(int *)((ctx->target)+184));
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
    part_spawn_spark_trail_between_points_pal(arg,delta,old);
    FastVecAdd(delta,arg->position,ctx->velocity);
    FastVecAdd(&hit,old,ctx->velocity);
    part_spawn_spark_trail_between_points_pal(arg,delta,&hit);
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
