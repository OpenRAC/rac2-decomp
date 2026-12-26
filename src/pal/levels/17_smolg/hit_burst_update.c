#include "common.h"
#include "pal_units.h"
#include "pvars/smolg_follower.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/particles.h"

extern u8 *part_l17_spawn_fading(f32, s32, s32, s32);
extern f32 g_effect_spawner_seconds __attribute__((sda));
extern char *SpawnExplosion(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern s32 g_hit_burst_piece_param __attribute__((sda));
extern s32 g_hit_burst_piece_table_c __attribute__((sda));
extern s32 g_hit_burst_piece_table_b __attribute__((sda));
extern s32 g_hit_burst_piece_table_a __attribute__((sda));

/* Sets the object's stage up: the first stage asks the level's own spawner for a child and
   gives up its handle, the second one only releases the handle. */
void hit_l17_burst_update_pal(Moby *obj)
{
    u8 stage = obj->state;

    switch (stage) {
    case 0:
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (moby_get_hit(obj, 0x4010001, 0) != 0) {
            moby_set_state(obj, 2, -1);
            obj->hit_slot = 0xFF;
        }
        break;
    case 2:
        part_explode_object_into_pieces(obj, &g_hit_burst_piece_table_c, &g_hit_burst_piece_table_b, &g_hit_burst_piece_table_a,
                          0xFFFF, 0, g_hit_burst_piece_param, 0, 0xFFFF, 0xFF, 0);
        SpawnExplosion((int)obj->position, 0, 12, 10, 10, 10, 0, 0,
                      obj->scale * 10.0f, 20.0f, 1, 0, 0, 0);
        DeleteMoby(obj);
        break;
    }
}

extern char *g_moby_l17_pool;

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
    state->ride.flags |= 4;
    state->info.unk_1E |= 8;
    stage[0] = FastCos(obj->rot[2]) * (0.080000006f);
    stage[1] = FastSin(obj->rot[2]) * (0.080000006f);
    stage[2] = 0;
    moby_ride_from_poses(&state->ride, stage, obj->rot, obj->rot);

    if (state->linked_moby == -1 ||
        !moby_get_ride(g_moby_l17_pool + (state->linked_moby << 8))) {
        state->step = state->speed * (0.020000001f);
    } else {
        moby_transform_point_and_rotation_by_parent(obj, g_moby_l17_pool + (state->linked_moby << 8),
                      obj->position, obj->rot, target, dir);
        target[2] = 0;
        FastVecSub(delta, target, obj->position);
        vec_copy(target, delta);
        dir[0] = FastCos(obj->rot[2]);
        dir[1] = FastSin(obj->rot[2]);
        dir[2] = 0;
        state->step = FastVecDot(target, dir);
    }
    stage[0] = FastCos(obj->rot[2]) * state->step;
    stage[1] = FastSin(obj->rot[2]) * state->step;
    stage[2] = 0;
    moby_ride_from_poses(&state->ride, stage, obj->rot, obj->rot);
    obj->anim_speed = state->step * PAL_TO_USA_SPEED(14.999999f);

    if (math_fabs(obj->anim_speed) < 0.1f) {
        if (state->sound != -1) {
            VoicePoolRow *effect = VOICE_ROW(state->sound);
            if (effect->voice.moby == obj && effect->voice.state)
                snd_stop_voice(state->sound);
        }
        state->sound = -1;
    } else {
        VoicePoolRow *effect = VOICE_ROW(state->sound);
        if (effect->voice.moby != obj || !effect->voice.state)
            state->sound = PlayMobySound(0, 4, obj);
    }
}
