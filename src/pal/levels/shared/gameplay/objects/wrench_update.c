#include "include_asm.h"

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

typedef struct {
    u8 pad0[0x70];
    f32 f70;
    f32 f74;
    u8 pad78[0x68];
} LevelClass;
typedef struct {
    s32 i0;
    s32 i4;
    u8 pad8[0x14];
    s32 i1C;
    s32 i20;
    u8 pad24[8];
} CamMode;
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
extern void ref_L00_0038BF18_00(void *, void *);
extern void UpdateTrailStrips(void *);
extern void anim_start_blended_pal(void *, int, int, int);
extern void weapon_sync_anim_to_hero_pal(char *);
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
extern void part_spawn_weapon_impact_sparks_pal(char *);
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
extern void moby_trigger_nearby_response_pal(char *);
extern void hero_set_anim_mode_pal(int);
extern void snd_stop_voice(int);
extern int hero_play_sound(int, int);
extern void level_release_slot_list(void *);
extern int moby_is_in_special_class_range(char *);
extern float *moby_get_private_value_0(char *);
extern void LerpVector4(void *, void *, void *, float);
extern void part_l00_spawn_spark_pairs_pal(void *, int);

void wrench_update_pal(Moby *m)
{
    f32 vec[8][4] __attribute__((aligned(16)));
    WrenchVars *pv;
    float ang;
    Moby *t;
    Moby *t2;
    char *t3;
    char *mode;
    char *pos;
    VoicePoolRow *snd;
    float *r;
    float yaw;
    float diff;
    float lim;
    float range;
    float k;
    float sc;
    float d;
    float zf;
    float g;
    float top;
    LevelClass *cls;
    CamMode *cm;
    int ok;
    int found;
    int hit;
    int done;
    int far;

    pv = m->pvars;
    g_hero.items[0].switch_lock = 0;
    if (g_hero.items[0].state == HERO_ITEM_RELEASED) {
        return;
    }
    switch (m->state) {
    case 0:
        m->parent = g_hero.moby;
        if ((g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON)
            && (g_hero.moby->flags & 1)) {
            hud_add_moby_marker(m, 0xFF917267, 0, 0x25, -1, 4, 1.0f, 0.0f, 90.0f);
        }
        if (pv != 0 && pv->unk_70 != 0.0f) {
            ref_L00_0038BF18_00(UpdateTrailStrips, m);
        }
        if (g_current_weapon_channel == 0) {
            m->flags &= ~MOBY_GLOWS;
        } else {
            m->glow_color = 0x80909090;
            m->flags |= MOBY_GLOWS;
        }
        if (m->next_seq != 0) {
            if (m->next_seq == 0xE) {
                if (m->anim_flags & MOBY_ANIM_ENDED) {
                    anim_start_blended_pal(m, 1, 0, 4);
                }
                return;
            }
            if (g_hero.hide_wrench != 0) {
                if ((u8)(m->next_seq - 0xF) >= 2) {
                    anim_start_blended_pal(m, 0xF, 0, 3);
                } else if ((m->anim_flags & MOBY_ANIM_ENDED) && m->next_seq == 0xF) {
                    anim_start_blended_pal(m, 0x10, 0, 4);
                }
                return;
            }
            if ((u8)(m->next_seq - 0xF) < 2) {
                anim_start_blended_pal(m, 0xE, 0, 2);
                return;
            }
        }
        if ((m->anim_flags & MOBY_ANIM_ENDED) && g_hero.state.current != HERO_STATE_CRANK && g_hero.state.control_mode != 0x22
            && m->next_seq != 1) {
            anim_start_blended_pal(m, 1, 0, 4);
        }
        weapon_sync_anim_to_hero_pal(m);
        if (g_hero.state.current != HERO_STATE_WRENCH_COMBO && g_hero.state.current != HERO_STATE_ATTACK_BOUNCE && g_hero.state.current != HERO_STATE_GRIND_ATTACK
            && g_hero.state.current != HERO_STATE_MAGNET_ATTACK && g_hero.state.current != HERO_STATE_WRENCH_SLAM
            && m->next_seq >= 3 && m->next_seq < 6) {
            anim_start_blended_pal(m, 1, 0, 3);
        }
        t = g_hero.moby;
        if (t->next_seq != t->seq || t->next_frame - t->frame >= 3) {
            pv->unk_74 += 1;
        }
        m->anim_speed = g_hero.anim_speed;
        cm = &g_hero_l00_action_table[g_hero.attack_record];
        if (g_hero.state.control_mode != HERO_MODE_ATTACK && g_hero.state.current != HERO_STATE_GRIND_ATTACK) {
            return;
        }
        ok = 1;
        if (g_hero.anim_changing != 0 || g_hero.anim_frame < (f32)cm->i1C || (f32)cm->i20 < g_hero.anim_frame) {
            ok = 0;
        }
        found = 0;
        if (pv->unk_7C != pv->unk_74) {
            t2 = g_hero.moby;
            if (t2->seq == t2->next_seq) {
                if (t2->seq == 0x17) {
                    found = 1;
                    if (!(0.0f <= g_hero.anim_frame)) {
                        found = 0;
                    }
                } else if (t2->seq == 0x18) {
                    found = 1;
                    if (!(0.0f <= g_hero.anim_frame)) {
                        found = 0;
                    }
                } else if (t2->seq == 0x19) {
                    found = 1;
                    if (!(12.0f <= g_hero.anim_frame)) {
                        found = 0;
                    }
                } else if (t2->seq == 0x2B) {
                    found = 1;
                    if (!(23.0f <= g_hero.anim_frame)) {
                        found = 0;
                    }
                }
            }
        }
        if (found != 0) {
            pv->unk_70 = 1.0f;
            pv->unk_7C = pv->unk_74;
        }
        diff = 0.0f;
        yaw = g_hero.motion.rot[2];
        qcopy(g_hero.last_wrench_tip, g_hero.wrench_tip);
        qcopy(g_hero.last_wrench_handle, g_hero.wrench_handle);
        moby_transform_joint_to_world(m, 1, g_hero.wrench_tip);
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
            FastVecSub(vec[0], g_hero.wrench_tip, g_hero.wrench_handle);
            vec_scale_to_length(vec[0], vec[0], FastVecLength(vec[0]) + 0.17f);
            if (g_hero.state.control_mode != HERO_MODE_GRIND && g_hero.state.current != HERO_STATE_MAGNET_ATTACK && g_hero.state.current != HERO_STATE_WRENCH_SLAM) {
                diff = FastDiffRots(g_hero.motion.rot[2],
                                     fast_arc_tan(g_hero.wrench_tip[0] - g_hero.motion.pos[0],
                                                   g_hero.wrench_tip[1] - g_hero.motion.pos[1]));
                if (diff > 1.57079649f) {
                    ok = 0;
                }
                vec_scale_by_angle_limit((char *)vec[0]);
            }
            FastVecAdd(g_hero.wrench_tip, g_hero.wrench_handle, vec[0]);
            if (g_hero.state.current != HERO_STATE_GRIND_ATTACK && g_hero.state.current != HERO_STATE_MAGNET_ATTACK && diff < 1.22173059f
                && g_hero.state_timer >= 9) {
                qcopy(vec[0], g_hero.motion.pos);
                vec[0][2] = vec[0][2] + 0.5f;
                ang = fast_arc_tan(g_hero.wrench_tip[0] - g_hero.motion.pos[0], g_hero.wrench_tip[1] - g_hero.motion.pos[1]);
                qcopy(vec[1], g_hero.motion.pos);
                vec[1][2] = vec[1][2] + 0.5f;
                vec[2][0] = FastCos(ang) * 1.4f;
                vec[2][1] = FastSin(ang) * 1.4f;
                vec[2][2] = 0.0f;
                vec_scale_by_angle_limit((char *)vec[2]);
                FastVecAdd(vec[1], vec[1], vec[2]);
                if (g_hero.wrench_hit_latch == 0 && CollLine(vec[0], vec[1], 2, 0, 0) != 0 && GetCollHitMaterial() != 0
                    && ((char *)g_collision_result.moby == 0 || moby_is_missing_or_class_502((char *)g_collision_result.moby) != 0)) {
                    g_hero.wrench_hit_latch = 1;
                    PlayMobySound(2, 0, m);
                    part_spawn_weapon_impact_sparks_pal(m);
                    if ((char *)g_collision_result.moby != 0) {
                        if (g_hero.gravity_mode == HERO_GRAVITY_WORLD_DOWN) {
                            vec[3][0] = FastCos(yaw);
                            vec[3][1] = FastSin(yaw);
                            vec[3][2] = 0.0f;
                        } else {
                            qcopy(vec[3], g_hero.rot_matrix);
                        }
                        moby_queue_hit((char *)g_collision_result.moby, m, 0x10000, g_collision_result.point.f, vec[3], 1.0f);
                    }
                }
            }
            if (g_hero.state.current == HERO_STATE_WRENCH_SLAM && math_is_below_plane_within_depth(27.0f) != 0) {
                PlayMobySound(2, 0, m);
                qcopy(vec[0], g_hero.wrench_tip);
                qcopy(vec[1], vec[0]);
                hero_apply_mode_transform_reversed(vec[0], vec[0], 0.7f);
                hero_apply_mode_transform_reversed(vec[1], vec[1], -0.9f);
                if (CollLine(vec[0], vec[1], 2, 0, 0) != 0) {
                    part_spawn_weapon_impact_sparks_pal(m);
                }
            }
        }
        if (ok != 0) {
            cls = (LevelClass *)&g_weapon_l00_table[g_item_slot_to_record[ITEM_WRENCH]];
            sc = 1.0f;
            range = cls->f70;
            if (g_hero.state.current == HERO_STATE_WRENCH_SLAM) {
                range = cls->f74;
                sc = 1.55f;
            }
            vec[3][0] = FastCos(yaw);
            vec[3][1] = FastSin(yaw);
            vec[3][2] = 0.0f;
            make_hit_descriptor(vec[0], m, 0x10000, vec[3], range);
            vec_set_length_xy(vec[0], vec[0], sc);
            vec[0][2] = 1.0f;
            vec[0][3] = HIT_PUSH_MARK;
            ((CollQuery *)vec[0])->b19 = 1;
            ((CollQuery *)vec[0])->h1A = (u16)m->oclass;
            ((CollQuery *)vec[0])->b18 = 0;
            if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
                qzero_nc(vec[3]);
                vec_add_transformed_point(g_hero.moby, vec[3], 1.0f, 0.0f, 1.0f);
            }
            if (coll_sweep_segment_for_hit(g_hero.wrench_handle, g_hero.wrench_tip, g_hero.last_wrench_handle, g_hero.last_wrench_tip,
                                  g_hero.moby, (CollQuery *)vec[0], 5) != 0
                && (char *)g_collision_result.moby != 0 && record_is_current_flag_set() == 0 && g_hero.wrench_hit_latch == 0
                && ((char *)g_collision_result.moby == 0 || *(char **)((char *)g_collision_result.moby + 0x24) == 0
                    || *(s16 *)(*(char **)((char *)g_collision_result.moby + 0x24) + 0x46) != 0x14)) {
                g_hero.wrench_hit_latch = 1;
                PlayMobySound(record_is_current_byte_one(), 0, m);
                part_spawn_weapon_impact_sparks_pal(m);
            }
            FastVecSub(vec[5], g_hero.wrench_tip, g_hero.wrench_handle);
            vec_scale_to_length(vec[5], vec[5], FastVecLength(vec[5]) - 0.085f);
            FastVecAdd(vec[4], vec[5], g_hero.wrench_handle);
            g = 0.35f;
            if (g_hero.state.control_mode == HERO_MODE_GRIND) {
                g = 0.7f;
            }
            if (g_hero.state.current == HERO_STATE_WRENCH_SLAM) {
                g = 0.47f;
            }
            if (coll_process_hit(g, vec[4], 0, g_hero.moby, (CollQuery *)vec[0]) == 0) {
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
            PlayMobySound(record_is_current_byte_one(), 0, m);
            part_spawn_weapon_impact_sparks_pal(m);
        }
        break;
    case 10:
    case 11: {
        moby_update_transform_history_followers(((char *)&g_hero + 0x1A30), 0);
        m->parent = g_hero.moby;
        g_hero.items[0].switch_lock = 2;
        if (m->state == 10) {
            snd = VOICE_ROW(g_hero.sound_slots[1]);
            if (snd->voice.moby != g_hero.moby || snd->voice.state == VOICE_FREE) {
                g_hero.sound_slots[1] = PlayMobySound(0xB, 4, g_hero.moby);
            }
        }
        mat_apply_offset_to_object(m, 0.0f, 0.0f, 0.48869228f);
        if (g_hero.wrench_hit_latch != 0 && fast_dec_word_timer((char *)pv + 0x6C) != 0) {
            g_hero.wrench_hit_latch = 0;
        }
        pos = m->position;
        if (g_hero.gravity_mode == HERO_GRAVITY_WORLD_DOWN) {
            top = coll_probe_ground_height_below(pos, 0, 0.5f);
            zf = m->position[2];
            if (zf - top < 0.8f) {
                top = top + 0.55f;
                if (zf < top) {
                    ApproachValue(&m->position[2], top, 0.080000006f);
                } else {
                    ApproachValue(&m->position[2], top, 0.020000001f);
                }
            }
        }
        qcopy(vec[0], pos);
        if (m->state == 10) {
            qcopy(vec[1], g_hero.motion.platform_carry);
            FastVecScale(vec[1], vec[1], 0.98f);
            FastVecAdd(pos, pos, vec[1]);
            vec_scale_to_length(vec[1], pv->unk_40, pv->unk_60);
            FastVecAdd(pos, pos, vec[1]);
            pv->unk_64 = pv->unk_64 + 0.00136f;
            ApproachValue(&pv->unk_60, 0.0f, pv->unk_64);
            if (pv->unk_60 == 0.0f) {
                m->state = 11;
            }
        } else {
            qcopy(vec[1], g_hero.motion.platform_carry);
            FastVecScale(vec[1], vec[1], 0.98f);
            done = 0;
            FastVecAdd(pos, pos, vec[1]);
            moby_trigger_nearby_response_pal(m);
            FastVecSub(vec[1], ((char *)&g_hero + 0x1200), pos);
            pv->unk_64 = pv->unk_64 + 0.00036f;
            pv->unk_60 = pv->unk_60 + pv->unk_64;
            d = FastVecLength(vec[1]);
            if (d / pv->unk_60 < 4.0f && m->next_seq != 1) {
                anim_start_blended_pal(m, 1, 0, 4);
            }
            if (d <= pv->unk_60) {
                pv->unk_60 = d;
                done = 1;
            }
            vec_scale_to_length(vec[1], vec[1], pv->unk_60);
            FastVecAdd(pos, pos, vec[1]);
            if (d / pv->unk_60 < 3.0f && g_hero.anim_loop_frame != -1) {
                hero_set_anim_mode_pal(2);
                g_hero.queued_anim_frame = 0x1A;
                if (g_hero.sound_slots[1] != -1) {
                    snd = VOICE_ROW(g_hero.sound_slots[1]);
                    if (snd->voice.moby == g_hero.moby && snd->voice.state != VOICE_FREE) {
                        snd_stop_voice(g_hero.sound_slots[1]);
                    }
                }
                g_hero.sound_slots[1] = -1;
            }
            far = 0;
            if (g_hero.state.current == HERO_STATE_RIDE || g_hero.state.current == HERO_STATE_CUTSCENE || d > 32.0f) {
                far = 1;
            }
            if (done != 0 || far != 0) {
                if (far == 0) {
                    hero_play_sound(5, 0);
                }
                if (g_hero.sound_slots[1] != -1) {
                    snd = VOICE_ROW(g_hero.sound_slots[1]);
                    if (snd->voice.moby == g_hero.moby && snd->voice.state != VOICE_FREE) {
                        snd_stop_voice(g_hero.sound_slots[1]);
                    }
                }
                g_hero.sound_slots[1] = -1;
                level_release_slot_list(((char *)&g_hero + 0x1A30));
                g_hero.items[0].thrown = 0;
                m->state = 0;
            }
        }
        hit = 0;
        if (CollLine(vec[0], pos, 2, 0, 0) != 0 && GetCollHitMaterial() != 0
            && ((char *)g_collision_result.moby == 0 || moby_is_in_special_class_range((char *)g_collision_result.moby) == 0)) {
            hit = g_collision_result.surface != 0;
        }
        if (hit != 0 || pv->unk_76 != 0) {
            pv->unk_76 = 0;
            if (g_hero.wrench_hit_latch == 0) {
                pv->timer = 0x19;
                g_hero.wrench_hit_latch = 1;
                PlayMobySound(2, 0, m);
            }
            if (m->state == 10) {
                part_spawn_weapon_impact_sparks_pal(m);
                pv->unk_60 = pv->unk_60 * 0.5f;
                m->state = 11;
            }
        }
        k = 1.2f;
        if (m->state == 11) {
            k = -0.37f;
        }
        vec_scale_to_length(vec[4], pv->unk_40, k);
        make_hit_descriptor(vec[1], m, 0x10000, vec[4], (&g_weapon_l00_table[g_item_slot_to_record[ITEM_WRENCH]])->damage);
        vec[1][2] = 1.0f;
        if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
            qzero_nc(vec[1]);
            vec_add_transformed_point(g_hero.moby, vec[1], k, 0.0f, 1.0f);
        }
        vec[1][3] = HIT_PUSH_MARK;
        ((CollQuery *)vec[1])->b19 = 1;
        ((CollQuery *)vec[1])->h1A = *(u16 *)&g_hero.wrench_throw_flip + 1;
        ((CollQuery *)vec[1])->b18 = 0;
        moby_transform_joint_to_world(m, 1, vec[5]);
        if ((coll_process_hit(0.4f, vec[5], 0, g_hero.moby, (CollQuery *)vec[1]) != 0
             || (moby_transform_joint_to_world(m, 0, vec[5]), coll_process_hit(0.4f, vec[5], 0, g_hero.moby, (CollQuery *)vec[1]) != 0))
            && g_hero.wrench_hit_latch == 0 && (char *)g_collision_result.moby != 0) {
            t3 = *(char **)((char *)g_collision_result.moby + 0x24);
            if (t3 == 0 || *(s16 *)(t3 + 0x46) != 0x14) {
                r = moby_get_private_value_0((char *)g_collision_result.moby);
                if (r == 0 || *(s16 *)((char *)r + 0x1C) == 0 || *(char **)((char *)r + 0x18) != m) {
                    *(VecQuad *)vec[7] = *(VecQuad *)((char *)g_collision_result.moby + 0x10);
                    LerpVector4(vec[6], vec[5], vec[7], 0.5f);
                    part_l00_spawn_spark_pairs_pal(vec[6], 5);
                    pv->timer = 0x19;
                    g_hero.wrench_hit_latch = 1;
                    PlayMobySound(record_is_current_byte_one(), 0, m);
                }
            }
        }
        break;
    }
    }
}
