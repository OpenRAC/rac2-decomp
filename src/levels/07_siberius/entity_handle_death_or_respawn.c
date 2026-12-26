#include "common.h"
#include "units.h"
#include "pvars/siberius_group_entity.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/math.h"

extern void *SpawnExplosion(void *, float, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, float);
extern void part_spawn_masked_debris(void *, int, void *, float, float, float, float, int);
extern float g_death_explosion_scale __attribute__((sda));

/* Handles the entity's death: stops its sound, spawns an explosion and flying pickups, then
   respawns it with one life fewer or removes it. */
void entity_handle_death_or_respawn(Moby *obj) {
    SiberiusGroupEntityVars *vars = obj->pvars;
    int slot;
    VoicePoolRow *rec;
    u8 *pos;
    u8 *platform;
    union { VecQuad q; f32 f[4]; } burst_pos;
    f32 impulse[4] __attribute__((aligned(16)));
    f32 carry[4] __attribute__((aligned(16)));
    int lives_left;

    if (vars->info.morph != 2) {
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
    SpawnExplosion(&burst_pos, g_death_explosion_scale, 0, 0, 0, 0, 0x14, 0x2D, 1, 1, 0, 0, (s32)vars->platform, 20.0f);
    FastVecSub(impulse, pos, g_hero.motion.pos);
    impulse[2] = 0.0f;
    vec_set_length_xy(impulse, impulse, PER_SEC(4));
    platform = (u8 *)(s32)vars->platform;
    if (platform != 0) {
        moby_transform_point_by_attachment(obj, platform, pos, carry);
        FastVecAdd(impulse, impulse, carry);
    }
    part_spawn_masked_debris(obj, 3, impulse, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    lives_left = vars->lives_left - 1;
    vars->lives_left = lives_left;
    if ((s16)lives_left != -1) {
        vars->reaction.flags = 0;
        obj->collision = 0;
        obj->flags = (obj->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby_set_state(obj, 8, 4);
        vars->info.morph = 1;
        vars->info.health = vars->info.max_health;
    } else {
        DeleteMoby(obj);
    }
}
