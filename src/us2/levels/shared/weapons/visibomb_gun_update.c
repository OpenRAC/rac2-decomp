#include "include_asm.h"

/* func_US2_L00_00390CB4, the v2.00 copy of func_L00_0038F8B8: the same C with one test added
 * after the level 111/98 gate, on g_hero_scalar_transition_value. */
#include "common.h"
#include "pvars/visibomb_gun.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
/* Partial resident view: only fields observed by the launch gate are named. */
typedef struct { char pad00[0xA8]; u16 launches; char padAA[2]; u32 best_time, mask; } LaunchStats;
extern LaunchStats g_statistics_table;
extern int g_game_l00_mode[] __attribute__((sda)), g_input_lock_state[] __attribute__((sda));
extern PadState g_pad_state;
extern u32 g_frame_counter MACRO_ADDR;
extern u32 g_current_map_index[] __attribute__((sda));
extern char *g_follow_camera_object;
extern float g_hero_scalar_transition_value __attribute__((sda));
extern int fast_dec_word_timer(int *), weapon_spend_ammo(int, int);
extern float vec_length_xy(void *), fast_arc_tan(float, float);
extern void vec_build_spherical_offset(float *, float, float, float), FastVecAdd(void *, void *, void *);
extern void anim_start_blended(void *, int, int, int), level_start_timed_object_once(void);
extern char *visibomb_create_missile(char *, char *, float, float);
extern int PlayMobySound(int, int, char *);
/* Starts the tether when the shared input and movement gates permit it. */
void visibomb_gun_update_us2(Moby *actor) {
    VisibombGunVars *state;
    int ready;
    float point[4];
    float heading, pitch;
    u32 now;
    if (!actor) return;
    state = actor->pvars;
    ready = 1;
    fast_dec_word_timer(state);
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) { if (!fast_dec_word_timer((int *)&g_hero.weapon_cooldown)) ready = 0; }
    else g_hero.weapon_cooldown = 40;
    if (g_game_l00_mode[0] || g_input_lock_state[0] != -2 || !(g_pad_state.pressed & g_hero.items[0].button_mask) || state->fire_delay || state->missile || g_hero.item_use_locked) goto finish;
    if (g_hero.state.control_mode == HERO_MODE_HURT || g_hero.state.control_mode == HERO_MODE_FALL || g_hero.state.control_mode == HERO_MODE_LEDGE || g_hero.state.control_mode == HERO_MODE_JUMP || g_hero.state.control_mode == HERO_MODE_GLIDE || g_hero.state.control_mode == HERO_MODE_ATTACK || g_hero.state.control_mode == HERO_MODE_SLIDE || g_hero.state.control_mode == HERO_MODE_GRAPPLE_SWING || g_hero.state.control_mode == HERO_MODE_NO_CONTROL || g_hero.state.control_mode == HERO_MODE_PUSHBACK || g_hero.state.control_mode == HERO_MODE_THRUSTER_SLAM || g_hero.state.control_mode >= 13 || g_hero.state.current == HERO_STATE_STAND_STILL || g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE) goto finish;
    if (g_hero_scalar_transition_value != 0.0f) goto finish;
    if ((g_follow_camera_object && *(short *)(g_follow_camera_object + 0x86) == 5) || !g_hero.grounded_frames || g_hero.items[0].ready_frames < 23) goto finish;
    if (g_hero.ground_moby && (g_hero.ground_moby->oclass == 0x13E || g_hero.ground_moby->oclass == 0x46F) && ready) goto finish;
    if (weapon_spend_ammo(-1, 1)) {
        pitch = 0.0f;
        heading = g_hero.held_pose_rot[2];
        if (g_hero.item_near_wall == 1 || g_hero.item_mode) {
            pitch = fast_arc_tan(vec_length_xy(actor->rot_rows[1]), actor->rot_rows[1][2]);
            vec_build_spherical_offset(point, 0.6f, heading, -pitch);
            FastVecAdd(point, point, actor->position);
        } else {
            vec_build_spherical_offset(point, 0.6f, heading, -pitch);
            FastVecAdd(point, point, actor->position);
        }
        if (actor->next_seq != 3) anim_start_blended(actor, 3, 0, 0);
        level_start_timed_object_once();
        *(char **)&state->missile = visibomb_create_missile(actor, (char *)point, heading, pitch);
        if (g_statistics_table.launches < 0xFFFF) g_statistics_table.launches++;
        now = g_frame_counter;
        if (g_statistics_table.best_time < now) g_statistics_table.best_time = now;
        g_statistics_table.mask |= 1U << g_current_map_index[0];
        g_statistics_table.mask |= 0x80000000;
        state->fire_delay = 60;
        goto finish;
    }
    if (g_pad_state.pressed & g_hero.items[0].button_mask) PlayMobySound(0, 0, actor);
finish:
    if ((actor->anim_flags & MOBY_ANIM_ENDED) && actor->next_seq != 1) anim_start_blended(actor, 1, 0, 0);
    actor->flags |= MOBY_NO_BOUNDS;
}
