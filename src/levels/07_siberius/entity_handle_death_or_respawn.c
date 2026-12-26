#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SiberiusEntityHandleVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x62];
    /* 0x88 */ s16 unk_88;
    /* 0x8A */ u8 pad_8A[0x190];
    /* 0x21A */ u16 lives_left;
    /* 0x21C */ u8 pad_21C[0x44];
    /* 0x260 */ s32 platform;
    /* 0x264 */ s32 slot;
} SiberiusEntityHandleVars;


extern void SetDeathBits(void *, int, int);
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_set_length_xy(void *, void *, float);
extern void *SpawnExplosion(void *, s32, s32, s32, s32, s32, s32, s32, float, float, s32, s32, s32, s32);
extern int moby_transform_point_by_attachment(void *, void *, void *, void *);
extern void part_spawn_masked_debris(void *, int, void *, float, float, float, float, int);
extern void moby_set_state(u8 *, int, int);
extern void DeleteMoby(void *);
extern SoundVoices g_sound_state;
extern float g_death_explosion_scale __attribute__((sda));

/* Handles the entity's death: stops its sound, spawns an explosion and flying pickups, then
   respawns it with one life fewer or removes it. */
void entity_handle_death_or_respawn(Moby *obj) {
    SiberiusEntityHandleVars *vars = obj->pvars;
    int slot;
    VoicePoolRow *rec;
    u8 *pos;
    u8 *platform;
    union { VecQuad q; f32 f[4]; } burst_pos;
    f32 impulse[4] __attribute__((aligned(16)));
    f32 carry[4] __attribute__((aligned(16)));
    int lives_left;

    if (((u8 *)vars)[0x2E] != 2) {
        SetDeathBits(obj, 0, 1);
    }
    slot = vars->slot;
    if (slot != -1) {
        rec = VOICE_ROW(slot);
        if ((u8 *)rec->voice.moby == obj && rec->voice.state != VOICE_FREE) {
            snd_stop_voice(slot);
        }
    }
    vars->slot = -1;
    PlayMobySound(0, 0, obj);
    pos = obj->position;
    burst_pos.q = 0;
    burst_pos.f[2] = 0.5f;
    FastVecAdd(&burst_pos, &burst_pos, pos);
    SpawnExplosion(&burst_pos, 0, 0, 0, 0, 0x14, 0x2D, 1, g_death_explosion_scale, 20.0f, 1, 0, 0, vars->platform);
    FastVecSub(impulse, pos, g_hero.motion.pos);
    impulse[2] = 0.0f;
    vec_set_length_xy(impulse, impulse, 0.06666667f);
    platform = (u8 *)vars->platform;
    if (platform != 0) {
        moby_transform_point_by_attachment(obj, platform, pos, carry);
        FastVecAdd(impulse, impulse, carry);
    }
    part_spawn_masked_debris(obj, 3, impulse, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    lives_left = vars->lives_left - 1;
    vars->lives_left = lives_left;
    if ((s16)lives_left != -1) {
        vars->unk_88 = 0;
        obj->collision = 0;
        obj->flags = (obj->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby_set_state(obj, 8, 4);
        ((u8 *)vars)[0x2E] = 1;
        vars->unk_20 = vars->unk_24;
    } else {
        DeleteMoby(obj);
    }
}
