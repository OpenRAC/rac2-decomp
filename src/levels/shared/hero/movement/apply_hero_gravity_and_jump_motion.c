#include "common.h"
#include "structs/voice.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"

extern void ApplyHeroGravityAndJumpMotion(void);
extern void hero_apply_mode_transform(int, int, float);
extern int hero_slot_item_id(int index);

/* The EE passes the three floats independently of the two integer arguments. */
extern void hero_build_relative_point(void *, float, float, float, int);

extern unsigned char g_item_owned_flags[] MACRO_ADDR;
extern int g_pad_pressed_flags[];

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
void ApplyHeroGravityAndJumpMotion(void)
{
    float offset[4], ray_end[4], ray_start[4], current_speed;
    float speed, distance;
    int near, clear;

    {
        Hero *hero = (char *)&g_hero;
        int state = hero->state.current, age;

        if (!((state == 27 && hero->state_timer < 10) ||
              (state == 137 && (age = hero->state_timer) < 12) ||
              (state == 72 && hero->state_timer < 13))) {
            if (hero->state_timer < hero->takeoff_frame) {
                cam_set_view_space_height(hero->motion.velocity, hero->motion.velocity, 0.0f);
                hero_apply_mode_transform(hero->motion.velocity, hero->motion.velocity, 0.013333334f);
            } else if (hero->frames_since_landing) {
                cam_set_view_space_height(hero->motion.velocity, hero->motion.velocity, 0.0f);
                hero_apply_mode_transform(hero->motion.velocity, hero->motion.velocity, 0.015000001f);
            } else {
                float fall_speed;

                hero_apply_mode_transform(hero->motion.velocity, hero->motion.velocity, hero->jump_gravity);
                fall_speed = cam_get_view_space_height(hero->motion.velocity);
                if (fall_speed < -hero->max_fall_speed)
                    fall_speed = -hero->max_fall_speed;
                cam_set_view_space_height(hero->motion.velocity, hero->motion.velocity, fall_speed);
            }
        }
    }
    {
        Hero *hero = (char *)&g_hero;

        if (hero->state.current == 14) {
            speed = 0.116666675f;
            near = 0;
            if (g_item_owned_flags[ITEM_HELI_PACK] && hero->pack_disabled == 0)
                near = hero_slot_item_id(3) == ITEM_THRUSTER_PACK;
            {
                char *position = &g_hero.motion;

                FastVecSub(offset, position, position + 0x3E0);
                distance = cam_get_view_space_height(offset);
                clear = 1;
                if (near) {
                    Hero *hero = position - 0x80;

                    if (!hero->past_jump_apex) {
                        snd_update_slot_object(4, ((int)hero->moby), 13);
                    } else {
                        int index = hero->sound_slots[4];

                        if (index != -1) {
                            VoicePoolRow *entry = VOICE_ROW(index);

                            if ((int)entry->voice.moby == ((int)hero->moby) &&
                                entry->voice.state) {
                                snd_stop_voice(index);
                            }
                        }
                        {
                            Hero *hero_alt = &g_hero;

                            hero_alt->sound_slots[4] = -1;
                        }
                    }
                    hero_build_relative_point(ray_start, 0.0f, 0.0f, 1.0f, 1);
                    hero_build_relative_point(ray_end, 0.0f, 0.0f, 2.7f, 1);
                    if (CollLine(ray_start, ray_end, 2, 0, 0))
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
                Hero *hero = (char *)&g_hero;

                if (hero->pack_disabled == 0) {
                    if (clear)
                        speed *= 1.25f;
                }
            }
            {
                Hero *hero = (char *)&g_hero;

                if (hero->state_timer < 8) {
                    current_speed = cam_get_view_space_height(hero->motion.velocity);
                    if (current_speed < speed)
                        ApproachValue(&current_speed, speed, 0.041666668f);
                    cam_set_view_space_height(hero->motion.velocity, hero->motion.velocity, current_speed);
                }
            }
        } else {
            int zero = 0;
            Hero *hero_check;

            if (hero->jump_push == 0.0f && hero->jump_push_total == 0.0f)
                zero = 1;
            if ((g_pad_pressed_flags[0] & 0x40) || zero ||
                (hero_check = (char *)&g_hero, hero_check->state.current == HERO_STATE_WATER_JUMP)) {
                Hero *hero = (char *)&g_hero;

                if (hero->jump_height < hero->jump_height_max &&
                    hero->state_timer <= hero->jump_rise_frames) {
                    hero->jump_height +=
                        (hero->jump_height_max - hero->jump_height_start) /
                        (float)hero->jump_rise_frames;
                    if (hero->jump_height_max < hero->jump_height)
                        hero->jump_height = hero->jump_height_max;
                    hero->jump_push +=
                        square_root(hero->jump_height * 2.0f * hero->jump_gravity) -
                        hero->jump_push_total - hero->jump_push;
                }
            }
            {
                Hero *hero = (char *)&g_hero;

                if (hero->state_timer >= hero->takeoff_frame &&
                    hero->jump_push > 0.0f) {
                    cam_offset_point_in_view_space(hero->motion.velocity, hero->motion.velocity, hero->jump_push);
                    hero->jump_push_total += hero->jump_push;
                    hero->jump_push = 0.0f;
                }
            }
            {
                Hero *hero = (char *)&g_hero;

                if (hero->velocity_keys_active &&
                    hero->state_timer >= hero->velocity_keys_start_frame &&
                    hero->state_timer < hero->velocity_keys_end_frame) {
                    HeroMotionSequence *sequence = (HeroMotionSequence *)(&hero->velocity_keys_start_frame);

                    sequence->ticks++;
                    while (sequence->index == -1 || sequence->ticks >= sequence->entries[sequence->index].duration) {
                        sequence->ticks = 0;
                        sequence->index++;
                        if (sequence->entries[sequence->index].initial != -999999.0f)
                            sequence->value = sequence->entries[sequence->index].initial * 0.00027777778450399637f;
                    }
                    if (sequence->ticks > 0)
                        sequence->value += sequence->entries[sequence->index].acceleration * 0.00027777778450399637f;
                    cam_offset_point_in_view_space(g_hero.motion.velocity,
                                     g_hero.motion.velocity, sequence->value);
                }
            }
        }
    }
}
