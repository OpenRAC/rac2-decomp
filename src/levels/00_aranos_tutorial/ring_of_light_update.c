#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RingOfVars {
    /* 0x00 */ u8 pad_00[0x200];
    /* 0x200 */ s32 unk_200;
    /* 0x204 */ s32 unk_204;
    /* 0x208 */ u8 pad_208[0x4];
    /* 0x20C */ s32 cuboid_index_20C;
    /* 0x210 */ f32 unk_210[4];
    /* 0x220 */ s32 cuboid_index_220;
    /* 0x224 */ s32 handle;
} RingOfVars;

/* -frac2-zero-ti-por: the clear of frame.offset stays por + sq at 0($sp).
 * -g: the nop pair before the div.s of the angle step.
 */

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union {
    Quad q;
    float f[4];
} Vec;


typedef struct {
    unsigned char pad[4];
    unsigned char active;
    unsigned char gap[0x13];
    char *object;
    unsigned char tail[0x54];
} SoundSlot;

extern SoundSlot g_sound_state[];
extern Vec g_hero_l00_position;
extern float FastCos(float);
extern float FastSin(float);
extern float IntToFloat(int);
extern void math_build_axis_angle_quat(void *, void *, float);
extern void vec_rotate_by_quaternion(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern int fast_dec_word_timer(int *);
extern int IsPointInCuboid(void *, int);
extern void gfx_draw_scrolling_rings(void *);
extern void gfx_add_draw_callback_first(void (*)(void *), void *);
extern int coll_test_point(void *, int, void *, float);
extern int snd_is_voice_playing_for_owner(void *, int);
extern int snd_start_in_slot(int, int, void *);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern float math_random_angle(void);
extern int math_random_int_below(int);
extern void vec_build_spherical_offset(void *, float, float, float);
/* The FP arguments travel in their own bank: declaring the last integer after them keeps its setup late. */
extern void *part_spawn_ground_effect(void *, int, int, int, int, void *, float, float, float, int);
extern void snd_stop_voice(int);

/* Moves a ring of light along its heading and resets it after a while, and sprays sparks when the player is close. */
void ring_of_light_update(Moby *obj) {
    struct {
        Vec offset, direction, rotated, position;
    } frame;
    RingOfVars *ctx = obj->pvars;
    char *p;
    int i, handle, sign;
    int particle_count;
    char *camera;
    SoundSlot *sound;
    float angle, step, size, yaw, pitch, speed;

    if ((unsigned char)obj->state == 0) {
        obj->position[2] += 1.5f;
        ctx->unk_200 = 0;
        qcopy(ctx->unk_210, obj->position);
        ctx->unk_204 = 0;
        frame.offset.q = 0;
        frame.offset.f[3] = 1.0f;
        frame.offset.f[2] = 3.0f;
        frame.direction.f[0] = FastCos(obj->rot[2]);
        frame.direction.f[1] = FastSin(obj->rot[2]);
        angle = 0.0f;
        frame.direction.f[3] = 1.0f;
        frame.direction.f[2] = angle;
        step = 6.283186f / (IntToFloat(9) - 1.0f);
        p = ctx;
        i = 8;
        do {
            math_build_axis_angle_quat(&frame.rotated, &frame.direction, angle);
            angle += step;
            --i;
            vec_rotate_by_quaternion(p, &frame.offset, &frame.rotated);
            FastVecAdd(p, p, obj->position);
            *(float *)(p + 0xC) = 0.6f;
            p += 0x10;
        } while (i >= 0);
        obj->state = 1;
    }
    if ((unsigned char)obj->state == 1 && fast_dec_word_timer((int *)((char *)ctx + 0x208))) {
        obj->state = 2;
    }
    if ((unsigned char)obj->state == 2) {
        frame.offset.f[0] = FastCos(obj->rot[2]) * 0.083333336f;
        frame.offset.f[1] = FastSin(obj->rot[2]) * 0.083333336f;
        frame.offset.f[2] = 0.0f;
        FastVecAdd(obj->position, &frame.offset, obj->position);
        if (++ctx->unk_204 > 0x207) {
            ctx->unk_204 = 0;
            qcopy(obj->position, ctx->unk_210);
        }
        if (IsPointInCuboid(&(*(Vec *)&g_hero.motion), ctx->cuboid_index_220)) {
            gfx_add_draw_callback_first(gfx_draw_scrolling_rings, obj);
        }
    }
    camera = (char *)&(*(Vec *)&g_hero.motion);
    if (IsPointInCuboid(camera, ctx->cuboid_index_20C)) {
        qcopy(&frame.offset, &(*(Vec *)&g_hero.motion));
        frame.offset.f[2] += 0.75f;
        camera -= 0x80;
        if (coll_test_point(&frame.offset, 2, *(char **)(camera + 0x2290), 0.5f)) {
            if (!snd_is_voice_playing_for_owner(g_hero.moby, ctx->handle)) {
                ctx->handle = snd_start_in_slot(0x18, 4, g_hero.moby);
            }
            qcopy(&frame.position, &g_hero_l00_position);
            particle_count = 0;
            do {
                size = math_random_float_range(1.0f, 2.0f);
                sign = math_random_int_below(2);
                if (!sign) {
                    sign = sign - 1;
                }
                yaw = math_random_angle();
                pitch = math_random_float_range(0.3490659f, 1.5358898639678955f);
                speed = math_random_float_range(0.05f, 0.1f);
                vec_build_spherical_offset(&frame.direction, speed, yaw, pitch);
                qcopy(&frame.rotated, &frame.position);
                frame.position.f[0] += math_random_signed_float_range(0.0f, 0.15f);
                --particle_count;
                frame.position.f[1] += math_random_signed_float_range(0.0f, 0.15f);
                frame.position.f[2] += math_random_signed_float_range(0.0f, 0.15f);
                part_spawn_ground_effect(&frame.position, 15, 0xFF400000, 0, sign, &frame.direction, size * 0.1f, size, 0.006f, 0);
                part_spawn_ground_effect(&frame.position, 15, 0x3F7F7F7F, 1, -sign, &frame.direction, size * 0.04f, size * 0.4f, 0.006f, 0);
            } while (particle_count >= 0);
            return;
        }
        /* Stop the sound if it is still the player's. Written out on each path: jump2 merges their tails. */
        handle = ctx->handle;
        if (handle != -1) {
            sound = &g_sound_state[handle];
            if (sound[1].object == *(char **)(camera + 0x2290) && sound[1].active) {
                snd_stop_voice(handle);
            }
        }
        ctx->handle = -1;
    } else {
        handle = ctx->handle;
        if (handle != -1) {
            sound = &g_sound_state[handle];
            if (sound[1].object == *(char **)(camera + 0x2210) && sound[1].active) {
                snd_stop_voice(handle);
            }
        }
        ctx->handle = -1;
    }
}
