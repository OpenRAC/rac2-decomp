#include "common.h"
#include "structs/orbit_spark.h"
#include "structs/path.h"
#include "structs/collision.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/path_walker.h"
#include "pvars/hover_enemy.h"
#include "pvars/three_part_turret.h"
#include "pvars/thrown_shot.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "structs/moby_blocks.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/particles.h"
#include "structs/camera.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PartSpawn4Vars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 size;
} PartSpawn4Vars;

extern int g_spark_slot_pool MACRO_ADDR;
extern TargetInfo *moby_get_target_info(void *);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern void moby_set_state(void *, int, int);
extern CollisionHit g_collision_hit;

extern void DeleteMoby(void *);
extern void SetDeathBits(void *, int, int);
extern int group_is_moby_member(unsigned char *);
extern void moby_wobble(char *, char *, char *, float, float, float);

/* One of the twelve 0xA0-byte records at *g_spark_slot_pool that spark_update_targeted steps for their
   owner: the boot counterpart of the level records effect_update_spark_slots updates. */
typedef struct {
    float out0[4];          /* 0x00: ang0 through the two angle helpers, times amp0 */
    float out1[4];          /* 0x10: the same for ang1 */
    float start[4];         /* 0x20: copied from the owner's position each frame */
    float pos[4];           /* 0x30: follows the target */
    float ang0[3];          /* 0x40 */
    float rate0[3];         /* 0x4C */
    float amp0[3];          /* 0x58 */
    float ang1[3];          /* 0x64 */
    float rate1[3];         /* 0x70 */
    float amp1[3];          /* 0x7C */
    int life;               /* 0x88: timer, frees the record when it expires */
    char *owner;            /* 0x8C */
    Moby *target;           /* 0x90 */
    int time;               /* 0x94: timer, also counts the approach */
    int duration;           /* 0x98 */
    int hit;                /* 0x9C */
} SparkTargetedSlot;

extern void make_hit_descriptor(void *packet, char *owner, int flags, void *direction, float amount);
extern void QueueMobyImpact(char *target, void *packet);

extern char g_coll_hit_normal[];










extern void F5a19df7a_FUN_0031EB00(char *a, int b, float e, char *c, float f, int d, int g);

/* The four 16-byte blocks the record carries and scales. */
typedef struct {
    float q[4];
} FlyerStatesBlock;

/* The 240-byte record gfx_draw_facing_glow_quad builds: a scaled matrix, a colour, the
   looked-up handle, the fixed fields and the two computed vectors. */
typedef struct {
    FlyerStatesBlock b0;
    FlyerStatesBlock b1;
    FlyerStatesBlock b2;
    FlyerStatesBlock b3;
    int k0;
    int k1;
    int k2;
    int k3;
    int z80;
    int z84;
    int z88;
    float f92;
    float f96;
    int z100;
    float f104;
    float f108;
    long long v112;
    long long v120;
    long long v128;
    long long v136;
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
    float v192;
    float v196;
    float v200;
    float v204;
    float v208;
    float f212;
    float f216;
    float v220;
    float e0;
    float e1;
    float e2;
    float e3;
} Loc;

/* The state block whose +0x140 holds the position the record is built around. */

extern CameraSystem g_camera;

extern int moby_dispatch_action_by_kind(char *, char *);
extern void *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, void *, float);
extern void SetDeathBits(void *, int, int);
extern void DeleteMoby(void *);
extern int moby_turn_toward_target_and_step(void *, void *, float);
extern int coll_test_hit_at_bone(void *, int, float, float, int, float, int, int, int);
extern LevelPath *g_paths[];
/* Keeps state 6's transition from cross-jumping into state 10's identical call tail, as
   RAC1 pause.c does for its duplicate start_audio_stream_read_r3/r4 calls. Both names
   have the same EE interface. */
extern void changeMode3173Six(void *, int, int) __asm__("func_002A7750");
/* Updates the flying enemy each frame: handles its moods, rises, follows its path and attacks. */
void flyer_update_states(Moby *self)
{
    PathWalkerVars *vars = self->pvars;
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
        if (vars->sees_target==1 && fast_dec_word_timer(&vars->timer_2A4) && vars->can_attack) {
            if (vars->launch_path==-1) {
                moby_set_state(self,PATH_WALKER_STARTS_BLADES,PATH_WALKER_FIGHTS);
                self->position[2]=vars->unk_28C;
                if (self->next_seq!=2) anim_start_blended(self,2,0,5);
            } else moby_set_state(self,PATH_WALKER_FOLLOWS_PATH,PATH_WALKER_FIGHTS);
        } else if (vars->was_hit) {
            moby_set_state(self,PATH_WALKER_LOOKS_AROUND,PATH_WALKER_IS_ALERT);
            vars->was_hit=0;
            if (vars->call_delay<300) vars->call_delay=math_random_int_range(480,600);
        }
        self->rot[2]=FastAddRotations(self->rot[2],DEG(2));
        break;
    case PATH_WALKER_IS_ALERT:
        if (moby_enters_behavior(self))
            moby_set_controller_speed_limits(self,0.006666667f,PER_SEC(4),PER_SEC(DEG(2880)),PER_SEC(DEG(2880)));
        if ((vars->sees_target==1 || vars->sees_target_2==1) && vars->can_attack) {
            if (vars->launch_path!=-1) moby_set_state(self,PATH_WALKER_FOLLOWS_PATH,PATH_WALKER_FIGHTS);
            else {
                moby_set_state(self,PATH_WALKER_STARTS_BLADES,PATH_WALKER_FIGHTS);
                self->position[2]=vars->unk_28C;
                if (self->next_seq!=2) anim_start_blended(self,2,0,5);
            }
        }
        self->rot[2]=FastAddRotations(self->rot[2],DEG(2));
        break;
    case PATH_WALKER_FIGHTS:
        if (moby_enters_behavior(self))
            moby_set_controller_speed_limits(self,0.006666667f,PER_SEC(4),PER_SEC(DEG(2880)),PER_SEC(DEG(2880)));
        if (vars->sees_target!=1 && vars->sees_target_2!=1 && self->state!=PATH_WALKER_FOLLOWS_PATH) {
            moby_set_state(self,PATH_WALKER_GOES_TO_HEIGHT,PATH_WALKER_IS_ALERT);
            if (self->next_seq) anim_start_blended(self,0,0,20);
            vars->call_delay=math_random_int_range(580,600);
        }
        break;
    case PATH_WALKER_WAS_HIT:
        flags=moby_dispatch_action_by_kind(self,&vars->reaction);
        if (flags&1) {
            n=vars->voice;
            if (n!=-1) {
                sound=VOICE_ROW(n);
                if ((char *)sound->voice.moby==self && sound->voice.state) snd_stop_voice(n);
            }
            vars->voice=-1;
            SpawnExplosion(self->position, 0.3f, 0, 0, 0, 0, 20, 45, 1, 1, 0, 0, 0, 20.0f);
            PlayMobySound(0,0,self);
            SetDeathBits(self,0,3);
            DeleteMoby(self);
            return;
        }
        if (flags&2) {
            if (vars->sees_target==1 || vars->sees_target_2==1) {
                moby_set_state(self,PATH_WALKER_CHASES,PATH_WALKER_FIGHTS);
                if (self->next_seq) anim_start_blended(self,0,0,5);
                if (vars->launch_path!=-1) moby_set_state(self,PATH_WALKER_FOLLOWS_PATH,PATH_WALKER_FIGHTS);
            } else {
                moby_set_state(self,PATH_WALKER_LOOKS_AROUND,PATH_WALKER_IS_ALERT);
                vars->call_delay=math_random_int_range(580,600);
            }
        }
        break;
    }
    switch (self->state) {
    case PATH_WALKER_GOES_TO_HEIGHT:
        if (self->state_time>=26) {
            if (self->next_seq) anim_start_blended(self,0,0,5);
            moby_set_state(self,PATH_WALKER_HOVERS,-1);
            self->position[2]=vars->unk_28C;
        } else {
            f=FastSin((float)self->state_time*0.12566361f)*0.02f;
            if (self->position[2]>vars->unk_28C) self->position[2]-=f;
            else self->position[2]+=f;
        }
        break;
    case PATH_WALKER_FOLLOWS_PATH:
        path=(char *)g_paths[vars->launch_path];
        if (vars->path_point>=path->count) {
            vars->launch_path=-1;
            vars->unk_28C=coll_probe_ground_height_below(self->position,0,0.5f)+0.5f;
            moby_set_state(self,PATH_WALKER_CHASES,-1);
        } else {
            qcopy(target,&path->points[vars->path_point]);
            FastVecSub(delta,target,self->position);
            vec_scale_to_length(delta,delta,vars->move.speed);
            FastVecAdd(self->position,self->position,delta);
            if (vec_distance_xy(self->position,target)<0.5f) vars->path_point++;
            if (vars->path_point>=path->count-6 && vars->move.speed>=PER_SEC(6))
                vars->move.speed-=PER_SEC_SQ(8);
            height=coll_probe_ground_height_below(self->position,0,0.5f)+0.5f;
            if (self->position[2]<height) self->position[2]=height;
            vars->unk_28C=self->position[2];
            light_moby_from_zones(self);
        }
        self->rot[2]=FastAddRotations(self->rot[2],DEG(2));
        break;
    case PATH_WALKER_CHASES:
        savedHeight=self->position[2];
        moby_turn_toward_target_and_step(self,&vars->aim.position,vars->turn_speed);
        self->position[2]=savedHeight;
        if (vec_distance_xy(self->position,*(char **)(((u8 *)vars) + 0x240)+0x10)<1.3f) moby_set_state(self,PATH_WALKER_PREPARES,-1);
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
        for (i=0;i<4;i++) coll_test_hit_at_bone(self, i, 0.17f, vars->hit_damage, 1, 1.0f, 0, 1, 0);
        if (g_hero.damage_source_moby==self) moby_set_state(self,PATH_WALKER_HAS_HIT,-1);
        if (vec_distance_xy(self->position,*(char **)(((u8 *)vars) + 0x240)+0x10)>1.3f && (float)self->state_time>120.0f) {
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
    if (self->state!=PATH_WALKER_FOLLOWS_PATH && self->behavior==PATH_WALKER_FIGHTS && self->position[2]<vars->unk_28C) self->position[2]=vars->unk_28C;
    flyer_tick_timers(self);
}

/* Called when the enemy dies: wakes up its group mates. */
void flyer_alert_group_on_death(void *object) {
    flyer_alert_group(object);
}

extern void moby_bob(char *, char *, char *, float, float, float);
extern void moby_wobble(char *, char *, char *, float, float, float);

/* Runs the enemy's small timers and counts the frames it has been in this state. */
void flyer_tick_timers(Moby *object)
{
    PathWalkerVars *data = object->pvars;
    gfx_update_color_fade(object, &data->fade);
    FastDecTimer(&data->call_delay);
    if (FastDecTimer(&data->idle_frames)) {
        moby_bob(object, &data->bob_phase, &data->bob_offset, 0.1f, DEG(5), -1.0f);
        moby_wobble(object, &data->wobble_phase, &data->wobble_turn, DEG(8), PER_SEC(DEG(90)), PER_SEC(DEG(90)));
    }
    if (object->state_time <= 65534)
        object->state_time++;
}

/* Sets up the hovering enemy the first time it runs: speeds, sizes, start position and first animation. */
void hover_enemy_init(Moby *self)
{
    HoverEnemyVars *d = self->pvars;
    d->info.look_range = FloatToInt(15.0f);
    d->info.look_height = FloatToInt(12.0f);
    self->scale *= 1.1f;
    self->flags |= MOBY_OWN_MATRIX | MOBY_MIRRORED;
    d->blocks.move = &d->move.radius;
    d->info.weight=3;
    d->reaction.state=17;
    d->reaction.behavior=HOVER_ENEMY_IS_HIT;
    d->reaction.area_path=*(s32 *)&d->unk_220[80];
    d->reaction.air_anim=13;
    d->reaction.big_hit=0.3f;
    d->reaction.small_hit=0.05f;
    d->reaction.rise_speed=PER_SEC(4);
    d->reaction.gravity=PER_SEC_SQ(15);
    d->reaction.fall_gravity=PER_SEC_SQ(30);
    d->reaction.radius=0.5f;
    d->reaction.height=0.5f;
    d->reaction.bounce=0.4f;
    d->reaction.speed=PER_SEC(6);
    if ((float)*(s32 *)&d->unk_2E4[4]>0.0f) d->reaction.min_height=(float)*(s32 *)&d->unk_2E4[4];
    d->move.gravity=0.0f;
    d->move.max_slope=DEG(720);
    d->move.radius=0.8f;
    d->move.clearance=0.5f;
    d->move.max_step_up=0.4f;
    d->move.max_step_down=0.4f;
    d->move.walk_angle=DEG(30);
    d->move.flags|=5;
    moby_set_controller_speed_limits(self,0.0033333334f,PER_SEC(6),DEG_PER_SEC(4),PER_SEC(DEG(360)));
    qcopy(d->unk_220,self->position);
    *(f32 *)&d->unk_220[16]=1.0f;
    *(f32 *)&d->unk_220[28]=3.0f;
    *(f32 *)&d->unk_220[32]=10.0f;
    *(s32 *)&d->unk_2D4[4]=math_random_int_range(120,700);
    *(f32 *)d->unk_294*=0.017453294f;
    d->unk_220[48]=176;
    d->unk_220[49]=128;
    d->unk_220[50]=64;
    d->hover_sound=1;
    *(f32 *)&d->unk_2B0[12]=0.0f;
    d->air_frames=0;
    qcopy(d->unk_340,self->position);
    d->height_velocity=0.0f;
    d->claw_hits=0;
    *(s32 *)d->unk_2CC=0;
    d->launched=0;
    moby_transform_joint_to_world(self,0,&d->unk_2E4[12]);
    qcopy(d->joint_0,&d->unk_2E4[12]);
    *(f32 *)&d->unk_2E4[20]+=20.0f;
    if (CollLine(d->joint_0,&d->unk_2E4[12],0,self,0))
        *(f32 *)&d->unk_2E4[20]=g_collision_hit.point.f[2];
    d->move.flags|=4;
    self->flags|=0x100;
    d->move.max_slope=DEG(720);
    d->move.flags|=1;
    if (d->keeps_aiming==0) {
        if (d->launch_path!=-1) {
            moby_set_state(self,HOVER_ENEMY_FLIES_IN,HOVER_ENEMY_FIGHTS);
            if (self->next_seq!=7) anim_start_blended(self,7,0,0);
        } else {
            moby_set_state(self,1,HOVER_ENEMY_IS_CALM);
            if (self->next_seq!=0) anim_start_blended(self,0,0,0);
        }
    } else {
        moby_set_state(self,HOVER_ENEMY_AIMS,HOVER_ENEMY_WAITS_HIGH);
        if (self->next_seq!=11) anim_start_blended(self,11,0,0);
    }
}

/* Runs the hovering enemy's timers and counts its frames. */
void hover_enemy_tick_timers(Moby *object)
{
    HoverEnemyVars *data = object->pvars;
    gfx_update_color_fade(object, data->flash_2);
    FastDecTimer(&data->walk_timer);
    FastDecTimer(data->attack_delay);
    if (object->state_time < 65535)
        object->state_time++;
    joint_turn_set_cheat_scale(object, data->unk_380, 5, 1, 2.0f);
}

/* Draws the glow effects of the hovering enemy. */
void hover_enemy_draw_effects(Moby *object)
{
    char *data = object->pvars;
    int mode = object->state;
    if (mode == 12 || mode == 14 || mode == 16 || mode == 13 || object->behavior == 1)
        gfx_draw_beam_between_points(object);
    gfx_draw_facing_glow_quad(object, data + 0x310, 0.125f, 0x36F6, 0x20000000, 0x20000000);
    gfx_draw_facing_glow_quad(object, data + 0x320, 0.15f, 0x1050B0, 0x30000000, 0x20000000);
    gfx_draw_facing_glow_quad(object, data + 0x330, 0.15f, 0x1050B0, 0x10000000, 0x30000000);
}

extern void gfx_fill_quad_from_template(void *record);

/* Builds the 240-byte record around a position: the looked-up handle, the colour
   of the object, the position the object sits at and the scaled matrix it keeps.
   The first argument is not read. */
void gfx_draw_facing_glow_quad(char *unused, char *p1, float scale, int col0, int col1, int col2)
{
    Loc local;
    float x;

    gfx_fill_quad_from_template(&local);
    local.v120 = GetEffectTextureDescriptor(11);
    local.k3 = col0 + col1;
    local.k2 = col0 + col1;
    local.k1 = col0 + col1;
    local.k0 = col0 + col1;
    local.v136 = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    local.v220 = 0.0f;
    local.f216 = fast_arc_tan(g_camera.pos[0] - *(float *)p1,
                                g_camera.pos[1] - *(float *)(p1 + 4));
    x = fast_arc_tan(vec_distance_xy(p1, &g_camera.pos),
                      g_camera.pos[2] - *(float *)(p1 + 8));
    local.f212 = -x;
    local.v208 = math_random_angle();
    euler_to_matrix(&local.m00, &local.v208);
    FastVecSub(&local.e0, &g_camera.pos, p1);
    vec_scale_to_length(&local.e0, &local.e0, 0.5f);
    local.v192 = *(float *)p1 + local.e0;
    local.v196 = *(float *)(p1 + 4) + local.e1;
    local.v200 = *(float *)(p1 + 8) + local.e2;
    local.v204 = 1.0f;
    FastVecScale(&local.b0, &local.b0, scale);
    FastVecScale(&local.b1, &local.b1, scale);
    FastVecScale(&local.b2, &local.b2, scale);
    FastVecScale(&local.b3, &local.b3, scale);
    draw_world_quad(&local, &local.m00, 0);
    local.k3 = col0 + col2;
    local.k2 = col0 + col2;
    local.k1 = col0 + col2;
    local.k0 = col0 + col2;
    FastVecScale(&local.b0, &local.b0, 0.5f);
    FastVecScale(&local.b1, &local.b1, 0.5f);
    FastVecScale(&local.b2, &local.b2, 0.5f);
    FastVecScale(&local.b3, &local.b3, 0.5f);
    draw_world_quad(&local, &local.m00, 0);
}

/* Tells whether the object belongs to a group. */
int group_is_moby_member(unsigned char *object) {
    return ((Moby *)object)->group != 255;
}

extern short *g_moby_group_lists[];
extern Moby *g_moby_pool_start MACRO_ADDR;

/* Picks the nearest live moby on the object's list (skipping 0x9B4 ones) that is closer than
   the hero, and records it as the object's target. */
void group_pick_nearest_target(Moby *self)
{
    HoverEnemyVars *vars = self->pvars;
    short *list;
    Moby *moby;
    float best;

    best = fast_vec_dist(self->position, g_hero.motion.pos);
    if (self->group == 0xFF && g_moby_group_lists[self->group] == 0 && vars->takes_turns == 0)
        return;
    list = g_moby_group_lists[self->group];
    do {
        moby = &g_moby_pool_start[*list & 0x7FFF];
        if ((s8)moby->state >= 0 && moby->oclass != MOBY_CLASS_SHOOTING_ENEMY) {
            if (fast_vec_dist(self->position, moby->position) < best) {
                vars->aim.moby = moby;
                best = fast_vec_dist(self->position, moby->position);
            }
        }
    } while (*list++ >= 0);
}

/* Works out which way to push the object, away from a wall if one is just ahead. */
void moby_compute_push_direction(char *self, char *out_dir, int flip)
{
    float a[4];
    float b[4];

    vec_scale_to_length(a, self + 224, 0.1f);
    vec_scale_to_length(b, self + 224, -3.0f);
    FastVecAdd(a, a, self + 16);
    FastVecAdd(b, b, self + 16);

    if (CollLine(a, b, 2, self, 0))
        vec_scale_to_length(out_dir, g_coll_hit_normal, 1.0f);
    else
        vec_scale_to_length(out_dir, self + 224, -1.0f);

    if (flip == 0)
        FastVecScale(out_dir, out_dir, -1.0f);
}

/* Gets the movement settings the object keeps in its private data. */
unsigned int moby_get_motion_params(struct Moby *moby)
{
    HoverEnemyVars *vars;
    unsigned int result;

    vars = (unsigned int)moby->pvars;
    result = (unsigned int)vars->blocks.move;
    return result;
}

/* Refresh the auxiliary state for modes 4, 5, 10 or flag 2, then issue
   three calls with the embedded vectors and three with the referenced vectors. */
/* Draws the glow effects of the hovering enemy and its three parts. */
void three_part_turret_draw_effects(Moby *self)
{
    ThreePartTurretVars *data = self->pvars;
    unsigned char mode = (s8)self->state;

    if (mode == 4 || mode == 5 || (unsigned char)(s8)self->behavior == 2 || mode == 10)
        gfx_draw_beam_quad_between_points(self);

    gfx_draw_facing_glow_flare(self, (char *)data + 0x370, 0x41DE, 0x10000000, 0x20000000, 0.125f);
    gfx_draw_facing_glow_flare(self, (char *)data + 0x380, 0x00800000, 0x10000000, 0x30000000, 0.125f);
    gfx_draw_facing_glow_flare(self, (char *)data + 0x390, 0x00800000, 0x10000000, 0x30000000, 0.125f);

    gfx_draw_facing_glow_two_textures(self, data->target_270->position, 0.075f, 0x204080, 0x204080);
    gfx_draw_facing_glow_two_textures(self, data->target_274->position, 0.075f, 0x204080, 0x204080);
    gfx_draw_facing_glow_two_textures(self, data->target_278->position, 0.075f, 0x204080, 0x204080);
}

/* Resets a draw packet to a large square (size 2) with white colour. */
void gfx_init_large_quad_packet(WorldQuad *packet)
{
    packet->clamp = GS_CLAMP_REPEAT;
    packet->uv[0][0] = 0.0f;
    packet->uv[0][1] = 0.0f;
    packet->uv[1][0] = 1.0f;
    packet->uv[1][1] = 0.0f;
    packet->uv[2][0] = 0.0f;
    packet->uv[2][1] = 1.0f;
    packet->uv[3][0] = 1.0f;
    packet->uv[3][1] = 1.0f;
    packet->corners[0][2] = -2.0f;
    packet->corners[1][2] = 2.0f;
    packet->corners[2][2] = -2.0f;
    packet->corners[3][2] = 2.0f;
    packet->corners[0][1] = -2.0f;
    packet->corners[2][1] = 2.0f;
    packet->corners[0][0] = 0.0f;
    packet->corners[1][0] = 0.0f;
    packet->corners[2][0] = 0.0f;
    packet->corners[3][0] = 0.0f;
    packet->corners[0][3] = 1.0f;
    packet->corners[1][3] = 1.0f;
    packet->corners[2][3] = 1.0f;
    packet->tex1 = GS_TEX1_SMOOTH;
    packet->corners[1][1] = -2.0f;
    packet->corners[3][1] = 2.0f;
    packet->corners[3][3] = 1.0f;
}

/* Saves the current position as the newest point of the trail behind the object. */
void gfx_record_trail_point(Moby *moby) {
    ThreePartTurretVars *state = moby->pvars;

    state->unk_288 = 0;
    state->trail_index = (state->trail_index + 1) % 4;
    if (state->trail_count < 4)
        state->trail_count++;
    mat_build_rotation_from_angles((char *)state + (state->trail_index * 16 + 0x4A0), moby->rot);
    qcopy((char *)state + state->trail_index * 16 + 0x3A0,
          (char *)(state->target_278->position));
}

/* Starts a new spark on a free slot, flying toward the target with random spin and speed. */
void spark_spawn_targeted(Moby *self, char *target, int count)
{
    int pool = g_spark_slot_pool;
    char *position = self->position;
    char *target_position = target + 0x10;
    ThrownShotVars *data = self->pvars;
    OrbitSpark *p;
    TargetInfo *info;
    float v[4];
    int i;
    for (i = 0; i < 12; i++) {
        p = (OrbitSpark *)(pool + i * 0xA0);
        if (p->owner == 0) {
            p->owner = self;
            data->frames++;
            qcopy(p->start, position);
            p->angle_a[0] = math_random_float_range(-3.1415927f, 3.1415927f);
            p->angle_a[1] = math_random_float_range(-3.1415927f, 3.1415927f);
            p->angle_a[2] = math_random_float_range(-3.1415927f, 3.1415927f);
            p->angle_b[0] = math_random_float_range(-3.1415927f, 3.1415927f);
            p->angle_b[1] = math_random_float_range(-3.1415927f, 3.1415927f);
            p->angle_b[2] = math_random_float_range(-3.1415927f, 3.1415927f);
            p->turn_a[0] = math_random_signed_float_range(0.001f, 0.05f);
            p->turn_a[1] = math_random_signed_float_range(0.001f, 0.05f);
            p->turn_a[2] = math_random_signed_float_range(0.001f, 0.05f);
            p->turn_b[0] = math_random_signed_float_range(0.001f, 0.05f);
            p->turn_b[1] = math_random_signed_float_range(0.001f, 0.05f);
            p->turn_b[2] = math_random_signed_float_range(0.001f, 0.05f);
            p->radius_a[0] = math_random_float_range(3.25f, 6.75f);
            p->radius_a[1] = math_random_float_range(3.25f, 6.75f);
            p->radius_a[2] = math_random_float_range(3.25f, 6.75f);
            p->radius_b[0] = math_random_float_range(1.25f, 4.75f);
            p->radius_b[1] = math_random_float_range(1.25f, 4.75f);
            p->radius_b[2] = math_random_float_range(1.25f, 4.75f);
            vec_clear_128(p);
            vec_clear_128(p->start_wobble);
            p->time_left = count;
            p->flight_time = count;
            p->target = target;
            p->has_arrived = 0;
            p->linger = 20;
            info = moby_get_target_info(target);
            if (info) {
                gravity_get_dir_at_object(target, v, 1);
                FastVecScale(v, v, info->aim_height);
                FastVecAdd(p->end, v, target + 0x10);
            } else {
                qcopy(p->end, target_position);
            }
            break;
        }
    }
}

/* Returns the weapon table record at the given index. */
static inline WeaponRow *Class31DEE8At(int index)
{
    return (WeaponRow *)&g_weapon_table[index].is_weapon;
}

/* Steps every record the owner holds: refreshes its start from the owner, advances the two
   angle triples (faster while the approach timer runs), and while it has a target moves its
   position towards it. When the approach timer expires and the target is still live, it
   sends one hit packet (make_hit_descriptor/QueueMobyImpact) and marks the record; when the life
   timer expires the record is released and the owner's count drops. */
void spark_update_targeted(Moby *owner)
{
    float v[4];
    struct {
        char pad_00[0x18];
        unsigned char kind;
        unsigned char mode;
        short id;
        char pad_1c[0x14];
    } packet;
    ThrownShotVars *ctx = owner->pvars;
    SparkTargetedSlot *slot;
    TargetInfo *other;
    float ratio;
    float damage;
    float boost = 100.0f;
    int i;

    for (i = 0; i < 12; i++) {
        if (((SparkTargetedSlot *)g_spark_slot_pool)[i].owner != owner)
            continue;
        slot = &((SparkTargetedSlot *)g_spark_slot_pool)[i];
        qcopy(slot->start, owner->position);
        if (slot->time) {
            slot->ang0[0] = FastAddRotations(slot->ang0[0], slot->rate0[0] * boost);
            slot->ang0[1] = FastAddRotations(slot->ang0[1], slot->rate0[1] * boost);
            slot->ang0[2] = FastAddRotations(slot->ang0[2], slot->rate0[2] * boost);
            slot->ang1[0] = FastAddRotations(slot->ang1[0], slot->rate1[0] * boost);
            slot->ang1[1] = FastAddRotations(slot->ang1[1], slot->rate1[1] * boost);
            slot->ang1[2] = FastAddRotations(slot->ang1[2], slot->rate1[2] * boost);
        } else {
            slot->ang0[0] = FastAddRotations(slot->ang0[0], slot->rate0[0]);
            slot->ang0[1] = FastAddRotations(slot->ang0[1], slot->rate0[1]);
            slot->ang0[2] = FastAddRotations(slot->ang0[2], slot->rate0[2]);
            slot->ang1[0] = FastAddRotations(slot->ang1[0], slot->rate1[0]);
            slot->ang1[1] = FastAddRotations(slot->ang1[1], slot->rate1[1]);
            slot->ang1[2] = FastAddRotations(slot->ang1[2], slot->rate1[2]);
        }
        slot->out0[0] = FastCos(slot->ang0[0]) * slot->amp0[0];
        slot->out0[1] = FastSin(slot->ang0[1]) * slot->amp0[1];
        slot->out0[2] = -FastSin(slot->ang0[2]) * slot->amp0[2];
        slot->out1[0] = FastCos(slot->ang1[0]) * slot->amp1[0];
        slot->out1[1] = FastSin(slot->ang1[1]) * slot->amp1[1];
        slot->out1[2] = -FastSin(slot->ang1[2]) * slot->amp1[2];
        if (slot->target) {
            other = moby_get_target_info(slot->target);
            if (other) {
                gravity_get_dir_at_object(slot->target, v, 1);
                FastVecScale(v, v, other->aim_height);
                FastVecAdd(slot->pos, v, slot->target->position);
            } else {
                qcopy(slot->pos, slot->target->position);
            }
            ratio = IntToFloat(slot->time);
            ratio /= IntToFloat(slot->duration);
            lerp_vector(slot->pos, slot->start, slot->pos, 1.0f - ratio);
        }
        if (!fast_dec_word_timer(&slot->time))
            continue;
        if (slot->target->collision && !slot->hit) {
            FastVecSub(v, slot->pos, slot->start);
            vec_scale_to_length(v, v, PER_SEC(2));
            damage = Class31DEE8At(g_item_slot_to_record[ITEM_PLASMA_COIL])->damage_more[0];
            make_hit_descriptor(&packet, owner, 0x210000, v, damage);
            packet.kind = 1;
            packet.mode = 3;
            packet.id = owner->oclass;
            QueueMobyImpact(slot->target, &packet);
            slot->hit = 1;
            part_spawn_hit_sparks(slot->pos, 10, 1);
            StartAttachedEffect(slot->target, 28, (int)owner->parent);
        }
        if (fast_dec_word_timer(&slot->life)) {
            slot->owner = 0;
            --ctx->frames;
        }
    }
}

/* Resets a draw packet to a small square (size 1) with white colour. */
void gfx_init_small_quad_packet(WorldQuad *packet)
{
    packet->clamp = GS_CLAMP_REPEAT;
    packet->uv[0][0] = 0.0f;
    packet->uv[0][1] = 0.0f;
    packet->uv[1][0] = 1.0f;
    packet->uv[1][1] = 0.0f;
    packet->uv[2][0] = 0.0f;
    packet->uv[2][1] = 1.0f;
    packet->uv[3][0] = 1.0f;
    packet->uv[3][1] = 1.0f;
    packet->corners[0][2] = -1.0f;
    packet->corners[1][2] = 1.0f;
    packet->corners[2][2] = -1.0f;
    packet->corners[3][2] = 1.0f;
    packet->corners[0][1] = -1.0f;
    packet->corners[2][1] = 1.0f;
    packet->corners[3][1] = 1.0f;
    packet->corners[0][0] = 0.0f;
    packet->corners[1][0] = 0.0f;
    packet->corners[2][0] = 0.0f;
    packet->corners[3][0] = 0.0f;
    packet->corners[0][3] = 1.0f;
    packet->corners[1][3] = 1.0f;
    packet->corners[2][3] = 1.0f;
    packet->tex1 = GS_TEX1_SMOOTH;
    packet->corners[1][1] = -1.0f;
    packet->corners[3][3] = 1.0f;
}

/* Finds a point along a smooth curve between two points, given by how far along it is (0 to 1). */
void math_interpolate_cubic_curve(float *out, float *start, float *end, float *before_start, float *after_end, float fraction)
{
    float fraction_sq, fraction_cubed, square_coef, cubic_coef, linear_coef;
    if (fraction == 0.0f) { qcopy(out, start); return; }
    if (fraction == 1.0f) { qcopy(out, end); return; }
    fraction_sq = fraction*fraction;
    fraction_cubed = fraction_sq*fraction;
    cubic_coef = after_end[0]-end[0]-(before_start[0]-start[0]); square_coef = before_start[0]-start[0]-cubic_coef; linear_coef = end[0]-before_start[0];
    out[0] = cubic_coef*fraction_cubed + square_coef*fraction_sq + linear_coef*fraction + start[0];
    cubic_coef = after_end[1]-end[1]-(before_start[1]-start[1]); square_coef = before_start[1]-start[1]-cubic_coef; linear_coef = end[1]-before_start[1];
    out[1] = cubic_coef*fraction_cubed + square_coef*fraction_sq + linear_coef*fraction + start[1];
    cubic_coef = after_end[2]-end[2]-(before_start[2]-start[2]); square_coef = before_start[2]-start[2]-cubic_coef; linear_coef = end[2]-before_start[2];
    out[2] = cubic_coef*fraction_cubed + square_coef*fraction_sq + linear_coef*fraction + start[2];
    out[3] = 0.0f;
}

/* Scales all four corners of a draw packet. */
void gfx_scale_quad_corners(char *packet, float scale)
{
    FastVecScale(packet, packet, scale);
    FastVecScale(packet + 16, packet + 16, scale);
    FastVecScale(packet + 32, packet + 32, scale);
    FastVecScale(packet + 48, packet + 48, scale);
}

/* Draws the glow of a flying shot: four sprites of different colors and sizes at the moby's
   position, sized from the float at pvars+0x18, each with a random opacity and roll. */
void part_spawn_spark_burst(Moby *moby)
{
    char *position;
    PartSpawn4Vars *pvars;
    char *alpha;
    float size;
    float roll;

    position = moby->position;
    pvars = moby->pvars;
    VU1_addGSregister(0x47, 0x53001UL);
    spark_update_owned_slots(moby);
    glow_ring_emit_beams(moby);

    size = pvars->size;
    size = size * 0.5f;
    alpha = math_random_int_range(80, 96);
    roll = math_random_angle();
    F5a19df7a_FUN_0031EB00(position, 0x103080, size, alpha, roll, 49, 2);

    size = pvars->size;
    size = size * 0.3f;
    alpha = math_random_int_range(80, 96);
    roll = math_random_angle();
    F5a19df7a_FUN_0031EB00(position, 0xFFFFFF, size, alpha, roll, 49, 2);

    size = pvars->size;
    size = size * 0.7f;
    alpha = math_random_int_range(8, 22);
    roll = math_random_angle();
    F5a19df7a_FUN_0031EB00(position, 0x803010, size, alpha, roll, 11, 2);

    size = pvars->size;
    size = size * 0.45f;
    alpha = math_random_int_range(32, 64);
    roll = math_random_angle();
    F5a19df7a_FUN_0031EB00(position, 0x803010, size, alpha, roll, 11, 2);

    VU1_addGSregister(0x47, 0x5360bUL);
}

extern float D_FLT_001B5200[];

/* Draws one glowing sprite at a position, turned to face the hero. */
void gfx_draw_glow_sprite(float *position, int color, float scale, char *opacity, float roll, int texture_id, int flag)
{
    WorldQuad quad;
    float matrix[4][4];
    float angles[4];
    unsigned int rgba;
    unsigned long long mode_bits;
    float first_angle;
    float second_angle;
    float distance;

    gfx_init_small_quad_packet(&quad);
    quad.tex0 = GetEffectTextureDescriptor(texture_id);

    mode_bits = ((unsigned long long)flag << 2) | 0x0000008000000040ULL;
    quad.alpha = mode_bits;
    quad.tex1 = GS_TEX1_SMOOTH;

    rgba = (unsigned int)color + ((unsigned int)opacity << 24);
    quad.colors[3] = rgba;
    quad.colors[2] = rgba;
    quad.colors[1] = rgba;
    quad.colors[0] = rgba;
    quad.clamp = 0;

    angles[3] = 0.0f;
    first_angle = fast_arc_tan(D_FLT_001B5200[0x140 / 4] - position[0],
                                D_FLT_001B5200[0x144 / 4] - position[1]);
    angles[2] = first_angle;

    distance = vec_distance_xy(position, &D_FLT_001B5200[0x140 / 4]);
    second_angle = fast_arc_tan(distance, D_FLT_001B5200[0x148 / 4] - position[2]);
    angles[0] = roll;
    angles[1] = -second_angle;

    euler_to_matrix(matrix, angles);
    matrix[3][0] = position[0];
    matrix[3][1] = position[1];
    matrix[3][2] = position[2];
    matrix[3][3] = 1.0f;
    gfx_scale_quad_corners(&quad, scale);
    draw_world_quad(&quad, matrix, 0);
}

/* Adds the next ribbon point by continuing the line of the last two points. */
void gfx_extrapolate_ribbon_point(Vec4f *object, int index)
{
    char local[16];

    FastVecSub(local, (char *)&object[index - 2], (char *)&object[index - 3]);
    FastVecAdd((char *)&object[index - 1], (char *)&object[index - 2], local);
}
