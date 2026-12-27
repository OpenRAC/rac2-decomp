#include "common.h"
#include "enums/bot_command.h"
#include "pal_units.h"
#include "game/hero.h"
#include "game/audio.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/collision.h"
#include "globals/hero_tuning_block.h"

#include "structs/voice.h"
#include "structs/hero.h"
#include "game/animation.h"
#include "structs/moby.h"

extern void giant_clank_update_weapons_pal(void);
extern void AdvanceHeroAnimation_pal(void);
extern void UpdateHeroInputAndHistory_pal(void);
extern int hero_find_ledge_grab_pal(void *, void *, void *);
extern void UpdateHeroMotionResponseParameters_pal(void);
extern int coll_sweep_from_object(void *, void *, float, float, int, int, float, int, int);
extern void hero_update_actions_pal(void);
extern void UpdateDelayedSounds_pal(void);
extern void UpdateHeroGlowAndExtraManipulators_pal(void);
extern void UpdateHeroJointEffect_pal(void);
extern void hero_update_held_object_pal(void);
extern HeroTuningBlock g_hero_joint_eases_l22;
extern int g_hero_flag_a;
extern volatile unsigned char g_cheat_big_head_clank[] MACRO_ADDR;
extern float g_hero_update_rate __attribute__((sda));

/* Runs the hero's per-frame update for the current vehicle or mode, calling the movement, camera and effect updates in order (PAL). */
void hero_update_pal(void) {
    float vec[4] __attribute__((aligned(16)));
    AdvanceHeroAnimation_pal();
    UpdateHeroInputAndHistory_pal();
    hero_process_action_command();
    {
        Hero *hero = (Hero *)(&g_hero);
        if (hero->vehicle_mode == HERO_AS_CLANK) {
            hero_find_ledge_grab_pal(hero->motion.pos, hero->motion.rot, hero->ledge_pull_pos);
            UpdateHeroMotionResponseParameters_pal();
        }
        if (hero->vehicle_mode == HERO_AS_GIANT_CLANK) {
            if (hero->state.current == HERO_STATE_GIANT_CLANK_JUMP) {
                snd_update_slot_object(8, hero->moby, 10);
            } else {
                int effect_slot = hero->sound_slots[0];
                if (effect_slot != -1) {
                    VoicePoolRow *entry = VOICE_ROW(effect_slot);
                    if (entry->voice.moby == (void *)hero->moby && entry->voice.state)
                        snd_stop_voice(effect_slot);
                }
                {
                    Hero *hero = (Hero *)(&g_hero);
                    hero->sound_slots[0] = -1;
                }
            }
            {
                Hero *hero = (Hero *)(&g_hero);
                if ((int)hero->ground_moby) {
                    vec_add_transformed_point(hero->moby, vec, 0, 0, 2.5f);
                    FastVecAdd(vec, vec, hero->motion.pos);
                    coll_sweep_from_object(hero->moby, vec, 4, 100, 0x80000, 0, 1, 1, 0);
                }
                if (hero->locked_on && hero->stick_magnitude > 0.15f && !hero->lock_no_strafe) {
                    float angle;
                    g_hero_joint_eases_l22.unk_1498 = PAL_ACCEL(0.27f);
                    g_hero_joint_eases_l22.unk_1494 = PAL_ACCEL(0.037f);
                    g_hero_joint_eases_l22.unk_1334 = PAL_ACCEL(0.025f);
                    g_hero_joint_eases_l22.unk_1338 = PAL_ACCEL(0.27f);
                    if (g_hero_flag_a) angle = hero_get_direction_angle_delta(hero->lock_dir, 0);
                    else angle = fast_subtract_rotations(hero->lock_yaw, hero->motion.rot[2]);
                    g_hero_joint_eases_l22.angle = angle;
                    g_hero_joint_eases_l22.negative_angle = -angle;
                }
            }
        }
    }
    hero_update_actions_pal();
    RebuildRegionObjectMembership();
    {
        Hero *hero = (Hero *)(&g_hero);
        if (!hero->vehicle_mode) return;
        UpdateDelayedSounds_pal();
        attachment_update_all();
        if (!hero->vehicle_mode) return;
        hero_update_moby_from_hero();
        gfx_fade_screen_effect();
        ApplyHeroAxisScales();
        if (hero->vehicle_mode == HERO_AS_CLANK) {
            g_hero_joint_eases_l22.rate = g_hero_update_rate;
            UpdateHeroGlowAndExtraManipulators_pal();
            UpdateHeroJointEffect_pal();
            hero_update_held_object_pal();
            if (hero->bot_command) {
                PlayMobySound((char *)hero->bot_command + 0x10, 0, hero->moby);
                hero->antenna_flash_timer = 0x2F;
                hero->antenna_flash_kind = hero->bot_command;
            }
            hero->bot_command = BOT_COMMAND_NONE;
        }
    }
    {
        char *pos = &g_hero.motion;
        Hero *hero = (Hero *)(pos - 0x80);
        coll_clear_map_bits_around_pos(pos);
        if (hero->vehicle_mode == 2) {
            if (*g_cheat_big_head_clank) g_hero_joint_eases_l22.unk_13EC = g_hero_update_rate * 1.4f;
            if (hero->attack_record_frames < 10000) ++hero->attack_record_frames;
            UpdateHeroGlowAndExtraManipulators_pal();
            companion_update_carry_anim();
            giant_clank_update_weapons_pal();
            if ((((Moby *)(*(char * *)&hero->moby))->flags ^ 1) & 1) {
                moby_transform_joint_to_world(hero->moby, 6, vec);
                qcopy(pos + 0x1F90, vec);
                hero_queue_glow_draw_routine();
            }
        }
        UpdateHeroMobyProbedHeightBounds();
    }
    light_moby_from_zones(g_hero.moby);
}
