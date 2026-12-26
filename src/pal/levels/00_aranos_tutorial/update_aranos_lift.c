/* UpdateAranosLift_pal, the PAL copy of UpdateAranosLift: the same C, where rename anim_start_blended becomes anim_start_blended_pal. */
#include "common.h"
#include "pal_units.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/math.h"


typedef struct LiftContext LiftContext;
typedef struct { char pad[0x10]; int animation; } LiftModel;
typedef struct LiftObject {
    char pad00[0x10];
    Vec4 position;
    unsigned char state, pad21[3];
    LiftModel *model;
    char pad28[8];
    unsigned char group, childMode;
    unsigned short identifier;
    char pad34[4];
    long long parameter;
    char pad40[3];
    unsigned char animation;
    char pad44[0x24];
    LiftContext *context;
    char pad6C[0xC];
    unsigned int color;
    char pad7C[0x1C];
    int animationData;
    char pad9C[0x54];
    Vec4 rotation;
} LiftObject;
struct LiftContext {
    char pad00[0x5C];
    int flags;
    Vec4 home;
    char pad70[0x10];
    int active, frames, sound;
    float otherHeight;
    int direction;
    float upperHeight, lowerHeight;
    LiftObject *child;
    float phase, rate;
    unsigned int blockFlag;
};

extern unsigned char g_sound_state[];
extern void anim_start_blended_pal(void *, int, int, int);

typedef struct {
    unsigned char pad00[0x74];
    unsigned char active;
    unsigned char pad75[0x13];
    LiftObject *owner;
} LiftSound;

#define STOP_SOUND() { \
    handle = ctx->sound; \
    if (handle != -1) { \
        LiftSound *sound = (LiftSound *)(handle * 0x70 + (int)g_sound_state); \
        if (sound->owner == obj && sound->active) snd_stop_voice(handle); \
    } \
    ctx->sound = -1; \
}
#define START_SOUND() \
    if (!snd_is_voice_playing_for_owner(obj, ctx->sound)) ctx->sound = PlayMobySound(0, 4, obj)
#define SET_ACTIVE(s) \
    moby_set_state(obj, s, -1); \
    if (obj->animation != 2) anim_start_blended_pal(obj, 2, 0, 5); \
    ctx->child->color = 0x8000DF2A; \
    snd_play_from_class_bank(0, 0, obj, 0x8A1); \
    ctx->child->animationData = 0

/* Moves the lift between its two heights and updates its child and looping sound. */
void UpdateAranosLift_pal(LiftObject *obj) {
    struct { Vec4 old, rotation, delta; } frame;
    LiftContext *ctx = obj->context;
    LiftObject *child;
    int value, handle;
    unsigned int brightness, color;

    qcopy(&frame.old, &obj->position);
    qcopy(&frame.rotation, &obj->rotation);
    switch (obj->state) {
    case 0: {
        LiftObject *child;

        ctx->flags |= 1;
        qcopy(&ctx->home, &obj->position);
        obj->state = 1;
        if (!ctx->direction) {
            ctx->upperHeight = ctx->home.f[2];
            ctx->lowerHeight = ctx->otherHeight;
            ctx->active = 0;
        } else {
            ctx->active = 1;
            ctx->upperHeight = ctx->otherHeight;
            ctx->lowerHeight = ctx->home.f[2];
        }
        ctx->frames = 0;
        ctx->sound = -1;
        ctx->child = CreateMoby(0xC16);
        if (!ctx->child) {
            DeleteMoby(obj);
            return;
        }
        ctx->child->group = obj->group;
        ctx->child->identifier = obj->identifier;
        ctx->child->childMode = 1;
        ctx->child->parameter = obj->parameter;
        child = ctx->child;
        qcopy(&child->position, &obj->position);
        child->position.f[2] += 0.15f;
        refresh_moby_spatial_bounds(ctx->child);
        if (obj->animation != 2) anim_start_blended_pal(obj, 2, 0, 0);
        ctx->phase = math_random_angle();
        break;
    }
    case 1:
        ctx->phase = FastAddRotations(ctx->phase, PAL_SPEED(PER_SEC(DEG(360))));
        value = FloatToInt((FastSin(ctx->phase) * 4.0f - 3.0f) * 208.0f);
        if (value > 208) value = 208;
        else if (value < 80) value = 80;
        brightness = (value << 8) | 0x80000000;
        color = (value << 16) | brightness;
        ctx->child->color = color | value;
        if (vec_distance_xy(&obj->position, g_hero.motion.pos) < 6.0f && obj->animation == 2)
            anim_start_blended_pal(obj, 1, 0, 5);
        if (hero_is_current_selected_id((int)ctx->child)) {
            if (!ctx->active) {
                moby_set_state(obj, 3, -1);
                if (obj->animation != 2) anim_start_blended_pal(obj, 2, 0, 5);
                ctx->child->animationData = 0;
                ctx->child->color = 0x8000DF2A;
                snd_play_from_class_bank(0, 0, obj, 0x8A1);
                START_SOUND();
            } else {
                SET_ACTIVE(2);
                START_SOUND();
            }
        }
        if (math_fabs(obj->position.f[2] - g_hero.motion.pos[2]) > 14.0f &&
            !ctx->active && g_hero.motion.pos[2] < obj->position.f[2]) {
            START_SOUND();
            SET_ACTIVE(3);
        } else if (math_fabs(obj->position.f[2] - g_hero.motion.pos[2]) > 6.0f &&
                   ctx->active == 1 && obj->position.f[2] < g_hero.motion.pos[2]) {
            START_SOUND();
            SET_ACTIVE(2);
        }
        break;
    case 2:
        qcopy(&frame.delta, &obj->position);
        frame.delta.f[2] = ctx->upperHeight;
        if (fast_vec_dist(&obj->position, &frame.delta) > 0.14f) {
            math_spring_float_to_goal(&obj->position.f[2], &ctx->rate, frame.delta.f[2],
                          0.02f, 0.3f, 0.120000005f);
            ++ctx->frames;
        } else {
            if (vec_distance_xy(&obj->position, g_hero.motion.pos) > 1.2f) {
                ctx->active = 0;
                STOP_SOUND();
                moby_set_state(obj, 1, -1);
                if (obj->animation != 1) anim_start_blended_pal(obj, 1, 0, 5);
                ctx->child->color = 0x808C8C8C;
                ctx->child->animationData = ctx->child->model->animation;
            } else {
                if (ctx->frames > 0) {
                    PlayMobySound(1, 0, obj);
                    ctx->frames = 0;
                }
                STOP_SOUND();
                if (obj->animation != 1) anim_start_blended_pal(obj, 1, 0, 5);
            }
        }
        break;
    case 3: {
        float height = obj->position.f[2];

        if (ctx->lowerHeight < height) {
            if (height - g_hero.motion.pos[2] < 1.8f && g_hero.motion.pos[2] < height) {
                if (IsPointInCuboid(g_hero.motion.pos, ctx->blockFlag)) break;
                math_spring_float_to_goal(&obj->position.f[2], &ctx->rate, ctx->lowerHeight,
                              0.02f, 0.3f, 0.120000005f);
                ++ctx->frames;
            } else {
                math_spring_float_to_goal(&obj->position.f[2], &ctx->rate, ctx->lowerHeight,
                              PAL_ACCEL(PER_SEC_SQ(6)), PAL_ACCEL(0.0033333334f), 0.120000005f);
                ++ctx->frames;
            }
            break;
        }
        if (vec_distance_xy(&obj->position, g_hero.motion.pos) > 1.2f) {
            ctx->active = 1;
            STOP_SOUND();
            moby_set_state(obj, 1, -1);
            if (obj->animation != 1) anim_start_blended_pal(obj, 1, 0, 5);
            ctx->child->color = 0x808C8C8C;
            ctx->child->animationData = ctx->child->model->animation;
        } else {
            if (ctx->frames > 0) {
                PlayMobySound(1, 0, obj);
                ctx->frames = 0;
            }
            STOP_SOUND();
            if (obj->animation != 1) anim_start_blended_pal(obj, 1, 0, 5);
        }
        break;
    }
    }
    FastVecSub(&frame.delta, &obj->position, &frame.old);
    moby_ride_from_poses((char *)ctx + 0x20, &frame.delta, &frame.rotation, &obj->rotation);
    child = ctx->child;
    qcopy(&child->position, &obj->position);
    child->position.f[2] += 0.2f;
}
