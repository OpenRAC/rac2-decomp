#include "common.h"
#include "structs/collision.h"
#include "structs/level_chunks.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/hero.h"
#include "structs/camera.h"
/* UpdateCountdownExplosive_pal, the PAL copy of UpdateCountdownExplosive: the same C at 50 Hz, where
   pushable_moby_update becomes pushable_moby_update_pal, SpawnExplosion becomes SpawnExplosion_pal
   and grab_target_update_highlight becomes grab_target_update_highlight_pal. */
#include "pvars/countdown_explosive.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern LevelChunks g_level_chunks_l02 NOT_SDA;
extern CollisionHit g_collision_hit_l02 NOT_SDA;
extern CameraSystem g_camera_l02;
extern u16 g_moby_link_id NOT_SDA;
extern int g_actor_stop_flag __attribute__((sda));
/* One table: [0] is a bare small symbol ($gp), [1] and [2] are symbol + offset: two-word tied absolute loads. */
extern int g_platform_pulse_colors[] __attribute__((sda));
extern float g_explosion_scale __attribute__((sda));
extern void pushable_moby_update_pal(char *, void *, int, float, float, float), platform_respawn_timed(char *), grab_target_update_highlight_pal(char *);
extern int coll_sweep_from_object(void *, float, float *, int, float, float, int, int, int);
/* Full constructor: (self + 0x10), seven register words, four stack words, and two FP inputs. */
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, int, int, int, int, float, float);
/* Drives the timed platform through activation, falling, detonation and respawn. */
void UpdateCountdownExplosive_pal(Moby *self) {
    Vec4 point;
    CountdownExplosiveVars *state;
    float shake, radius;
    int timer, hits, i, old;
    if (g_level_chunks_l02.current) return;
    state = self->pvars;
    switch (((u8 *)self)[0x20]) {
    case 0:
        ((u8 *)self)[0x30] = 0xFF; self->flags |= 0x1000;
        state->talk_distance = 2.75f; state->radius = 0.333f;
        state->unk_70 |= 6; ((u8 *)self)[0x20] = 1;
        *(float *)((char *)self + 0x18) = coll_probe_ground_height_below((self->position), 0, 0.5f) + 0.7f;
        if ((char *)g_collision_hit_l02.moby) state->fuse_time = 14.5f;
        else state->fuse_time = 10.0f;
        qcopy(state->target_position,self->position);
        break;
    case 1:
        pushable_moby_update_pal(self, (char *)state + 0x50, -1, 0.5f, 0.5f, 0.1f);
        if (g_actor_stop_flag) { g_actor_stop_flag = 0; moby_set_state(self, 5, -1); break; }
        if (g_hero.lock_moby != self) break;
        g_moby_link_id = 0xFFFF; moby_set_state(self, 2, -1);
        state->timer = FloatToInt((state->unk_C0 * 300.0f + 2.0f) * 0.16666667f);
        break;
    case 2:
        if (flag_set_first_pending(self)) state->is_lit = 0;
        pushable_moby_update_pal(self, (char *)state + 0x50, -1, 0.5f, 0.5f, 0.1f);
        if (state->cuboid_index != -1 && g_hero.lock_moby == self) grab_target_update_highlight_pal(self);
        timer = state->timer;
        if (timer % 50 == 8 || (timer < 100 && timer % 25 == 8)) snd_play_from_class_bank(1, 0, self, 0x1F9);
        if (fast_dec_word_timer((int *)&state->timer)) { moby_set_state(self, 5, -1); break; }
        if (flag_is_third_pending_set(self)) moby_set_state(self, 3, -1);
        break;
    case 4:
        FastVecAdd(self->position, self->position, state->velocity);
        state->velocity[2] -= 0.006f;
        hits = 0; i = 0;
        do {
            qcopy(&point,self->position);
            point.f[2] += (float)i; ++i;
            if (coll_test_point(&point, 0, self, state->radius)) hits = 1;
        } while (i < 1);
        if (hits || self->position[2] < state->target_position[2] - 1.0f) moby_set_state(self, 5, -1);
        if (self->position[0] < 2 || self->position[0] > 1021 || self->position[1] < 2 ||
            self->position[1] > 1021 || self->position[2] < 2 || self->position[2] > 1021)
            moby_set_state(self, 6, -1);
        break;
    case 5:
        if (flag_set_first_pending(self)) {
            SpawnExplosion_pal(self->position, 1, 25, 20, 20, 20, 45, 0, 1, 1, 0, 0, g_explosion_scale, 20.0f);
            ((u8 *)self)[0x31] = 0; self->flags = (self->flags | 1) & 0xEFFF;
            PlayMobySound(1, 0, self);
            shake = (24.0f - fast_vec_dist((Vec4 *)g_camera_l02.pos, self->position)) * 0.0062500006f;
            if (shake > 0.15f) shake = 0.15f; else if (shake < 0) shake = 0;
            if (shake != 0) {
                g_camera_l02.shake[2].frames = 75;
                g_camera_l02.shake[0].frames_max = 0;
                g_camera_l02.shake[2].amplitude = shake;
            }
        }
        coll_sweep_from_object(self, (float)self->state_time * 0.6f, (float *)((self->position)), 0x830000, 5.0f, 1.0f, 0, 1, 0);
        if ((char *)g_collision_hit_l02.moby && *(short *)((char *)g_collision_hit_l02.moby + 0xAA) == 0xC82) math_step_int_toward_target((int *)&state->frames, 0, 4);
        if (self->state_time < 9) break;
        old = state->frames; state->frames = old + 1;
        if (old + 1 >= 8) {
            radius = (float)(old - 6) * 0.09514286f + 0.333f;
            state->radius = radius;
            if (radius > 1) state->radius = 1;
        } else state->radius = 0.333f;
        coll_sweep_from_object(self, 6.0f, (float *)((self->position)), 0x830000, 10.0f, 1.0f, 0, 1, 0);
        moby_set_state(self, 6, -1); break;
    case 6:
        qcopy(&point,state->target_position); point.f[2] += 0.7f;
        if (!coll_test_point(&point, 5, self, 0.75f)) platform_respawn_timed(self);
        break;
    case 3: default: break;
    }
    if (((u8 *)self)[0x31]) {
        self->rot[1] = FastAddRotations(self->rot[1], PAL_SPEED(PER_SEC(DEG(90))));
        self->rot[2] = FastAddRotations(self->rot[1], 0.018151427f);
        if (((u8 *)self)[0x20] == 1) self->glow_color = g_platform_pulse_colors[0];
        else {
            state->phase = FastAddRotations(state->phase, PAL_SPEED(PER_SEC(DEG(720))));
            self->glow_color = PulseColor(g_platform_pulse_colors[1], g_platform_pulse_colors[2], state->phase);
        }
    }
    ++self->state_time;
}
