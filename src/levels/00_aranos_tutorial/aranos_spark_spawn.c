#include "common.h"
#include "structs/path.h"
#include "units.h"
#include "enums/game_mode.h"
#include "structs/collision.h"
#include "pvars/aranos_projectile_falling.h"
#include "pvars/path_walker.h"
#include "pvars/random_turner.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "structs/particle_data.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/camera.h"
#include "game/ui.h"
#include "game/render.h"
#include "game/animation.h"
#include "game/vehicles.h"

typedef struct {
    char pad00[0x24];
    float f24;
} AranosModel;

/* Context of the child objects spawned by aranos_spark_burst_update. */

/* The generic object these functions work on: position at 0x10, state at 0x20, context at 0x68. */
typedef struct AranosMoby {
    char pad00[0x10];
    Vec4 position;
    unsigned char state;
    char pad21[2];
    unsigned char f23;
    AranosModel *model;
    char pad28[4];
    float f2C;
    char pad30;
    unsigned char f31;
    char pad32[2];
    unsigned short flags;
    char pad36[0x2E];
    void (*hook)(void *);
    void *ctx;
    char pad6C[0x10];
    unsigned short f7C;
    char pad7E[0x1A];
    int f98;
    char pad9C[0xC];
    unsigned char fA8;
    char padA9;
    short classId;
    char padAC[0x14];
    char matrix[0x30];
    Vec4 rotation;
} AranosMoby;

extern float g_frame_time_scale_l00 __attribute__((sda));
extern float g_draw_frame_time_ratio_l00 __attribute__((sda));

extern unsigned char g_bouncing_weapon_index;

/* sda: one `lw` macro instruction at -G0, scheduled as a single load as in retail. */
extern int g_projectile_model_ref __attribute__((sda));
extern int g_ripple_surfaces_l00 __attribute__((sda)), g_ripple_surface_count_l00 __attribute__((sda));
extern CollisionHit g_collision_hit_l00;

extern unsigned char *g_aranos_spark_table[];

/* Per-spark data after the common header: velocity, fade rate and colour. */
typedef struct {
    Vec4 velocity;
    float duration;
    int rgb;
    int color;
    unsigned short step;
} AranosSparkTail;

/* A spark particle object. */
typedef struct {
    char pad00;
    unsigned char f01;
    unsigned char f02;
    unsigned char f03;
    int rgb;
    unsigned char f08;
    unsigned char f09;
    unsigned short frames;
    float f0C;
    Vec4 position;
    AranosSparkTail tail;
} AranosSpark;

/* Allocates a spark at the given position and velocity; the last arguments set its life, step and colour. */
void *aranos_spark_spawn(VecQuad *position, VecQuad *velocity, int frames, int step, int color, float scale) {
    AranosSpark *obj;
    AranosSparkTail *cursor;

    obj = part_alloc(0x30);
    if (obj != 0) {
        qcopy_nc(&obj->position, position);
        cursor = &obj->tail;
        obj->rgb = color & 0x00FFFFFF;
        obj->f09 = FloatToInt(2.0f) + 0x10;
        obj->f03 = 0x44;
        obj->f01 = 0;
        obj->f02 = g_aranos_spark_table[0][0];
        obj->f0C = scale * 210000.0f;
        obj->f08 = math_random_int_below(0x100);
        qcopy_nc(cursor, velocity);
        cursor->duration = 2.0f / IntToFloat(frames);
        obj->frames = frames;
        cursor->step = step;
        cursor->rgb = color & 0x00FFFFFF;
        cursor->color = color;
    }
    return obj;
}

/* A particle (create_part returns one, KillPart frees it): 64 bytes. The second half is the type's own data; each type
   reads it through its own view. docs/game/effects.md. */
struct PartBase {
    u8 type; /* 0x00: PART_TYPE_* */
    u8 shape; /* 0x01: 0 faces the camera, 1 lies flat, 2 and 3 are a line between two places; bit 5: it was
                 in view when it was last drawn; bit 7: it is gone */
    u8 texture; /* 0x02: from the type's texture table */
    u8 blend; /* 0x03: PART_* */
    s32 color; /* 0x04: RGBA, alpha in the top byte */
    u8 spin; /* 0x08: rotation as a byte angle */
    /* 0x09: where it is drawn: low half, not nearer than this / 4 units; high half, not further than this * 32 units */
    u8 draw_range;
    s16 timer; /* 0x0A: frames left (FastDecTimer) */
    f32 size; /* 0x0C */
    Vec4 pos; /* 0x10 */
    u8 data[32]; /* 0x20: the own data of the type */
};
typedef struct PartBase Particle;
/* PART_TYPE_TUMBLING */

/* Moves a spark, fades it out over time and removes it when its life runs out. */
/* rac1-decomp src/overlays/shared/alpha_fade_particle_updates.c: update_tumbling_particle() */
void aranos_spark_update(Particle *part) {
    TumblingData *data = (TumblingData *)part->data;
    *(char *)&part->spin += data->spin_speed;
    FastVecAdd(&part->pos, &part->pos, &data->vel);
    part->color = FastTweenColor(data->color_middle, data->color_start,
                                 math_fabs(IntToFloat(part->timer) * data->inv_half_life - 1.0f));
    if (FastDecTimer(&part->timer)) {
        part_kill(part);
    }
}

extern unsigned int g_ship_parts_shown __attribute__((sda));

/* Draws the object once, or three times when a special display mode is on. */
void gfx_draw_object_multi_pass(void *obj) {
    int count;
    int i;
    count = 1;
    if (((g_ship_parts_shown >> 4) & 1) != 0) count = 3;
    i = 0;
    while (i < count) {
        ship_spawn_engine_flame(obj, i, 1);
        i++;
    }
    part_draw_effect_records();
}

/* AranosMoby.matrix as the three rows it holds. */
typedef struct { char pad[0xC0]; float matrix[3][4]; } AranosMatrixView;

extern AranosMoby *g_ship_parts_l00[];
extern int g_current_game_mode_l00 __attribute__((sda));

/* Moves every attached object of the null-terminated list onto obj, taking its orientation. */
void SnapMobyListToParent(AranosMoby *obj) {
    Vec4 position, rotation;
    float matrix[4][4];
    Vec4 transformed, offset;
    int i = 0, j;
    Vec4 *source;

    if (g_ship_parts_l00[0]) {
        do {
            g_ship_parts_l00[i]->flags &= 0xFFBE;
            g_ship_parts_l00[i]->flags |= 0x1000;
            g_ship_parts_l00[i]->f98 = *(int *)((char *)g_ship_parts_l00[i]->model + 0x10);
            /* Retail stores these two saves and never reads them back. */
            qcopy_nc(&position, &g_ship_parts_l00[i]->position);
            qcopy_nc(&rotation, &g_ship_parts_l00[i]->rotation);
            /* A statement of its own: the longer life lets loop hoist it on its first pass. */
            source = &obj->position;
            qcopy(&g_ship_parts_l00[i]->position, source);
            moby_transform_joint_point(obj, 0, matrix);
            for (j = 0; j < 3; j++) {
                float *row = matrix[j];
                ((AranosMatrixView *)g_ship_parts_l00[i])->matrix[j][0] = row[0];
                ((AranosMatrixView *)g_ship_parts_l00[i])->matrix[j][1] = row[1];
                ((AranosMatrixView *)g_ship_parts_l00[i])->matrix[j][2] = row[2];
            }
            if (g_current_game_mode_l00 == GAME_MODE_CUTSCENE) {
                offset.q = 0;
                offset.f[0] = -4.1919f;
                offset.f[2] = -1.355f;
                moby_transform_joint_to_world(obj, 1, &transformed);
                matrix_mul_vec3(&offset, &offset, g_ship_parts_l00[i]->matrix);
                FastVecAdd(&transformed, &transformed, &offset);
                qcopy(&g_ship_parts_l00[i]->position, &transformed);
            }
            mat_get_euler_angles(g_ship_parts_l00[i]->matrix, &g_ship_parts_l00[i]->rotation);
            refresh_moby_spatial_bounds_from_basis(g_ship_parts_l00[i]);
            if (g_current_game_mode_l00 != GAME_MODE_PLAY) {
                g_ship_parts_l00[i]->f98 = 0;
            } else if (obj->f98) {
                g_ship_parts_l00[i]->f98 = *(int *)((char *)g_ship_parts_l00[i]->model + 0x10);
            }
            i++;
        } while (g_ship_parts_l00[i]);
    }
}

/* Moves a falling projectile, bounces it off surfaces it hits and spawns hit effects when it lands. */
void projectile_falling_update(Moby *obj) {
    struct {
        Vec4 old, velocity, normal;
        HitInfo packet;
        Vec4 position, spread;
    } frame;
    AranosProjectileFallingVars *ctx = obj->pvars;
    char *position = obj->position;
    int i, lifetime;
    float angle, speed;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PER_SEC(2);
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, ctx, position);
    part_steer_effect_direction(ctx->effect, ctx, 0);
    vec_transform_or_copy(position, position);
    shop_trigger_current_state_effect(ctx, ctx);
    vec_add_object_direction_scaled(position, ctx, PER_SEC_SQ(11));
    part_emit_sparkle(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (ctx->timer_18 < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage =
        (&g_weapon_table_l00[g_item_slot_to_record[ITEM_BOMB_GLOVE]])->damage;
    qcopy(&frame.packet.push, ctx);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.push.f[2] = 1.0f;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.kind = 2;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.strength = 1;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        if (!GetCollHitMaterial() && ctx->target_pitch < 0.0f) {
            char *effect;
            Vec4 *spread;
            RippleDisturb(g_ripple_surfaces_l00, g_ripple_surface_count_l00, 1,
                obj->position[0], obj->position[1], 0.5f, -0.35f);
            ctx->fade_frames = 1;
            vec_clear_128(ctx);
            ctx->target_pitch = -PER_SEC(1.5f);
            frame.position.f[0] = obj->position[0];
            frame.position.f[1] = obj->position[1];
            frame.position.f[2] = g_collision_hit_l00.point.f[2];
            effect = moby_spawn_scaled_effect(&frame.position, 2.0f);
            if (effect)
                effect[0x23] = 0x70;
            spread = &frame.spread;
            i = 15;
            do {
                --i;
                angle = math_random_angle();
                speed = math_random_float_range(0.0f, PER_SEC(3));
                frame.spread.f[0] = FastCos(angle) * speed;
                frame.spread.f[1] = FastSin(angle) * speed;
                frame.spread.f[2] = math_random_float_range(PER_SEC(3), PER_SEC(6.5f));
                lifetime = math_random_int_range(90, 120);
                part_spawn_water_drop(&frame.position, spread, math_random_int_below(2), lifetime);
            } while (i >= 0);
        } else {
            /* The hit branch re-reads the &g_collision_hit_l00 record through its own pointer and has its
               own copy of the response; jump optimization merges the two identical responses.
               This shape gives retail's reload of the hit moby and its register assignment. */
            Moby *model;
            Moby *hit;
            hit = g_collision_hit_l00.moby;
            if (hit) {
                if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || ctx->timer_18 <= 0x121) {
                    model = g_collision_hit_l00.moby;
                    if (((int)model->update) != g_projectile_model_ref || model->oclass == 0x336) {
                        obj->command = 1;
                        qcopy(obj->position, &g_collision_hit_l00.point);
                        reflect_vector(&frame.velocity, ctx, &g_collision_hit_l00.normal);
                        vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                        vec_scale_to_length(&frame.normal, &g_collision_hit_l00.normal, 1.0f);
                    }
                }
            } else {
                if (g_collision_hit_l00.surface >= 1) {
                    obj->command = 1;
                    qcopy(obj->position, &g_collision_hit_l00.point);
                    reflect_vector(&frame.velocity, ctx, &g_collision_hit_l00.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l00.normal, 1.0f);
                }
            }
        }
    } else if (fast_dec_word_timer(&ctx->timer_18)) {
        obj->command = 1;
        FastVecAdd(&frame.velocity, &frame.velocity, ctx);
    }
    if (obj->command) {
        effect_slot_free(ctx->effect);
        part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
    }
}

/* Moves a bouncing projectile and passes each hit on to the impact code, using a different one after 20 bounces. */
void projectile_bouncing_update(Moby *obj) {
    struct {
        Vec4 velocity, normal, old, surface;
        HitInfo packet;
    } frame;
    AranosProjectileFallingVars *ctx = obj->pvars;
    char *position = obj->position;
    Moby *hit;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PER_SEC(2);
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, ctx);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_random_bubble(obj);
    frame.packet.source = obj;
    frame.packet.flags = 0x830000;
    if (ctx->timer_18 < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.has_push = 1;
    frame.packet.damage = (&g_weapon_table_l00[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.push, ctx);
    vec_set_length_xy(&frame.packet.push, &frame.packet.push, 1.0f);
    frame.packet.kind = 2;
    frame.packet.push.f[3] = HIT_PUSH_MARK;
    frame.packet.source_class = (u16)obj->oclass;
    frame.packet.push.f[2] = 1.0f;
    frame.packet.strength = 1;
    ctx->fade_frames++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        hit = g_collision_hit_l00.moby;
        if (hit) {
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || ctx->timer_18 < 0x122) {
                model = g_collision_hit_l00.moby;
                if (((int)model->update) != g_projectile_model_ref || model->oclass == 0x336) {
                    obj->command = 1;
                    {
                        Vec4 *source = &g_collision_hit_l00.point;
                        void *dest = obj->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, ctx, &g_collision_hit_l00.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l00.normal, 1.0f);
                }
            }
        } else {
            if (g_collision_hit_l00.surface > 0) {
                obj->command = 1;
                qcopy(position, &g_collision_hit_l00.point);
                reflect_vector(&frame.velocity, ctx, &g_collision_hit_l00.normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                vec_scale_to_length(&frame.normal, &g_collision_hit_l00.normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&ctx->timer_18)) {
        obj->command = 1;
        FastVecAdd(&frame.velocity, &frame.velocity, ctx);
    }
    if (obj->command) {
        effect_slot_free(ctx->effect);
        if (ctx->fade_frames < 20)
            part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
        else
            part_spawn_impact_burst_l00(obj, &frame.velocity, &frame.normal);
    }
}

/* The level's copy of flyer_update_states (src/game/gameplay/flyer_update_states.c): same instructions, its own path table. */
extern void *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, void *, float);
extern int coll_test_hit_at_bone(void *, int, float, float, int, float, int, int, int);
extern LevelPath *g_paths_l00[];
/* Keeps state 6's transition from cross-jumping into state 10's identical call tail, as
   RAC1 pause.c does for its duplicate start_audio_stream_read_r3/r4 calls. Both names
   have the same EE interface. */
extern void changeMode3173Six(void *, int, int) __asm__("func_002A7750");
/* Updates a path-following enemy that idles, walks toward the player, reacts to hits and explodes when destroyed. */
void path_walker_update(Moby *self)
{
    PathWalkerVars *d = self->pvars;
    int flags, n, i;
    VoicePoolRow *sound;
    LevelPath *path;
    float target[4], delta[4];
    float f, height, savedHeight;
    /* Written out here and at the end of state 3, not shared through a label: cross-jumping
       merges the two after sched1, which has to see DeleteMoby in the same block as the
       explosion's calls for it to set a3..t3 up before a0..a2. */
    if (flyer_init_check_death(self)) {
        DeleteMoby(self);
        return;
    }
    switch (self->behavior) {
    case PATH_WALKER_IS_CALM:
        if (moby_enters_behavior(self))
            moby_set_controller_speed_limits(self,0.006666667f,PER_SEC(4),PER_SEC(DEG(2880)),PER_SEC(DEG(2880)));
        if (d->sees_target==1 && fast_dec_word_timer(&d->timer_2A4) && d->can_attack) {
            if (d->launch_path==-1) {
                moby_set_state(self,PATH_WALKER_STARTS_BLADES,PATH_WALKER_FIGHTS);
                self->position[2]=d->unk_28C;
                if (self->next_seq!=2) anim_start_blended(self,2,0,5);
            } else moby_set_state(self,PATH_WALKER_FOLLOWS_PATH,PATH_WALKER_FIGHTS);
        } else if (d->was_hit) {
            moby_set_state(self,PATH_WALKER_LOOKS_AROUND,PATH_WALKER_IS_ALERT);
            d->was_hit=0;
            if (d->call_delay<300) d->call_delay=math_random_int_range(480,600);
        }
        self->rot[2]=FastAddRotations(self->rot[2],DEG(2));
        break;
    case PATH_WALKER_IS_ALERT:
        if (moby_enters_behavior(self))
            moby_set_controller_speed_limits(self,0.006666667f,PER_SEC(4),PER_SEC(DEG(2880)),PER_SEC(DEG(2880)));
        if ((d->sees_target==1 || d->sees_target_2==1) && d->can_attack) {
            if (d->launch_path!=-1) moby_set_state(self,PATH_WALKER_FOLLOWS_PATH,PATH_WALKER_FIGHTS);
            else {
                moby_set_state(self,PATH_WALKER_STARTS_BLADES,PATH_WALKER_FIGHTS);
                self->position[2]=d->unk_28C;
                if (self->next_seq!=2) anim_start_blended(self,2,0,5);
            }
        }
        self->rot[2]=FastAddRotations(self->rot[2],DEG(2));
        break;
    case PATH_WALKER_FIGHTS:
        if (moby_enters_behavior(self))
            moby_set_controller_speed_limits(self,0.006666667f,PER_SEC(4),PER_SEC(DEG(2880)),PER_SEC(DEG(2880)));
        if (d->sees_target!=1 && d->sees_target_2!=1 && self->state!=PATH_WALKER_FOLLOWS_PATH) {
            moby_set_state(self,PATH_WALKER_GOES_TO_HEIGHT,PATH_WALKER_IS_ALERT);
            if (self->next_seq) anim_start_blended(self,0,0,20);
            d->call_delay=math_random_int_range(580,600);
        }
        break;
    case PATH_WALKER_WAS_HIT:
        flags=moby_dispatch_action_by_kind(self,&d->reaction.fade.timer);
        if (flags&1) {
            n=d->voice;
            if (n!=-1) {
                sound=VOICE_ROW(n);
                if ((char *)sound->voice.moby==self && sound->voice.state) snd_stop_voice(n);
            }
            d->voice=-1;
            SpawnExplosion(self->position, 0.3f, 0, 0, 0, 0, 20, 45, 1, 1, 0, 0, 0, 20.0f);
            PlayMobySound(0,0,self);
            SetDeathBits(self,0,3);
            DeleteMoby(self);
            return;
        }
        if (flags&2) {
            if (d->sees_target==1 || d->sees_target_2==1) {
                moby_set_state(self,PATH_WALKER_CHASES,PATH_WALKER_FIGHTS);
                if (self->next_seq) anim_start_blended(self,0,0,5);
                if (d->launch_path!=-1) moby_set_state(self,PATH_WALKER_FOLLOWS_PATH,PATH_WALKER_FIGHTS);
            } else {
                moby_set_state(self,PATH_WALKER_LOOKS_AROUND,PATH_WALKER_IS_ALERT);
                d->call_delay=math_random_int_range(580,600);
            }
        }
        break;
    }
    switch (self->state) {
    case PATH_WALKER_GOES_TO_HEIGHT:
        if (self->state_time>=26) {
            if (self->next_seq) anim_start_blended(self,0,0,5);
            moby_set_state(self,PATH_WALKER_HOVERS,-1);
            self->position[2]=d->unk_28C;
        } else {
            f=FastSin((float)self->state_time*0.12566361f)*0.02f;
            if (self->position[2]>d->unk_28C) self->position[2]-=f;
            else self->position[2]+=f;
        }
        break;
    case PATH_WALKER_FOLLOWS_PATH:
        path=(char *)g_paths_l00[d->launch_path];
        if (d->path_point>=path->count) {
            d->launch_path=-1;
            d->unk_28C=coll_probe_ground_height_below(self->position,0,0.5f)+0.5f;
            moby_set_state(self,PATH_WALKER_CHASES,-1);
        } else {
            qcopy(target,&path->points[d->path_point]);
            FastVecSub(delta,target,self->position);
            vec_scale_to_length(delta,delta,d->move.speed);
            FastVecAdd(self->position,self->position,delta);
            if (vec_distance_xy(self->position,target)<0.5f) d->path_point++;
            if (d->path_point>=path->count-6 && d->move.speed>=PER_SEC(6))
                d->move.speed-=PER_SEC_SQ(8);
            height=coll_probe_ground_height_below(self->position,0,0.5f)+0.5f;
            if (self->position[2]<height) self->position[2]=height;
            d->unk_28C=self->position[2];
            light_moby_from_zones(self);
        }
        self->rot[2]=FastAddRotations(self->rot[2],DEG(2));
        break;
    case PATH_WALKER_CHASES:
        savedHeight=self->position[2];
        moby_turn_toward_target_and_step(self,d->aim.position,d->turn_speed);
        self->position[2]=savedHeight;
        if (vec_distance_xy(self->position,d->aim.moby->position)<1.3f) moby_set_state(self,PATH_WALKER_PREPARES,-1);
        self->rot[2]=FastAddRotations(self->rot[2],DEG(2));
        break;
    case PATH_WALKER_STARTS_BLADES:
        if (self->anim_flags&2) {
            if (self->next_seq!=3) anim_start_blended(self,3,0,5);
            changeMode3173Six(self,8,-1);
        }
        break;
    case PATH_WALKER_ATTACKS:
        height=1.75f;
        self->anim_speed=height;
        for (i=0;i<4;i++) coll_test_hit_at_bone(self, i, 0.17f, d->hit_damage, 1, 1.0f, 0, 1, 0);
        if (g_hero.damage_source_moby==self) moby_set_state(self,PATH_WALKER_HAS_HIT,-1);
        if (vec_distance_xy(self->position,d->aim.moby->position)>1.3f && (float)self->state_time>120.0f) {
            if (self->next_seq) anim_start_blended(self,0,0,15);
            moby_set_state(self,PATH_WALKER_CHASES,-1);
            self->anim_speed=1.0f;
        }
        break;
    case PATH_WALKER_HAS_HIT:
        if ((float)self->state_time>20.0f) {
            moby_set_state(self,PATH_WALKER_ENDS_ATTACK,-1);
            if (self->next_seq!=4) anim_start_blended(self,4,0,5);
            self->anim_speed=1.0f;
        }
        break;
    case PATH_WALKER_ENDS_ATTACK:
        if (self->anim_flags&2) {
            if (self->next_seq) anim_start_blended(self,0,0,15);
            moby_set_state(self,PATH_WALKER_CHASES,-1);
        }
        break;
    case PATH_WALKER_PREPARES:
        if (self->state_time>=30) {
            moby_set_state(self,PATH_WALKER_STARTS_BLADES,-1);
            if (self->next_seq!=1) anim_start_blended(self,1,0,2);
            self->anim_speed=1.0f;
        }
        break;
    }
    if (self->state!=PATH_WALKER_FOLLOWS_PATH && self->behavior==PATH_WALKER_FIGHTS && self->position[2]<d->unk_28C) self->position[2]=d->unk_28C;
    flyer_tick_timers(self);
}

/* Context of aranos_drift_update's object: the flag that starts it and a frame counter. */
typedef struct {
    unsigned int flag;
    int frames;
} AranosDriftCtx;

/* Once its flag is set, drifts the object along its heading for 100 frames, then removes it. */
void aranos_drift_update(AranosMoby *obj) {
    AranosDriftCtx *ctx;
    int result;
    float angle;
    float point[3];

    ctx = obj->ctx;
    if (obj->state == 0) {
        result = IsPointInCuboid(g_hero.motion.pos, ctx->flag);
        if (result != 0) {
            obj->state = 1;
            ctx->frames = 0;
            PlayMobySound(0, 0, obj);
        }
    }
    if (obj->state != 1)
        return;
    angle = obj->rotation.f[2];
    point[0] = FastCos(angle) * PER_SEC(25);
    angle = obj->rotation.f[2];
    point[1] = FastSin(angle) * PER_SEC(25);
    point[2] = 0.0f;
    FastVecAdd(&obj->position, &obj->position, point);
    ctx->frames += 1;
    if (ctx->frames < 0x65)
        return;
    DeleteMoby(obj);
}

/* Slowly turns the object to random angles and pauses between turns. */
void random_turner_update(Moby *obj) {
    RandomTurnerVars *ctx;
    float limit;
    ctx = obj->pvars;
    if (obj->state == 0) {
        ctx->turn_limit = math_random_signed_float_range(5.0f, 15.0f);
        obj->state = 1;
        ctx->timer = math_random_int_range(0x3C, 0x78);
        limit = ctx->turn_limit * DEG(1);
        if (obj->rot[0] < limit) {
            PlayMobySound(0, 0, obj);
        } else {
            PlayMobySound(1, 0, obj);
        }
    }
    if (obj->state != 1) return;
    limit = ctx->turn_limit * DEG(1);
    math_spring_float_to_goal(obj->rot, ctx, limit,
        DEG_PER_SEC(3), DEG_PER_SEC(3), PER_SEC(DEG(15)));
    euler_rotation_basis(obj->rot_rows, obj->rot);
    if (fast_dec_word_timer(&ctx->timer) != 0) {
        obj->state = 0;
    } else if (obj->rot[0] == ctx->turn_limit * DEG(1)) {
        obj->state = 0;
    }
}

/* Context of aranos_spark_burst_update's object: the sparks it spawned and their decay rates. */
typedef struct {
    AranosMoby *sparks[16];
    float decay[16];
    int hold;
    int timer;
} AranosSparkerCtx;

/* Spawns a burst of sparks around the object, then fades them until the timer runs out. */
void aranos_spark_burst_update(AranosMoby *obj) {
    struct {
        Vec4 velocity, offset, position;
    } frame;
    AranosSparkerCtx *ctx = obj->ctx;
    Moby *child;
    Moby *childctx;
    int type, i;
    float life;

    switch (obj->state) {
    case 0:
        for (i = 15; i >= 0; i--)
            ctx->sparks[i] = 0;
        if (obj->classId == 0xAC9) {
            obj->rotation.f[1] += DEG(45);
            euler_rotation_basis(obj->matrix, &obj->rotation);
        }
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (moby_get_hit(obj, 0x10000, 0) && ctx->hold == 0)
            moby_set_state(obj, 2, -1);
        obj->fA8 = 0xFF;
        return;
    case 2: {
        unsigned char alpha;
        int count = 5, n;

        if (g_frame_time_scale_l00 < 0.85f && g_draw_frame_time_ratio_l00 < 0.85f)
            count = 14;
        for (n = 0; n < count; n++) {
            vec_random_direction(&frame.offset, 0.85f, 1.95f);
            coll_scatter_points_in_shapes(obj, 1, &frame.position, 0xFFFF, 1000.0f);
            FastVecAdd(&frame.offset, &frame.offset, &frame.position);
            frame.velocity.f[2] = math_random_float_range(0.0f, 5.0f) * PER_SEC(1);
            frame.velocity.f[1] = math_random_float_range(-6.0f, 6.0f) * PER_SEC(1);
            if (math_random_int_below(4)) {
                type = 1;
                ctx->decay[n] = math_random_float_range(20.0f, 40.0f) * PER_SEC_SQ(1);
                frame.velocity.f[0] = math_random_float_range(-8.0f, -4.0f) * PER_SEC(1);
                life = math_random_float_range(5.0f, 10.0f);
            } else {
                type = 2;
                ctx->decay[n] = 0.0f;
                frame.velocity.f[0] = math_random_float_range(2.0f, 4.0f) * PER_SEC(1);
                life = math_random_float_range(15.0f, 20.0f);
            }
            child = cam_moby_create(obj, type, 0x43E, math_random_int_below(4), &frame.offset, &obj->rotation, &frame.velocity,
                                  0xFF, 180.0f, life);
            ctx->sparks[n] = (AranosMoby *)child;
            if (child) {
                child->update = glow_fade_update;
                life = math_random_float_range(0.75f, 5.0f);
                ctx->sparks[n]->f2C = ctx->sparks[n]->model->f24 * life;
                childctx = ctx->sparks[n]->ctx;
                alpha = 0x80;
                set_moby_color(ctx->sparks[n], 0x20, 0x60, alpha);
                ctx->sparks[n]->f23 = alpha;
                *(int *)&childctx->anim_slots = 0x1806020;
            }
        }
        snd_play_from_class_bank(math_random_int_range(0, 1), 0, obj, 0xC0A);
        switch (obj->classId) {
        case 0xC0A:
            moby_spawn_child_l00(obj, 0xC10, 0);
            break;
        case 0xC0B:
            moby_spawn_child_l00(obj, 0xC11, 0);
            break;
        case 0xC0C:
            moby_spawn_child_l00(obj, 0xC12, 0);
            break;
        case 0xC0D:
            moby_spawn_child_l00(obj, 0xC13, 0);
            break;
        case 0xE01:
            obj->f7C = 0x8001;
            break;
        case 0xE02:
            obj->f7C = 0x8001;
            break;
        case 0xAC9:
            obj->f7C = 0x8001;
            break;
        }
        moby_set_state(obj, 3, -1);
        break;
    }
    case 3:
        if (moby_enters_state(obj)) {
            if (!(obj->f7C & 0x8000)) {
                obj->f31 = 0;
                obj->flags |= 1;
            }
            obj->f98 = 0;
            ctx->timer = 300;
        }
        if (!fast_dec_word_timer(&ctx->timer)) {
            for (i = 0; i < 16; i++) {
                if (ctx->sparks[i])
                    ((Moby *)ctx->sparks[i]->ctx)->bsphere[1] -= ctx->decay[i];
            }
        } else if (!(obj->f7C & 0x8000)) {
            DeleteMoby(obj);
        }
        return;
    default:
        return;
    }
}
