#include "common.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/animation.h"
#include "game/hero.h"

/* A lift that eases its height between a home height and an endpoint. Its child moby (0xC16)
 * pulses until the hero triggers it; UpdateAranosVerticalLift is alone in this -G8 unit. */

typedef unsigned int Quad __attribute__((mode(TI)));
typedef struct { char head[0x10]; Vec4 position; char tail[0xD0]; Vec4 rotation; } LiftMoby;
typedef struct { char pad[0x74]; unsigned char active; char gap[0x13]; char *owner; } LiftSound;
extern unsigned char g_sound_state[];
typedef struct { char pad[0x140]; Vec4 from, to; char gap[0x30]; char *camera; } LiftCamera;
extern LiftCamera g_camera_l00_state;
extern const int g_menu_toggle_option;

typedef struct {
    char head[0x20], transform[0x3C];
    int flags;
    Vec4 home;
    char gap[0x10];
    int direction, counter, sound;
    float endpoint;
    int initialDirection;
    float target, otherTarget;
    char *camera, *child;
    int release;
    float phase, velocity;
    int trigger;
} LiftContext;

#define I(p, o) (*(int *)((p) + (o)))
#define F(p, o) (*(float *)((p) + (o)))
#define P(p, o) (*(char **)((p) + (o)))
#define STOP_SOUND() {                                                                  \
        handle = ctx->sound;                                                            \
        if (handle != -1) {                                                             \
            LiftSound *sound = (LiftSound *)(handle * 0x70 + (int)g_sound_state);          \
            if (sound->owner == obj && sound->active)                                   \
                snd_stop_voice(handle);                                                  \
        }                                                                               \
        ctx->sound = -1;                                                                \
    }
#define RELEASE()                                                                       \
    if (ctx->release) {                                                                 \
        cam_end_override(ctx->camera);                                                 \
        ctx->release = 0;                                                               \
    }
#define START_SOUND(s)                                                                  \
    if (!snd_is_voice_playing_for_owner(obj, ctx->sound))                                                \
        ctx->sound = PlayMobySound(s, 4, obj)
#define RESET_CHILD()                                                                   \
    moby_set_state(obj, 1, -1);                                                          \
    I(ctx->child, 0x78) = 0x808C8C8C;                                                   \
    I(ctx->child, 0x98) = I(P(ctx->child, 0x24), 0x10)

/* Moves the lift between its two heights and updates its child object and looping sound. */
void UpdateAranosVerticalLift(LiftMoby *moby) {
    char *obj = (char *)moby;
    struct { Vec4 old, rotation, delta, camera; } frame;
    LiftContext *ctx = *(LiftContext **)(obj + 0x68);

    int value, handle;
    unsigned int brightness;
    qcopy(&frame.old, &moby->position);
    qcopy(&frame.rotation, &moby->rotation);
    switch ((unsigned char)obj[0x20]) {
    case 0: {
        Moby *created;
        *(unsigned short *)(obj + 0x34) |= 0x800;
        ctx->flags |= 1;
        qcopy(&ctx->home, &moby->position);
        ctx->velocity = 0.0f;
        obj[0x20] = 1;
        if (!ctx->initialDirection) {
            ctx->target = ctx->home.f[2];
            ctx->otherTarget = ctx->endpoint;
            ctx->direction = 0;
        } else {
            ctx->direction = 1;
            ctx->target = ctx->endpoint;
            ctx->otherTarget = ctx->home.f[2];
        }
        ctx->counter = 0;
        ctx->sound = -1;
        created = CreateMoby(0xC16 /* moby class 3094 */);
        ctx->child = created;
        if (!created) {
            DeleteMoby(obj);
            return;
        }
        created->update_dist = obj[0x30];
        *(short *)(ctx->child + 0x32) = *(short *)(obj + 0x32);
        ctx->child[0x31] = 1;
        {
            char *child = ctx->child;
            qcopy(&((LiftMoby *)child)->position, &moby->position);
            F(child, 0x18) += 0.25f;
        }
        refresh_moby_spatial_bounds(ctx->child);
        ctx->phase = math_random_angle();
        break;
    }
    case 1:
        ctx->phase = FastAddRotations(ctx->phase, 0.10471977f);
        value = FloatToInt((FastSin(ctx->phase) * 4.0f - 3.0f) * 208.0f);
        if (value > 208)
            value = 208;
        else if (value < 80)
            value = 80;
        brightness = value;
        {
            unsigned int low = brightness << 8 | 0x80000000;
            unsigned int color = brightness << 16 | low;
            I(ctx->child, 0x78) = color | brightness;
        }
        if (hero_is_current_selected_id((int)ctx->child) && ctx->direction) {
            moby_set_state(obj, 2, -1);
            ctx->velocity = 0.0f;
            I(ctx->child, 0x78) = 0x8000DF2A;
            if (!g_menu_toggle_option) {
                SetCamera5Pose(&g_camera_l00_state.from, &g_camera_l00_state.to, 2, 120, 0);
                frame.camera.f[0] = 246.85f;
                frame.camera.f[1] = 198.19f;
                frame.camera.f[2] = g_hero.motion.pos[2] + 1.5f;
                frame.delta.f[2] = 1.5707965f;
                frame.delta.f[0] = 0;
                frame.delta.f[1] = 0;
                cam_set_state_rotation(&frame.delta);
                object_copy_vector_to_selected(&frame.camera);
            }
            snd_play_from_class_bank(0, 0, obj, 0x8A1);
            I(ctx->child, 0x98) = 0;
            START_SOUND(0);
            ctx->camera = cam_alloc_override_slot(5);
            F(ctx->camera, 0) = 2.0f;
            F(ctx->camera, 4) = 1.5f;
            ctx->release = 1;
        }
        if (math_fabs(F(obj, 0x18) - g_hero.motion.pos[2]) > 12.0f && !ctx->direction) {
            START_SOUND(0);
            moby_set_state(obj, 3, -1);
            I(ctx->child, 0x78) = 0x8000DF2A;
            I(ctx->child, 0x98) = 0;
        } else if (math_fabs(F(obj, 0x18) - g_hero.motion.pos[2]) > 12.0f && ctx->direction == 1) {
            START_SOUND(1);
            moby_set_state(obj, 2, -1);
            ctx->velocity = 0.0f;
            I(ctx->child, 0x78) = 0x8000DF2A;
            I(ctx->child, 0x98) = 0;
        }
        break;
    case 2:
        qcopy(&frame.delta, &moby->position);
        frame.delta.f[2] = ctx->target;
        if (fast_vec_dist(&moby->position, &frame.delta) > 0.14f) {
            math_step_value_toward_target(obj + 0x18, &ctx->velocity, frame.delta.f[2], 0.0019444445f, 0.0016666667f,
                          0.10000001f);
            ++ctx->counter;
        } else if (vec_distance_xy(&moby->position, (Vec4 *)g_hero.motion.pos) > 1.2f) {
            RELEASE();
            ctx->direction = 0;
            STOP_SOUND();
            RESET_CHILD();
        } else {
            if (ctx->counter > 0) {
                PlayMobySound(1, 0, obj);
                ctx->counter = 0;
            }
            RELEASE();
            STOP_SOUND();
        }
        if (math_fabs(F(obj, 0x18) - g_hero.motion.pos[2]) > 3.0f
            && g_hero.motion.pos[2] < F(obj, 0x18))
            moby_set_state(obj, 3, -1);
        break;
    case 3:
        if (F(obj, 0x18) > ctx->otherTarget) {
            if (IsPointInCuboid((Vec4 *)g_hero.motion.pos, ctx->trigger)) {
                if (F(obj, 0x18) - g_hero.motion.pos[2] < 1.8f && g_hero.motion.pos[2] < F(obj, 0x18))
                    break;
                math_spring_float_to_goal(obj + 0x18, &ctx->velocity, ctx->otherTarget, 0.02f, 0.3f, 0.10000001f);
                ++ctx->counter;
            } else {
                F(obj, 0x18) -= 0.08f;
                ++ctx->counter;
            }
        } else if (vec_distance_xy(&moby->position, (Vec4 *)g_hero.motion.pos) > 1.0f) {
            PlayMobySound(1, 0, obj);
            RELEASE();
            ctx->direction = 1;
            STOP_SOUND();
            RESET_CHILD();
            ctx->counter = 0;
        } else {
            RELEASE();
            STOP_SOUND();
        }
        break;
    }
    FastVecSub(&frame.delta, &moby->position, &frame.old);
    moby_ride_from_poses(ctx->transform, &frame.delta, &frame.rotation, obj + 0xF0);
    {
        char *child = ctx->child;
        qcopy(child + 0x10, &moby->position);
        F(child, 0x18) += 0.25f;
    }
    if (*(short *)(g_camera_l00_state.camera + 0x86) == 5) {
        frame.camera.f[0] = 246.85f;
        frame.camera.f[1] = 198.19f;
        frame.camera.f[2] = g_hero.motion.pos[2] + 1.5f;
        object_copy_vector_to_selected(&frame.camera);
        if (vec_distance_xy(g_camera_l00_state.camera + 0x30, &frame.camera) < 0.5f)
            cam_set_mode_state(1);
    }
}
