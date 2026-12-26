#include "names.h"
/* func_L00_0038BF18 (27 places), in a unit of its own for its profile:
   -O2 -G8 -ffunction-sections -frac2-keep-block-order -frac2-hazard-labels.
   keep-block-order puts case 0 before the 10/11 body, as retail's `b` to it requires;
   hazard-labels keeps the threshold chain's join label on the mtc1 hazard nop.
   The two quadword clears are qzero_nc: retail recomputes the hero address and reloads
   1.0f right after each `sq $zero`, which is CSE forgetting its table at a volatile asm
   with no clobber. The stack is one vec[8][4] scratch array, since this compiler never
   shares stack slots between block-scope locals. The arm offset `pv + 0x40` is written
   out at each use: gcse then carries it in one register across both arms (retail's s5),
   which is what leaves %hi(g_hero) in s6. */
#include "common.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct WrenchVars {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ u8 pad_50[0x10];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ u8 pad_68[0x4];
    /* 0x6C */ s32 timer;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s16 unk_74;
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ u8 pad_78[0x4];
    /* 0x7C */ s16 unk_7C;
} WrenchVars;


/* the level-class table entry, 0xE0 bytes */
typedef struct {
    u8 pad0[0x70];
    f32 f70;
    f32 f74;
    u8 pad78[0x68];
} LevelClass;

/* the camera-mode table entry, 0x2C bytes */
typedef struct {
    s32 i0;
    s32 i4;
    u8 pad8[0x14];
    s32 i1C;
    s32 i20;
    u8 pad24[8];
} CamMode;

/* the collision query's result */

/* the query passed to the collision tests */
typedef struct {
    f32 v[4];
    char *moby;
    s32 mask;
    s8 b18;
    s8 b19;
    u16 h1A;
    f32 f1C;
    s32 i20;
} CollQuery;

extern u8 g_item_slot_to_record[];
extern SoundVoices g_sound_state;
extern WeaponRow g_weapon_l00_table[];
extern CamMode g_hero_l00_action_table[];
extern CollisionHit g_collision_result __attribute__((aligned(16)));
extern char *g_area_hit_targets __attribute__((nosda));
extern int g_current_weapon_channel;

extern void hud_add_moby_marker(void *, int, int, int, int, int, float, float, float);
/* The binder: func_L00_002E6EF8 in 23 programs, its twin func_L08_002F2D10 in levels 08, 09,
   19 and 30, so the call carries a name without an address. */
extern void ref_L00_0038BF18_00(void *, void *);
extern void UpdateTrailStrips(void *);
extern void anim_start_blended(void *, int, int, int);
extern void weapon_sync_anim_to_hero(char *);
extern float fast_arc_tan(float, float);
extern float FastAddRotations(float, float);
extern float FastDiffRots(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern void vec_set_length_xy(void *, void *, float);
extern float FastVecLength(void *);
extern void vec_scale_by_angle_limit(char *);
extern int CollLine(void *, void *, int, void *, void *);
extern int GetCollHitMaterial(void);
extern int moby_is_missing_or_class_502(char *);
extern int PlayMobySound(int, int, void *);
extern void part_spawn_weapon_impact_sparks(char *);
extern void moby_queue_hit(void *, void *, int, void *, void *, float);
extern int math_is_below_plane_within_depth(float);
extern void hero_apply_mode_transform_reversed(void *, void *, float);
extern void make_hit_descriptor(void *, void *, int, void *, float);
extern void vec_add_transformed_point(void *, void *, float, float, float);
extern int coll_sweep_segment_for_hit(char *, char *, char *, char *, void *, void *, int);
extern int record_is_current_flag_set(void);
extern int record_is_current_byte_one(void);
extern int coll_process_hit(float, void *, int, void *, void *);
extern void moby_update_transform_history_followers(void *, int);
extern void mat_apply_offset_to_object(void *, float, float, float);
extern int fast_dec_word_timer(void *);
extern float coll_probe_ground_height_below(void *, int, float);
extern float ApproachValue(float *, float, float);
extern void moby_trigger_nearby_response(char *);
extern void hero_set_anim_mode(int);
extern void snd_stop_voice(int);
extern int hero_play_sound(int, int);
extern void level_release_slot_list(void *);
extern int moby_is_in_special_class_range(char *);
extern float *moby_get_private_value_0(char *);
extern void LerpVector4(void *, void *, void *, float);
extern void part_l00_spawn_spark_pairs(void *, int);


/* Updates the hero's wrench object: checks what the swing hits, and handles the throw out and the return to the hero. */
void wrench_update(Moby *moby)
{
    f32 vectors[8][4] __attribute__((aligned(16)));
    WrenchVars *vars;
    float angle;
    Moby *hero_moby;
    Moby *hero_moby_check;
    char *hit_class;
    char *mode;
    char *pos;
    VoicePoolRow *sound;
    float *link;
    float yaw;
    float yaw_diff;
    float lim;
    float range;
    float pull;
    float reach_scale;
    float distance_to_hero;
    float moby_z;
    float check_radius;
    float ground_z;
    LevelClass *level_class;
    CamMode *cam_mode;
    int can_hit;
    int swing_allowed;
    int did_hit;
    int arrived;
    int too_far;

    vars = moby->pvars;
    g_hero.items[0].switch_lock = 0;
    if (g_hero.items[0].state == HERO_ITEM_RELEASED) {
        return;
    }
    switch (moby->state) {
    case 0:
        moby->parent = g_hero.moby;
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON)
            && (g_hero.moby->flags & 1)) {
            hud_add_moby_marker(moby, 0xFF917267, 0, 0x25, -1, 4, 1.0f, 0.0f, 90.0f);
        }
        if (vars != 0 && vars->unk_70 != 0.0f) {
            ref_L00_0038BF18_00(UpdateTrailStrips, moby);
        }
        if (g_current_weapon_channel == 0) {
            moby->flags &= ~0x10;
        } else {
            moby->glow_color = 0x80909090;
            moby->flags |= 0x10;
        }
        if (moby->next_seq != 0) {
            if (moby->next_seq == 0xE) {
                if (moby->anim_flags & 2) {
                    anim_start_blended(moby, 1, 0, 5);
                }
                return;
            }
            if (g_hero.hide_wrench != 0) {
                if ((u8)(moby->next_seq - 0xF) >= 2) {
                    anim_start_blended(moby, 0xF, 0, 4);
                } else if ((moby->anim_flags & 2) && moby->next_seq == 0xF) {
                    anim_start_blended(moby, 0x10, 0, 5);
                }
                return;
            }
            if ((u8)(moby->next_seq - 0xF) < 2) {
                anim_start_blended(moby, 0xE, 0, 2);
                return;
            }
        }
        if ((moby->anim_flags & 2) && g_hero.state.current != HERO_STATE_CRANK && g_hero.state.control_mode != 0x22
            && moby->next_seq != 1) {
            anim_start_blended(moby, 1, 0, 5);
        }
        weapon_sync_anim_to_hero(moby);
        if (g_hero.state.current != HERO_STATE_WRENCH_COMBO && g_hero.state.current != HERO_STATE_ATTACK_BOUNCE && g_hero.state.current != HERO_STATE_GRIND_ATTACK
            && g_hero.state.current != HERO_STATE_MAGNET_ATTACK && g_hero.state.current != HERO_STATE_WRENCH_SLAM
            && moby->next_seq >= 3 && moby->next_seq < 6) {
            anim_start_blended(moby, 1, 0, 4);
        }
        hero_moby = g_hero.moby;
        if (hero_moby->next_seq != hero_moby->seq || hero_moby->next_frame - hero_moby->frame >= 3) {
            vars->unk_74 += 1;
        }
        moby->anim_speed = g_hero.anim_speed;
        cam_mode = &g_hero_l00_action_table[g_hero.attack_record];
        if (g_hero.state.control_mode != HERO_MODE_ATTACK && g_hero.state.current != HERO_STATE_GRIND_ATTACK) {
            return;
        }
        can_hit = 1;
        if (g_hero.anim_changing != 0 || g_hero.anim_frame < (f32)cam_mode->i1C || (f32)cam_mode->i20 < g_hero.anim_frame) {
            can_hit = 0;
        }
        swing_allowed = 0;
        if (vars->unk_7C != vars->unk_74) {
            hero_moby_check = g_hero.moby;
            if (hero_moby_check->seq == hero_moby_check->next_seq) {
                if (hero_moby_check->seq == 0x17) {
                    swing_allowed = 1;
                    if (!(0.0f <= g_hero.anim_frame)) {
                        swing_allowed = 0;
                    }
                } else if (hero_moby_check->seq == 0x18) {
                    swing_allowed = 1;
                    if (!(0.0f <= g_hero.anim_frame)) {
                        swing_allowed = 0;
                    }
                } else if (hero_moby_check->seq == 0x19) {
                    swing_allowed = 1;
                    if (!(12.0f <= g_hero.anim_frame)) {
                        swing_allowed = 0;
                    }
                } else if (hero_moby_check->seq == 0x2B) {
                    swing_allowed = 1;
                    if (!(23.0f <= g_hero.anim_frame)) {
                        swing_allowed = 0;
                    }
                }
            }
        }
        if (swing_allowed != 0) {
            vars->unk_70 = 1.0f;
            vars->unk_7C = vars->unk_74;
        }
        yaw_diff = 0.0f;
        yaw = g_hero.motion.rot[2];
        qcopy(g_hero.last_wrench_tip, g_hero.wrench_tip);
        qcopy(g_hero.last_wrench_handle, g_hero.wrench_handle);
        moby_transform_joint_to_world(moby, 1, g_hero.wrench_tip);
        moby_transform_joint_to_world(g_hero.moby, 0, g_hero.wrench_handle);
        if (g_hero.state.current == HERO_STATE_WRENCH_COMBO || g_hero.state.current == HERO_STATE_MAGNET_ATTACK || g_hero.state.current == HERO_STATE_GRIND_ATTACK) {
            yaw = fast_arc_tan(g_hero.wrench_tip[0] - g_hero.motion.pos[0], g_hero.wrench_tip[1] - g_hero.motion.pos[1]);
            if (g_hero_l00_action_table[g_hero.attack_record].i4 == 1) {
                yaw = FastAddRotations(yaw, -1.57079649f);
            } else {
                yaw = FastAddRotations(yaw, 1.57079649f);
            }
        }
        {
            FastVecSub(vectors[0], g_hero.wrench_tip, g_hero.wrench_handle);
            vec_scale_to_length(vectors[0], vectors[0], FastVecLength(vectors[0]) + 0.17f);
            if (g_hero.state.control_mode != HERO_MODE_GRIND && g_hero.state.current != HERO_STATE_MAGNET_ATTACK && g_hero.state.current != HERO_STATE_WRENCH_SLAM) {
                yaw_diff = FastDiffRots(g_hero.motion.rot[2],
                                     fast_arc_tan(g_hero.wrench_tip[0] - g_hero.motion.pos[0],
                                                   g_hero.wrench_tip[1] - g_hero.motion.pos[1]));
                if (yaw_diff > 1.57079649f) {
                    can_hit = 0;
                }
                vec_scale_by_angle_limit((char *)vectors[0]);
            }
            FastVecAdd(g_hero.wrench_tip, g_hero.wrench_handle, vectors[0]);
            if (g_hero.state.current != HERO_STATE_GRIND_ATTACK && g_hero.state.current != HERO_STATE_MAGNET_ATTACK && yaw_diff < 1.22173059f
                && g_hero.state_timer >= 11) {
                qcopy(vectors[0], g_hero.motion.pos);
                vectors[0][2] = vectors[0][2] + 0.5f;
                angle = fast_arc_tan(g_hero.wrench_tip[0] - g_hero.motion.pos[0], g_hero.wrench_tip[1] - g_hero.motion.pos[1]);
                qcopy(vectors[1], g_hero.motion.pos);
                vectors[1][2] = vectors[1][2] + 0.5f;
                vectors[2][0] = FastCos(angle) * 1.4f;
                vectors[2][1] = FastSin(angle) * 1.4f;
                vectors[2][2] = 0.0f;
                vec_scale_by_angle_limit((char *)vectors[2]);
                FastVecAdd(vectors[1], vectors[1], vectors[2]);
                if (g_hero.wrench_hit_latch == 0 && CollLine(vectors[0], vectors[1], 2, 0, 0) != 0 && GetCollHitMaterial() != 0
                    && ((char *)g_collision_result.moby == 0 || moby_is_missing_or_class_502((char *)g_collision_result.moby) != 0)) {
                    g_hero.wrench_hit_latch = 1;
                    PlayMobySound(2, 0, moby);
                    part_spawn_weapon_impact_sparks(moby);
                    if ((char *)g_collision_result.moby != 0) {
                        if (g_hero.gravity_mode == HERO_GRAVITY_WORLD_DOWN) {
                            vectors[3][0] = FastCos(yaw);
                            vectors[3][1] = FastSin(yaw);
                            vectors[3][2] = 0.0f;
                        } else {
                            qcopy(vectors[3], g_hero.rot_matrix);
                        }
                        moby_queue_hit((char *)g_collision_result.moby, moby, 0x10000, g_collision_result.point.f, vectors[3], 1.0f);
                    }
                }
            }
            if (g_hero.state.current == HERO_STATE_WRENCH_SLAM && math_is_below_plane_within_depth(27.0f) != 0) {
                PlayMobySound(2, 0, moby);
                qcopy(vectors[0], g_hero.wrench_tip);
                qcopy(vectors[1], vectors[0]);
                hero_apply_mode_transform_reversed(vectors[0], vectors[0], 0.7f);
                hero_apply_mode_transform_reversed(vectors[1], vectors[1], -0.9f);
                if (CollLine(vectors[0], vectors[1], 2, 0, 0) != 0) {
                    part_spawn_weapon_impact_sparks(moby);
                }
            }
        }
        if (can_hit != 0) {
            level_class = (LevelClass *)&g_weapon_l00_table[g_item_slot_to_record[ITEM_WRENCH]];
            reach_scale = 1.0f;
            range = level_class->f70;
            if (g_hero.state.current == HERO_STATE_WRENCH_SLAM) {
                range = level_class->f74;
                reach_scale = 1.55f;
            }
            vectors[3][0] = FastCos(yaw);
            vectors[3][1] = FastSin(yaw);
            vectors[3][2] = 0.0f;
            make_hit_descriptor(vectors[0], moby, 0x10000, vectors[3], range);
            vec_set_length_xy(vectors[0], vectors[0], reach_scale);
            vectors[0][2] = 1.0f;
            vectors[0][3] = HIT_PUSH_MARK;
            ((CollQuery *)vectors[0])->b19 = 1;
            ((CollQuery *)vectors[0])->h1A = (u16)moby->oclass;
            ((CollQuery *)vectors[0])->b18 = 0;
            if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                qzero_nc(vectors[3]);
                vec_add_transformed_point(g_hero.moby, vectors[3], 1.0f, 0.0f, 1.0f);
            }
            if (coll_sweep_segment_for_hit(g_hero.wrench_handle, g_hero.wrench_tip, g_hero.last_wrench_handle, g_hero.last_wrench_tip,
                                  g_hero.moby, (CollQuery *)vectors[0], 5) != 0
                && (char *)g_collision_result.moby != 0 && record_is_current_flag_set() == 0 && g_hero.wrench_hit_latch == 0
                && ((char *)g_collision_result.moby == 0 || *(char **)((char *)g_collision_result.moby + 0x24) == 0
                    || *(s16 *)(*(char **)((char *)g_collision_result.moby + 0x24) + 0x46) != 0x14)) {
                g_hero.wrench_hit_latch = 1;
                PlayMobySound(record_is_current_byte_one(), 0, moby);
                part_spawn_weapon_impact_sparks(moby);
            }
            FastVecSub(vectors[5], g_hero.wrench_tip, g_hero.wrench_handle);
            vec_scale_to_length(vectors[5], vectors[5], FastVecLength(vectors[5]) - 0.085f);
            FastVecAdd(vectors[4], vectors[5], g_hero.wrench_handle);
            check_radius = 0.35f;
            if (g_hero.state.control_mode == HERO_MODE_GRIND) {
                check_radius = 0.7f;
            }
            if (g_hero.state.current == HERO_STATE_WRENCH_SLAM) {
                check_radius = 0.47f;
            }
            if (coll_process_hit(check_radius, vectors[4], 0, g_hero.moby, (CollQuery *)vectors[0]) == 0) {
                return;
            }
            if (g_area_hit_targets != 0 && *(char **)(g_area_hit_targets + 0x24) != 0
                && *(s16 *)(*(char **)(g_area_hit_targets + 0x24) + 0x46) == 0x12) {
                return;
            }
            if (record_is_current_flag_set() != 0) {
                return;
            }
            if (g_hero.wrench_hit_latch != 0) {
                return;
            }
            g_hero.wrench_hit_latch = 1;
            PlayMobySound(record_is_current_byte_one(), 0, moby);
            part_spawn_weapon_impact_sparks(moby);
        }
        break;
    case 10:
    case 11: {
        moby_update_transform_history_followers(((char *)&g_hero + 0x1A30), 0);
        moby->parent = g_hero.moby;
        g_hero.items[0].switch_lock = 2;
        if (moby->state == 10) {
            sound = VOICE_ROW(g_hero.sound_slots[1]);
            if (sound->voice.moby != g_hero.moby || sound->voice.state == VOICE_FREE) {
                g_hero.sound_slots[1] = PlayMobySound(0xB, 4, g_hero.moby);
            }
        }
        mat_apply_offset_to_object(moby, 0.0f, 0.0f, 0.40724355f);
        if (g_hero.wrench_hit_latch != 0 && fast_dec_word_timer((char *)vars + 0x6C) != 0) {
            g_hero.wrench_hit_latch = 0;
        }
        pos = moby->position;
        if (g_hero.gravity_mode == HERO_GRAVITY_WORLD_DOWN) {
            ground_z = coll_probe_ground_height_below(pos, 0, 0.5f);
            moby_z = moby->position[2];
            if (moby_z - ground_z < 0.8f) {
                ground_z = ground_z + 0.55f;
                if (moby_z < ground_z) {
                    ApproachValue(&moby->position[2], ground_z, 0.06666667f);
                } else {
                    ApproachValue(&moby->position[2], ground_z, 0.016666668f);
                }
            }
        }
        qcopy(vectors[0], pos);
        if (moby->state == 10) {
            qcopy(vectors[1], g_hero.motion.platform_carry);
            FastVecScale(vectors[1], vectors[1], 0.98f);
            FastVecAdd(pos, pos, vectors[1]);
            vec_scale_to_length(vectors[1], vars->unk_40, vars->unk_60);
            FastVecAdd(pos, pos, vectors[1]);
            vars->unk_64 = vars->unk_64 + 0.000787037017f;
            ApproachValue(&vars->unk_60, 0.0f, vars->unk_64);
            if (vars->unk_60 == 0.0f) {
                moby->state = 11;
            }
        } else {
            qcopy(vectors[1], g_hero.motion.platform_carry);
            FastVecScale(vectors[1], vectors[1], 0.98f);
            arrived = 0;
            FastVecAdd(pos, pos, vectors[1]);
            moby_trigger_nearby_response(moby);
            FastVecSub(vectors[1], ((char *)&g_hero + 0x1200), pos);
            vars->unk_64 = vars->unk_64 + 0.00025f;
            vars->unk_60 = vars->unk_60 + vars->unk_64;
            distance_to_hero = FastVecLength(vectors[1]);
            if (distance_to_hero / vars->unk_60 < 5.0f && moby->next_seq != 1) {
                anim_start_blended(moby, 1, 0, 5);
            }
            if (distance_to_hero <= vars->unk_60) {
                vars->unk_60 = distance_to_hero;
                arrived = 1;
            }
            vec_scale_to_length(vectors[1], vectors[1], vars->unk_60);
            FastVecAdd(pos, pos, vectors[1]);
            if (distance_to_hero / vars->unk_60 < 4.0f && g_hero.anim_loop_frame != -1) {
                hero_set_anim_mode(2);
                g_hero.queued_anim_frame = 0x1A;
                if (g_hero.sound_slots[1] != -1) {
                    sound = VOICE_ROW(g_hero.sound_slots[1]);
                    if (sound->voice.moby == g_hero.moby && sound->voice.state != VOICE_FREE) {
                        snd_stop_voice(g_hero.sound_slots[1]);
                    }
                }
                g_hero.sound_slots[1] = -1;
            }
            too_far = 0;
            if (g_hero.state.current == HERO_STATE_RIDE || g_hero.state.current == HERO_STATE_CUTSCENE || distance_to_hero > 32.0f) {
                too_far = 1;
            }
            if (arrived != 0 || too_far != 0) {
                if (too_far == 0) {
                    hero_play_sound(5, 0);
                }
                if (g_hero.sound_slots[1] != -1) {
                    sound = VOICE_ROW(g_hero.sound_slots[1]);
                    if (sound->voice.moby == g_hero.moby && sound->voice.state != VOICE_FREE) {
                        snd_stop_voice(g_hero.sound_slots[1]);
                    }
                }
                g_hero.sound_slots[1] = -1;
                level_release_slot_list(((char *)&g_hero + 0x1A30));
                g_hero.items[0].thrown = 0;
                moby->state = 0;
            }
        }
        did_hit = 0;
        if (CollLine(vectors[0], pos, 2, 0, 0) != 0 && GetCollHitMaterial() != 0
            && ((char *)g_collision_result.moby == 0 || moby_is_in_special_class_range((char *)g_collision_result.moby) == 0)) {
            did_hit = g_collision_result.surface != 0;
        }
        if (did_hit != 0 || vars->unk_76 != 0) {
            vars->unk_76 = 0;
            if (g_hero.wrench_hit_latch == 0) {
                vars->timer = 0x1E;
                g_hero.wrench_hit_latch = 1;
                PlayMobySound(2, 0, moby);
            }
            if (moby->state == 10) {
                part_spawn_weapon_impact_sparks(moby);
                vars->unk_60 = vars->unk_60 * 0.5f;
                moby->state = 11;
            }
        }
        pull = 1.2f;
        if (moby->state == 11) {
            pull = -0.37f;
        }
        vec_scale_to_length(vectors[4], vars->unk_40, pull);
        make_hit_descriptor(vectors[1], moby, 0x10000, vectors[4], (&g_weapon_l00_table[g_item_slot_to_record[ITEM_WRENCH]])->damage);
        vectors[1][2] = 1.0f;
        if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
            qzero_nc(vectors[1]);
            vec_add_transformed_point(g_hero.moby, vectors[1], pull, 0.0f, 1.0f);
        }
        vectors[1][3] = HIT_PUSH_MARK;
        ((CollQuery *)vectors[1])->b19 = 1;
        ((CollQuery *)vectors[1])->h1A = *(u16 *)&g_hero.wrench_throw_flip + 1;
        ((CollQuery *)vectors[1])->b18 = 0;
        moby_transform_joint_to_world(moby, 1, vectors[5]);
        if ((coll_process_hit(0.4f, vectors[5], 0, g_hero.moby, (CollQuery *)vectors[1]) != 0
             || (moby_transform_joint_to_world(moby, 0, vectors[5]), coll_process_hit(0.4f, vectors[5], 0, g_hero.moby, (CollQuery *)vectors[1]) != 0))
            && g_hero.wrench_hit_latch == 0 && (char *)g_collision_result.moby != 0) {
            hit_class = *(char **)((char *)g_collision_result.moby + 0x24);
            if (hit_class == 0 || *(s16 *)(hit_class + 0x46) != 0x14) {
                link = moby_get_private_value_0((char *)g_collision_result.moby);
                if (link == 0 || *(s16 *)((char *)link + 0x1C) == 0 || *(char **)((char *)link + 0x18) != moby) {
                    *(VecQuad *)vectors[7] = *(VecQuad *)((char *)g_collision_result.moby + 0x10);
                    LerpVector4(vectors[6], vectors[5], vectors[7], 0.5f);
                    part_l00_spawn_spark_pairs(vectors[6], 5);
                    vars->timer = 0x1E;
                    g_hero.wrench_hit_latch = 1;
                    PlayMobySound(record_is_current_byte_one(), 0, moby);
                }
            }
        }
        break;
    }
    }
}
