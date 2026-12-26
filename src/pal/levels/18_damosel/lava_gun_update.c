/* func_PAL_L18_0044C9C0, the PAL copy of func_L18_00447128: the same C, where rename func_002A7470 becomes func_PAL_002A7E68; rename func_0032D758 becomes func_PAL_0032F0B8; rename func_L18_002E0070 becomes func_PAL_L18_002E01E0; rename func_L00_0041A5C0 becomes func_PAL_L00_0041F868; rename func_L00_0041BAE8 becomes func_PAL_L00_00420D90; lit 10.0f becomes 12.0f. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselLavaGunVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0x14];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 handle;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 pad_4C[0x4];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
} DamoselLavaGunVars;

extern u8 g_sound_state[], g_item_slot_to_record[];
typedef struct DamoselInputView {
    u8 pad[0x1A0];
    int held, pressed;
} DamoselInputView;
extern DamoselInputView g_pad_state;
typedef struct DamoselWeaponView {
    u8 pad[0x70];
    float damage;
    u8 tail[0x6C];
} DamoselWeaponView;
extern u8 g_weapon_l18_table[];
typedef struct DamoselHitRecord {
    float direction[4];
    u8 pad10[8];
    u8 type, active;
    u16 classId;
    int pad1C, flag;
    u8 pad24[12];
} __attribute__((aligned(16))) DamoselHitRecord;

typedef int DamoselQuad __attribute__((mode(TI)));
extern u8 *g_lava_gun_entries __attribute__((sda));
extern u8 *g_lava_gun_slot_body __attribute__((sda));
extern u8 *g_lava_gun_buffer_b __attribute__((sda));
extern u8 *g_nearby_hit_targets[];
extern int g_hero_l18_busy_flag, g_game_l18_mode_state;
extern void table_clear_entry_flag(int);
extern int AcquireEntitySlot(void *, int, void *);
extern u8 *level_get_slot_body(int, int);
extern unsigned char *mem_align_up_sixteen_alt(void *);
extern void snd_stop_voice(int);
extern void anim_start_blended_with_flags(void *, int, int, int, int);
extern int fast_dec_word_timer(void *);
extern int get_ammo(int);
extern float math_spring_float_to_goal(void *, void *, float, float, float, float);
extern int weapon_spend_ammo(int, int);
extern int snd_is_voice_playing_for_owner(void *, int);
extern int PlayMobySound(int, int, void *);
extern void anim_start_blended_pal(void *, int, int, int);
extern int coll_process_hit(float, void *, int, void *, int);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void make_hit_descriptor(void *, void *, int, float, void *);
extern void QueueMobyImpact(void *, void *);
extern int StartAttachedEffect_pal(void *, int, void *);
extern s32 hero_l18_set_move_state_pal(int, int);
extern void vec_clear_128(void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void vec_compute_object_to_target(void *, void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void AppendVectorRingEntry(void *, void *, void *, int);
extern void lava_gun_update_blobs_pal(void *);
extern void lava_gun_update_ring_entries(void *);
extern void part_l00_update_effect_slots_2_pal(void *);
extern void gfx_add_draw_callback_third(void (*)(char *), void *);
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
    if (g_hero.items[0].state == HERO_ITEM_RELEASED && g_lava_gun_entries) {
        for (i = 0; i < 35; i++) {
            u8 *entry = g_lava_gun_entries + i * 64;
            if (*(int *)(entry + 0x38) >= 0) {
                table_clear_entry_flag(*(int *)(entry + 0x38));
                *(int *)(entry + 0x38) = -1;
            }
        }
    }
    if (!obj->state) {
        state->unk_34 = AcquireEntitySlot(obj, 0, &scratch);
        g_lava_gun_slot_body = level_get_slot_body(obj->oclass, state->unk_34);
        g_lava_gun_buffer_b = mem_align_up_sixteen_alt(g_lava_gun_slot_body + 0x33E0);
        g_lava_gun_entries = mem_align_up_sixteen_alt(g_lava_gun_buffer_b + 0x1F40);
        {
            int *word = (int *)(g_lava_gun_buffer_b + 0x1F30);
            for (i = 124; i >= 0; i--, word -= 16) *word = 1;
        }
        entry = g_lava_gun_slot_body + 0x33C4;
        for (i = 9; i >= 0; i--, entry -= 0x530) *(int *)entry = 0;
        {
            int invalid = -1;
            entry = g_lava_gun_entries + 0x8B8;
            for (i = 34; i >= 0; i--, entry -= 64) *(int *)entry = invalid;
        }
        state->unk_3C = 0; state->unk_48 = 0;
        state->unk_40 = 0; state->unk_44 = 0;
        state->unk_54 = 0; state->unk_50 = 0;
        state->unk_58 = 0; state->unk_5C = 0;
        state->unk_60 = 0; state->unk_64 = 0;
        obj->state = 1; state->handle = -1;
    }
    if (g_hero.items[0].state == HERO_ITEM_RELEASED) {
        int handle = state->handle;
        if (handle != -1) {
            u8 *p = g_sound_state + handle * 0x70;
            if (*(u8 **)(p + 0x88) == obj && p[0x74]) snd_stop_voice(handle);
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
        math_spring_float_to_goal(&state->unk_50, &state->unk_54, 10.0f, 0.009000001f, 0.0024f, 12.0f);
        if (state->unk_60 % 10 == 0) weapon_spend_ammo(-1, 1);
        ++state->unk_60;
        if (!snd_is_voice_playing_for_owner(obj, state->handle)) state->handle = PlayMobySound(0, 4, obj);
        if (obj->next_seq != 2) anim_start_blended_pal(obj, 2, 0, 0);
        count = coll_process_hit(0.5f, state, 16, obj, 0);
        if (count > 0) {
            targets = g_nearby_hit_targets;
            {
                int remaining = count;
                do {
                    if (*targets != g_hero.moby) {
                        FastVecSub(direction, *targets + 0x10, obj->position);
                        vec_scale_to_length(direction, direction, 1.0f);
                        vec_scale_to_length(&hit, &hit, 1.0f);
                        make_hit_descriptor(&hit, obj, 0x910000,
                            ((DamoselWeaponView *)(g_weapon_l18_table + g_item_slot_to_record[0x1D] * 0xE0))->damage,
                            direction);
                        hit.flag = 1;
                        *(DamoselQuad *)&hit = *(DamoselQuad *)direction;
                        hit.direction[3] = 5627.925f;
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
            u8 *p = g_sound_state + handle * 0x70;
            if (*(u8 **)(p + 0x88) == obj && p[0x74]) snd_stop_voice(handle);
        }
        state->handle = -1;
        if ((g_pad_state.pressed & g_hero.items[0].button_mask) && !get_ammo(-1) && !g_hero.item_use_locked) PlayMobySound(2, 0, obj);
        math_spring_float_to_goal(&state->unk_50, &state->unk_54, 0.0f, 0.072000004f, 0.012f, 0.15f);
        state->unk_60 = 0;
    }
    if (g_hero.state.current == HERO_STATE_LOOK) hero_l18_set_move_state_pal(HERO_STATE_LOOK_WITH_WEAPON, 1);
    moby_transform_joint_to_world(obj, 0, state);
    vec_clear_128(velocity);
    velocity[1] = -1.0f;
    matrix_mul_vec3(velocity, velocity, obj->rot_rows);
    velocity[2] += 0.02f;
    vec_scale_to_length(velocity, velocity, state->unk_50 * 0.05f);
    if (g_hero.lock_target) {
        g_hero.unk_BF8 = g_hero.lock_target;
        vec_compute_object_to_target(g_hero.lock_target, state, velocity, state->unk_50 * 0.05f);
        if (g_hero_l18_busy_flag) {
            FastVecScale(direction, obj->rot_rows[2], 0.02f);
            FastVecAdd(velocity, velocity, direction);
        } else {
            velocity[2] += 0.02f;
        }
    }
    qcopy(state->unk_10, state);
    if (g_hero.state.current) math_apply_axis_rotation_to_quat(velocity, velocity, g_hero.moby->rot_rows[1], -0.09817477f);
    if (state->unk_50 != 0.0f) AppendVectorRingEntry(obj, state, velocity, 33);
    state->unk_58 -= 0.1f;
    if (state->unk_58 <= -8.0f) state->unk_58 += 8.0f;
    state->unk_5C -= 0.025f;
    if (state->unk_5C <= -8.0f) state->unk_5C += 8.0f;
    if (state->unk_50 != 0.0f) {
        lava_gun_update_blobs_pal(obj); lava_gun_update_ring_entries(obj);
    } else {
        state->unk_44 = 0; state->unk_3C = 0;
        state->unk_48 = 0; state->unk_40 = 0;
    }
    part_l00_update_effect_slots_2_pal(obj);
    if (g_game_l18_mode_state != 2 && obj->in_view) gfx_add_draw_callback_third(lava_gun_draw_shot, obj);
}
