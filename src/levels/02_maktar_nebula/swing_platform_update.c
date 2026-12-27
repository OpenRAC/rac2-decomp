#include "common.h"
#include "enums/progress_flag.h"
#include "units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/save.h"
#include "game/moby.h"
#include "game/render.h"
/* swing_platform_update: a Maktar platform's state handler (activation, swing, travel, release and
   the scrolling surface), a nine-state switch. The activation timer is read into one local that
   is incremented and stored while a copy keeps the old value for the test: retail's
   daddu copy / addiu. The usual `timer = field++` gives an andi 0xFFFF instead.
   -O2 -G8 -ffunction-sections (config/cflags.txt). */
#include "pvars/maktar_nebula_swing_platform.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern int g_swing_platform_initialized __attribute__((sda));
extern int g_swing_platform_direction __attribute__((sda));
extern float g_swing_platform_speed __attribute__((sda));
extern float g_swing_platform_angle_step __attribute__((sda));
extern int g_level_frame_count_l02;
extern u8 g_game_flag_table[] __attribute__((nosda));
extern void swing_platform_init_group(void *);
extern void group_set_moby_states_from_mode(void *);
extern int swing_platform_is_leading(void *);
extern int group_are_mobys_settled(void *);
extern void group_reset_moby_hit_points(void *);
extern int group_update_effect_mobys(void *, void *);
extern void gfx_draw_energy_sheet(char *);

/* Updates the platform's activation, swing, travel and scrolling surface. */
void swing_platform_update(Moby *actor) {
    MaktarNebulaSwingPlatformVars *state = actor->pvars;
    float angles[4], rotation[12], inverse[16], offset[4];
    float speed, distance, target;
    switch (actor->state) {
    case 0:
    swing_platform_init_group(actor);
    return;
    case 2:
    if (g_swing_platform_initialized == 0) {
        unsigned int timer, next;
        if (!moby_is_switched_on(actor)) return;
        next = actor->state_time;
        timer = next;
        next++;
        actor->state_time = next;
        if (timer < 6) return;
    }
    if (state->saves_bridges) { g_game_flag_table[PROGRESS_ENERGY_BRIDGES_REPAIRED] = 1; MemcardSave(0, -1); }
    state->sound = PlayMobySound(0, 4, actor);
    group_set_moby_states_from_mode(actor);
    return;
    case 3:
    if (!(math_fabs((float)g_level_frame_count_l02 - *((float *)state->swing_frame)) > 10.0f)) return;
    if (swing_platform_is_leading(actor)) {
        *state->swing_frame = (float)g_level_frame_count_l02;
        moby_set_state(actor, 4, -1);
        actor->flags = (actor->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
        actor->collision = actor->pclass->collision;
        state->move_speed = 0;
    }
    return;
    case 4:
    speed = PER_SEC(1);
    if (moby_enters_state(actor)) speed = 60.0f;
    qzero(angles);
    angles[2] = state->home[3];
    euler_rotation_basis(rotation, angles);
    matrix_from_basis_rows(inverse, rotation);
    FastVecSub(offset, actor->position, state->home);
    matrix_mul_vec3(offset, offset, inverse);
    distance = math_fabs(offset[1]);
    if (distance <= math_fabs(state->move_speed)) {
        offset[1] = 0;
        moby_set_state(actor, 5, -1);
    } else math_step_value_toward_target(offset + 1, &state->move_speed, 0.0f, speed, speed, 1.0f);
    matrix_mul_vec3(offset, offset, rotation);
    FastVecAdd(actor->position, state->home, offset);
    return;
    case 5:
    if (moby_enters_state(actor)) {
        qcopy(state->return_start, actor->position);
        state->return_fraction = 0;
        state->move_speed = 0;
    }
    distance = math_fabs(state->return_fraction - 1.0f);
    if (distance < math_fabs(state->move_speed)) {
        state->return_fraction = 1.0f;
        moby_set_state(actor, 6, -1);
    } else math_step_value_toward_target(&state->return_fraction, &state->move_speed, 1.0f, PER_SEC_SQ(10), PER_SEC_SQ(10), PER_SEC(10));
    lerp_vector(actor->position, state->return_start, state->home, state->return_fraction);
    actor->rot[2] = FastAddRotations(state->home[3], (1.0f - state->return_fraction) * DEG(90));
    actor->rot[0] = (1.0f - state->return_fraction) * PI;
    return;
    case 7:
    if (group_are_mobys_settled(actor)) {
        int index = state->sound;
        if (index != -1) {
            VoicePoolRow *slot = VOICE_ROW(index);
            if ((char *)slot->voice.moby == actor && slot->voice.state) snd_stop_voice(index);
        }
        state->sound = -1;
        group_reset_moby_hit_points(actor);
        moby_set_state(actor, 8, -1);
    }
    return;
    case 8:
    target = (float)g_swing_platform_direction * PER_SEC(4);
    ApproachValue(&g_swing_platform_speed, target, PER_SEC_SQ(16));
    vec_scale_to_length(angles, actor->rot_rows[1], g_swing_platform_speed);
    if (group_update_effect_mobys(actor, angles)) {
        if (g_swing_platform_speed == target) {
            if (FastVecDot(g_hero.motion.velocity, angles) < -0.001f) {
                if (++state->pushed_back_frames > 30) g_swing_platform_direction = -g_swing_platform_direction;
            } else state->pushed_back_frames = 0;
        } else state->pushed_back_frames = 0;
    }
    state->beam_angle = FastAddRotations(state->beam_angle, g_swing_platform_angle_step * DEG_PER_SEC(1));
    state->beam_scroll += g_swing_platform_speed * 0.5f;
    if (state->beam_scroll > 1.0f) state->beam_scroll -= 1.0f;
    else if (state->beam_scroll < -1.0f) state->beam_scroll += 1.0f;
    ApproachValue((((char *)&state->beam_fade)), 1.0f, PER_SEC(1));
    gfx_add_draw_callback_first(gfx_draw_energy_sheet, actor);
    case 1:
    case 6:
        return;
    }
}
