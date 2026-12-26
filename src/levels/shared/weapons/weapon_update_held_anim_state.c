/* func_L00_00420C38 in its own unit: it reads the level's tuning values through $gp and is built
   with -g. The state byte has no local: every test re-reads s->state, gcse's reaching register for
   those loads is what stays in $a1 unmasked, and each compare keeps its own andi. */
#include "common.h"
#include "structs/camera.h"
#include "structs/hero.h"


/* The animation state at +0x60 of the object's state. */
typedef struct {
    char pad0[0x10];
    float a[4];                   /* 0x10 */
    float b[4];                   /* 0x20 */
    char sound[0x94];             /* 0x30 */
    u8 state, prev;               /* 0xC4 */
    short timer;                  /* 0xC6 */
    float rate, rate2, level;     /* 0xC8 */
    short timer2;                 /* 0xD4 */
    u8 pad[1];
    u8 flag;                      /* 0xD7 */
} Anim;

extern float IntToFloat(int);
extern int FastDecTimer(void *);
extern void cam_compute_offset(void *, int, float);
extern int g_weapon_anim_skip_flag __attribute__((sda));
extern u16 g_camera_default_frame_count __attribute__((sda)), g_weapon_anim_ctrl4_frames __attribute__((sda)), g_weapon_anim_ctrl2_frames __attribute__((sda)), g_weapon_aim_in_frames __attribute__((sda));
extern u16 g_weapon_aim15_in_frames __attribute__((sda)), g_weapon_aim_out_frames __attribute__((sda)), g_weapon_anim_return_frames __attribute__((sda)), g_weapon_aim5_in_frames __attribute__((sda));
extern u16 g_weapon_anim_state12_frames __attribute__((sda)), g_weapon_anim_state12_exit_frames __attribute__((sda)), g_weapon_anim_timer2_frames __attribute__((sda)), g_weapon_anim_state9_exit_frames __attribute__((sda));
extern float g_weapon_aim_in_level __attribute__((sda)), g_weapon_aim15_level __attribute__((sda)), g_weapon_aim5_level __attribute__((sda)), g_weapon_anim_base_level __attribute__((sda));

/* Switch to state n, with t frames of blend. */
#define GO(n, t) { s->prev = s->state; s->state = n; s->timer = t; s->rate = 1.0f / func_00283CE0(s->timer); return; }

/* Switch to aiming state n: start both blends, play the sound and keep the current pose. */
#define AIM(n, t2, t, lv, fl, snd, from, to) { float one = 1.0f; \
    s->prev = s->state; s->state = n; \
    s->timer2 = t2; s->rate2 = one / func_00283CE0(s->timer2); \
    s->timer = t; s->rate = one / func_00283CE0(s->timer); \
    s->level = lv; s->flag = 0; \
    func_003349E8(snd, fl, lv); \
    qcopy(to, from); return; }

/* Decides which pose the held weapon is in (idle, aiming, firing or putting away), based on what the hero is doing, and starts the blend into it. */
void weapon_update_held_anim_state(Camera *moby)
{
    char *moby_vars = moby->state_buf;
    Anim *s = (Anim *)(moby_vars + 0x60);
    if (g_weapon_anim_skip_flag) { g_weapon_anim_skip_flag = 0; return; }
    if (s->state == 0) {
        if (g_hero.state.control_mode == HERO_MODE_FALL || g_hero.state.control_mode == HERO_MODE_LEVITATOR) GO(1, g_weapon_anim_ctrl2_frames)
        if (g_hero.state.current == HERO_STATE_HELI_JUMP) AIM(3, g_weapon_aim15_in_frames, g_weapon_aim_out_frames, g_weapon_aim15_level, 1, moby_vars + 0x90, moby_vars + 0x70, moby_vars + 0x80)
        if (g_hero.state.current == HERO_STATE_JUMP_12) GO(8, g_weapon_anim_state12_frames)
        if (g_hero.state.current == HERO_STATE_HIGH_JUMP) AIM(6, g_weapon_aim_in_frames, g_weapon_aim_out_frames, g_weapon_aim_in_level, 0, moby_vars + 0x90, moby_vars + 0x70, moby_vars + 0x80)
        if ((unsigned)(g_hero.state.current - 13) < 2) {
            AIM(5, g_weapon_aim5_in_frames, g_weapon_anim_state12_frames, g_weapon_aim5_level, 1, moby_vars + 0x90, moby_vars + 0x70, moby_vars + 0x80)
        }
        if (g_hero.state.control_mode == HERO_MODE_JUMP) GO(2, g_weapon_anim_ctrl4_frames)
        return;
    }
    if (s->state == 2 && (g_hero.state.current == HERO_STATE_BOUNCE_JUMP || g_hero.state.current == HERO_STATE_GIANT_CLANK_JUMP)) GO(1, g_weapon_anim_ctrl2_frames)
    if (s->state != 9 && s->state != 1 && g_hero.state.current == HERO_STATE_WRENCH_SLAM) {
        s->prev = s->state; s->state = 9;
        s->timer2 = g_weapon_anim_timer2_frames;
        s->rate2 = 1.0f / IntToFloat(s->timer2);
        s->timer = 0; s->rate = 1.0f; s->level = g_weapon_anim_base_level; s->flag = 0;
        cam_compute_offset(s->sound, 1, g_weapon_anim_base_level);
        qcopy(s->b, s->a);
        return;
    }
    if ((s->state == 1 || s->state == 2) && g_hero.state.control_mode != HERO_MODE_JUMP && g_hero.state.control_mode != HERO_MODE_FALL && g_hero.state.control_mode != HERO_MODE_LEVITATOR && g_hero.state.current != HERO_STATE_BOUNCE_JUMP) {
        s->timer = 0; s->rate = 1.0f; s->state = 0;
        return;
    }
    if (s->state == 7) {
        if (!g_hero.past_jump_apex) AIM(6, g_weapon_aim_in_frames, g_weapon_aim_out_frames, g_weapon_aim_in_level, 1, s->sound, s->a, s->b)
        if (g_hero.state.control_mode == HERO_MODE_FALL) GO(1, g_weapon_anim_return_frames)
    }
    if (s->state == 4 && g_hero.state.control_mode != HERO_MODE_JUMP) {
        if (g_hero.state.control_mode == HERO_MODE_FALL) {
            s->prev = 4; s->state = 1;
            s->timer = g_weapon_anim_return_frames; s->rate = 1.0f / IntToFloat(s->timer);
            return;
        } else {
            s->prev = 4; s->state = 0;
            s->timer = g_weapon_anim_return_frames; s->rate = 1.0f / IntToFloat(s->timer);
            return;
        }
    }
    if (s->state == 3 && g_hero.state.current == HERO_STATE_HIGH_JUMP) AIM(6, g_weapon_aim_in_frames, g_weapon_aim_out_frames, g_weapon_aim_in_level, 1, s->sound, s->a, s->b)
    if (s->state == 5 && g_hero.state.current == HERO_STATE_JUMP_12) GO(8, g_weapon_anim_state12_frames)
    if (s->state == 8 && g_hero.state.current != HERO_STATE_JUMP_12) GO(0, g_weapon_anim_state12_exit_frames)
    if (s->state == 6 && g_hero.state.current != HERO_STATE_HIGH_JUMP) GO(0, g_weapon_anim_return_frames)
    if ((s->state == 3 || s->state == 5) && g_hero.state.control_mode != HERO_MODE_JUMP) GO(0, g_weapon_anim_return_frames)
    if ((s->state == 9 && (g_hero.state.control_mode == HERO_MODE_FALL || g_hero.frames_off_ground >= 0x37)) ||
        (s->state == 10 && (g_hero.state.control_mode == HERO_MODE_FALL || g_hero.frames_off_ground >= 0x37))) {
        float one = 1.0f;
        char *q;
        s->prev = s->state; s->state = 1;
        s->timer = g_weapon_anim_return_frames;
        s->rate = one / IntToFloat(s->timer);
        q = moby->state_buf + 0x20;
        *(short *)q = g_camera_default_frame_count;
        *(float *)(q + 0x24) = one / IntToFloat(*(short *)q);
        qcopy(moby->type_data, moby);
        return;
    }
    if (s->state == 9 && g_hero.state.current != HERO_STATE_WRENCH_SLAM) GO(10, g_weapon_anim_state9_exit_frames)
    if (s->state == 10 && FastDecTimer(&s->timer2)) {
        s->prev = s->state; s->state = 0;
        s->timer = g_weapon_anim_return_frames; s->rate = 1.0f / IntToFloat(s->timer);
    }
}
