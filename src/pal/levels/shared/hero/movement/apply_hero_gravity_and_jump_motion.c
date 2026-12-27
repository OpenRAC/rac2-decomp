#include "common.h"
#include "structs/hero.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"

extern void hero_apply_mode_transform(int, int, float);
extern int hero_slot_item_id(int index);
/* ApplyHeroGravityAndJumpMotion_pal, the PAL copy of ApplyHeroGravityAndJumpMotion: the same C, where scale p- becomes entries[p->index].duration. */
#include "structs/pad.h"
#include "structs/voice.h"
#include "enums/item_id.h"

/* The EE passes the three floats independently of the two integer arguments. */
extern void hero_build_relative_point(void *, float, float, float, int);

extern unsigned char g_item_owned_flags[] MACRO_ADDR;

typedef struct {
    float initial, acceleration;
    int duration;
} HeroMotionEntry;

typedef struct {
    char pad[20];
    HeroMotionEntry *entries;
    int index, ticks;
    float value;
} HeroMotionSequence;

/* Apply gravity and the current jump or hovering motion to the hero's velocity. */
void ApplyHeroGravityAndJumpMotion_pal(void)
{
    float v[4], w[4], u[4], len;
    float speed, distance;
    int near, clear;

    {
        Hero *g = &g_hero;
        int state = g->state.current, age;

        if (!((state == 27 && g->state_timer < 8) ||
              (state == 137 && (age = g->state_timer) < 12) ||
              (state == 72 && g->state_timer < 11))) {
            if (g->state_timer < g->takeoff_frame) {
                cam_set_view_space_height(g->motion.velocity, g->motion.velocity, 0.0f);
                hero_apply_mode_transform(g->motion.velocity, g->motion.velocity, 0.0192f);
            } else if (g->frames_since_landing) {
                cam_set_view_space_height(g->motion.velocity, g->motion.velocity, 0.0f);
                hero_apply_mode_transform(g->motion.velocity, g->motion.velocity, 0.0216f);
            } else {
                float z;

                hero_apply_mode_transform(g->motion.velocity, g->motion.velocity, g->jump_gravity);
                z = cam_get_view_space_height(g->motion.velocity);
                if (z < -g->max_fall_speed)
                    z = -g->max_fall_speed;
                cam_set_view_space_height(g->motion.velocity, g->motion.velocity, z);
            }
        }
    }
    {
        Hero *g = &g_hero;

        if (g->state.current == 14) {
            speed = PAL_SPEED(PER_SEC(7));
            near = 0;
            if (g_item_owned_flags[ITEM_HELI_PACK] && g->pack_disabled == 0)
                near = hero_slot_item_id(3) == ITEM_THRUSTER_PACK;
            {
                char *position = &g_hero.motion;

                FastVecSub(v, position, position + 0x3E0);
                distance = cam_get_view_space_height(v);
                clear = 1;
                if (near) {
                    char *g = position - 0x80;

                    if (!*(unsigned char *)(g + 0x49E)) {
                        snd_update_slot_object(4, *(int *)(g + 0x2290), 13);
                    } else {
                        int index = *(int *)(g + 0x243C);

                        if (index != -1) {
                            VoicePoolRow *entry = VOICE_ROW(index);

                            if ((int)entry->voice.moby == *(int *)(g + 0x2290) &&
                                entry->voice.state) {
                                snd_stop_voice(index);
                            }
                        }

                        g_hero.sound_slots[4] = -1;
                    }
                    hero_build_relative_point(u, 0.0f, 0.0f, 1.0f, 1);
                    hero_build_relative_point(w, 0.0f, 0.0f, 2.7f, 1);
                    if (CollLine(u, w, 2, 0, 0))
                        clear = 0;
                }
            }
            if (near && clear) {
                if (distance > 2.8f)
                    speed *= 0.47f;
                else if (distance > 2.2f)
                    speed *= 0.7f;
            } else {
                if (distance > 2.1f)
                    speed *= 0.45f;
                else if (distance > 1.7f)
                    speed *= 0.7f;
            }
            if (hero_slot_item_id(3) == ITEM_THRUSTER_PACK) {
                Hero *g = &g_hero;

                if (g->pack_disabled == 0) {
                    if (clear)
                        speed *= 1.25f;
                }
            }
            {
                Hero *g = &g_hero;

                if (g->state_timer < 7) {
                    len = cam_get_view_space_height(g->motion.velocity);
                    if (len < speed)
                        ApproachValue(&len, speed, PAL_ACCEL(PER_SEC(2.5f)));
                    cam_set_view_space_height(g->motion.velocity, g->motion.velocity, len);
                }
            }
        } else {
            int zero = 0;
            Hero *k;

            if (g->jump_push == 0.0f && g->jump_push_total == 0.0f)
                zero = 1;
            if ((g_pad_state.held & PAD_CROSS) || zero ||
                (k = &g_hero, k->state.current == HERO_STATE_WATER_JUMP)) {
                Hero *g = &g_hero;

                if (g->jump_height < g->jump_height_max &&
                    g->state_timer <= g->jump_rise_frames) {
                    g->jump_height +=
                        (g->jump_height_max - g->jump_height_start) /
                        (float)g->jump_rise_frames;
                    if (g->jump_height_max < g->jump_height)
                        g->jump_height = g->jump_height_max;
                    g->jump_push +=
                        square_root(g->jump_height * 2.0f * g->jump_gravity) -
                        g->jump_push_total - g->jump_push;
                }
            }
            {
                Hero *g = &g_hero;

                if (g->state_timer >= g->takeoff_frame &&
                    g->jump_push > 0.0f) {
                    cam_offset_point_in_view_space(g->motion.velocity, g->motion.velocity, g->jump_push);
                    g->jump_push_total += g->jump_push;
                    g->jump_push = 0.0f;
                }
            }
            {
                Hero *g = &g_hero;

                if (g->velocity_keys_active &&
                    g->state_timer >= g->velocity_keys_start_frame &&
                    g->state_timer < g->velocity_keys_end_frame) {
                    HeroMotionSequence *p = (HeroMotionSequence *)&g->velocity_keys_start_frame;

                    p->ticks++;
                    while (p->index == -1 || p->ticks >= PAL_FRAMES(p->entries[p->index].duration)) {
                        p->ticks = 0;
                        p->index++;
                        if (p->entries[p->index].initial != -999999.0f)
                            p->value = p->entries[p->index].initial * PAL_ACCEL(PER_SEC_SQ(1));
                    }
                    if (p->ticks > 0)
                        p->value += p->entries[p->index].acceleration * PAL_ACCEL(PER_SEC_SQ(1));
                    cam_offset_point_in_view_space(g_hero.motion.velocity,
                                     g_hero.motion.velocity, p->value);
                }
            }
        }
    }
}
