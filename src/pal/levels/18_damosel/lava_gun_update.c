#include "common.h"
#include "pal_units.h"
#include "enums/game_mode.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/hero.h"
#include "game/render.h"

extern void QueueMobyImpact(struct Moby *moby, struct HitInfo *request);
/* lava_l18_gun_update_pal, the PAL copy of lava_l18_gun_update: the same C, where rename anim_start_blended becomes anim_start_blended_pal; rename StartAttachedEffect becomes StartAttachedEffect_pal; rename hero_l18_set_move_state becomes hero_l18_set_move_state_pal; rename lava_gun_update_blobs becomes lava_gun_update_blobs_pal; rename part_l00_update_effect_slots_2 becomes part_l00_update_effect_slots_2_pal; lit 10.0f becomes 12.0f. */
#include "pvars/damosel_lava_gun.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "structs/pad.h"
#include "structs/voice.h"
#include "enums/item_id.h"
#include "vector_math.h"

extern WeaponRow g_weapon_table_l18[];
typedef struct DamoselHitRecord {
    float direction[4];
    u8 pad10[8];
    u8 type, active;
    u16 classId;
    int pad1C, flag;
    u8 pad24[12];
} __attribute__((aligned(16))) DamoselHitRecord;

extern u8 *g_lava_gun_ring_entries_l18 __attribute__((sda));
extern u8 *g_lava_gun_beam_slots_l18 __attribute__((sda));
extern u8 *g_lava_gun_buffer_b __attribute__((sda));
extern u8 *g_nearby_mobys_l18[];
extern int g_spherical_world_l18, g_current_game_mode_l18;
extern void anim_start_blended_pal(void *, int, int, int);
extern int coll_process_hit(float, void *, int, void *, int);
extern void make_hit_descriptor(void *, void *, int, float, void *);
extern int StartAttachedEffect_pal(void *, int, void *);
extern s32 hero_l18_set_move_state_pal(int, int);
extern void lava_gun_update_blobs_pal(void *);
extern void part_l00_update_effect_slots_2_pal(void *);
extern void lava_gun_draw_shot(char *);

/* Updates the lava gun: spends ammo, damages what the flame touches, and draws the shot (PAL: 50 Hz timings). */
void lava_l18_gun_update_pal(Moby *obj)
{
    float velocity[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    DamoselHitRecord hit;
    int scratch;
    DamoselLavaGunVars *state = obj->pvars;
    int i = 0, active, count;
    u8 *entry;
    u8 **targets;
    if (g_hero.items[0].state == HERO_ITEM_RELEASED && g_lava_gun_ring_entries_l18) {
        for (i = 0; i < 35; i++) {
            u8 *entry = g_lava_gun_ring_entries_l18 + i * 64;
            if (*(int *)(entry + 0x38) >= 0) {
                effect_slot_free(*(int *)(entry + 0x38));
                *(int *)(entry + 0x38) = -1;
            }
        }
    }
    if (!obj->state) {
        state->handle_2 = AcquireEntitySlot(obj, 0, &scratch);
        g_lava_gun_beam_slots_l18 = level_get_slot_body(obj->oclass, state->handle_2);
        g_lava_gun_buffer_b = mem_align_up_sixteen_alt(g_lava_gun_beam_slots_l18 + 0x33E0);
        g_lava_gun_ring_entries_l18 = mem_align_up_sixteen_alt(g_lava_gun_buffer_b + 0x1F40);
        {
            int *word = (int *)(g_lava_gun_buffer_b + 0x1F30);
            for (i = 124; i >= 0; i--, word -= 16) *word = 1;
        }
        entry = g_lava_gun_beam_slots_l18 + 0x33C4;
        for (i = 9; i >= 0; i--, entry -= 0x530) *(int *)entry = 0;
        {
            int invalid = -1;
            entry = g_lava_gun_ring_entries_l18 + 0x8B8;
            for (i = 34; i >= 0; i--, entry -= 64) *(int *)entry = invalid;
        }
        state->ring_tail = 0; state->ring_head = 0;
        state->ring_frames = 0; state->ring_count = 0;
        state->stream_accel = 0; state->stream_speed = 0;
        state->scroll = 0; state->scroll_2 = 0;
        state->fire_frames = 0; state->is_firing = 0;
        obj->state = 1; state->handle = -1;
    }
    if (g_hero.items[0].state == HERO_ITEM_RELEASED) {
        int handle = state->handle;
        if (handle != -1) {
            if (g_sound_state.voices[handle].moby == obj && g_sound_state.voices[handle].state) snd_stop_voice(handle);
        }
        state->handle = -1;
        return;
    }
    moby_transform_joint_to_world(obj, 0, state);
    if (obj->seq == obj->next_seq && (obj->anim_flags & MOBY_ANIM_ENDED)) anim_start_blended_with_flags(obj, 1, 0, 2, 0);
    active = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer((int *)&g_hero.weapon_cooldown)) active = 0;
    } else g_hero.weapon_cooldown = 33;
    if ((g_pad_state.held & g_hero.items[0].button_mask) && active && get_ammo(-1) && !g_hero.item_use_locked) {
        math_spring_float_to_goal(&state->stream_speed, &state->stream_accel, 10.0f, PAL_SPEED(0.0075f), PAL_SPEED(0.002f), PAL_SPEED(10.0f));
        if (state->fire_frames % 10 == 0) weapon_spend_ammo(-1, 1);
        ++state->fire_frames;
        if (!snd_is_voice_playing_for_owner(obj, state->handle)) state->handle = PlayMobySound(0, 4, obj);
        if (obj->next_seq != 2) anim_start_blended_pal(obj, 2, 0, 0);
        count = coll_process_hit(0.5f, state, 16, obj, 0);
        if (count > 0) {
            targets = g_nearby_mobys_l18;
            {
                int remaining = count;
                do {
                    if (*targets != g_hero.moby) {
                        FastVecSub(direction, *targets + 0x10, obj->position);
                        vec_scale_to_length(direction, direction, 1.0f);
                        vec_scale_to_length(&hit, &hit, 1.0f);
                        make_hit_descriptor(&hit, obj, 0x910000,
                            (&g_weapon_table_l18[g_item_slot_to_record[ITEM_LAVA_GUN]])->damage,
                            direction);
                        hit.flag = 1;
                        vec_copy(&hit, direction);
                        hit.direction[3] = HIT_PUSH_MARK;
                        hit.type = 9; hit.active = 1;
                        hit.classId = *(short *)(*targets + 0xAA);
                        QueueMobyImpact(*targets, &hit);
                        StartAttachedEffect_pal(*targets, 29, obj);
                        PlayMobySound(1, 0, obj);
                    }
                    ++targets;
                } while (--remaining);
            }
        }
    } else {
        int handle = state->handle;
        if (handle != -1) {
            if (g_sound_state.voices[handle].moby == obj && g_sound_state.voices[handle].state) snd_stop_voice(handle);
        }
        state->handle = -1;
        if ((g_pad_state.pressed & g_hero.items[0].button_mask) && !get_ammo(-1) && !g_hero.item_use_locked) PlayMobySound(2, 0, obj);
        math_spring_float_to_goal(&state->stream_speed, &state->stream_accel, 0.0f, PAL_SPEED(0.06f), PAL_SPEED(0.01f), PAL_SPEED(0.125f));
        state->fire_frames = 0;
    }
    if (g_hero.state.current == HERO_STATE_LOOK) hero_l18_set_move_state_pal(HERO_STATE_LOOK_WITH_WEAPON, 1);
    moby_transform_joint_to_world(obj, 0, state);
    vec_clear_128(velocity);
    velocity[1] = -1.0f;
    matrix_mul_vec3(velocity, velocity, obj->rot_rows);
    velocity[2] += 0.02f;
    vec_scale_to_length(velocity, velocity, state->stream_speed * 0.05f);
    if (g_hero.lock_target) {
        g_hero.aim_target = g_hero.lock_target;
        vec_compute_object_to_target(g_hero.lock_target, state, velocity, state->stream_speed * 0.05f);
        if (g_spherical_world_l18) {
            FastVecScale(direction, obj->rot_rows[2], 0.02f);
            FastVecAdd(velocity, velocity, direction);
        } else {
            velocity[2] += 0.02f;
        }
    }
    qcopy(state->nozzle, state);
    if (g_hero.state.current) math_apply_axis_rotation_to_quat(velocity, velocity, g_hero.moby->rot_rows[1], -0.09817477f);
    if (state->stream_speed != 0.0f) AppendVectorRingEntry(obj, state, velocity, 33);
    state->scroll -= 0.1f;
    if (state->scroll <= -8.0f) state->scroll += 8.0f;
    state->scroll_2 -= 0.025f;
    if (state->scroll_2 <= -8.0f) state->scroll_2 += 8.0f;
    if (state->stream_speed != 0.0f) {
        lava_gun_update_blobs_pal(obj); lava_gun_update_ring_entries(obj);
    } else {
        state->ring_count = 0; state->ring_tail = 0;
        state->ring_head = 0; state->ring_frames = 0;
    }
    part_l00_update_effect_slots_2_pal(obj);
    if (g_current_game_mode_l18 != GAME_MODE_CUTSCENE && obj->in_view) gfx_add_draw_callback_third(lava_gun_draw_shot, obj);
}
