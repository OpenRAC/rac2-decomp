/* UpdateTodanoRotatingLift_pal, the PAL copy of UpdateTodanoRotatingLift: the same C, where template us2 UpdateTodanoRotatingLift_us2; rename hero_set_move_state_by_speed becomes hero_set_move_state_by_speed_pal; lit 0.0028000001f becomes 0.6f; lit 0.5f becomes 0.6f; lit 0.6f becomes 0.0028000001f. */

#include "common.h"
#include "pal_units.h"
#include "structs/pad.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/audio.h"
typedef struct {
    u8 pad[0x60];
    s32 node;
    s32 destination;
    f32 angularSpeed;
    f32 speed;
    f32 origin[4];
    s32 sound;
    f32 targetHeight;
    f32 targetAngle;
    s32 timer;
} LiftVars;
extern u8 *g_path_waypoint_table MACRO_ADDR;
extern void hero_set_move_state_by_speed_pal(void);
extern f32 math_approach_target_with_direction_mode(void *, void *, f32, f32, f32, f32, s32);

/* Moves a lift up and down while turning it, when the hero stands on it and asks, or walks up to it (PAL: 50 Hz timings). */
void UpdateTodanoRotatingLift_pal(Moby *self)
{
    f32 old_pos[4] __attribute__((aligned(16)));
    f32 old_rot[4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    LiftVars *vars = self->pvars;
    f32 target, max_speed, node_height;

    qcopy(old_pos, self->position);
    qcopy(old_rot, self->rot);
    switch (self->state) {
    case 0:
        self->rot[2] = FastAddRotations(self->rot[2], DEG(90));
        qcopy_nc(vars->origin, self->position);
        vars->origin[3] = self->rot[2];
        moby_set_state(self, 2, -1);
        break;
    case 2:
        vars->targetHeight = vars->destination ?
            *(f32 *)((u8 *)((u8 *)(vars->node * 128 + (u32)g_path_waypoint_table)) + 0x38) : vars->origin[2];
        vars->targetAngle = vars->destination ?
            FastAddRotations(*(f32 *)((u8 *)((u8 *)(vars->node * 128 + (u32)g_path_waypoint_table)) + 0x78),
                          DEG(270)) : vars->origin[3];
        node_height = *(f32 *)((u8 *)((u8 *)(vars->node * 128 + (u32)g_path_waypoint_table)) + 0x38);
        if (g_hero.ground_moby == self && g_hero.grounded_frames) {
            TryClaimNotice(8, 0x12EC, 1);
            if (g_pad_state.pressed & PAD_TRIANGLE) {
                vars->destination = (vars->destination + 1) & 1;
                moby_set_state(self, 3, -1);
            }
        } else if (vars->destination) {
            if (math_fabs(g_hero.motion.pos[2] - vars->origin[2]) < 4.0f &&
                vec_distance_xy(g_hero.motion.pos, self->position) < 32.0f) {
                vars->destination = 0;
                moby_set_state(self, 1, -1);
            }
        } else if (math_fabs(g_hero.motion.pos[2] - node_height) < 4.0f &&
                   vec_distance_xy(g_hero.motion.pos, self->position) < 32.0f) {
            vars->destination = 1;
            moby_set_state(self, 1, -1);
        }
        break;
    case 3:
        if (flag_set_first_pending(self)) {
            hero_start_target_state(self->position, 0, g_hero.moby->rot[2]);
            vars->timer = 0;
        }
        if (++vars->timer >= 301) {
            hero_set_move_state_by_speed_pal();
            moby_set_state(self, 2, -1);
        } else if (hero_get_target_state_kind() != 1) {
            moby_set_state(self, 1, -1);
        }
        break;
    case 1:
        if (flag_set_first_pending(self)) {
            vars->angularSpeed = 0;
            vars->speed = 0;
        }
        vars->targetHeight = vars->destination ?
            *(f32 *)((u8 *)((u8 *)(vars->node * 128 + (u32)g_path_waypoint_table)) + 0x38) : vars->origin[2];
        vars->targetAngle = vars->destination ?
            FastAddRotations(*(f32 *)((u8 *)((u8 *)(vars->node * 128 + (u32)g_path_waypoint_table)) + 0x78),
                          DEG(270)) : vars->origin[3];
        target = vars->targetHeight;
        max_speed = PAL_ACCEL(PER_SEC_SQ(14));
        if (vars->destination) {
            if (g_hero.motion.pos[2] < self->position[2] - 1.0f &&
                IsPointInCuboid(g_hero.motion.pos, vars->node)) {
                target += 3.0f;
                max_speed = PAL_ACCEL(PER_SEC_SQ(28));
            } else {
                target += 0.5f;
            }
        }
        math_step_value_toward_target(&self->position[2], &vars->speed, target, PAL_ACCEL(PER_SEC_SQ(7)), max_speed, 0.6f);
        if (math_fabs(vars->targetHeight - self->position[2]) < 0.6f &&
            math_fabs(vars->speed) < 0.01f) {
            {
                s32 index = vars->sound;

                if (index != -1) {
                    VoicePoolRow *entry = VOICE_ROW(index);

                    if ((u8 *)entry->voice.moby == self && entry->voice.state)
                        snd_stop_voice(index);
                }
            }
            vars->sound = -1;
            moby_set_state(self, 2, -1);
        } else {
            VoicePoolRow *entry = VOICE_ROW(vars->sound);

            if ((u8 *)entry->voice.moby != self || !entry->voice.state)
                vars->sound = PlayMobySound(0, 4, self);
        }
        math_approach_target_with_direction_mode(&self->rot[2], &vars->angularSpeed, vars->targetAngle,
                      PAL_ACCEL(DEG_PER_SEC_SQ(30)), PAL_ACCEL(DEG_PER_SEC_SQ(30)), PAL_SPEED(PER_SEC(DEG(360))), 0);
        break;
    }
    FastVecSub(delta, self->position, old_pos);
    moby_ride_from_poses((u8 *)vars + 0x20, delta, old_rot, self->rot);
}
