#include "common.h"
#include "enums/text_id.h"
#include "structs/moby_blocks.h"
#include "units.h"
#include "structs/pad.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/elevator_platform.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "structs/cuboid.h"

extern void gfx_draw_moby_edge_lines(char *, int);
extern void lift_clamp_group_riders(char *);
extern int group_is_linked_to_owner(char *), group_is_misaligned(char *);
/* Retail reads the same projection-table pointer absolutely in state 1 and
 * through $gp in state 2. Both declarations bind the same storage. */
extern Cuboid *g_cuboids_l14 __attribute__((sda));
extern Cuboid *g_platform_projection_table_gp SDATA(D_L14_001B268C);
extern Vec4 g_zero_vector_l14 __attribute__((sda));

/* Move between the initial height and the projection-table height, updating
 * the collision displacement and keeping the movement sound active. */
/* Updates moby classes 2792 and 2793: a platform that rises and lowers between two heights when the player calls it, and carries the player. */
void elevator_platform_update(Moby *self) {
    Vec4 move_delta, velocity;
    ElevatorPlatformVars *vars = self->pvars;
    float target, speed;
    int active, blocked;

    switch ((unsigned char)(s8)self->state) {
    case 0:
        if (!vars || vars->cuboid_index == -1) {
            DeleteMoby(self);
            return;
        }
        {
            float originalHeight = self->position[2];
            vars->goes_up = 0;
            vars->original_height = originalHeight;
        }
        gfx_draw_moby_edge_lines(self, 0);
        moby_set_state(self, 1, -1);
        break;
    case 1:
        active = 0;
        if (g_hero.ground_moby == self && g_hero.grounded_frames) {
            lift_clamp_group_riders(self);
            if (!vars->is_powered || group_is_linked_to_owner(self) || group_is_misaligned(self)) {
                TryClaimNotice(4, TEXT_ACTIVATE_ELEVATOR, 1);
                {
                    int flags = g_pad_state.pressed & PAD_TRIANGLE;
                    active = flags != 0;
                }
            }
        } else {
            /* Keeping the distance guard in each height case lets the
             * compiler share the floating-point branch, as retail does. */
            if (vars->goes_up) {
                if (g_hero.motion.pos[2] - vars->original_height > -0.25f) {
                    if (vec_distance_xy(g_hero.motion.pos, self->position) < 24.0f)
                        active = 1;
                }
            } else {
                if (math_fabs(g_hero.motion.pos[2] - g_cuboids_l14[vars->cuboid_index].position[2]) < 1.0f) {
                    if (vec_distance_xy((&g_hero.motion), self->position) < 24.0f)
                        active = 1;
                }
            }
        }
        if (active) {
            moby_set_state(self, 2, -1);
            vars->goes_up = (vars->goes_up + 1) & 1;
            gfx_draw_moby_edge_lines(self, 1);
        }
        break;
    case 2:
        if (vars->goes_up)
            target = g_platform_projection_table_gp[vars->cuboid_index].position[2];
        else
            target = vars->original_height;
        speed = PER_SEC_SQ(4);
        blocked = 0;
        if (vars->goes_up && g_hero.motion.pos[2] < self->position[2] - 1.0f &&
            IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
            blocked = 1;
            target += 1.5f;
            speed = PER_SEC_SQ(8);
        }
        if (!blocked && math_fabs(self->position[2] - target) <= vars->speed) {
            self->position[2] = target;
            vars->speed = 0.0f;
            moby_set_state(self, 1, -1);
            gfx_draw_moby_edge_lines(self, 0);
            {
                MobyRide *collision = &vars->ride;
                moby_ride_from_poses(collision, &g_zero_vector_l14, self->rot, self->rot);
            }
        } else {
            math_step_value_toward_target(&self->position[2], &vars->speed, target, PER_SEC_SQ(2), speed, PER_SEC(10));
            velocity.q = 0;
            velocity.f[2] = vars->speed;
            move_delta.q = velocity.q;
            moby_ride_from_poses(&vars->ride, &move_delta, self->rot, self->rot);
        }
        break;
    }
    if (math_fabs(vars->speed) > 0.01f) {
        VoicePoolRow *sound_entry = VOICE_ROW(vars->sound);
        if ((char *)sound_entry->voice.moby != self || !sound_entry->voice.state)
            vars->sound = PlayMobySound(0, 4, self);
    } else {
        int sound_slot = vars->sound;
        if (sound_slot != -1) {
            VoicePoolRow *sound_entry = VOICE_ROW(sound_slot);
            if ((char *)sound_entry->voice.moby == self && sound_entry->voice.state)
                snd_stop_voice(sound_slot);
        }
        vars->sound = -1;
    }
}
