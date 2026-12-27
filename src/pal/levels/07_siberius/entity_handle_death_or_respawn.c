#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/siberius_group_entity.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern void SetDeathBits_pal(void *, int, int);
extern void *SpawnExplosion_pal(void *, s32, s32, s32, s32, s32, s32, s32, float, float, s32, s32, s32, s32);
extern void part_spawn_masked_debris_pal(void *, int, void *, float, float, float, float, int);
extern float g_death_explosion_scale __attribute__((sda));

/* Handles a group member being killed: stops its sound, spawns an explosion and debris, and either respawns it or removes it (PAL: 50 Hz timings). */
void entity_handle_death_or_respawn_pal(Moby *obj) {
    SiberiusGroupEntityVars *vars = obj->pvars;
    int slot;
    VoicePoolRow *rec;
    u8 *moby_pos;
    u8 *parent;
    union { VecQuad q; f32 f[4]; } explosion_pos;
    f32 impulse[4] __attribute__((aligned(16)));
    f32 carry[4] __attribute__((aligned(16)));
    int count;

    if (vars->info.morph != 2) {
        SetDeathBits_pal(obj, 0, 1);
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
    moby_pos = obj->position;
    explosion_pos.q = 0;
    explosion_pos.f[2] = 0.5f;
    FastVecAdd(&explosion_pos, &explosion_pos, moby_pos);
    SpawnExplosion_pal(&explosion_pos, 0, 0, 0, 0, 0x14, 0x2D, 1, g_death_explosion_scale, 20.0f, 1, 0, 0, (s32)vars->platform);
    FastVecSub(impulse, moby_pos, g_hero.motion.pos);
    impulse[2] = 0.0f;
    vec_set_length_xy(impulse, impulse, PAL_SPEED(PER_SEC(4)));
    parent = (u8 *)(s32)vars->platform;
    if (parent != 0) {
        moby_transform_point_by_attachment(obj, parent, moby_pos, carry);
        FastVecAdd(impulse, impulse, carry);
    }
    part_spawn_masked_debris_pal(obj, 3, impulse, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    count = vars->lives_left - 1;
    vars->lives_left = count;
    if ((s16)count != -1) {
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

extern void *part_spawn_hero_relative(void *, void *, int, float, unsigned char, unsigned char, int);
extern float g_particle_pair_height __attribute__((sda));
extern float g_particle_pair_speed __attribute__((sda));
extern float g_particle_pair_lift_speed[] __attribute__((sda));
extern int g_particle_pair_value_range[] __attribute__((sda));
extern float g_particle_pair_scale_range[] __attribute__((sda));
extern int g_particle_pair_kind __attribute__((sda));

/* Emit two particles at opposite local offsets, including platform motion. */
void entity_spawn_particle_pair_pal(Moby *moby)
{
    float carryDelta[4] __attribute__((aligned(16)));
    float angles[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    SiberiusGroupEntityVars *state = moby->pvars;
    int side;

    qzero_nc(angles);
    if (state->platform) {
        moby_transform_point_and_rotation_by_parent(moby, state->platform, moby->position, angles, carryDelta, angles);
        FastVecSub(carryDelta, carryDelta, moby->position);
    } else {
        qzero_nc(carryDelta);
    }
    for (side = 0; side < 2; side++) {
        int randomValue, randomByte;
        float scale;

        qzero_nc(position);
        position[2] = g_particle_pair_height;
        if (!side)
            position[2] = -position[2];
        vec_random_direction(velocity, g_particle_pair_speed * (0.020000001f),
                      g_particle_pair_lift_speed[0] * (0.020000001f));
        FastVecAdd(velocity, velocity, carryDelta);
        randomValue = PAL_FRAMES(math_random_int_range(g_particle_pair_value_range[0], g_particle_pair_value_range[1]));
        matrix_mul_vec3(position, position, moby->rot_rows);
        randomValue = (unsigned char)randomValue;
        FastVecAdd(position, position, moby->position);
        scale = math_random_float_range(g_particle_pair_scale_range[0], g_particle_pair_scale_range[1]);
        randomByte = math_random_int_below(255);
        part_spawn_hero_relative(position, velocity, g_particle_pair_kind, scale, randomValue, (unsigned char)randomByte, 0);
    }
}
