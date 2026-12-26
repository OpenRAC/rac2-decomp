#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SmolgFollowerVars {
    /* 0x00 */ u8 pad_00[0x3E];
    /* 0x3E */ u16 unk_3E;
    /* 0x40 */ u8 pad_40[0x4C];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ u8 pad_94[0x4];
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ s32 sound;
} SmolgFollowerVars;

extern u8 *part_l17_spawn_fading(f32, s32, s32, s32);
extern f32 g_effect_spawner_seconds __attribute__((sda));
extern void moby_set_state(void *, s32, s32);
extern void *moby_get_hit(void *, s32, s32);
extern void part_explode_object_into_pieces(void *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern char *SpawnExplosion(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void DeleteMoby(void *);
extern s32 g_hit_burst_piece_param __attribute__((sda));
extern s32 g_hit_burst_piece_table_c __attribute__((sda));
extern s32 g_hit_burst_piece_table_b __attribute__((sda));
extern s32 g_hit_burst_piece_table_a __attribute__((sda));

/* Sets the object's stage up: the first stage asks the level's own spawner for a child and
   gives up its handle, the second one only releases the handle. */
void hit_l17_burst_update_pal(s32 obj)
{
    u8 stage = *(u8 *)(obj + 0x20);

    switch (stage) {
    case 0:
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (moby_get_hit(obj, 0x4010001, 0) != 0) {
            moby_set_state(obj, 2, -1);
            *(u8 *)(obj + 0xA8) = 0xFF;
        }
        break;
    case 2:
        part_explode_object_into_pieces(obj, &g_hit_burst_piece_table_c, &g_hit_burst_piece_table_b, &g_hit_burst_piece_table_a,
                          0xFFFF, 0, g_hit_burst_piece_param, 0, 0xFFFF, 0xFF, 0);
        SpawnExplosion(obj + 0x10, 0, 12, 10, 10, 10, 0, 0,
                      *(f32 *)(obj + 0x2C) * 10.0f, 20.0f, 1, 0, 0, 0);
        DeleteMoby(obj);
        break;
    }
}

typedef int Quad __attribute__((mode(TI)));
typedef struct {
    char pad[0x74];
    unsigned char active;
    char pad75[0x13];
    void *owner;
} SoundAnchor;
extern unsigned char g_sound_state[];
extern char *g_moby_l17_pool;
extern float FastCos(float);
extern float FastSin(float);
extern float math_fabs(float);
extern char *moby_get_private_value_2(void *);
extern int moby_transform_point_and_rotation_by_parent(void *, void *, void *, void *, void *, void *);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, void *);

/* Steers toward the linked object and maintains its movement sound. */
void follower_l17_update_pal(Moby *obj)
{
    float stage[4] __attribute__((aligned(16)));
    float target[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    SmolgFollowerVars *state = obj->pvars;

    if (!obj->state) {
        state->sound = -1;
        obj->state = 1;
    }
    state->unk_8C |= 4;
    state->unk_3E |= 8;
    stage[0] = FastCos(obj->rot[2]) * (0.080000006f);
    stage[1] = FastSin(obj->rot[2]) * (0.080000006f);
    stage[2] = 0;
    mat_combine_and_store((char *)state + 0x50, stage, obj->rot, obj->rot);

    if (state->unk_90 == -1 ||
        !moby_get_private_value_2(g_moby_l17_pool + (state->unk_90 << 8))) {
        state->unk_9C = state->unk_98 * (0.020000001f);
    } else {
        moby_transform_point_and_rotation_by_parent(obj, g_moby_l17_pool + (state->unk_90 << 8),
                      obj->position, obj->rot, target, dir);
        target[2] = 0;
        FastVecSub(delta, target, obj->position);
        *(Quad *)target = *(Quad *)delta;
        dir[0] = FastCos(obj->rot[2]);
        dir[1] = FastSin(obj->rot[2]);
        dir[2] = 0;
        state->unk_9C = FastVecDot(target, dir);
    }
    stage[0] = FastCos(obj->rot[2]) * state->unk_9C;
    stage[1] = FastSin(obj->rot[2]) * state->unk_9C;
    stage[2] = 0;
    mat_combine_and_store((char *)state + 0x50, stage, obj->rot, obj->rot);
    obj->anim_speed = state->unk_9C * 12.499999f;

    if (math_fabs(obj->anim_speed) < 0.1f) {
        if (state->sound != -1) {
            SoundAnchor *effect = (SoundAnchor *)(g_sound_state + state->sound * 0x70);
            if (effect->owner == obj && effect->active)
                snd_stop_voice(state->sound);
        }
        state->sound = -1;
    } else {
        SoundAnchor *effect = (SoundAnchor *)(g_sound_state + state->sound * 0x70);
        if (effect->owner != obj || !effect->active)
            state->sound = PlayMobySound(0, 4, obj);
    }
}
