#include "common.h"
#include "moby_classes.h"
#include "pal_units.h"
#include "enums/game_mode.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/hero.h"
/* update_hero_item_mobys_pal, the PAL copy of update_hero_item_mobys: the same C, where rename MobyAnimAdvance becomes func_PAL_002A0F68; rename FilterTransformHistory becomes FilterTransformHistory_pal. */
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
} UpdateHeroItemMobysP;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 joint;
    /* 0x14 */ u8 pad_14[0x8];
    /* 0x1C */ s32 unk_1C;
} UpdateHeroItemMobysDef;

/* update_hero_item_mobys_pal: places the hero's item mobys (seven slots, up to three attachments each) on their
 * joints and drives the glow effect of slot 3's second attachment. RAC1 counterpart: update_hero_item_mobys
 * (func_L00_0020FC18, src/overlays/shared/hero_animation_slots.c); RAC2 adds the default argument, the third
 * attachment, the cinematic scaling and the quaternion/position blending. Its own unit for -G8.
 *
 * Source forms that matter here (all measured):
 * - joint_mtx is set in the outer loop and added as RAC1 does, (joint * 0x40) + (s32)joint_mtx. That keeps
 *   the joint matrix base out of the inner loop's invariant set, so loop.c still hoists the matrix pointer
 *   (sp+0x30) into the inner preheader, as retail stores it there.
 * - The slot pointer is computed inside the inner loop: loop.c hoists its 80 together with the body's, so the
 *   constant is reloaded after the mtlo and i/j land in s7/fp.
 * - The nested cinematic test lets loop.c hoist the constant 2, which reload rematerialises for both tests.
 * - random_range is a function-wide constant (RAC1: scale_ticks(0x78)); reload rematerialises it into v1.
 */

extern int g_current_game_mode_l00[] __attribute__((sda));
extern int g_hero_item_attach_enabled __attribute__((sda));
extern float g_hero_item_step_scale __attribute__((sda));
extern float g_hero_item_time_scale __attribute__((sda));
extern int g_level_frame_count_l00[] __attribute__((sda));
extern u8 g_hero_item_pose_buffer[], g_hero_pose_buffer_a[];
extern u8 g_item_pose_template_a[], g_hero_pose_buffer_b[];
extern u8 g_item_pose_template_b[], g_hero_pose_buffer_c[];
extern u8 g_item_pose_template_c[], g_hero_pose_buffer_d[];
extern u8 g_glow_records_l00[], g_hero_item_saved_pose[];
extern void func_PAL_002A0F68(void *);
extern void FilterTransformHistory_pal(void *, void *, int);
extern void PackPose(void *, void *, void *, int, int);

extern struct {
    u8 pad[0x2E0];
    float scale0[3];
    u8 gap[0x390 - 0x2EC];
    float scale1[3];
} g_hero_joint_eases;

/* Puts each item the hero carries on the right body joint every frame, and makes the glow on one of them. */
void update_hero_item_mobys_pal(void *value)
{
    union {
        float direction[4];
        VecQuad saved[2];
    } scratch __attribute__((aligned(16)));
    float quaternion[4] __attribute__((aligned(16)));
    float matrix[4][4] __attribute__((aligned(16)));
    int i, j, joint, first, second, third;
    Moby *moby;
    u8 *joint_mtx;
    int random_range = 100;

    if (!value)
        value = (int)g_hero.moby;
    for (i = 0; i < 7; i++) {
        if (g_current_game_mode_l00[0] == GAME_MODE_CUTSCENE || g_current_game_mode_l00[0] == GAME_MODE_SPACE) {
            if (!(i == 2 && g_hero.items[2].item_id == ITEM_MEGACORP_HELMET) && i != 1 && i != 4)
                continue;
        }
        joint_mtx = g_hero.joint_matrices;
        for (j = 0; j < 3; j++) {
            Hero *slot_mobys;
            if (j > 0 && i != 1 && i != 3 && i != 4)
                break;
            slot_mobys = (char *)&g_hero + i * 80;
            moby = slot_mobys->items[0].moby;
            if (j == 1)
                moby = slot_mobys->items[0].moby2;
            else if (j == 2)
                moby = slot_mobys->items[0].moby3;
            if (moby) {
                u8 *slot = (char *)&g_hero + i * 80;
                moby->light = g_hero.moby->light;
                {
                    UpdateHeroItemMobysDef *def = (unsigned char *)&g_weapon_table_l00[g_item_slot_to_record[*(int *)(slot + 0x1248)]].is_weapon;
                    joint = def->joint;
                    if (i == 1 && j == 1)
                        joint = 3;
                    if (slot[0x123A]) {
                        qcopy((char *)&g_hero + 0x1200 + i * 80, (char *)&g_hero + 0xC80 + joint * 64);
                        mat_get_euler_angles((u8 *)(joint * 64 + (int)joint_mtx), (char *)&g_hero + 0x1210 + i * 80);
                        func_PAL_002A0F68(moby);
                        refresh_moby_spatial_bounds(moby);
                        moby->flags &= ~MOBY_NO_BOUNDS;
                    } else {
                        qcopy(moby->position, (char *)&g_hero + 0xC80 + joint * 64);
                        if (!g_hero_item_attach_enabled || !def->unk_1C) {
                            if (i == 0)
                                FilterTransformHistory_pal(moby, (u8 *)(joint * 64 + (int)joint_mtx), 0);
                            first = hero_is_slot_item_wrench(i);
                            second = hero_is_slot_item_helmet(i);
                            third = hero_is_slot_item_boots(i);
                            if (!first && !second && !third)
                                func_PAL_002A0F68(moby);
                            refresh_moby_spatial_bounds(moby);
                            copy_matrix3x4(moby->rot_rows, (u8 *)(joint * 64 + (int)joint_mtx));
                            if (!first && !second && !third)
                                mat_normalize_columns(moby->rot_rows);
                            scratch.direction[0] = 1.0f;
                            scratch.direction[1] = 0;
                            scratch.direction[2] = 0;
                            matrix_mul_vec3(scratch.direction, scratch.direction, moby->rot_rows);
                            moby->rot[1] =
                                -fast_arc_tan(vec_length_xy(scratch.direction), scratch.direction[2]);
                            moby->rot[2] = fast_arc_tan(scratch.direction[0], scratch.direction[1]);
                            refresh_moby_spatial_bounds_from_basis(moby);
                            moby->flags |= MOBY_NO_UPDATE | MOBY_NO_BOUNDS;
                            if (first) {
                                PackPose(g_hero_item_pose_buffer, g_hero_pose_buffer_a, moby->pclass, 0, value);
                                moby->anim_time = 0;
                                *(int *)((char *)moby + 0x40) = 0;
                                moby->cur_frame_data = g_hero_pose_buffer_a;
                                moby->next_frame_data = g_hero_pose_buffer_a;
                            } else if (second) {
                                PackPose(g_item_pose_template_a, g_hero_pose_buffer_b, moby->pclass, 0, value);
                                moby->anim_time = 0;
                                *(int *)((char *)moby + 0x40) = 0;
                                moby->cur_frame_data = g_hero_pose_buffer_b;
                                moby->next_frame_data = g_hero_pose_buffer_b;
                            } else if (third) {
                                int k;
                                if (g_current_game_mode_l00[0] == GAME_MODE_CUTSCENE || g_current_game_mode_l00[0] == GAME_MODE_SPACE) {
                                    u8 *p = g_glow_records_l00;
                                    for (k = 1; k >= 0; k--, p += 64) {
                                        ((UpdateHeroItemMobysP *)p)->unk_20 = 1;
                                        ((UpdateHeroItemMobysP *)p)->unk_24 = 1;
                                        ((UpdateHeroItemMobysP *)p)->unk_28 = 1;
                                    }
                                } else {
                                    u8 *saved_pose = g_hero_item_saved_pose;
                                    scratch.saved[0] = *(VecQuad *)saved_pose;
                                    scratch.saved[1] = *(VecQuad *)(saved_pose + 0xB0);
                                    g_hero_joint_eases.scale0[0] = 1;
                                    g_hero_joint_eases.scale0[1] = 1;
                                    g_hero_joint_eases.scale0[2] = 1;
                                    g_hero_joint_eases.scale1[0] = 1;
                                    g_hero_joint_eases.scale1[1] = 1;
                                    g_hero_joint_eases.scale1[2] = 1;
                                }
                                if (!j) {
                                    PackPose(g_item_pose_template_b, g_hero_pose_buffer_c, moby->pclass, 0, value);
                                    moby->cur_frame_data = g_hero_pose_buffer_c;
                                    moby->next_frame_data = g_hero_pose_buffer_c;
                                } else {
                                    PackPose(g_item_pose_template_c, g_hero_pose_buffer_d, moby->pclass, 0, value);
                                    moby->cur_frame_data = g_hero_pose_buffer_d;
                                    moby->next_frame_data = g_hero_pose_buffer_d;
                                }
                                *(int *)((char *)moby + 0x40) = 0;
                                moby->anim_time = 0;
                                if (g_current_game_mode_l00[0] == GAME_MODE_CUTSCENE || g_current_game_mode_l00[0] == GAME_MODE_SPACE) {
                                    u8 *p = g_glow_records_l00;
                                    for (k = 1; k >= 0; k--, p += 64) {
                                        ((UpdateHeroItemMobysP *)p)->unk_20 = 0.01f;
                                        ((UpdateHeroItemMobysP *)p)->unk_24 = 0.01f;
                                        ((UpdateHeroItemMobysP *)p)->unk_28 = 0.01f;
                                    }
                                } else {
                                    *(VecQuad *)g_hero_item_saved_pose = scratch.saved[0];
                                    *(VecQuad *)(g_hero_item_saved_pose + 0xB0) = scratch.saved[1];
                                }
                            }
                        } else {
                            Hero *p;
                            func_PAL_002A0F68(moby);
                            if (!g_hero_item_attach_enabled || i != 0)
                                mat_get_euler_angles((u8 *)(joint * 64 + (int)joint_mtx), moby->rot);
                            else
                                FilterTransformHistory_pal(moby, (u8 *)(joint * 64 + (int)joint_mtx), 1);
                            p = &g_hero;
                            if (p->item_mode_blend > 0 && !p->item_mode) {
                                float step = g_hero_item_step_scale * PAL_ACCEL(PER_SEC_SQ(1));
                                math_step_value_toward_target((float *)&p->item_mode_blend, (float *)(&p->item_mode_blend_vel), 0.0f, step, step,
                                              g_hero_item_time_scale * PAL_SPEED(PER_SEC(1)));
                                matrix_mul_vec3(scratch.direction, p->view_offset, p);
                                FastVecAdd(scratch.direction, scratch.direction, p->motion.pos);
                                lerp_vector(moby->position, moby->position, scratch.direction, p->item_mode_blend);
                                mat_build_rotation_from_angles(&scratch.saved[1], moby->rot);
                                quaternion_nlerp(quaternion, &scratch.saved[1], p->view_quat, p->item_mode_blend);
                                quaternion_to_rotation_basis(quaternion, moby->rot_rows);
                                mat_get_euler_angles(moby->rot_rows, moby->rot);
                            }
                            refresh_moby_spatial_bounds(moby);
                            refresh_moby_spatial_bounds_from_basis(moby);
                            moby->flags |= MOBY_NO_UPDATE | MOBY_NO_BOUNDS;
                        }
                    }
                }
            }
            if (i == 3 && j == 1 && moby) {
                Hero *p = &g_hero;
                Moby *effect;
                Moby *created;
                if (!(u8 *)p->items[3].glow_moby) {
                    p->items[3].glow_moby = CreateMoby(MOBY_CLASS_PACK_GLOW);
                    if ((u8 *)p->items[3].glow_moby) {
                        p->items[3].glow_moby->glow_color = 0x801432D7;
                        created = (u8 *)p->items[3].glow_moby;
                        qcopy(created->position, p->motion.pos);
                        qcopy(created->rot, p->motion.rot);
                        created->draw_dist = 0x40;
                        ((u8 *)p->items[3].glow_moby)[0x31] = 1;
                        ((u8 *)p->items[3].glow_moby)[0x30] = 0;
                        p->items[3].glow_moby->flags = 0;
                        p->items[3].glow_moby->scale *= 1.3f;
                        refresh_moby_spatial_bounds((u8 *)p->items[3].glow_moby);
                    }
                }
                if ((u8 *)p->items[3].glow_moby) {
                    effect = (u8 *)p->items[3].glow_moby;
                    if (((effect->flags ^ 1) & 1) != 0) {
                        float angle;
                        int red, green, blue, color_red;
                        moby_transform_joint_point(moby, 8, matrix);
                        /* The glow position and its draw request, as one step. */
                        {
                            qcopy(p->glow_pos[3], matrix[3]);
                            hero_queue_glow_draw_routine();
                        }
                        qcopy(effect->position, matrix[3]);
                        copy_matrix3x4(effect->rot_rows, matrix);
                        refresh_moby_spatial_bounds(effect);
                        effect->light = p->moby->light;
                        angle = FastSin(((float)(g_level_frame_count_l00[0] % random_range) / IntToFloat(random_range)
                                               * 2.0f) * 3.1415927f + (-3.1415927f));
                        color_red = FloatToInt(angle * 90.0f);
                        green = FloatToInt(angle * 50.0f);
                        blue = FloatToInt(angle * 10.0f);
                        blue = ((blue + 20) << 16) | 0x80000000;
                        red = color_red + 215;
                        if (red > 255)
                            red = 255;
                        effect->flags |= MOBY_GLOWS;
                        effect->glow_color = blue | ((green + 50) << 8) | red;
                    }
                }
            }
        }
    }
}
