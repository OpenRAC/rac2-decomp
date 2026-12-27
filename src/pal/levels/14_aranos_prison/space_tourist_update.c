#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/animation.h"
#include "vector_math.h"

typedef struct AranosActorPlayVars {
    /* 0x00 */ u8 pad_00[0x740];
    /* 0x740 */ f32 unk_740;
    /* 0x744 */ f32 unk_744;
    /* 0x748 */ u8 pad_748[0x20];
    /* 0x768 */ f32 unk_768;
    /* 0x76C */ u8 pad_76C[0xA];
    /* 0x776 */ s16 unk_776;
    /* 0x778 */ u8 pad_778[0x2];
    /* 0x77A */ s16 unk_77A;
} AranosActorPlayVars;

extern void actor_init_pal();
extern void protopet_holder_update_pal();
extern void prison_actor_state_update_pal();
extern void func_423B30();
extern void func_423BD8();

/* Updates the tourist actor: sets it up on its first update, then runs its per-frame handlers. (PAL) */
void space_tourist_update_l14_pal(Moby *self)
{
    if (self->state == 0) {
        actor_init_pal(self);
    } else {
        protopet_holder_update_pal(self);
        prison_actor_state_update_pal(self);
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
            moby_step_controller(object, (char *)state + 0x700, state->unk_768);
        } else {
            moby_turn_toward_target_and_step(object, (char *)state + 0x700, state->unk_740);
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

/* The private data of the object, as far as this file uses it. */
typedef struct AranosActorRestartVars {
    /* 0x00 */ u8 pad_00[0x776];
    /* 0x776 */ u16 unk_776;
    /* 0x778 */ u16 unk_778;
    /* 0x77A */ u16 unk_77A;
} AranosActorRestartVars;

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
    gfx_update_color_fade_pal(self, (char *)vars + 0x50);
    joint_turn_update(self, (char *)vars + 0x680, 1, fade_speed, fade_limit);
    joint_turn_update(self, (char *)vars + 0x600, 0, fade_speed, fade_limit);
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
