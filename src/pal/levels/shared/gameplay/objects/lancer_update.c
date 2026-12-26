/* func_PAL_L00_003AA2D8, the PAL copy of func_L00_003A6C30: the same C, with the frame timers
 * (D_L00_001AF6C0 to D_L00_001AF6CC, read whole here, and D_001A7390) scaled to 50 Hz,
 * the frame constants 10, 9 and 40 at 8, 7 and 33, and the 1/60 step at 1/50.
 * The null-candidate arm keeps two stores of the timer: the extra reference puts state in $s2.
 * Built with -g like its template.
 */
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "structs/pad.h"
#include "enums/item_id.h"
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct { u16 count; u16 pad; u32 maximum; u32 levels; } Statistics;
typedef struct RumbleWave { u8 b0,b1,b2,b3; u16 s4,s6,s8,s10,s12; u8 e,f; } RumbleWave;
typedef struct { char prefix[0x50]; float speed, rate; char middle[0x18]; float damage; char tail[0x6C]; } WeaponEntry;
typedef struct { float radius, spread, power, reserved; float position[4]; } MuzzleLight;

extern PadState g_pad_state;
extern u8 g_item_slot_to_record[];
extern Statistics g_progress_statistics[];
extern u32 g_frame_counter;
extern u32 g_current_map_index;
extern RumbleWave g_lancer_shot_rumble_waves[], g_lancer_held_rumble_waves[];
extern int g_game_l00_mode;
extern float g_lancer_horizontal_arc;
extern float g_lancer_range;
extern float g_lancer_vertical_arc;
extern int g_lancer_fire_held;
extern int g_lancer_state_short __attribute__((sda));
extern int g_lancer_state_int __attribute__((sda));
extern int g_other_weapon_state_short __attribute__((sda));
extern int g_other_weapon_state_int __attribute__((sda));
extern float g_camera_l00_position[4];
extern char *g_area_hit_targets[];
extern WeaponRow g_weapon_l00_table[];
extern MuzzleLight g_light_table[];

extern void lancer_init_pal(char *);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern int FastDecTimer(void *);
extern int fast_dec_word_timer(void *);
extern int fast_dec_float_timer(void *);
extern float *moby_get_private_value_0(char *);
extern int moby_is_in_special_class_range(char *);
extern void vec_build_spherical_offset(void *, float, float, float);
extern char *moby_get_or_find_target(void *, void *, float, float, float, float, float, int);
extern int get_ammo(int);
extern int weapon_spend_ammo(int, int);
extern void hud_add_moby_marker(void *, float, u32, void *, int, float, int, float, int);
extern float fast_vec_dist(void *, void *);
extern float math_fabs(float);
extern float IntToFloat(int);
extern void anim_start_blended_with_flags(void *, int, int, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern s32 hero_l00_set_move_state_pal(int, int);
extern void EmitParticleTrailLayers_pal(char *);
extern void part_spawn_line_at_moby_pal(char *);
extern void start_equipped_item_animation_pal(void);
extern void cancel_hero_item_animation_pal(void);
extern int gfx_add_point_light(void *, int, float, float);
extern int snd_play_from_class_bank(int, int, char *, int);
extern int PlayMobySound(int, int, char *);
extern int actuator_play_waves(RumbleWave *);
extern int actuator_is_channel_active(int);
extern char *CreateTargetedMovingEffect_pal(void *, char *, char *, float);
extern char *SpawnAimedShot_pal(void *, char *, char *);
extern int coll_process_hit(float, void *, int, void *, int);
extern void QueueMobyImpact(void *, void *);
extern void gravity_get_up_direction(void *, void *, int);
extern void part_l00_spawn_spark_burst_3_pal(void *, int, int);
extern void actuator_end_looping_waves(int);
extern void gfx_free_point_light(int);
extern void matrix_mul_vec3(void *, void *, void *);

#define TYPE(m) (*(short *)((m) + 0xAA))

/* Per-frame update of the lancer: locks onto a target, shows the HUD markers, fires and drives the beam (PAL: 50 Hz timings). */
void lancer_update_pal(char *moby)
{
    Vector muzzle, targetPosition, playerPoint, offset, direction;
    char damage[0x30] __attribute__((aligned(16)));
    Vector center;
    char *state = ((Moby *)moby)->pvars;
    Moby *target = 0;
    float previousRange, horizontal, vertical;
    int specialMode = g_hero.items[0].state == HERO_ITEM_RELEASED;

    if (g_game_l00_mode == 8)
        return;
    if (((Moby *)moby)->state == 0) {
        ((Moby *)moby)->state = 2;
        lancer_init_pal(moby);
    }
    horizontal = g_lancer_horizontal_arc;
    previousRange = g_lancer_range;
    if (TYPE(moby) == 0x5D2)
        g_lancer_range = 20.0f;
    else
        g_lancer_range = 30.0f;
    if (TYPE(moby) == 0x5D2)
        moby_transform_joint_to_world(moby, 0, muzzle);
    else {
        FastVecScale(muzzle, ((Moby *)moby)->rot_rows[1], -1.3f);
        FastVecAdd(muzzle, muzzle, ((Moby *)moby)->position);
    }
    {
        float *dst = (float *)(state + 0x14);
        dst[0] = muzzle[0];
        dst[1] = muzzle[1];
        dst[2] = muzzle[2];
    }
    FastVecScale(playerPoint, g_hero.moby->rot_rows[2], 0.75f);
    FastVecAdd(playerPoint, g_hero.motion.pos, playerPoint);
    vertical = g_lancer_vertical_arc;
    g_lancer_horizontal_arc = g_lancer_vertical_arc = 0.1047197655f;
    *(int *)(state + 0x2C) = 0;
    FastDecTimer(state + 6);
    {
        char *locked = *(char **)state;
        if (locked) {
            float *component;
            target = locked;
            component = moby_get_private_value_0(target);
            if (component) {
                FastVecScale(offset, target->rot_rows[2], component[4]);
                FastVecAdd(targetPosition, target->position, offset);
            } else {
                qcopy(targetPosition, target->position);
            }
            if (!locked || *(u8 *)(locked + 0x20) == 0xFE || *(u8 *)(locked + 0x20) == 0xFD
                || (component && *component <= 0.0f && !moby_is_in_special_class_range(locked))
                || !*(u8 *)(locked + 0x31) || g_hero.item_near_wall) {
                target = 0;
                *(short *)(state + 4) = -1;
                *(int *)state = 0;
                *(int *)(state + 8) = 0;
            } else {
                g_hero.unk_BF8 = locked;
            }
        }
    }
    if (!g_hero.item_mode && ((Moby *)moby)->state == 1 && !g_hero.item_near_wall && *(short *)(state + 6) == 0) {
        char *candidate;
        vec_build_spherical_offset(offset, 1.0f, g_hero.held_pose_rot[2], g_hero.held_pose_rot[1]);
        candidate = moby_get_or_find_target(playerPoint, offset, vertical, horizontal, previousRange, 0.7853982449f, 0.6108652949f, 1);
        if (candidate) {
            if (candidate == *(char **)(state + 0x30)) {
                if (fast_dec_word_timer(state + 0x34)) {
                    float *component;
                    target = candidate;
                    *(char **)state = target;
                    *(short *)(state + 4) = target->oclass;
                    *(int *)(state + 8) = 0;
                    *(short *)(state + 6) = ((s32)(TYPE(moby) == 0x5D2 ? g_lancer_state_short : g_other_weapon_state_short) * 5 + 2) / 6;
                    component = moby_get_private_value_0(candidate);
                    if (component) {
                        *(float *)(state + 8) = component[4];
                        FastVecScale(direction, *(char **)state + 0xE0, component[4]);
                        FastVecAdd(targetPosition, *(char **)state + 0x10, direction);
                    } else {
                        qcopy(targetPosition, *(char **)state + 0x10);
                    }
                }
            } else {
                *(int *)(state + 0x34) = ((s32)(TYPE(moby) == 0x5D2 ? g_lancer_state_int : g_other_weapon_state_int) * 5 + 2) / 6;
            }
        } else {
            *(int *)state = 0;
            *(short *)(state + 4) = -1;
            *(int *)(state + 8) = 0;
            target = 0;
            if (TYPE(moby) == 0x5D2)
                *(int *)(state + 0x34) = ((s32)g_lancer_state_int * 5 + 2) / 6;
            else
                *(int *)(state + 0x34) = ((s32)g_other_weapon_state_int * 5 + 2) / 6;
        }
        *(char **)(state + 0x30) = candidate;
    } else if (g_hero.item_mode) {
        *(int *)state = 0;
    }
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON || g_hero.item_mode) {
        hud_add_moby_marker(moby, 1.0f, *(float *)(state + 0xC) > 0.0f && get_ammo(-1) ? 0x600000FF : 0x600FFF0F, 0, 0x26, 0.0f, -1, 90.0f, 4);
    }
    if (*(char **)state) {
        float distance = fast_vec_dist(g_camera_l00_position, targetPosition);
        hud_add_moby_marker(moby, math_fabs(0.9f - distance * 0.006666667f * 0.65f), 0xFF0FFF0F, targetPosition, 0x26, 0.0f, -1, 90.0f, 4);
    }
    if (*(int *)(state + 0x28) > 0
        && (*(int *)(state + 0x28) > 6 || !(g_pad_state.held & g_hero.items[0].button_mask) || !get_ammo(-1)))
        (*(int *)(state + 0x28))--;
    if (((Moby *)moby)->seq == ((Moby *)moby)->next_seq && (((Moby *)moby)->anim_flags & 2))
        anim_start_blended_with_flags(moby, 1, 0, 2, 0);
    switch (((Moby *)moby)->state) {
    case 1: {
        int ready;
        if (g_hero.state.current == HERO_STATE_LOOK)
            hero_l00_set_move_state_pal(HERO_STATE_LOOK_WITH_WEAPON, 1);
        ready = 1;
        if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON)
        {
            ready = 0;
            if (fast_dec_word_timer(&g_hero.weapon_cooldown))
                ready = 1;
        }
        else
            g_hero.weapon_cooldown = 33;
        if (fast_dec_float_timer(state + 0xC) && !g_hero.item_use_locked && (g_pad_state.held & g_hero.items[0].button_mask) && ready) {
            if (weapon_spend_ammo(-1, 1)) {
                int count, i;
                g_lancer_fire_held = 1;
                if (g_progress_statistics[33].count < 0xFFFF)
                    g_progress_statistics[33].count++;
                if (((s32)g_frame_counter * 5 + 2) / 6 > g_progress_statistics[33].maximum)
                    g_progress_statistics[33].maximum = ((s32)g_frame_counter * 5 + 2) / 6;
                g_progress_statistics[33].levels = (g_progress_statistics[33].levels | (1u << g_current_map_index)) | 0x80000000u;
                if (TYPE(moby) == 0x5D2)
                    EmitParticleTrailLayers_pal(moby);
                else
                    part_spawn_line_at_moby_pal(moby);
                if (*(short *)(state + 0x10) == 0) {
                    start_equipped_item_animation_pal();
                    *(short *)(state + 0x10) = 1;
                }
                if (((Moby *)moby)->next_seq != 2)
                    anim_start_blended_pal(moby, 2, 0, 0);
                if (*(int *)(state + 0x24) == -1)
                    *(int *)(state + 0x24) = gfx_add_point_light(((Moby *)moby)->position, 0, 4.0f, 0.0f);
                *(int *)(state + 0x28) = 8;
                snd_play_from_class_bank(0, 0, moby, TYPE(moby));
                if (TYPE(moby) == 0x5D2)
                    actuator_play_waves(g_lancer_shot_rumble_waves);
                else if (*(int *)(state + 0x3C) < 0)
                    *(int *)(state + 0x3C) = actuator_play_waves(g_lancer_held_rumble_waves);
                if (TYPE(moby) == 0x5D2)
                    CreateTargetedMovingEffect_pal(muzzle, moby, target, previousRange);
                else
                    SpawnAimedShot_pal(muzzle, moby, target);
                {
                    WeaponEntry *entry = (WeaponEntry *)&g_weapon_l00_table[g_item_slot_to_record[ITEM_LANCER]];
                    *(float *)(state + 0xC) = 1.0f / entry->rate;
                }
                count = coll_process_hit(0.5f, muzzle, 0, moby, 0);
                for (i = 0; i < count; i++) {
                    float *component;
                    if (g_area_hit_targets[i] == g_hero.moby)
                        continue;
                    component = moby_get_private_value_0(g_area_hit_targets[i]);
                    if (!component)
                        continue;
                    *(int *)(damage + 0x14) = 0x10000;
                    *(int *)(damage + 0x20) = 1;
                    *(char **)(damage + 0x10) = moby;
                    *(float *)(damage + 0x1C) = (&g_weapon_l00_table[g_item_slot_to_record[ITEM_LANCER]])->damage;
                    FastVecSub(offset, g_area_hit_targets[i] + 0x10, muzzle);
                    vec_scale_to_length(offset, offset, (&g_weapon_l00_table[g_item_slot_to_record[ITEM_LANCER]])->shot_speed * 0.020000001f);
                    qcopy(damage, offset);
                    vec_scale_to_length(damage, damage, 1.0f);
                    *(float *)(damage + 0xC) = HIT_PUSH_MARK;
                    *(short *)(damage + 0x1A) = TYPE(moby);
                    *(u8 *)(damage + 0x18) = 1;
                    *(u8 *)(damage + 0x19) = 1;
                    QueueMobyImpact(g_area_hit_targets[i], damage);
                    gravity_get_up_direction(g_area_hit_targets[i] + 0x10, direction, 1);
                    FastVecScale(direction, direction, component[4]);
                    FastVecAdd(center, direction, g_area_hit_targets[i] + 0x10);
                    part_l00_spawn_spark_burst_3_pal(center, 0x19, 1);
                }
            } else {
                if ((g_pad_state.pressed & g_hero.items[0].button_mask) || g_lancer_fire_held == 1) {
                    PlayMobySound(1, 0, moby);
                    g_lancer_fire_held = 0;
                }
                {
                    WeaponEntry *entry = (WeaponEntry *)&g_weapon_l00_table[g_item_slot_to_record[ITEM_LANCER]];
                    *(float *)(state + 0xC) = 1.0f / entry->rate;
                }
            }
        }
        if (!((g_pad_state.held & g_hero.items[0].button_mask) && get_ammo(-1) && g_hero.item_anim_active)) {
            if (*(int *)(state + 0x3C) >= 0) {
                actuator_end_looping_waves(*(int *)(state + 0x3C));
                *(int *)(state + 0x3C) = -1;
            }
        }
        if (*(int *)(state + 0x3C) > 0 && !actuator_is_channel_active(*(int *)(state + 0x3C) - 1))
            *(int *)(state + 0x3C) = -1;
        if (!((g_pad_state.held & g_hero.items[0].button_mask) && get_ammo(-1))
            && !(g_hero.item_anim_frames < 8 && g_hero.item_anim_active)) {
            cancel_hero_item_animation_pal();
            *(short *)(state + 0x10) = 0;
        }
        break;
    }
    case 2:
        cancel_hero_item_animation_pal();
        if (fast_dec_float_timer(state + 0xC))
            ((Moby *)moby)->state = 1;
        break;
    }
    if (*(int *)(state + 0x24) != -1) {
        if (specialMode || *(int *)(state + 0x28) <= 0) {
            gfx_free_point_light(*(int *)(state + 0x24));
            *(int *)(state + 0x24) = -1;
        } else {
            float ratio;
            qzero_nc(offset);
            offset[0] = 2.0f;
            offset[2] = 2.0f;
            matrix_mul_vec3(offset, offset, g_hero.basis);
            (*(int *)(state + 0x24) + g_light_table)->position[0] = g_hero.motion.pos[0] + offset[0];
            (*(int *)(state + 0x24) + g_light_table)->position[1] = g_hero.motion.pos[1] + offset[1];
            (*(int *)(state + 0x24) + g_light_table)->position[2] = g_hero.motion.pos[2] + offset[2];
            (*(int *)(state + 0x24) + g_light_table)->position[3] = 4.0f;
            {
                float b;
                ratio = IntToFloat(*(int *)(state + 0x28));
                b = IntToFloat(8);
                ratio /= b;
                /* Both weapons light the muzzle the same way. */
                if (TYPE(moby) == 0x5D2) {
                    (*(int *)(state + 0x24) + g_light_table)->radius = ratio;
                    (*(int *)(state + 0x24) + g_light_table)->spread = ratio * 0.5f;
                    (*(int *)(state + 0x24) + g_light_table)->power = (*(int *)(state + 0x24) + g_light_table)->spread;
                } else {
                    (*(int *)(state + 0x24) + g_light_table)->radius = ratio;
                    (*(int *)(state + 0x24) + g_light_table)->spread = ratio * 0.5f;
                    (*(int *)(state + 0x24) + g_light_table)->power = (*(int *)(state + 0x24) + g_light_table)->spread;
                }
            }
        }
    }
}
