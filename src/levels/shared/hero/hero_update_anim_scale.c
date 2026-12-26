#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef struct { float start, end, reserved0, reserved1; } AnimationRange;
/* The same table from its first end field; retail reaches these through an absolute address. */
extern float g_hero_anim_range_table[][4] MACRO_ADDR;
extern AnimationRange animation_ranges[2] SDATA(D_L00_001A7DA8);
extern int g_hero_anim_offset_table[2][2] SDATA(D_L00_001A7DC8);
extern void set_hero_animation(int, int, float);

/* Sets the animation scale. Mode 1 scales from field_170. With both 0x1454 flags set it plays
 * animation 20 and clamps a scale from the time. Otherwise it moves frame to the range holding the
 * time, restarts the animation at the matching frame when frame changes (the table gives an
 * offset per old and new frame), and clamps a scale chosen by frame. */
void hero_update_anim_scale(void)
{
    float limit;
    int old;
    if (g_hero.vehicle_mode == HERO_AS_CLANK) {
        g_hero.anim_speed = g_hero.motion.full_speed * 90.0f;
        if (g_hero.anim_speed < 0.5f) g_hero.anim_speed = 0.5f;
        return;
    }
    if (g_hero.locked_on != 0 && g_hero.lock_no_strafe != 0) {
        if (((unsigned char *)g_hero.moby)[0x43] != 20)
            set_hero_animation(20, 0, 11.0f);
        g_hero.anim_speed = g_hero.ground_speed * 25.0f;
        if (g_hero.anim_speed < 0.7f) g_hero.anim_speed = 0.7f;
        if (2.2f < g_hero.anim_speed) g_hero.anim_speed = 2.2f;
        return;
    }
    if (((unsigned char *)g_hero.moby)[0x43] == 20) {
        set_hero_animation(g_hero.state.step + 3, 0, 7.0f);
    } else if (g_hero.step_frames > 4 && g_hero.run_start_blending == 0) {
        float time = g_hero.ground_speed;
        float start;
        int before_range;
        old = g_hero.state.step;
        start = animation_ranges[old].start * 0.01666666753590107f;
        before_range = time < start;
        if (before_range || g_hero_anim_range_table[old][0] * 0.01666666753590107f < time) {
            if (before_range) {
                if (time < start) {
                    do {
                        --g_hero.state.step;
                    } while (time < animation_ranges[g_hero.state.step].start * 0.01666666753590107f);
                }
            } else {
                while (g_hero_anim_range_table[g_hero.state.step][0] * 0.01666666753590107f < time) g_hero.state.step++;
            }
            if (g_hero.state.step < 0) g_hero.state.step = 0;
            if (g_hero.state.step > 1) g_hero.state.step = 1;
            if (old != g_hero.state.step) {
                Moby *object = g_hero.moby;
                struct { char pad[0x48]; unsigned char *entry[1]; } *frames = object->pclass;
                int before = frames->entry[old + 3][0x10];
                int after = frames->entry[g_hero.state.step + 3][0x10];
                int offset = g_hero_anim_offset_table[old][g_hero.state.step];
                set_hero_animation(g_hero.state.step + 3, ((unsigned char)(s8)object->next_frame * after / before + offset) % after, 8.0f);
            }
        }
    }
    switch (g_hero.state.step) {
    case 0:
        g_hero.anim_speed = g_hero.ground_speed * 157.0f;
        if (g_hero.anim_speed < 0.6f) g_hero.anim_speed = 0.6f;
        if (4.0f < g_hero.anim_speed) g_hero.anim_speed = 4.0f;
        break;
    case 1:
        g_hero.anim_speed = g_hero.ground_speed * 14.0f;
        if (g_hero.anim_speed < 0.6f) g_hero.anim_speed = 0.6f;
        if (2.2f < g_hero.anim_speed) g_hero.anim_speed = 2.2f;
        break;
    }
}
