#include "common.h"
#include "structs/vector.h"
#include "units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/hero.h"
/* launch_platform_update: the launch platform's update (the Yeedil twin of UpdateGroupLauncher).
   Own unit, flags -O2 -G16 -ffunction-sections -Wa,-G16 (the -g16 precedent rows in
   config/cflags.txt): the two 16-byte vectors g_launch_platform_spawn_offset/g_launch_platform_direction are reached
   through $gp (addiu $aN,$gp,..), which -G8 does not give a 16-byte object.
   g_zero_vector_l20 is MACRO_ADDR, so its address is one `la` macro that the assembler
   expands to an adjacent lui/addiu, after the other argument moves as in retail (with a
   split address the lui is scheduled first). */
#include "structs/voice.h"
#include "structs/hero.h"
#include "structs/moby.h"

extern char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
extern void part_spawn_masked_debris(void *, int, void *, float, float, float, float, int);

extern float g_launch_platform_lift_max __attribute__((sda));
extern float g_launch_platform_spin_x_max __attribute__((sda));
extern float g_launch_platform_spin_y_max __attribute__((sda));
extern float g_launch_platform_jitter __attribute__((sda));
extern float g_launch_platform_speed __attribute__((sda));
extern float g_launch_platform_gravity __attribute__((sda));
extern int g_launch_platform_spawn_min __attribute__((sda));
extern int g_launch_platform_spawn_max __attribute__((sda));
extern float g_launch_platform_spawn_offset[4] __attribute__((sda));
extern float g_launch_platform_direction[4] __attribute__((sda));
extern Vec4 g_zero_vector_l20 MACRO_ADDR;

typedef struct {
    u8 pad00[0x20];
    float timer;
    s16 initialized;
    u8 pad26[0x30 - 0x26];
    float scale;
    u8 pad34[0x50 - 0x34];
    u8 effect[0x10];
    float spinX;
    float spinY;
    u8 pad68[0x70 - 0x68];
    int startId;
    int stopId;
    int group;
    float restHeight;
    float verticalSpeed;
    int spawnTimer;
    int sound;
} PlatformState;


/* The sound slots: 0x70 bytes apart, the owner at +0x88 and the active byte at +0x74. */

/* Runs the launch platform (moby class 4588). It shakes and bounces while the hero is on it, then fires out its cargo and blows up. */
void launch_platform_update(Moby *self) {
    PlatformState *s = self->pvars;
    float dt;
    float zero;
    int count;
    Moby *p;
    float velocity[4];
    float position[4];
    float offset[4];
    float tip[4];

    dt = moby_update_aim_target_strength(self, moby_get_hit(self, 0x10000, 0));
    s->timer -= dt;
    if (dt > 0.0f) {
        gfx_start_color_fade(self, s->effect);
        if (s->timer <= 0.0f) {
            moby_set_state(self, 3, -1);
        }
    }
    self->hit_slot = 0xFF;
    gfx_update_color_fade(self, s->effect);

    switch (self->state) {
    case 0:
        s->restHeight = self->position[2];
        if (s->initialized == 0) {
            s->initialized = 1;
            s->timer = 1.0f;
        }
        s->spawnTimer = -1;
        s->scale = 1.0f;
        moby_set_state(self, 1, -1);
        s->sound = -1;
        break;
    case 1:
        if (math_random_int_below(2) == 0 && s->startId != -1) {
            if (IsPointInCuboid(g_hero.motion.pos, s->stopId)) {
                moby_set_state(self, 3, -1);
            } else if (IsPointInCuboid(g_hero.motion.pos, s->startId)) {
                moby_set_state(self, 2, -1);
            }
        }
        break;
    case 2:
        if (math_random_int_below(2) == 0 && IsPointInCuboid(g_hero.motion.pos, s->stopId)) {
            moby_set_state(self, 3, -1);
            if (s->sound != -1) {
                VoicePoolRow *slot = VOICE_ROW(s->sound);

                if (slot->voice.moby == self && slot->voice.state != VOICE_FREE) {
                    snd_stop_voice(s->sound);
                }
            }
            s->sound = -1;
        }
        if (flag_set_first_pending(self)) {
            self->rot[0] = 0;
            self->rot[1] = 0;
            zero = self->rot[0];
            self->position[2] = s->restHeight;
            s->verticalSpeed += math_random_float_range(zero, g_launch_platform_lift_max * PER_SEC(1));
            s->spinX = math_random_float_range(zero, g_launch_platform_spin_x_max * DEG_PER_SEC(1));
            s->spinY = math_random_float_range(zero, g_launch_platform_spin_y_max * DEG_PER_SEC(1));
            self->position[2] = s->restHeight;
        }
        {
            VoicePoolRow *slot = VOICE_ROW(s->sound);

            if (slot->voice.moby != self || slot->voice.state == VOICE_FREE) {
                s->sound = PlayMobySound(0, 4, self);
            }
        }
        if (self->position[2] >= s->restHeight) {
            self->position[2] += s->verticalSpeed;
            s->verticalSpeed -= g_launch_platform_gravity * PER_SEC_SQ(1);
            if (s->verticalSpeed > 0.0f) {
                self->rot[0] = FastAddRotations(s->spinX, self->rot[0]);
                self->rot[1] = FastAddRotations(s->spinY, self->rot[1]);
            } else {
                self->rot[0] = FastAddRotations(-s->spinX, self->rot[0]);
                self->rot[1] = FastAddRotations(-s->spinY, self->rot[1]);
            }
        } else {
            moby_set_state(self, 2, -1);
        }
        break;
    case 3:
        count = 0;
        for (p = protopet_count_group(s->group, &count); p != 0; p = protopet_count_group(s->group, &count)) {
            vec_scale_to_length(velocity, g_launch_platform_direction, g_launch_platform_speed * PER_SEC(1));
            matrix_mul_vec3(velocity, velocity, self->rot_rows);
            vec_add_random_offset(velocity, g_launch_platform_jitter * PER_SEC(1));
            matrix_mul_vec3(position, g_launch_platform_spawn_offset, self->rot_rows);
            FastVecAdd(position, position, self->position);
            vec_scale_to_length(offset, velocity, 0.3f);
            add_vectors(tip, position, offset);
            protopet_launch_shot(p, position, velocity);
            p->parent = self;
            s->spawnTimer = math_random_int_range(g_launch_platform_spawn_min, g_launch_platform_spawn_max);
        }
        SpawnExplosion(self->position, 1.0f, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1, 1, 0, 0, 20.0f);
        part_spawn_masked_debris(self, 0x1FF, &g_zero_vector_l20, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
        PlayMobySound(1, 0, self);
        SetDeathBits(self, 0, 3);
        DeleteMoby(self);
        return;
    }
    if (self->state_time <= 0xFFFE) {
        self->state_time++;
    }
}
