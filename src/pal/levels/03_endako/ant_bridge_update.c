#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "globals/path_entry_entry.h"
#include "globals/camera_override_slot.h"
/* ant_bridge_update_pal, the PAL copy of ant_bridge_update: the same C, where scale g_ant_bridge_divisor; wrap g_ant_bridge_divisor PAL_FRAMES({e}); lit 1.6964601f becomes 2.035752f. */

#include "pvars/ant_bridge.h"
#include "structs/voice.h"
#include "structs/moby.h"

/* case 0 makes the object opaque and moves it to state 1; case 1 scrolls the three
   offsets in its vars by the table's rates per frame (wrapping below -1) and queues
   its draw callback with the object as argument (AddDrawCallback in rac1-decomp) */
/* spawns the actor and seeds its aim from the caller's vector */

/* The object pointer is small data (the retail reaches it through $gp in
   ordinary flow, not only in a delay slot), the state word is not: the retail
   reads it with an absolute lui/%lo pair and clears it from a delay slot. */
extern u8  *g_moby_pool_start_l03;
extern s32  g_ant_bridge_divisor __attribute__((sda));
extern f32  g_ant_bridge_angle_limit __attribute__((sda));

/* The actor's per-frame update: state 0 spawns it and aims, state 2 looks the
   target up, states 3 and 4 turn it by a rate that decays; every other state
   does nothing.  The actor's angle is at 0xF4, its rate at 0x74 of the state. */
void ant_bridge_update_pal(char *moby)
{
    Moby *self = moby;
    AntBridgeVars *vars = self->pvars;
    char buf[0x40];
    char *offset;

    switch (self->state) {
    case 0:
        if (vars->anchor_moby != -1) {
            moby_set_state(self, 2, -1);
            offset = ((char *)vars->anchor_offset);
            FastVecSub(offset, g_moby_pool_start_l03 + vars->anchor_moby * 0x100 + 0x10, self->position);
            vars->sound = -1;
            vars->frames = 0;
            matrix_from_basis_rows(buf, self->rot_rows);
            matrix_mul_vec3(offset, offset, buf);
        } else {
            moby_set_state(self, 1, -1);
        }
        break;
    case 2: {
        VoicePoolRow *sound_slot;

        if (flag_is_third_pending_set(g_moby_pool_start_l03 + vars->anchor_moby * 0x100) == 0) {
            break;
        }
        sound_slot = VOICE_ROW(vars->sound);
        if ((char *)sound_slot->voice.moby != self || sound_slot->voice.state == VOICE_FREE) {
            vars->sound = PlayMobySound(0, 4, self);
        }
        moby_set_state_in_list(self->group, 4);
        moby_set_state(self, 3, -1);
        break;
    }
    case 3: {
        VoicePoolRow *sound_slot;
        char *anchor_pos;
        f32 angle;
        f32 rate;

        vars->rate = vars->rate
            + (self->rot[1] / (f32)(PAL_FRAMES(g_ant_bridge_divisor)) + PAL_ACCEL(DEG_PER_SEC_SQ(20)));
        angle = self->rot[1] + vars->rate;
        self->rot[1] = angle;
        if (1.6964601f < angle) {
            if (vars->frames < 5) {
                if (vars->sound != -1) {
                    sound_slot = VOICE_ROW(vars->sound);
                    if ((char *)sound_slot->voice.moby == self && sound_slot->voice.state != VOICE_FREE) {
                        snd_stop_voice(vars->sound);
                    }
                }
                vars->sound = -1;
                PlayMobySound(1, 0, self);
                vars->frames++;
            }
            self->rot[1] = 1.6964601f;
            rate = vars->rate;
            if (PAL_SPEED(DEG_PER_SEC(2)) < rate) {
                vars->rate = rate * -0.5f;
            } else {
                vars->rate = 0;    /* the retail stores the word, not the float */
                moby_set_state(self, 5, -1);
            }
        }
        anchor_pos = g_moby_pool_start_l03 + vars->anchor_moby * 0x100 + 0x10;
        matrix_mul_vec3(anchor_pos, vars->anchor_offset, self->rot_rows);
        FastVecAdd(anchor_pos, anchor_pos, self->position);
        break;
    }
    case 4: {
        f32 limit;
        f32 angle;
        f32 rate;

        limit = g_ant_bridge_angle_limit * PI;
        vars->rate = vars->rate
            + (self->rot[1] / (f32)(PAL_FRAMES(g_ant_bridge_divisor)) + PAL_ACCEL(DEG_PER_SEC_SQ(20)));
        angle = self->rot[1] + vars->rate;
        self->rot[1] = angle;
        if (limit < angle) {
            self->rot[1] = limit;
            rate = vars->rate;
            if (PAL_SPEED(DEG_PER_SEC(2)) < rate) {
                vars->rate = rate * -0.5f;
            } else {
                vars->rate = 0;    /* the retail stores the word, not the float */
                moby_set_state(self, 5, -1);
            }
        }
        break;
    }
    }
}

