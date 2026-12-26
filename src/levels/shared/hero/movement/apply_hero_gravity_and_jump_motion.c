#include "common.h"
#include "structs/voice.h"
#include "structs/hero.h"
#include "enums/item_id.h"

extern int hero_slot_item_id(int);
extern void hero_apply_mode_transform(void *, void *, float);
extern float cam_get_view_space_height(void *);
extern void cam_set_view_space_height(void *, void *, float);
extern void cam_offset_point_in_view_space(void *, void *, float);
extern void FastVecSub(void *, void *, void *);
extern f32 ApproachValue(float *, float, float);
extern float square_root(float);
extern void snd_update_slot_object(int, int, int);
extern void snd_stop_voice(int);
/* The EE passes the three floats independently of the two integer arguments. */
extern void hero_build_relative_point(void *, float, float, float, int);
extern int CollLine(void *, void *, int, int, int);

extern unsigned char g_item_owned_flags[] MACRO_ADDR;
extern SoundVoices g_sound_state;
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
        char *hero = (char *)&g_hero;
        int state = *(int *)(hero + 0x2294), age;

        if (!((state == 27 && *(int *)(hero + 0x1B8) < 10) ||
              (state == 137 && (age = *(int *)(hero + 0x1B8)) < 12) ||
              (state == 72 && *(int *)(hero + 0x1B8) < 13))) {
            if (*(int *)(hero + 0x1B8) < *(short *)(hero + 0x4AC)) {
                cam_set_view_space_height(hero + 0xF0, hero + 0xF0, 0.0f);
                hero_apply_mode_transform(hero + 0xF0, hero + 0xF0, 0.013333334f);
            } else if (*(unsigned char *)(hero + 0x49C)) {
                cam_set_view_space_height(hero + 0xF0, hero + 0xF0, 0.0f);
                hero_apply_mode_transform(hero + 0xF0, hero + 0xF0, 0.015000001f);
            } else {
                float fall_speed;

                hero_apply_mode_transform(hero + 0xF0, hero + 0xF0, *(float *)(hero + 0x520));
                fall_speed = cam_get_view_space_height(hero + 0xF0);
                if (fall_speed < -*(float *)(hero + 0x4A0))
                    fall_speed = -*(float *)(hero + 0x4A0);
                cam_set_view_space_height(hero + 0xF0, hero + 0xF0, fall_speed);
            }
        }
    }
    {
        char *hero = (char *)&g_hero;

        if (*(int *)(hero + 0x2294) == 14) {
            speed = 0.116666675f;
            near = 0;
            if (g_item_owned_flags[ITEM_HELI_PACK] && *(short *)(hero + 0x24FC) == 0)
                near = hero_slot_item_id(3) == ITEM_THRUSTER_PACK;
            {
                char *position = &g_hero.motion;

                FastVecSub(offset, position, position + 0x3E0);
                distance = cam_get_view_space_height(offset);
                clear = 1;
                if (near) {
                    char *hero = position - 0x80;

                    if (!*(unsigned char *)(hero + 0x49E)) {
                        snd_update_slot_object(4, *(int *)(hero + 0x2290), 13);
                    } else {
                        int index = *(int *)(hero + 0x243C);

                        if (index != -1) {
                            VoicePoolRow *entry = VOICE_ROW(index);

                            if ((int)entry->voice.moby == *(int *)(hero + 0x2290) &&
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
                char *hero = (char *)&g_hero;

                if (*(short *)(hero + 0x24FC) == 0) {
                    if (clear)
                        speed *= 1.25f;
                }
            }
            {
                char *hero = (char *)&g_hero;

                if (*(int *)(hero + 0x1B8) < 8) {
                    current_speed = cam_get_view_space_height(hero + 0xF0);
                    if (current_speed < speed)
                        ApproachValue(&current_speed, speed, 0.041666668f);
                    cam_set_view_space_height(hero + 0xF0, hero + 0xF0, current_speed);
                }
            }
        } else {
            int zero = 0;
            Hero *hero_check;

            if (*(float *)(hero + 0x4B0) == 0.0f && *(float *)(hero + 0x4B4) == 0.0f)
                zero = 1;
            if ((g_pad_pressed_flags[0] & 0x40) || zero ||
                (hero_check = (char *)&g_hero, hero_check->state.current == HERO_STATE_WATER_JUMP)) {
                char *hero = (char *)&g_hero;

                if (*(float *)(hero + 0x4A8) < *(float *)(hero + 0x50C) &&
                    *(int *)(hero + 0x1B8) <= *(short *)(hero + 0x518)) {
                    *(float *)(hero + 0x4A8) +=
                        (*(float *)(hero + 0x50C) - *(float *)(hero + 0x508)) /
                        (float)*(short *)(hero + 0x518);
                    if (*(float *)(hero + 0x50C) < *(float *)(hero + 0x4A8))
                        *(float *)(hero + 0x4A8) = *(float *)(hero + 0x50C);
                    *(float *)(hero + 0x4B0) +=
                        square_root(*(float *)(hero + 0x4A8) * 2.0f * *(float *)(hero + 0x520)) -
                        *(float *)(hero + 0x4B4) - *(float *)(hero + 0x4B0);
                }
            }
            {
                char *hero = (char *)&g_hero;

                if (*(int *)(hero + 0x1B8) >= *(short *)(hero + 0x4AC) &&
                    *(float *)(hero + 0x4B0) > 0.0f) {
                    cam_offset_point_in_view_space(hero + 0xF0, hero + 0xF0, *(float *)(hero + 0x4B0));
                    *(float *)(hero + 0x4B4) += *(float *)(hero + 0x4B0);
                    *(float *)(hero + 0x4B0) = 0.0f;
                }
            }
            {
                char *hero = (char *)&g_hero;

                if (*(unsigned char *)(hero + 0x49D) &&
                    *(int *)(hero + 0x1B8) >= *(int *)(hero + 0x430) &&
                    *(int *)(hero + 0x1B8) < *(int *)(hero + 0x434)) {
                    HeroMotionSequence *sequence = (HeroMotionSequence *)(hero + 0x430);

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
