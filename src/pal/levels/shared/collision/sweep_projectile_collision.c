#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/render.h"

/* func_PAL_L04_003FD4F8 is in L04_003FD4F8-shot.c. */

/* func_PAL_L04_003FD8F0 is in L04_003FD4F8-homing.c. */

/* func_PAL_L04_003FDE38 is in L04_003FDE38-zero.c. */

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
extern int CollLine(void *, void *, int, void *, void *);
extern int coll_process_hit(float, void *, int, void *, void *);
extern void func_001290E0(void *, void *);
extern void part_l04_spawn_burst_pal(void *, void *, int, int);
extern Collision g_probe_hit;
extern CollisionHit g_spark_origin_quad;

/* Sweeps a projectile from *position by direction (a line probe over the whole move and,
   when that is clear, a 0.5 sphere probe every 0.49 units) and works out its response.
   Hitting a moby other than the ignored one sets fBC to 2, moves onto that moby (or
   stays, for class 0xA1F) and returns the projectile. A surface whose normal lies 45 to
   90 degrees from direction bends direction by the normal, re-aims the projectile and
   marks the hit point; any other surface hit sets fBC to 1 and moves to the hit point.
   Moby and stopping surface hits fill response, hitNormal and hitDelta. The final
   position is written back to *position; the result is 0 unless a moby was hit. */
Moby *SweepProjectileCollision_pal(Moby *projectile, ProjectileVars *vars, float *position,
    float *direction, float *response, float *hit_normal, float *hit_delta)
{
    float pos[4];
    float unit[4];
    float step[4];
    CollisionProbe probe;
    float forward[4];
    float hit_point[4];
    float target[4];
    Collision *collision;
    Moby *hit_moby;
    Moby *result = 0;
    float remaining;
    float stride = 0;
    float dot;
    int line_hit;
    int collided = 0;

    *(VecQuad *)pos = *(VecQuad *)position;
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

    FastVecAdd(step, pos, direction);
    line_hit = CollLine(pos, step, 0, vars->ignored, &probe);
    if (line_hit) {
        collided = 1;
        remaining = 0;
    } else {
        stride = 0.49f;
        remaining = FastVecLength(direction);
        if (remaining > 0)
            FastVecScale(unit, direction, 1.0f / remaining);
        else
            qzero(unit);
    }
    while (remaining > 0 && !collided) {
        if (stride < remaining) {
            FastVecScale(step, unit, stride);
            remaining -= stride;
        } else {
            FastVecScale(step, unit, remaining);
            remaining = 0;
        }
        FastVecAdd(pos, pos, step);
        if (coll_process_hit(0.5f, pos, 0, vars->ignored, &probe))
            collided = 1;
    }

    if (collided) {
        collision = &g_probe_hit;
        if (collision->moby) {
            if (collision->moby != vars->ignored) {
                projectile->command = 2;
                hit_moby = collision->moby;
                if (hit_moby->oclass == 0xA1F)
                    qcopy(pos, projectile->position);
                else
                    qcopy(pos, hit_moby->position);
                FastVecSub(hit_delta, &g_spark_origin_quad.f30, &g_spark_origin_quad.f40);
                vec_scale_to_length((char *)hit_delta, (char *)hit_delta, 1);
                result = projectile;
                reflect_vector(response, direction, &g_spark_origin_quad.normal);
                vec_scale_to_length((char *)response, (char *)response, 0.040000003f);
                vec_scale_to_length((char *)hit_normal, (char *)&g_spark_origin_quad.normal, 1);
            }
        } else if (collision->count > 0) {
            *(VecQuad *)forward = *(VecQuad *)direction;
            func_001290E0(&collision->hit.normal, &collision->hit.normal);
            func_001290E0(forward, forward);
            dot = FastVecDot(forward, &collision->hit.normal);
            if (dot > 0 && dot < 0.707f) {
                FastVecScale(&collision->hit.normal, &collision->hit.normal, dot);
                FastVecAdd(direction, direction, &collision->hit.normal);
                add_vectors(target, pos, direction);
                projectile->rot[2] = fast_arc_tan(direction[0], direction[1]);
                projectile->rot[1] = -fast_arc_tan(vec_length_xy(direction), direction[2]);
                *(VecQuad *)hit_point = (VecQuad)collision->hit.point.q;
                part_l04_spawn_burst_pal(hit_point, direction, 4, 0);
            } else {
                projectile->command = 1;
                qcopy(pos, &g_spark_origin_quad.point);
                FastVecSub(hit_delta, &g_spark_origin_quad.f30, &g_spark_origin_quad.f40);
                vec_scale_to_length((char *)hit_delta, (char *)hit_delta, 1);
                reflect_vector(response, direction, &g_spark_origin_quad.normal);
                vec_scale_to_length((char *)response, (char *)response, 0.040000003f);
                vec_scale_to_length((char *)hit_normal, (char *)&g_spark_origin_quad.normal, 1);
            }
        }
    }
    *(VecQuad *)position = *(VecQuad *)pos;
    return result;
}


extern void func_002A0F48(void *a0);
extern void ref_L04_003FA5A8_00(void *, float, float, float);
extern unsigned char *ref_L04_003FA5A8_01(void *, void *, void *, float *, float *, float *, float, float);
extern void ref_L04_003FA5A8_02(void *, void *, void *);
extern void ref_L04_003FA5A8_03(void *, void *, void *, void *, void *, void *, void *);

/* Spawns a homing rocket for an owner: picks a target if none is given, sets its speed, turning and lifetime values and starts it moving. */
unsigned char *homing_rocket_spawn_pal(Moby *owner, float *pos,
    Moby *target, float x, float y, float z, float angle, float tilt)
{
    float origin[4], matrix[16], position[4];
    Moby *moby = CreateMoby((void *)0xABD);
    unsigned char *state;

    if (moby != 0) {
        moby->update_dist = 255;
        moby->draw_dist = 255;
        moby->in_view = 1;
        moby->state = 0;
        moby->rot[2] = angle;
        moby->rot[1] = tilt;
        moby->scale =
            *(float *)(*(unsigned char **)((char *)moby + 0x24) + 0x24) * 3.0f;
        state = moby->pvars;
        if (target == 0) {
            ref_L04_003FA5A8_00(matrix, 0.40000004f, angle, tilt);
            *(VecQuad *)position = *(VecQuad *)pos;
            target = ref_L04_003FA5A8_01(moby, position, matrix, &x, &y, &z,
                0.349065899848938f, 30.0f);
        }
        *(void **)(state + 0x20) = owner;
        qcopy(moby->position, pos);
        *(int *)(state + 0x48) = 1;
        *(float *)(state + 0x44) = 1.0000001f;
        *(int *)(state + 0x34) = 0;
        *(int *)(state + 0x38) = 0;
        *(int *)(state + 0x30) = 0;
        *(int *)(state + 0x54) = -1;
        *(int *)(state + 0x50) = -1;
        *(void **)(state + 0x28) = target;
        *(float *)(state + 0x3C) = x;
        *(float *)(state + 0x40) = y;
        *(int *)(state + 0x24) = 250;
        if (target != 0) {
            qcopy(state, target->position);
            *(float *)(state + 8) += z;
            *(float *)(state + 0x2C) = z;
        }
        if (owner != 0 && owner->oclass == 0xBBC) {
            *(short *)(state + 0x4E) = 50;
            *(short *)(state + 0x4C) = 50;
        } else {
            *(short *)(state + 0x4E) = 1;
            *(short *)(state + 0x4C) = 1;
        }
        *(VecQuad *)origin = *(VecQuad *)owner->position;
        origin[2] = pos[2];
        ref_L04_003FA5A8_02(matrix, pos, origin);
        if (target != 0 && target->oclass != 0xBBC) {
            ref_L04_003FA5A8_03(moby, state, origin, matrix,
                matrix + 12, matrix + 4, matrix + 8);
        }
        func_002A0F48(moby);
        moby->scale += moby->scale;
    }
    return moby;
}


typedef struct {
    unsigned char pad0[0x74];
    unsigned char *owner;
    int timer;
    float age;
} L04_C678Vars;
extern float StepAngleTowardTarget(void *, int, float, float);
extern void moby_damage_in_firing_cone_pal(unsigned char *, L04_C678Vars *);
extern void DrawDomeEffect_pal(void);
extern int g_shield_dome_sound_handle __attribute__((sda));

/* Updates the shield dome: follows its owner, ages, fades out and frees itself when its timer ends, and otherwise damages what is inside. */
void blast_effect_update_pal(Moby *moby)
{
    L04_C678Vars *vars = moby->pvars;
    int sound_handle;
    VoicePoolRow *slot;

    *(VecQuad *)moby->position = *(VecQuad *)(vars->owner + 0x10);
    StepAngleTowardTarget(&moby->rot[2], 0, *(float *)(vars->owner + 0xF8), 0.031415932f);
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
    if (25.0f < vars->age && vars->timer == 0) {
        vars->timer = FloatToInt(12.833334f);
    } else {
        moby_damage_in_firing_cone_pal(moby, vars);
    }
    gfx_add_draw_callback_second(DrawDomeEffect_pal, moby);
}

