#include "common.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/particles.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "globals/camera_position_data.h"
typedef struct { float progress[3]; u8 gap4C[4]; float rate[3]; } MissileTiming;
/* Measured interpolation/sound prefix; the complete allocation extent is unknown. */
typedef struct {
    Vec4 point[4]; MissileTiming timing; u8 gap5C[12]; int sound;
} MissileState;
extern CameraSystem g_camera_l16 NOT_SDA;
extern int g_current_game_mode_l16;
extern CollisionHit g_collision_hit_l16 NOT_SDA;
extern float g_snivelak_shot_angles[3] __attribute__((sda));
extern float g_snivelak_shot_times[3] __attribute__((sda));
extern float g_snivelak_missile_progress_limit __attribute__((sda));
extern void snivelak_emit_smoke_sparks(u8 *);
extern void *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, void *, float);
/* Preserve the order and widths in each EE argument register bank. */
extern int coll_sweep_from_object(void *, void *, float, int, float, float, int, int, int);

/* The sound handle indexes 0x70-byte resident records. The sound owner and
 * active byte are checked before stopping a handle that may have been reused. */
/* Updates the boss's homing missile: it flies along a curved path, then explodes when it hits something or is shot. */
void snivelak_missile_update(Moby *moby)
{
    MissileState *state = moby->pvars;
    float oldPosition[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    int handle, i;
    MissileTiming *timing;
    float *rate;
    Vec4 *segmentEnd;
    switch (moby->state) {
    case 0: {
        VoicePoolRow *rec = VOICE_ROW(state->sound);
        if ((u8 *)rec->voice.moby != moby || !rec->voice.state)
            state->sound = PlayMobySound(0, 4, moby);
        qcopy(oldPosition, moby->position);
        qcopy(moby->position, state->point);
        timing = &state->timing;
        rate = state->timing.rate;
        segmentEnd = &state->point[1];
        for (i = 0; i < 3; i++) {
            if (i == 0 || timing->progress[i-1] > g_snivelak_missile_progress_limit) {
                math_step_value_toward_target(&timing->progress[i],
                    &rate[i], 1.0f,
                    g_snivelak_shot_angles[i] * PER_SEC_SQ(1),
                    g_snivelak_shot_angles[i] * PER_SEC_SQ(1),
                    g_snivelak_shot_times[i] * PER_SEC(1));
                if (i == 2 && state->timing.progress[1] > 0.95f && moby->next_seq)
                    anim_start_blended(moby, 0, 0, 20);
            }
            FastVecSub(delta, &segmentEnd[i], &state->point[i]);
            FastVecScale(delta, delta, timing->progress[i]);
            FastVecAdd(moby->position, moby->position, delta);
        }
        StepAngleTowardTarget(&moby->rot[2], 0,
            fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                g_hero.motion.pos[1] - moby->position[1]), PER_SEC(DEG(720)));
        snivelak_emit_smoke_sparks(moby);
        if (moby_get_hit(moby, 0x10000, 0) || g_current_game_mode_l16 == 2) {
            PlayMobySound(2, 0, moby);
            handle = state->sound;
            if (handle != -1) {
                VoicePoolRow *rec = VOICE_ROW(handle);
                if ((u8 *)rec->voice.moby == moby && rec->voice.state) snd_stop_voice(handle);
            }
            state->sound = -1;
            for (i = 0; i < 3; i++) {
                switch (i) {
                case 0: FastVecScale(velocity, moby->rot_rows[1], 0.15f); break;
                case 1: FastVecScale(velocity, moby->rot_rows[1], -0.15f); break;
                case 2: FastVecScale(velocity, moby->rot_rows[2], PER_SEC(6)); break;
                default: qzero(velocity); break;
                }
                cam_moby_create(moby, 1, moby->oclass, i,
                    moby->position, moby->rot, velocity, 255, math_random_signed_float_range(90.0f, 180.0f), math_random_float_range(5.0f, 15.0f));
            }
            SpawnExplosion(moby->position, 1.0f, 0, 0, 0, 0, 20, 45, 1, 1, 0, 0, 0, 20.0f);
            DeleteMoby(moby);
        } else {
            if (state->timing.progress[2] >= 1.0f) moby_set_state(moby, 1, -1);
            if (CollLine(oldPosition, moby->position, 0, moby, 0)) {
                if ((u8 *)g_collision_hit_l16.moby &&
                    (*(short *)((u8 *)g_collision_hit_l16.moby + 0xaa) == 0xf78 ||
                     *(short *)((u8 *)g_collision_hit_l16.moby + 0xaa) == 0x7e8)) return;
            } else {
                if (!(state->timing.progress[1] >= 0.9f)) return;
                if (!coll_test_point(moby->position, 0, moby, 1.5f)) return;
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    case 1: {
        VoicePoolRow *rec;
        handle = state->sound;
        if (handle != -1) {
            rec = VOICE_ROW(handle);
            if ((u8 *)rec->voice.moby == moby && rec->voice.state) snd_stop_voice(handle);
        }
        state->sound = -1;
        PlayMobySound(1, 0, moby);
        FastVecSub(oldPosition, g_camera_l16.pos, moby->position);
        vec_scale_to_length(oldPosition, oldPosition, 1.0f);
        part_spawn_blast_effect_moby(moby, moby->position, oldPosition, 0.0f);
        coll_sweep_from_object(moby, moby->position, 2.0f, 0x10001, 5.0f, 1.0f, 0, 1, 0);
        DeleteMoby(moby);
        break;
    }
    }
}
