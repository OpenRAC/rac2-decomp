#include "common.h"
#include "structs/voice.h"
#include "structs/hero.h"
extern void companion_update_carry_anim(void);
extern void hero_update_effect_slot(void);
extern void vec_add_transformed_point(void *, void *, float, float, float);
extern void FastVecAdd(void *, void *, void *);
extern void moby_transform_joint_to_world(void *, int, void *);

extern void AdvanceHeroAnimation(void);
extern void UpdateHeroInputAndHistory(void);
extern void hero_process_action_command(void);
extern int hero_find_ledge_grab(void *, void *, void *);
extern void UpdateHeroMotionResponseParameters(void);
extern void snd_update_slot_object(int, void *, int);
extern void snd_stop_voice(int);
extern int coll_sweep_from_object(void *, void *, float, float, int, int, float, int, int);
extern float hero_get_direction_angle_delta(void *, int);
extern float fast_subtract_rotations(float, float);
extern void hero_update_actions(void);
extern void RebuildRegionObjectMembership(void);
extern void UpdateDelayedSounds(void);
extern void attachment_update_all(void);
extern void hero_update_moby_from_hero(void);
extern void gfx_fade_screen_effect(void);
extern void ApplyHeroAxisScales(void);
extern void UpdateHeroGlowAndExtraManipulators(void);
extern void UpdateHeroJointEffect(void);
extern void hero_update_held_object(void);
extern int PlayMobySound(void *, int, void *);
extern void coll_clear_map_bits_around_pos(void *);
extern void hero_queue_glow_draw_routine(void);
extern void UpdateHeroMobyProbedHeightBounds(void);
extern void func_002A677C(void *);
extern SoundVoices g_sound_state;
typedef struct {
    char pad0[0x11DC]; float rate;
    char pad11e0[0x12F8 - 0x11E0]; float negative_angle;
    char pad12fc[0x1334 - 0x12FC]; float field1334, field1338;
    char pad133c[0x13EC - 0x133C]; float field13ec;
    char pad13f0[0x1458 - 0x13F0]; float angle;
    char pad145c[0x1494 - 0x145C]; float field1494, field1498;
} UpdateCamera;
extern UpdateCamera g_hero_tuning_block;
extern int g_hero_flag_a;
/* Retail reads this byte only inside the mode-2 path (002AAD00..002AAD08).
 * Preserve that conditional access rather than speculating it before the guard.
 * Its owning allocation's extent is unknown, so retain an incomplete declaration. */
extern volatile unsigned char g_state_flag_b[] MACRO_ADDR;
extern float g_hero_update_rate __attribute__((sda));

/* Runs the hero's per-frame update for the current vehicle or mode, calling the movement, camera and effect updates in order. */
void hero_update(void) {
    float vec[4] __attribute__((aligned(16)));
    AdvanceHeroAnimation();
    UpdateHeroInputAndHistory();
    hero_process_action_command();
    {
        Hero *hero = &g_hero;
        if (hero->vehicle_mode == 1) {
            hero_find_ledge_grab(hero->motion.pos, hero->motion.rot, hero->unk_550);
            UpdateHeroMotionResponseParameters();
        }
        if (hero->vehicle_mode == 2) {
            if (hero->state.current == 0x5B) {
                snd_update_slot_object(8, (void *)hero->moby, 10);
            } else {
                int effect_slot = hero->sound_slots[0];
                if (effect_slot != -1) {
                    VoicePoolRow *entry = VOICE_ROW(effect_slot);
                    if (entry->voice.moby == (void *)hero->moby && entry->voice.state)
                        snd_stop_voice(effect_slot);
                }
                {
                    Hero *hero = &g_hero;
                    hero->sound_slots[0] = -1;
                }
            }
            {
                Hero *hero = &g_hero;
                if ((int)hero->ground_moby) {
                    vec_add_transformed_point((void *)hero->moby, vec, 0, 0, 2.5f);
                    FastVecAdd(vec, vec, hero->motion.pos);
                    coll_sweep_from_object((void *)hero->moby, vec, 4, 100, 0x80000, 0, 1, 1, 0);
                }
                if (hero->locked_on && hero->stick_magnitude > 0.15f && !hero->lock_no_strafe) {
                    float angle;
                    {
                        UpdateCamera *camera = &g_hero_tuning_block;
                        camera->field1498 = 0.27f;
                        camera->field1494 = 0.037f;
                        camera->field1334 = 0.025f;
                        camera->field1338 = 0.27f;
                    }
                    if (g_hero_flag_a) angle = hero_get_direction_angle_delta(hero->items[6].lock_dir, 0);
                    else angle = fast_subtract_rotations(hero->lock_yaw, hero->motion.rot[2]);
                    {
                        UpdateCamera *camera = &g_hero_tuning_block;
                        camera->angle = angle;
                        camera->negative_angle = -angle;
                    }
                }
            }
        }
    }
    hero_update_actions();
    RebuildRegionObjectMembership();
    {
        Hero *hero = &g_hero;
        if (!hero->vehicle_mode) return;
        UpdateDelayedSounds();
        attachment_update_all();
        if (!hero->vehicle_mode) return;
        hero_update_moby_from_hero();
        gfx_fade_screen_effect();
        ApplyHeroAxisScales();
        if (hero->vehicle_mode == 1) {
            g_hero_tuning_block.rate = g_hero_update_rate;
            UpdateHeroGlowAndExtraManipulators();
            UpdateHeroJointEffect();
            hero_update_held_object();
            if ((char *)hero->antenna_flash_request) {
                PlayMobySound((char *)hero->antenna_flash_request + 0x10, 0, (void *)hero->moby);
                hero->antenna_flash_timer = 0x39;
                hero->antenna_flash_kind = *(u16 *)&hero->antenna_flash_request;
            }
            hero->antenna_flash_request = 0;
        }
    }
    {
        char *pos = &g_hero.motion;
        char *hero = pos - 0x80;
        coll_clear_map_bits_around_pos(pos);
        if (*(u8 *)(hero + 0x22B4) == 2) {
            if (*g_state_flag_b) g_hero_tuning_block.field13ec = g_hero_update_rate * 1.4f;
            if (*(short *)(hero + 0x1E2) < 10000) ++*(u16 *)(hero + 0x1E2);
            UpdateHeroGlowAndExtraManipulators();
            companion_update_carry_anim();
            hero_update_effect_slot();
            if ((*(u16 *)(*(char **)(hero + 0x2290) + 0x34) ^ 1) & 1) {
                moby_transform_joint_to_world(*(void **)(hero + 0x2290), 6, vec);
                qcopy(pos + 0x1F90, vec);
                hero_queue_glow_draw_routine();
            }
        }
        UpdateHeroMobyProbedHeightBounds();
    }
    func_002A677C(g_hero.moby);
}
