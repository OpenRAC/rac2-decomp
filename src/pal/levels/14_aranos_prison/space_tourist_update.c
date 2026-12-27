#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/animation.h"
#include "vector_math.h"
#include "structs/moby_blocks.h"
#include "structs/aranos_actor_vars.h"


extern void actor_init_pal();
extern void protopet_holder_update_pal();
extern void UpdatePrisonActorState_pal();
extern void func_423B30();
extern void func_423BD8();

/* Updates the tourist actor: sets it up on its first update, then runs its per-frame handlers. (PAL) */
void space_tourist_update_l14_pal(Moby *self)
{
    if (self->state == 0) {
        actor_init_pal(self);
    } else {
        protopet_holder_update_pal(self);
        UpdatePrisonActorState_pal(self);
        func_423B30(self);
        func_423BD8(self);
    }
}

/* Dispatches on the owner's animation step and plays the matching bone animation. */
void actor_play_bone_anim_pal(Moby *object)
{
    AranosActorPlayVars *state;
    unsigned int sel;

    sel = object->seq - 1;
    state = object->pvars;
    switch (sel) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
    case 10:
    case 11:
    case 12:
        if (state->unk_776 != 0) {
            moby_step_at_own_position_factor(object, state->unk_744);
        } else {
            moby_step_at_own_position(object);
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 13:
    case 14:
        if (state->unk_77A != 0) {
            moby_step_controller(object, state->point, state->unk_768);
        } else {
            moby_turn_toward_target_and_step(object, state->point, state->unk_740);
        }
        break;
    case 15:
    case 16:
    case 17:
    case 18:
    default:
            return;
    }
}


extern CameraSystem g_camera_l14;
extern void gfx_update_color_fade_pal(char *a0, void *a1);

/* Restarts the owner's animation: two timed fades, the counter, then the panic state. */
void actor_restart_anim_pal(Moby *self)
{
    AranosActorRestartVars *vars;
    float fade_limit;
    float fade_speed;

    vars = self->pvars;
    fade_speed = 0.0432f;
    fade_limit = PAL_ACCEL(0.3f);
    gfx_update_color_fade_pal(self, &vars->fade);
    joint_turn_update(self, &vars->turn_b, 1, fade_speed, fade_limit);
    joint_turn_update(self, &vars->turn_a, 0, fade_speed, fade_limit);
    if (self->state_time <= 0xFFFE)
        self->state_time = self->state_time + 1;
    vars->unk_776 = 0;
    vars->unk_778 = 0;
    vars->unk_77A = 0;
    if (self->in_view != 0) {
        if (fast_vec_dist(self->position, g_camera_l14.pos) < 24.0f) {
            moby_update_ground_check(self);
            self->shadow_range = 0x16;
        }
    }
}
