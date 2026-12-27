#include "common.h"
#include "units.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "vector_math.h"

#include "pvars/swinging_mover.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern Moby *g_moby_pool_start_l14 __attribute__((sda));
extern int moby_count_used_child_slots(char *);
extern void moby_wake_children(char *);
extern void moby_place_from_group_matrices(char *, float);
extern void moby_clear_dead_linked(char *);

/* A two-position mover. State 0 stores its two end points (which one is the current
   position depends on word 0x70) and each linked entity's distance to them; state 1 waits on
   IsPointInCuboid; states 3 and 4 re-arm the timer at 0x8C and, once hero_is_current_selected_id says so
   or the player has moved to the other side of the object, start the turn (states 5 and 6),
   which steps moby_place_from_group_matrices until the angle at 0x80 reaches 0 or pi/2 and then stops the
   object's sound. */
void swinging_mover_update_pal(Moby *self)
{
    float pos[4] __attribute__((aligned(16)));
    float rot[4] __attribute__((aligned(16)));
    float movement[4] __attribute__((aligned(16)));
    float offset_from_pivot[4] __attribute__((aligned(16)));
    float end_offset_from_pivot[4] __attribute__((aligned(16)));
    SwingingMoverVars *vars = self->pvars;
    char **child_slot;
    float *child_distance;
    int i;
    float distance;
    int side;
    VoicePoolRow *sound;

    qcopy(pos, self->position);
    qcopy(rot, self->rot);

    switch ((unsigned char)(s8)self->state) {
    case 0:
        self->flags |= MOBY_OWN_MATRIX;
        vars->angle_step = DEG_PER_SEC(30);
        vars->sound = -1;
        vars->ride.flags |= 1;
        if (vars->has_child != 0) {
            qcopy(vars->second_end, self->position);
            qcopy(vars->first_end, vars->start_position);
            vars->swing_time = (PI / 2);
            moby_set_state(self, 4, -1);
        } else {
            qcopy(vars->first_end, self->position);
            qcopy(vars->second_end, vars->start_position);
            vars->swing_time = 0.0f;
            moby_set_state(self, 3, -1);
        }
        qcopy(vars->pivot, vars->first_end);
        vars->pivot[2] = vars->second_end[2];
        FastVecSub(offset_from_pivot, vars->first_end, vars->pivot);
        vars->second_length = FastVecLength(offset_from_pivot);
        FastVecSub(end_offset_from_pivot, vars->second_end, vars->pivot);
        vars->first_length = FastVecLength(end_offset_from_pivot);
        FastVecCross(vars->swing_axis, end_offset_from_pivot, offset_from_pivot);
        child_slot = (char **)vars->children;
        child_distance = (float *)vars->child_distances;
        /* The four linked-entity ids are the words at st+0xD0, just before the distances at
           st+0xF0, so each one is read eight words back from its distance. */
        for (i = 3; i >= 0; i--) {
            if (*(int *)(child_distance - 8) > 0) {
                *child_slot = &g_moby_pool_start_l14[*(int *)(child_distance - 8)];
                FastVecSub(offset_from_pivot, *child_slot + 0x10, vars->pivot);
                distance = FastVecLength(offset_from_pivot);
                if ((unsigned char)(s8)self->state == 4) {
                    child_distance[0] = distance;
                    child_distance[4] = vars->second_length - vars->first_length + distance;
                } else {
                    child_distance[4] = distance;
                    child_distance[0] = vars->first_length - vars->second_length + distance;
                }
            } else {
                *child_slot = 0;
            }
            child_slot++;
            child_distance++;
        }
        if (moby_count_used_child_slots(self) != 0 && vars->cuboid_index >= 0) {
            moby_set_state(self, 1, -1);
        }
        break;
    case 1:
        flag_set_first_pending(self);
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index) != 0) {
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        moby_set_state(self, 3, -1);
    case 3:
    case 4:
        if (flag_set_first_pending(self) != 0) {
            moby_wake_children(self);
            vars->timer = 83;
        }
        fast_dec_word_timer((int *)&vars->timer);
        if (hero_is_current_selected_id(self) == 0) {
            if (!(fast_vec_dist(g_hero.motion.pos, self->position) < 30.0f)) {
                break;
            }
            /* Which end the player is nearer; the object's own nearer end must differ. */
            side = fast_vec_dist(g_hero.motion.pos, vars->second_end) > fast_vec_dist(g_hero.motion.pos, vars->first_end);
            if ((side ^ (fast_vec_dist(self->position, vars->second_end) > fast_vec_dist(self->position, vars->first_end))) == 0) {
                break;
            }
        }
        if (moby_count_used_child_slots(self) == 0 && vars->timer <= 0) {
            if ((unsigned char)(s8)self->state == 4) {
                moby_set_state(self, 5, -1);
            } else {
                moby_set_state(self, 6, -1);
            }
        }
        break;
    case 5:
        if (flag_set_first_pending(self) != 0) {
            vars->sound = PlayMobySound(0, 4, self);
        }
        if (vars->swing_time > 0.0f) {
            moby_place_from_group_matrices(self, -vars->angle_step);
        } else {
            if (vars->sound >= 0) {
                if (vars->sound != -1) {
                    sound = VOICE_ROW(vars->sound);
                    if ((char *)sound->voice.moby == self && sound->voice.state) {
                        snd_stop_voice(vars->sound);
                    }
                }
                vars->sound = -1;
            }
            if (hero_is_current_selected_id(self) == 0) {
                moby_set_state(self, 3, -1);
            }
        }
        break;
    case 6:
        if (flag_set_first_pending(self) != 0) {
            vars->sound = PlayMobySound(0, 4, self);
        }
        if (vars->swing_time < (PI / 2)) {
            moby_place_from_group_matrices(self, vars->angle_step);
        } else {
            if (vars->sound >= 0) {
                if (vars->sound != -1) {
                    sound = VOICE_ROW(vars->sound);
                    if ((char *)sound->voice.moby == self && sound->voice.state) {
                        snd_stop_voice(vars->sound);
                    }
                }
                vars->sound = -1;
            }
            if (hero_is_current_selected_id(self) == 0) {
                moby_set_state(self, 4, -1);
            }
        }
        break;
    }
    moby_clear_dead_linked(self);
    FastVecSub(movement, self->position, pos);
    moby_ride_from_poses(&vars->ride, movement, rot, self->rot);
}
