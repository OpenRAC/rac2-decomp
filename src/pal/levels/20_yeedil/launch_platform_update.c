#include "common.h"
#include "structs/vector.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/hero.h"
/* launch_platform_update_pal, the PAL copy of launch_platform_update: the same C with the rates at 50 Hz
   and the spawn timer scaled by 5/6.
   launch_platform_update: the launch platform's update (the Yeedil twin of UpdateGroupLauncher).
   Own unit, flags -O2 -G16 -ffunction-sections -Wa,-G16 (the -g16 precedent rows in
   config/cflags.txt): the two 16-byte vectors g_launch_platform_spawn_offset/g_launch_platform_direction are reached
   through $gp (addiu $aN,$gp,..), which -G8 does not give a 16-byte object.
   g_zero_vector_l20 is MACRO_ADDR, so its address is one `la` macro that the assembler
   expands to an adjacent lui/addiu, after the other argument moves as in retail (with a
   split address the lui is scheduled first). */
#include "structs/voice.h"
#include "structs/hero.h"
#include "structs/moby.h"

extern char *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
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
    float spin_x;
    float spin_y;
    u8 pad68[0x70 - 0x68];
    int start_id;
    int stop_id;
    int group;
    float rest_height;
    float vertical_speed;
    int spawn_timer;
    int sound;
} PlatformState;


/* The sound slots: 0x70 bytes apart, the owner at +0x88 and the active byte at +0x74. */

/* Runs the launch platform (moby class 4588). It shakes and bounces while the hero is on it, then fires out its cargo and blows up. (PAL: 50 Hz timings) */
void launch_platform_update_pal(Moby *self) {
    PlatformState *vars = self->pvars;
    float dt;
    float zero;
    int count;
    Moby *protopet;
    float velocity[4];
    float position[4];
    float offset[4];
    float tip[4];

    dt = moby_update_aim_target_strength(self, moby_get_hit(self, 0x10000, 0));
    vars->timer -= dt;
    if (dt > 0.0f) {
        gfx_start_color_fade(self, vars->effect);
        if (vars->timer <= 0.0f) {
            moby_set_state(self, 3, -1);
        }
    }
    self->hit_slot = 0xFF;
    gfx_update_color_fade(self, vars->effect);

    switch (self->state) {
    case 0:
        vars->rest_height = self->position[2];
        if (vars->initialized == 0) {
            vars->initialized = 1;
            vars->timer = 1.0f;
        }
        vars->spawn_timer = -1;
        vars->scale = 1.0f;
        moby_set_state(self, 1, -1);
        vars->sound = -1;
        break;
    case 1:
        if (math_random_int_below(2) == 0 && vars->start_id != -1) {
            if (IsPointInCuboid(g_hero.motion.pos, vars->stop_id)) {
                moby_set_state(self, 3, -1);
            } else if (IsPointInCuboid(g_hero.motion.pos, vars->start_id)) {
                moby_set_state(self, 2, -1);
            }
        }
        break;
    case 2:
        if (math_random_int_below(2) == 0 && IsPointInCuboid(g_hero.motion.pos, vars->stop_id)) {
            moby_set_state(self, 3, -1);
            if (vars->sound != -1) {
                VoicePoolRow *slot = VOICE_ROW(vars->sound);

                if (slot->voice.moby == self && slot->voice.state != VOICE_FREE) {
                    snd_stop_voice(vars->sound);
                }
            }
            vars->sound = -1;
        }
        if (flag_set_first_pending(self)) {
            self->rot[0] = 0;
            self->rot[1] = 0;
            zero = self->rot[0];
            self->position[2] = vars->rest_height;
            vars->vertical_speed += math_random_float_range(zero, g_launch_platform_lift_max * PAL_SPEED(PER_SEC(1)));
            vars->spin_x = math_random_float_range(zero, g_launch_platform_spin_x_max * PAL_SPEED(DEG_PER_SEC(1)));
            vars->spin_y = math_random_float_range(zero, g_launch_platform_spin_y_max * PAL_SPEED(DEG_PER_SEC(1)));
            self->position[2] = vars->rest_height;
        }
        {
            VoicePoolRow *slot = VOICE_ROW(vars->sound);

            if (slot->voice.moby != self || slot->voice.state == VOICE_FREE) {
                vars->sound = PlayMobySound(0, 4, self);
            }
        }
        if (self->position[2] >= vars->rest_height) {
            self->position[2] += vars->vertical_speed;
            vars->vertical_speed -= g_launch_platform_gravity * PAL_ACCEL(PER_SEC_SQ(1));
            if (vars->vertical_speed > 0.0f) {
                self->rot[0] = FastAddRotations(vars->spin_x, self->rot[0]);
                self->rot[1] = FastAddRotations(vars->spin_y, self->rot[1]);
            } else {
                self->rot[0] = FastAddRotations(-vars->spin_x, self->rot[0]);
                self->rot[1] = FastAddRotations(-vars->spin_y, self->rot[1]);
            }
        } else {
            moby_set_state(self, 2, -1);
        }
        break;
    case 3:
        count = 0;
        for (protopet = protopet_count_group(vars->group, &count); protopet != 0; protopet = protopet_count_group(vars->group, &count)) {
            vec_scale_to_length(velocity, g_launch_platform_direction, g_launch_platform_speed * PAL_SPEED(PER_SEC(1)));
            matrix_mul_vec3(velocity, velocity, self->rot_rows);
            vec_add_random_offset(velocity, g_launch_platform_jitter * PAL_SPEED(PER_SEC(1)));
            matrix_mul_vec3(position, g_launch_platform_spawn_offset, self->rot_rows);
            FastVecAdd(position, position, self->position);
            vec_scale_to_length(offset, velocity, 0.3f);
            add_vectors(tip, position, offset);
            protopet_launch_shot(protopet, position, velocity);
            protopet->parent = self;
            vars->spawn_timer = PAL_FRAMES(math_random_int_range(g_launch_platform_spawn_min, g_launch_platform_spawn_max));
        }
        SpawnExplosion(self->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1.0f, 20.0f, 1, 1, 0, 0);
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
