#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/render.h"

extern void add_vectors(void *, void *, void *);
extern void reflect_vector(void *, void *, void *);

#include "structs/voice.h"
#include "structs/vector.h"
typedef struct {
    float v[4];                  
    void *owner;                 
    int flags;                   
    u8 mode;                     
    u8 enabled;                  
    u16 oClass;                  
    float radius;                
    int active;                  
} CollisionProbe;
typedef struct {
    Vec4 point;                   
    u8 pad10[0x20 - 0x10];
    Vec4 normal;                  
    Vec4 f30;                     
    Vec4 f40;                     
} CollisionHit;
typedef struct {
    u8 pad00[0x18];
    Moby *moby;                  
    int count;                   
    CollisionHit hit;            
} Collision;
typedef struct {
    u8 pad00[0x20];
    Moby *ignored;               
} ProjectileVars;
extern int coll_process_hit(float, void *, int, void *, void *);
extern void part_spawn_burst_l04_pal(void *, void *, int, int);
extern Collision g_collision_hit_l04;
extern CollisionHit g_coll_hit_position_l04;

/* Sweeps a projectile from *position by direction (a line probe over the whole move and,
   when that is clear, a 0.5 sphere probe every 0.49 units) and works out its response.
   Hitting a moby other than the ignored one sets fBC to 2, moves onto that moby (or
   stays, for class 0xA1F) and returns the projectile. A surface whose normal lies 45 to
   90 degrees from direction bends direction by the normal, re-aims the projectile and
   marks the hit point; any other surface hit sets fBC to 1 and moves to the hit point.
   Moby and stopping surface hits fill response, hitNormal and hitDelta. The final
   position is written back to *position; the result is 0 unless a moby was hit. */
Moby *SweepProjectileCollision_pal(Moby *projectile, ProjectileVars *vars, float *position, float *direction,
                               float *bounce, float *hit_normal, float *hit_edge)
{
    float current[4];
    float unit[4];
    float step[4];
    CollisionProbe probe;
    float forward[4];
    float hit_point[4];
    float target[4];
    Moby *hit_moby;
    Moby *result = 0;
    float remaining;
    float stride = 0;
    float dot;
    int line_hit;
    int has_hit = 0;

    vec_copy(current, position);
    probe.flags = 0x30000;
    probe.radius = 2;
    probe.owner = projectile;
    probe.active = 1;
    qcopy(probe.v, direction);
    vec_set_length_xy(&probe, &probe, 1);
    probe.enabled = 1;
    probe.v[3] = 5627.925f;
    probe.mode = 3;
    probe.oClass = projectile->oclass;
    probe.v[2] = 1;

    FastVecAdd(step, current, direction);
    line_hit = CollLine(current, step, 0, vars->ignored, &probe);
    if (line_hit) {
        has_hit = 1;
        remaining = 0;
    } else {
        stride = 0.49f;
        remaining = FastVecLength(direction);
        if (remaining > 0)
            FastVecScale(unit, direction, 1.0f / remaining);
        else
            qzero(unit);
    }
    while ((remaining > 0) && !has_hit) {
        if (stride < remaining) {
            FastVecScale(step, unit, stride);
            remaining -= stride;
        } else {
            FastVecScale(step, unit, remaining);
            remaining = 0;
        }
        FastVecAdd(current, current, step);
        if (coll_process_hit(0.5f, current, 0, vars->ignored, &probe))
            has_hit = 1;
    }

    if (has_hit) {
        if (g_collision_hit_l04.moby) {
            if (g_collision_hit_l04.moby != vars->ignored) {
                projectile->command = 2;
                hit_moby = g_collision_hit_l04.moby;
                if (hit_moby->oclass == MOBY_CLASS_PATH_FOLLOWER)
                    qcopy(current, projectile->position);
                else
                    qcopy(current, hit_moby->position);
                FastVecSub(hit_edge, &g_coll_hit_position_l04.f30, &g_coll_hit_position_l04.f40);
                vec_scale_to_length(hit_edge, hit_edge, 1);
                result = projectile;
                reflect_vector(bounce, direction, &g_coll_hit_position_l04.normal);
                vec_scale_to_length(bounce, bounce, 0.040000003f);
                vec_scale_to_length(hit_normal, (char *)&g_coll_hit_position_l04.normal, 1);
            }
        } else if (g_collision_hit_l04.count > 0) {
            vec_copy(forward, direction);
            sceVu0Normalize(&g_collision_hit_l04.hit.normal, &g_collision_hit_l04.hit.normal);
            sceVu0Normalize(forward, forward);
            dot = FastVecDot(forward, &g_collision_hit_l04.hit.normal);
            if (dot > 0 && dot < 0.707f) {
                FastVecScale(&g_collision_hit_l04.hit.normal, &g_collision_hit_l04.hit.normal, dot);
                FastVecAdd(direction, direction, &g_collision_hit_l04.hit.normal);
                add_vectors(target, current, direction);
                projectile->rot[2] = fast_arc_tan(direction[0], direction[1]);
                projectile->rot[1] = -fast_arc_tan(vec_length_xy(direction), direction[2]);
                *(VecQuad *)hit_point = (VecQuad)g_collision_hit_l04.hit.point.q;
                part_spawn_burst_l04_pal(hit_point, direction, 4, 0);
            } else {
                projectile->command = 1;
                qcopy(current, &g_coll_hit_position_l04.point);
                FastVecSub(hit_edge, &g_coll_hit_position_l04.f30, &g_coll_hit_position_l04.f40);
                vec_scale_to_length(hit_edge, hit_edge, 1);
                reflect_vector(bounce, direction, &g_coll_hit_position_l04.normal);
                vec_scale_to_length(bounce, bounce, 0.040000003f);
                vec_scale_to_length(hit_normal, (char *)&g_coll_hit_position_l04.normal, 1);
            }
        }
    }
    vec_copy(position, current);
    return result;
}

extern unsigned char *bike_find_aim_target(void *, void *, void *, float *, float *, float *, float, float);
extern void SweepProjectileCollision_any(void *, void *, void *, void *, void *, void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x14];
    /* 0x20 */ void *owner;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ void *target;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s16 unk_4C;
    /* 0x4E */ s16 unk_4E;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
} HomingRocketSpawnVars;

/* Spawns a homing rocket for an owner: picks a target if none is given, sets its speed, turning and lifetime values and starts it moving. */
unsigned char *homing_rocket_spawn_pal(Moby *owner, float *pos,
    Moby *target, float x, float y, float z, float angle, float tilt)
{
    float origin[4], matrix[16], position[4];
    Moby *rocket = CreateMoby(MOBY_CLASS_HOMING_ROCKET);
    HomingRocketSpawnVars *state;

    if (rocket != 0) {
        rocket->update_dist = 0xFF;
        rocket->draw_dist = 0xFF;
        rocket->in_view = 1;
        rocket->state = 0;
        rocket->rot[2] = angle;
        rocket->rot[1] = tilt;
        rocket->scale =
            ((MobyClass *)(*(unsigned char **)(&rocket->pclass)))->scale * 3.0f;
        state = rocket->pvars;
        if (target == 0) {
            vec_build_spherical_offset(matrix, PAL_SPEED(PER_SEC(20)), angle, tilt);
            vec_copy(position, pos);
            target = bike_find_aim_target(rocket, position, matrix, &x, &y, &z,
                0.3490659f, 30.0f);
        }
        state->owner = owner;
        qcopy(rocket->position, pos);
        state->unk_48 = 1;
        state->unk_44 = 1.0000001f;
        state->unk_34 = 0;
        state->unk_38 = 0;
        state->unk_30 = 0;
        state->unk_54 = -1;
        state->unk_50 = -1;
        state->target = target;
        state->unk_3C = x;
        state->unk_40 = y;
        state->unk_24 = 250;
        if (target != 0) {
            qcopy(state, target->position);
            state->unk_08 += z;
            state->unk_2C = z;
        }
        if (owner != 0 && owner->oclass == MOBY_CLASS_HOVERBIKE_RACE) {
            state->unk_4E = 50;
            state->unk_4C = 50;
        } else {
            state->unk_4E = 1;
            state->unk_4C = 1;
        }
        vec_copy(origin, owner->position);
        origin[2] = pos[2];
        FastVecSub(matrix, pos, origin);
        if (target != 0 && target->oclass != MOBY_CLASS_HOVERBIKE_RACE) {
            SweepProjectileCollision_any(rocket, state, origin, matrix,
                matrix + 12, matrix + 4, matrix + 8);
        }
        refresh_moby_spatial_bounds(rocket);
        rocket->scale += rocket->scale;
    }
    return rocket;
}

typedef struct {
    unsigned char pad0[0x74];
    unsigned char *owner;
    int timer;
    float age;
} SweepProjectileCollisionVars;
extern float StepAngleTowardTarget(void *, int, float, float);
extern void moby_damage_in_firing_cone_pal(unsigned char *, SweepProjectileCollisionVars *);
extern void DrawDomeEffect_pal(void);
extern int g_shield_dome_sound_handle __attribute__((sda));

/* Updates the shield dome: follows its owner, ages, fades out and frees itself when its timer ends, and otherwise damages what is inside. */
void blast_effect_update_pal(Moby *moby)
{
    SweepProjectileCollisionVars *vars = moby->pvars;
    int sound_handle;
    VoicePoolRow *slot;

    vec_copy(moby->position, vars->owner + 0x10);
    StepAngleTowardTarget(&moby->rot[2], 0, ((Moby *)vars->owner)->rot[2], PAL_SPEED(PER_SEC(DEG(90))));
    vars->age = vars->age + 1.0f;
    if (vars->timer != 0 && fast_dec_word_timer(&vars->timer) != 0) {
        sound_handle = g_shield_dome_sound_handle;
        if (sound_handle != -1) {
            slot = VOICE_ROW(sound_handle);
            if (slot->voice.moby == vars->owner && slot->voice.state != VOICE_FREE) {
                snd_stop_voice(sound_handle);
            }
        }
        g_shield_dome_sound_handle = -1;
        DeleteMoby(moby);
        return;
    }
    if ((25.0f < vars->age) && (vars->timer == 0)) {
        vars->timer = FloatToInt(12.833334f);
    } else {
        moby_damage_in_firing_cone_pal(moby, vars);
    }
    gfx_add_draw_callback_second(DrawDomeEffect_pal, moby);
}
