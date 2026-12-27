#include "common.h"
#include "structs/cuboid.h"
#include "structs/path.h"
#include "structs/moby.h"
#include "structs/moby_anim.h"
#include "structs/hero.h"
#include "structs/collision.h"
#include "globals/scene_playback_state.h"
#include "structs/camera.h"
#include "units.h"
#include "enums/cheat.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/math.h"
#include "globals/ship_trail_state.h"
#include "structs/moby_blocks.h"

extern unsigned char *g_burst_particle_color_table;
extern void cancel_hero_item_animation(void);
extern void UpdateHeroSlotCallbacks(void);
extern void hero_hide_mobys(void);
extern void hero_stop_slot_sounds(void);
extern void hero_clear_queued_anim(void);
extern void light_moby_from_zones(Moby *);

extern void draw_world_quad(void *, void *, int);
extern void gfx_init_quad_packet_state(void *, int, int, int);

extern char *g_moby_pool_start_l01 MACRO_ADDR;
extern unsigned char *g_particle_texture_table_l01;

typedef struct {
    Vec4 velocity;
    char pad10[0x10];
    int flags;
    char pad24[0xC];
    int frame;
    float gain;
    float distance;
    int pad3C;
    int sound;
} MotionState;

extern int g_level_frame_count_l01[] __attribute__((sda));
extern Cuboid *g_cuboids_l01[] __attribute__((sda));
extern float g_coll_ground_height_l01;
extern int coll_sweep_from_object(void *, void *, float, int, float, float, int, int, int);
extern int coll_capsule(float, void *, int, void *, float);
extern int moby_push_out_of_wall(void *, void *, void *, void *);

typedef struct { char *p[6]; } Sep6;

extern Sep6 g_number_separators;

extern char g_str_number_format_millions[];

extern char g_str_number_format_thousands[];

extern char g_str_number_format_plain[];

extern int sprintf(char *dst, char *fmt, ...);

extern WeaponRow g_weapon_table_l01[];

extern s32 g_current_game_mode_l01[] __attribute__((sda));

extern void AdvanceHeroAnimation(void);

extern void UpdateHeroInputAndHistory(void);

extern void func_002ADDC8(void);

extern void func_002C37C8(void);

extern void RebuildRegionObjectMembership(void);

extern void UpdateDelayedSounds(void);

extern void hero_update_moby_from_hero(void);

extern void gfx_fade_screen_effect(void);

extern void ApplyHeroAxisScales(void);

extern void coll_clear_map_bits_around_pos(void *a0);

extern void UpdateHeroMobyProbedHeightBounds(void);

extern void hero_empty_hook(int a0, int a1);

extern char g_weapon_ammo_type_table_l01[];

extern unsigned char g_screen_mode_flag[];

extern void func_002BEB90(unsigned long, unsigned long);

extern void *g_hero_moby;

extern float g_hero_move_speed_threshold;

extern unsigned short *g_moby_group_lists_l01[];

extern unsigned short *level_moby_groups[];

extern int level_moby_table_m __asm__("level_moby_table") MACRO_ADDR;

extern LevelPath *g_paths_l01[];

typedef struct {
    int path;
    float radius;
    int volumes[6];
    int lists[12];
    int mobys[11];
    /* Each switch is positive to turn its effect on, negative to turn it off, 0 to leave it. */
    signed char updates;
    signed char draws;
    signed char tests_camera; /* the camera is tested, not the hero */
    signed char collides;
} SpatialTriggerSettings;

extern CollisionHit g_collision_hit_l01;

extern int g_collision_hit_count;

extern void hero_build_relative_point(void *, float, float, float, int);

extern int CollLine(void *, void *, int, void *, int);

extern CameraSystem g_camera_l01;

extern char g_hero_position[];

extern int coll_is_point_inside_unit_sphere(char *a0, void *a1);

extern int coll_point_inside_record_volume(char *a0, void *a1);

extern void moby_set_light_color(void *a0, int a1);

extern int moby_step_controller(char *a0, char *a1, float f12);

extern char *moby_get_move_controller(int a0);

extern float math_approach_target_with_direction_mode(char *a0, float f12, char *a1, float f13, float f14, float f15, int a2);

extern char g_map_marker_table[];

extern int g_level_group_index;

extern int g_map_band_offsets_l01[];

extern int g_map_targets_l01[];

extern void STUB_printf(void *a0);

extern unsigned char g_path_segment_data[];

extern int game_lookup_table_value_by_key(int a0);

extern unsigned char g_level_flag_table[];

extern void func_003907B8(int a0, int a1, int a2);

/* Runs the hero's per-frame updates, and the extra ones only while the hero is in a mode that needs them. */
void hero_update_subsystems(void) {
    Hero *hero;

    AdvanceHeroAnimation();
    UpdateHeroInputAndHistory();
    func_002ADDC8();
    func_002C37C8();
    RebuildRegionObjectMembership();
    hero = &g_hero;
    if (hero->vehicle_mode != 0) {
        UpdateDelayedSounds();
        attachment_update_all();
        if (hero->vehicle_mode != 0) {
            hero_update_moby_from_hero();
            gfx_fade_screen_effect();
            ApplyHeroAxisScales();
            coll_clear_map_bits_around_pos(hero->motion.pos);
            UpdateHeroMobyProbedHeightBounds();
            light_moby_from_zones(hero->moby);
        }
    }
}

/* Starts the effect of the equipped weapon when that weapon has one and the hero holds a target. */
void weapon_update_equipped_effect(void) {
    Hero *hero = &g_hero;
    int i = hero->items[0].item_id;
    unsigned char weaponId;
    unsigned char *weapon_entry;

    if (i < 0)
        return;
    weaponId = *(unsigned char *)(g_weapon_ammo_type_table_l01 + i);
    weapon_entry = (unsigned char *)&g_weapon_table_l01[weaponId].is_weapon;
    if (weapon_entry[4] == 0)
        return;
    if (hero->items[0].moby == 0)
        return;
    hero_empty_hook(hero->items[0].moby, hero->moby);
}

extern char *moby_get_target_info(void *);
extern char *moby_get_ride(void *);
extern int coll_test_point(void *, int, void *, float);
typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 pad_2C[0x8];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ void *unk_38;
} ProbeLedgeGrabOut;

/* Looks for a ledge in front of the hero that can be grabbed: casts down for a flat top, finds
   the wall face below it and walks out to the lip. Returns 1 when one is found and, if out is
   given, fills it with the hang position, edge point, facing angle and the moby that was hit. */
int ProbeLedgeGrab(void *position, void *unused, ProbeLedgeGrabOut *out)
{
    float probe_base[4], probe_top[4], probe_bottom[4], probe_step[4], offset[4], to_hit[4], top_point[4], above_top[4], behind_point[4], probe_point[4], ray_rise[4], wall_ray_end[4], wall_normal[4], edge_ray_end[4], edge_ray_start[4], start_offset[4], end_offset[4], half_gap[4], edge_point[4], hang_offset[4];
    MobyRide *collision_info;
    TargetInfo *model_info;
    void *grab_moby;
    int can_grab, found, i, material, grabbable;
    int found_wall, j;
    float height;
    float step, max;
    float down, top, hang_drop, travelled, length;
    Hero *hero;
    if (out) out->unk_28=0;
    if (g_hero.ledge_probe_cooldown) return 0;
    can_grab=0;
    if (g_hero.vehicle_mode==0) {
        if ((g_hero.state.control_mode==HERO_MODE_JUMP && (g_hero.past_jump_apex || cam_get_view_space_height(g_hero.motion.velocity)<PER_SEC(3.5f))) || g_hero.state.control_mode==HERO_MODE_FALL || g_hero.state.current==8 || g_hero.state.current==25 || g_hero.state.current==26) can_grab=1;
        if (g_hero.state.current==14 && g_hero.anim_frame<37.0f) can_grab=0;
    }
    if (out != (char *)g_hero.ledge_pull_pos) can_grab=1;
    if (!can_grab) return 0;
    hero=&g_hero;
    down=-0.7f; top=1.15f; hang_drop=-1.43f;
    found=0;
    qcopy(probe_base,position);
    vec_scale_to_length(offset,hero,hero->capsule_radius);
    FastVecAdd(probe_base,probe_base,offset);
    vec_scale_to_length(offset,&g_hero.rot_matrix[8],1.65f);
    FastVecAdd(probe_top,probe_base,offset);
    vec_scale_to_length(offset,&g_hero.rot_matrix[8],-top);
    FastVecAdd(probe_bottom,probe_base,offset);
    vec_scale_to_length(probe_step,hero,0.075f);
    for(i=0; i<4; i++) {
        FastVecAdd(probe_top,probe_top,probe_step);
        FastVecAdd(probe_bottom,probe_bottom,probe_step);
        if(CollLine(probe_top,probe_bottom,4,g_hero.moby,0)) {
            material=GetCollHitMaterial();
            if(material!=9 && material!=12 && material!=0 && cam_get_view_space_angle(g_collision_hit_l01.normal.f)<DEG(20)) found=1;
        }
        if(found) break;
    }
    grab_moby=0;
    if (found) {
        if(g_collision_hit_l01.moby) {
            grabbable=0;
            model_info=moby_get_target_info(g_collision_hit_l01.moby);
            collision_info=moby_get_ride(g_collision_hit_l01.moby);
            if(model_info && (model_info->flags&1)) grabbable=1;
            else if(collision_info) grabbable=collision_info->flags&1;
            if(!grabbable) return 0;
            grab_moby=g_collision_hit_l01.moby;
        }
        if(out) out->unk_38=g_collision_hit_l01.moby;
        qcopy(top_point,g_collision_hit_l01.point.f);
        FastVecSub(to_hit,top_point,position);
        if(1.5f<cam_get_view_space_height(to_hit)) return 0;
        vec_scale_to_length(above_top,&g_hero.rot_matrix[8],0.005f);
        FastVecAdd(above_top,above_top,top_point);
        vec_scale_to_length(behind_point,&g_hero,-1.0f);
        FastVecAdd(behind_point,behind_point,above_top);
        if(CollLine(behind_point,above_top,2,g_hero.moby,0)) {
            if(!g_collision_hit_l01.moby || g_collision_hit_l01.moby!=grab_moby) return 0;
        }
        if(out) {
            vec_scale_to_length(probe_point,&g_hero.rot_matrix[8],0.6f);
            FastVecAdd(probe_point,probe_point,top_point);
            if(coll_test_point(probe_point,4,g_hero.moby,0.45f)) out->unk_34|=1;
            else out->unk_34&=~1;
        }
        height=cam_get_view_space_height(to_hit);
        if(height+g_hero.ground_distance<1.8f || height<0.5f) return 0;
        *(VecQuad *)wall_ray_end=0; *(float *)(wall_ray_end)=1.0f; wall_ray_end[2]=down;
        matrix_mul_vec3(wall_ray_end,wall_ray_end,&g_hero);
        found_wall=0;
        FastVecAdd(wall_ray_end,wall_ray_end,top_point);
        FastVecSub(probe_point,position,wall_ray_end);
        cam_set_view_space_height(probe_point,probe_point,0.0f);
        FastVecAdd(probe_point,probe_point,wall_ray_end);
        vec_scale_to_length(ray_rise,&g_hero.rot_matrix[8],-down*0.2f);
        for(j=0;j<5;j++) {
            if(CollLine(probe_point,wall_ray_end,2,0,0)) {
                vec_scale_to_length(wall_normal,g_collision_hit_l01.normal.f,1.0f);
                found_wall=1;
                cam_set_view_space_height(wall_normal,wall_normal,0.0f);
                break;
            }
            FastVecAdd(probe_point,probe_point,ray_rise);
            FastVecAdd(wall_ray_end,wall_ray_end,ray_rise);
        }
        if(!found_wall) return 0;
        length=FastVecDot((char *)&g_hero,wall_normal);
        if(!(length<FastCos(DEG(65)))) return 0;
        step=0.03f;
        max=2.4f;
        qcopy(edge_point,top_point);
        vec_scale_to_length(half_gap,(char *)&g_hero+0x2c0,-0.05f);
        vec_scale_to_length(end_offset,wall_normal,step);
        FastVecAdd(start_offset,end_offset,half_gap);
        FastVecSub(end_offset,end_offset,half_gap);
        FastVecAdd(edge_ray_end,edge_point,end_offset);
        FastVecAdd(edge_ray_start,edge_point,start_offset);
        for(travelled=0.0f;travelled<max;travelled+=step) {
            if(!CollLine(edge_ray_start,edge_ray_end,4,g_hero.moby,0)) {
                if(out) {
                    qcopy((u8 *)out+0x10,edge_point);
                    vec_scale_to_length(hang_offset,wall_normal,0.5f);
                    vec_scale_to_length(out,(char *)&g_hero+0x2c0,-hang_drop);
                    FastVecAdd(out,hang_offset,out);
                    FastVecAdd(out,(u8 *)out+0x10,out);
                    out->unk_24=fast_arc_tan(*(float *)(wall_normal),wall_normal[1]);
                    out->unk_28=1;
                }
                return 1;
            }
            qcopy(edge_point,g_collision_hit_l01.point.f);
            FastVecAdd(edge_ray_start,edge_point,start_offset);
            FastVecAdd(edge_ray_end,edge_point,end_offset);
        }
    }
    return 0;
}

extern char g_item_matrix_buffers_l01[];
extern int hero_slot_item_id(int);
extern void initialize_moby_animation_blend(void *, void *, int, int, int, int);

/* The two animation slots of the item in the hero's hands: gives them their pose buffers, starts the animation of the
   item, blends them in or out (and frees one that is out), then copies the hero's rotation to `basis` and `facing`. */
void hero_update_attached_mobys(void)
{
    Hero *hero;
    Hero *state;
    VecQuad *matrix;
    WeaponRow *weapon;
    int item_id, animation;
    int i;

    hero = &g_hero;
    if (hero->item_anim_active && hero->item_anim_held && !get_ammo(-1))
        cancel_hero_item_animation();
    for (i = 0; i < 2; i++) {
        Hero *player = &g_hero;
        MobyAnimSlot **slot = &player->held_item_anim_blend[i];

        if (*slot) {
            (*slot)->pose_buffers[0] = g_item_matrix_buffers_l01 + i * 0xC00;
            (*slot)->pose_buffers[1] = g_item_matrix_buffers_l01 + 0x600 + i * 0xC00;
            item_id = hero_slot_item_id(0);
            if (item_id == player->item_anim_item_id) {
                weapon = (WeaponRow *)&g_weapon_table_l01[g_item_slot_to_record[item_id]].is_weapon;
                animation = weapon->fire_anim_arms;
                if (player->state.control_mode == HERO_MODE_CROUCH)
                    animation = weapon->fire_anim_arms_crouch;
                if (animation != -1 && (*slot)->next_seq != animation) {
                    player->item_hold_anim = animation;
                    initialize_moby_animation_blend(player->moby, *slot, animation, 0, 8, 1);
                }
            }
            {
                Hero *owner = &g_hero;

                AdvanceAndDecodeAnimationFrames(owner->moby, *slot);
                if (owner->item_anim_fade) {
                    if (owner->item_anim_fade == 2)
                        ApproachValue(&(*slot)->weight, 0.0f, 0.25f);
                    else
                        ApproachValue(&(*slot)->weight, 0.0f, 0.07f);
                    hero = &g_hero;
                    if ((*slot)->weight == 0.0f) {
                        release_moby_animation_slot(hero->moby, slot);
                        return;
                    }
                } else {
                    ApproachValue(&(*slot)->weight, 1.0f, 0.2f);
                    if (((*slot)->events & MOBY_ANIM_LOOPED) && !owner->item_anim_held) {
                        owner->item_anim_fade = 1;
                        (*slot)->speed = 0.0f;
                        owner->item_anim_active = 0;
                        return;
                    }
                }
            }
        }
    }
    matrix = (VecQuad *)g_hero.basis;
    state = &g_hero;
    {
        Moby *moby = state->moby;

        matrix[0] = *(VecQuad *)moby->rot_rows[0];
        matrix[1] = *(VecQuad *)moby->rot_rows[1];
        matrix[2] = *(VecQuad *)moby->rot_rows[2];
        vec_clear_128(state->facing);
    }
    state->facing[0] = 1.0f;
    matrix_mul_vec3(state->facing, state->facing, matrix);
    *(VecQuad *)state->held_pose_rot = *(VecQuad *)state->motion.rot;
    if (!state->gravity_mode)
        state->held_pose_rot[2] = FastAddRotations(state->held_pose_rot[2], 0.0f);
}

extern void cancel_hero_item_animation(void);
extern void UpdateHeroSlotCallbacks(void);
extern void moby_trail_end(MobyTrail *trail);
extern void hero_hide_mobys(void);
extern void hero_stop_slot_sounds(void);
extern void hero_clear_queued_anim(void);
extern s32 SetHeroMoveState(int a0, int a1);
extern void hero_update_blend_channels_l01(void);

/* Switches the hero to a new mode and a new moby, and resets the hero's state for it. */
void hero_switch_mode_and_moby(int mode, int move_state, Moby *new_moby) {
    Hero *old_hero = &g_hero;

    cancel_hero_item_animation();
    old_hero->force_wrench = 1;
    UpdateHeroSlotCallbacks();
    old_hero->moby = old_hero->own_moby;
    moby_trail_end(&old_hero->trail);
    moby_trail_end(&old_hero->wrench_trail);
    old_hero->moby->ray_collision = -1;
    if (mode != 4 || old_hero->vehicle_mode != mode)
        hero_hide_mobys();
    hero_stop_slot_sounds();
    attachment_reset_all();
    {
        Hero *hero_for_mode = &g_hero;

        hero_for_mode->vehicle_mode = mode;
        hero_for_mode->vehicle_moby = new_moby;
        hero_for_mode->moby = new_moby;
    }
    hero_update_blend_channels_l01();
    {
        Hero *hero_for_state = &g_hero;

        hero_for_state->capsule_top = hero_for_state->capsule_top_target;
        hero_for_state->capsule_bottom = hero_for_state->capsule_bottom_target;
        hero_for_state->moby->flags |= 6;
        hero_for_state->anim_speed = 1.0f;
        hero_for_state->anim_frame_rate = 1.0f;
        hero_clear_queued_anim();
        light_moby_from_zones(hero_for_state->moby);
        hero_for_state->condition_anim = move_state;
    }
    SetHeroMoveState(move_state, 2);
}

/* Stops the hero against a wall: casts two rays along the movement direction (or the vector at
   the start of the hero's data when forced or nearly still), keeps the moby it hit and takes the
   velocity component into the wall's flattened normal away. */
void ClipHeroVelocityAgainstWall(int force)
{
    float origin[4] __attribute__((aligned(16)));
    float endpoint[4] __attribute__((aligned(16)));
    float lowOrigin[4] __attribute__((aligned(16)));
    float farEndpoint[4] __attribute__((aligned(16)));
    float height, radius, slope;
    int material;
    float *velocity = g_hero.motion.velocity;

    if (cam_get_view_space_vector_length(velocity) < 0.0016666668f)
        return;
    height = 0.37f;
    radius = 0.5f;
    if ((unsigned)(g_hero.state.control_mode - HERO_MODE_SWIM) < 2) {
        height = 0;
        radius = 0.7f;
    }
    hero_build_relative_point(origin, 0, 0, height, 1);
    hero_build_relative_point(lowOrigin, 0, 0, height * 0.3f, 1);
    if (force || vec_length_xy(velocity) < 0.01f) {
        vec_scale_to_length(endpoint, &g_hero, radius);
        vec_scale_to_length(farEndpoint, &g_hero, radius * 1.4f);
    } else {
        cam_set_view_space_height(endpoint, velocity, 0);
        vec_scale_to_length(endpoint, endpoint, radius);
        FastVecScale(farEndpoint, endpoint, 1.4f);
    }
    FastVecAdd(endpoint, endpoint, origin);
    material = -1;
    FastVecAdd(farEndpoint, farEndpoint, lowOrigin);
    {
        Hero *hero = &g_hero;

        if (CollLine(lowOrigin, farEndpoint, 2, hero->moby, 0) && g_collision_hit_count > 0)
            material = GetCollHitMaterial();
    }
    slope = 0;
    {
        Hero *hero = &g_hero;

        if (CollLine(origin, endpoint, 2, hero->moby, 0) && g_collision_hit_l01.surface > 0)
            slope = cam_get_view_space_angle(g_collision_hit_l01.normal.f);
    }
    if (slope >= DEG(50) || material == 8 || material == 12) {
        float dot;
        Hero *hero = &g_hero;

        hero->moby_ahead = g_collision_hit_l01.moby;
        cam_set_view_space_height(g_collision_hit_l01.normal.f, g_collision_hit_l01.normal.f, 0);
        vec_scale_to_length(g_collision_hit_l01.normal.f, g_collision_hit_l01.normal.f, 1);
        dot = FastVecDot(g_collision_hit_l01.normal.f, hero->motion.velocity);
        if (dot < 0) {
            FastVecScale(g_collision_hit_l01.normal.f, g_collision_hit_l01.normal.f, -dot);
            FastVecAdd(hero->motion.velocity, hero->motion.velocity, g_collision_hit_l01.normal.f);
        }
    }
}

/* Puts the hero into move state 1 or 2 unless a lock flag is set. */
void hero_start_move_state_walk_or_run(unsigned long alternate) {
    unsigned long mode = 1;
    if (alternate)
        mode = 2;
    if (g_screen_mode_flag[0] == 0)
        func_002BEB90(0, mode);
}

/* Hides the hero. */
void hero_hide(void) {
    ((Moby *)g_hero_moby)->flags |= MOBY_HIDDEN;
}

/* Shows the hero again. */
void hero_show(void) {
    ((Moby *)g_hero_moby)->flags &= (u16)~MOBY_HIDDEN;
}

/* Puts the hero into one of two move states depending on a speed value. */
void hero_set_move_state_by_speed(void) {
    if (g_hero_move_speed_threshold < 0.045f)
        func_002BEB90(0, 1);
    else
        func_002BEB90(3, 1);
}

/* Transforms each entry of a list by a matrix and then redraws the list several times with a growing matrix. */
void gfx_transform_and_draw_entries(char *entries, int entry_count, char *matrix, int passes, char *draw_arg) {
    float step_matrix[12];
    char *next_row;
    char *row;
    char *draw_ptr;
    int remaining;
    int i;

    if (entry_count > 0) {
        row = entries + 0x30;
        next_row = entries + 0x20;
        remaining = entry_count;
        for (; remaining != 0; remaining--) {
            matrix_mul_vec3(next_row, next_row, matrix);
            next_row += 0x90;
            matrix_mul_vec3(row, row, matrix);
            row += 0x90;
        }
    }
    multiply_matrix3x3(step_matrix, matrix, matrix);
    for (i = 0; i < passes; i++) {
        int k = (i & 1) ? 2 : 0;
        if (entry_count > 0) {
            next_row = entries + (k * 16 + 16);
            row = entries + k * 16;
            draw_ptr = entries;
            remaining = entry_count;
            while (remaining != 0) {
                matrix_mul_vec3(row, row, step_matrix);
                remaining--;
                row += 0x90;
                matrix_mul_vec3(next_row, next_row, step_matrix);
                next_row += 0x90;
                draw_world_quad(draw_ptr, draw_arg, 1);
                draw_ptr += 0x90;
            }
        }
    }
}

/* Draws a textured quad with the given corners and colour; rotate turns the texture
   coordinates by that many quarter turns. */
void DrawQuadWithRotatedUVs(Vec4 *corners, int texture, int kind, int color, int rotate)
{
    struct {
        Vec4 pos[4];
        int color[4];
        float uv[4][2];
        char reserved[32];
    } packet;
    float rotated[4][2];
    int i, j, k;

    gfx_init_quad_packet_state(&packet, texture, kind, 128);
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = color;

    packet.uv[0][0] = 0.0f;
    packet.uv[0][1] = 0.0f;
    packet.uv[1][0] = 0.0f;
    packet.uv[1][1] = 1.0f;
    packet.uv[2][0] = 1.0f;
    packet.uv[2][1] = 0.0f;
    packet.uv[3][0] = 1.0f;
    packet.uv[3][1] = 1.0f;
    if (rotate) {
        for (j = 0; j < 4; j++) {
            rotated[j][0] = packet.uv[j][0];
            rotated[j][1] = packet.uv[j][1];
        }
        for (k = 0; k < 4; k++) {
            packet.uv[k][0] = rotated[(k + rotate) % 4][0];
            packet.uv[k][1] = rotated[(k + rotate) % 4][1];
        }
    }

    for (i = 0; i < 4; i++) {
        qcopy(&packet.pos[i], &corners[i]);
        packet.pos[i].f[3] = 1;
    }
    draw_world_quad(&packet, 0, 0);
}

/* Original assembly: level copy of func_0029D7C0 (RAC1 miscproc func_0020C758): live-in $v1 and unconditional `teq` traps. */
ASM_FUNC("asm/levels", math_divide_with_zero_trap);

/* rac1-decomp src/overlays/shared/mobyutil_0026E8E0.c: func_L01_0026F090 */
// Walks a list of moby indices and sets the state byte of each one that is non-negative.
/* Walks a list of moby indices and sets the state byte of each one that is still in use. */
void moby_set_state_in_list(int list, int state)
{
    unsigned short *cursor;
    unsigned short *index_list = level_moby_groups[list];
    if (index_list != 0) {
        cursor = index_list;
        do {
            char *moby = (char *)(((*cursor & 0x7FFF) << 8) + level_moby_table_m);
            if (moby[0x20] >= 0) {
                moby[0x20] = state;
            }
        } while (*(short *)cursor++ >= 0);
    }
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ f32 unk_74;
} MobyResetVarsDefaultsVars;

/* Resets two values in a moby's private data to their starting values. */
void moby_reset_vars_defaults(MobyResetVarsDefaultsVars *vars) {
    vars->unk_70 = 0;
    vars->unk_74 = 0.2f;
}

/* chain of four probes on the same object; the first that reports a hit picks the code */
/* Tests a point against four shapes in turn and says which one it is inside of, or 0 if none. */
int coll_test_point_against_shapes(char *point, int shape_index, char *shape_b, char *shape_c, char *shape_d) {
    if (shape_index >= 0) {
        LevelPath *shape = g_paths_l01[shape_index];
        if (point_in_path_xy(point, shape->points, shape->count))
            return 1;
    }
    if (IsPointInCuboid(point, shape_b))
        return 2;
    if (coll_is_point_inside_unit_sphere(point, shape_c))
        return 3;
    if (coll_point_inside_record_volume(point, shape_d))
        return 4;
    return 0;
}

/* Moves an offset through two rotation matrices and writes the result relative to an origin. */
/* rac1-decomp src/overlays/shared/pivot_reorientation.c: reorient_position_about_pivot() */
void mat_transform_offset_two_matrices(void *pos, void *out, void *pivot, void *old_rot, void *new_rot) {
    float back[16];
    float turn[16];
    float offset[4];
    euler_to_matrix(back, old_rot);
    matrix_from_basis_rows(back, back); /* the transpose: takes the old turn off */
    euler_to_matrix(turn, new_rot);
    FastVecSub(offset, pos, pivot);
    transform_vector(offset, offset, back);
    transform_vector(offset, offset, turn);
    FastVecAdd(out, offset, pivot);
}

/* Turns a local offset into a world point using the moby's matrix and position. */
void moby_compute_local_point(char *moby, float *out, float x, float y, float z) {
    out[0] = x;
    out[1] = y;
    out[2] = z;
    matrix_mul_vec3(out, out, moby + 0xC0);
    FastVecAdd(out, out, moby + 0x10);
}

/* Retail compares the vertical speed on landing, then stores the same value on both sides of the
 * test, so this call's arms merge at jump2 and only the comparison stays behind. */
static inline void MotionLandingSpeed(float *speed, float rising, float falling)
{
    if (0 < *speed) {
        *speed = rising;
    } else {
        *speed = falling;
    }
}

/* Moves a crate-like moby that the hero can push or drag: applies friction, gravity, pushback from walls and plays its sliding sound. */
void pushable_moby_update(Moby *moby, MotionState *state, int path, float height, float radius, float extent)
{
    Vec4 old, start, delta, turn, target, change, samples[8], matrix[3], actual;
    float speed, gain, limit, accel, ground;
    int i, handle;
    int phase = g_level_frame_count_l01[0];

    if ((phase & 15) == (((int)moby >> 8) & 15)) {
        float dist = fast_vec_dist(g_hero.motion.pos, moby->position);

        if (moby->flags & MOBY_IS_TARGET) {
            if (state->distance < dist) {
                moby->flags &= ~MOBY_IS_TARGET;
            }
        } else if (dist < state->distance) {
            moby->flags |= MOBY_IS_TARGET;
        }
    }
    qcopy(&old, moby->position);
    if (g_hero.lock_moby == moby) {
        qcopy(&start, moby->position);
        start.f[2] += 0.5f;
        if (CollLine(&start, g_hero.motion.body_center, 2, moby, 0)) {
            g_hero.lock_moby = 0;
        }
        FastVecSub(&delta, moby->position, g_hero.motion.pos);
        if (state->frame != -1 && IsPointInCuboid(moby->position, state->frame)) {
            matrix_mul_vec3(&delta, &delta, g_cuboids_l01[0][state->frame].inverse);
            delta.f[1] = 0;
            matrix_mul_vec3(&delta, &delta, g_cuboids_l01[0][state->frame].axes);
        }
        gain = 4.0f;
        if (state->gain != 0) {
            gain = state->gain;
        }
        vec_set_length_xy(&delta, &delta, gain);
        FastVecAdd(&delta, &delta, g_hero.motion.pos);
        vec_scale_to_length(&turn, &g_hero, gain);
        FastVecAdd(&turn, &turn, g_hero.motion.pos);
        turn.f[2] = delta.f[2];
        lerp_vector(&delta, &delta, &turn, 0.5f);
        FastVecSub(&delta, &delta, g_hero.motion.pos);
        vec_scale_to_length(&delta, &delta, gain);
        FastVecAdd(&delta, &delta, g_hero.motion.pos);
        if (state->flags & 4) {
            gain = vec_distance_xy(moby->position, &delta) * PER_SEC(32);
            accel = PER_SEC_SQ(50);
            limit = PER_SEC(16);
        } else {
            gain = vec_distance_xy(moby->position, &delta) * PER_SEC(4);
            accel = PER_SEC_SQ(20);
            limit = PER_SEC(8);
        }
        if (limit < gain) {
            gain = limit;
        }
        FastVecSub(&target, &delta, moby->position);
        target.f[2] = 0;
        vec_scale_to_length(&target, &target, gain);
        FastVecSub(&change, &target, state);
        vec_clamp_length(&change, accel);
        state->velocity.f[0] += change.f[0];
        state->velocity.f[1] += change.f[1];
    } else {
        speed = FastVecLength(state);
        ApproachValue(&speed, 0, PER_SEC_SQ(10));
        vec_scale_to_length(state, state, speed);
    }
    if (0.001f < FastVecLength(state)) {
        if (!(state->flags & 2)) {
            qcopy(&start, moby->position);
            qcopy(&delta, moby->position);
            start.f[2] += 0.25f;
            delta.f[2] -= 1;
            ground = 0;
            if (CollLine(&start, &delta, 16, moby, 0)) {
                ground = g_coll_ground_height_l01;
            }
            if (moby->position[2] < ground) {
                moby->position[2] = ground;
                MotionLandingSpeed(&state->velocity.f[2], 0, 0);
            } else {
                state->velocity.f[2] -= PER_SEC_SQ(20);
            }
        }
        if (!(state->flags & 4) && vec_distance_xy(moby->position, g_hero.motion.pos) < radius + 2.5f) {
            float toward;

            FastVecSub(&start, g_hero.motion.pos, moby->position);
            start.f[2] = 0;
            vec_scale_to_length(&start, &start, 1);
            toward = FastVecDot(&start, state);
            if (0 < toward) {
                vec_scale_to_length(&delta, &start, -toward);
                FastVecAdd(state, state, &delta);
            }
        }
        turn.q = 0;
        turn.f[2] = DEG(45);
        FastVecAdd(moby->position, moby->position, state);
        qcopy(&delta, moby->position);
        delta.f[2] += 0.25f;
        euler_rotation_basis(matrix, &turn);
        vec_set_length_xy(&start, state, radius);
        for (i = 0; i < 8; i++) {
            matrix_mul_vec3(&start, &start, matrix);
            FastVecAdd(&samples[i], moby->position, &start);
            samples[i].f[2] += 0.25f;
            moby_push_out_of_wall(moby, state, &delta, &samples[i]);
        }
        FastVecScale(&target, state, 5);
        FastVecAdd(&target, &target, moby->position);
        target.f[2] += radius;
        coll_sweep_from_object(moby, &target, radius + 0.2f, 0x4000000, 1, 1, 0, 1, 0);
        qcopy(&change, moby->position);
        change.f[2] += height;
        if (coll_capsule(radius, &change, 0, moby, extent)) {
            moby->position[0] = g_collision_hit_l01.pushed.f[0];
            moby->position[1] = g_collision_hit_l01.pushed.f[1];
        }
        if (path != -1) {
            path_push_point_away(path, moby->position, moby->position, radius);
        }
        FastVecSub(&actual, moby->position, &old);
        gain = vec_length_xy(&actual);
        if (gain < vec_length_xy(state)) {
            state->velocity.f[0] = actual.f[0];
            state->velocity.f[1] = actual.f[1];
        }
        if (vec_length_xy(state) != 0) {
            VoicePoolRow *sound = VOICE_ROW(state->sound);

            if ((char *)sound->voice.moby != moby || !sound->voice.state) {
                state->sound = PlayMobySound(0, 4, moby);
            }
        } else {
            handle = state->sound;
            if (handle != -1) {
                VoicePoolRow *sound = VOICE_ROW(handle);

                if ((char *)sound->voice.moby == moby && sound->voice.state) {
                    snd_stop_voice(handle);
                }
            }
            state->sound = -1;
        }
    } else {
        handle = state->sound;
        if (handle != -1) {
            VoicePoolRow *sound = VOICE_ROW(handle);

            if ((char *)sound->voice.moby == moby && sound->voice.state) {
                snd_stop_voice(handle);
            }
        }
        state->sound = -1;
    }
}

/* Casts a short ray for a moby and, if it hits a wall, pushes the moby back out of it. */
int moby_push_out_of_wall(void *moby, void *unused, void *from, void *to) {
    Vec4 to_hit, normal;
    float saved_height;
    float pushback;
    char *hit;
    char *normal_ptr;
    Moby *hit_moby;
    int hit_class;

    if (CollLine(from, to, 0x10, moby, 0) != 0) {
        hit = (char *)&g_collision_hit_l01;
        hit_moby = *(char **)(hit + 0x18);
        if (hit_moby != 0) {
            hit_class = hit_moby->oclass;
            if (hit_class == 0x881 || hit_class == 0)
                return 0;
            saved_height = ((Moby *)moby)->position[2];
        } else {
            saved_height = ((Moby *)moby)->position[2];
        }
        qcopy(&normal, hit + 0x40);
        normal_ptr = hit + 0x40;
        vec_scale_to_length(normal.f, normal.f, 1.0f);
        FastVecSub(&to_hit, to, hit + 0x20);
        pushback = math_fabs(FastVecDot(to_hit.f, normal.f));
        vec_scale_to_length(normal.f, normal_ptr, pushback);
        FastVecAdd(moby + 0x10, moby + 0x10, &normal);
        ((Moby *)moby)->position[2] = saved_height;
        return 1;
    }
    return 0;
}

/* Returns the color a sine wave at the given phase picks between the two colors. */
int PulseColor(int color_a, int color_b, float phase) {
    float wave = FastSin(phase);
    return FastTweenColor(color_a, color_b, wave * 0.5f + 0.5f);
}

/* Makes a glow flicker with a changing colour and fades its brightness up or down. */
void glow_flicker_update(void *moby, float *phase, int active) {
    unsigned char *bytes = moby;
    float wave;
    int color;

    if (bytes[0x23] == 0 && active == 0)
        return;

    wave = FastAddRotations(*phase, DEG_PER_SEC(500));
    *phase = wave;
    wave = FastSin(wave);
    color = FastTweenColor(0x8000C020, 0x80008000, (wave + 0.5f) * 0.5f);
    if (math_random_float_range(0.0f, 1.0f) < 0.05f)
        color = FastTweenColor(color, 0x8080FFFF, 0.3f);
    moby_set_light_color(moby, color);

    if (active != 0) {
        if (bytes[0x23] < 0x3D)
            bytes[0x23] = bytes[0x23] + 3;
        else
            bytes[0x23] = 0x40;
    } else {
        if (bytes[0x23] >= 4)
            bytes[0x23] = bytes[0x23] - 3;
        else
            bytes[0x23] = 0;
    }
}

extern ScenePlaybackState g_scene_playback_state_l01;
extern u8 g_cheats[] __attribute__((sda));
extern u8 g_cutscene_scratch_d_l01[] __attribute__((sda));
extern f32 g_effect_match_values[] __attribute__((sda));
extern void AttachManipulator(u8 *p, int a1, u8 *a2);

/* Starts an effect on every thing in the group that is of the wanted class. */
void cutscene_scale_joint_of_class(Moby *entry, s32 effect_id, s32 id, f32 value)
{
    Moby *thing;
    s32 wanted;
    s32 i;

    if (g_current_game_mode_l01[0] != 2)
        return;
    if (g_cheats[CHEAT_BIG_HEAD_NPCS] == 0)
        return;
    wanted = entry->oclass;
    if (id != -1)
        wanted = id;
    for (i = 0; i < g_scene_playback_state_l01.count; i++) {
        thing = g_scene_playback_state_l01.objects[i];
        if (thing->oclass != wanted)
            continue;
        if (g_cutscene_scratch_d_l01[1] != 0)
            continue;
        AttachManipulator((u8 *)thing, effect_id, g_cutscene_scratch_d_l01);
        g_effect_match_values[0] = value;
        g_effect_match_values[1] = value;
        g_effect_match_values[2] = value;
    }
}

/* Turns a moby to face a target point. */
int moby_turn_toward_target_l01(Moby *moby, Moby *target) {
    float angle = fast_arc_tan(*(float *)target - moby->position[0],
                            target->bsphere[1] - moby->position[1]);
    return moby_step_controller(moby, target, angle);
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
} MobyTurnToYawEntry;

/* Turns a moby towards an angle with the limits of its move controller. Returns 0 when it has none. */
int moby_turn_to_yaw(void *moby, float value) {
    MobyTurnToYawEntry *entry = moby_get_move_controller(moby);
    if (entry == 0)
        return 0;
    math_approach_target_with_direction_mode((char *)moby + 0xF8, value, (u8 *)entry + 0xB4, entry->unk_14, entry->unk_18, entry->unk_1C, 0);
    return 1;
}

/* Writes a number as text with thousands separators, such as 1,234,567. */
void text_format_number_separators(char *dst, int number, int idx)
{
    Sep6 separators;
    separators = g_number_separators;
    if (number > 999999) {
        int millions = number / 1000000;
        int remainder = number % 1000000;
        sprintf(dst, g_str_number_format_millions, millions, separators.p[idx % 6], remainder / 1000,
                          separators.p[idx % 6], remainder % 1000);
    } else if (number >= 1000)
        sprintf(dst, g_str_number_format_thousands, number / 1000,
                          separators.p[idx % 6], number % 1000);
    else
        sprintf(dst, g_str_number_format_plain, number);
}

/* Expands a template: copies src into the scratchpad, then writes it to out, replacing %d (next number) and %<n>d (n-th number) with the numbers listed in nums (every second int, up to ten, stopped by -1). */
void text_expand_number_template(char *out, char *src, int *nums)
{
    int numbers[10];
    unsigned char digits[32];
    int count;
    int *num_ptr;
    int *table_ptr;
    unsigned char *read_ptr;
    char *write_ptr;
    int copied;
    int next_index;
    int value;

    num_ptr = nums;
    count = 0;
    strncpy((char *)0x70000000, src, 0xFF);

    table_ptr = numbers;
    for (;;) {
        num_ptr += 2;
        value = num_ptr[-2];
        if (value == -1)
            break;
        *table_ptr++ = value;
        count++;
        if (count >= 10)
            break;
    }

    read_ptr = (unsigned char *)0x70000000;
    write_ptr = out;
    next_index = 0;
    while (*read_ptr != 0) {
        if (*read_ptr == '%') {
            if (read_ptr[1] == 'd') {
                value = next_index++;
                read_ptr += 2;
            } else {
                value = read_ptr[1] - '0';
                read_ptr += 3;
            }
            text_format_number_separators(digits, numbers[value], 0);
            copied = 0;
            if (*digits != 0) {
                while (digits[copied] != 0 && copied < 32) {
                    *write_ptr = digits[copied];
                    copied++;
                    write_ptr++;
                }
            }
            *write_ptr = 0;
        } else {
            *write_ptr = *read_ptr;
            read_ptr++;
            write_ptr++;
        }
    }
    *write_ptr = 0;
}

/* Marks an entry of the table as used if it is not already. */
void level_mark_table_entry_used(int index) {
    char *table = g_map_marker_table;
    char *entry;
    table = table + 0xC;
    entry = table + index * 16;
    if (*(int *)entry == 0)
        *(int *)entry = 1;
}

/* Scans the half-open span of the pair table for the caller's key. */
int level_find_key_in_pair_table(int key) {
 unsigned group=(unsigned)g_level_group_index;
 int i;
 int end;
 if(group>=0x13) return 0;
 i=g_map_band_offsets_l01[group];
 end=g_map_band_offsets_l01[group+1];
 while(i<end) {
  if(g_map_targets_l01[i]==key) return i;
  i++;
 }
 return -1;
}

typedef struct SpanParticle {
    unsigned char f0;
    unsigned char f1;
    unsigned char texture;      /* 2 */
    unsigned char f3;
    int color0;                 /* 4 */
    char pad8;
    unsigned char f9;
    short kind;                 /* 0xA */
    int color1;                 /* 0xC */
    Vec4 start;          /* 0x10: v[3] is the life */
    Vec4 end;            /* 0x20: start plus the scaled velocity, v[3] = 1 */
    Vec4 velocity;       /* 0x30: v[3] is the caller's scale */
} SpanParticle;

/* RAC1 counterpart: src/overlays/shared/span_particle.c, spawn_span_particle. */
/* Spawns a span particle of the given kind (0 to 2) at pos, moving along vec and carrying scale. */
void SpawnSpanParticle(float *pos, int kind, float *vec, float scale)
{
    float velocity[4];
    float *velocityPtr = velocity;
    float scaled[4];
    float end[4];
    SpanParticle *particle;
    int alpha;
    float speed;
    float life;
    int texture;

    vec_copy(velocity, vec);
    particle = part_alloc(0);
    if (particle != 0) {
        alpha = 0;
        texture = kind;
        life = 0.0f;
        speed = life;
        switch (texture) {
        case 0:
            alpha = 0x14;
            life = 0.015f;
            speed = math_random_float_range(0.01f, 1.0f);
            break;
        case 1:
            alpha = 0xD;
            life = 0.5f;
            speed = math_random_float_range(1.0f, 5.0f);
            break;
        case 2:
            alpha = 0xD;
            life = 1.0f;
            texture = 1;
            speed = math_random_float_range(20.0f, 30.0f);
            break;
        }
        vec_copy(scaled, velocityPtr);
        vec_scale_to_length(scaled, scaled, speed);
        particle->kind = kind;
        particle->color0 = ((alpha >> 2) << 24) | 0x606060;
        particle->color1 = (alpha << 24) | 0x907070;
        particle->f9 = FloatToInt(4.0f) + 0x60;
        particle->f3 = 0x44;
        particle->f1 = 3;
        particle->texture = g_particle_texture_table_l01[texture];
        particle->start.q = *(VecQuad *)pos;
        FastVecAdd(end, pos, scaled);
        particle->end.q = *(VecQuad *)end;
        particle->start.f[3] = life;
        particle->end.f[3] = 1.0f;
        particle->velocity.q = *(VecQuad *)velocityPtr;
        particle->velocity.f[3] = scale;
    }
}

typedef struct { unsigned char b0, b1, b2, b3; int color; unsigned char seed, alpha; unsigned short size; float life; union { VecQuad q; float f[4]; } position; float payload[8]; } Particle;
extern unsigned char *g_burst_particle_color_table;

/* Spawns the burst particle of the given kind at position, carrying the velocity and the size scale in its payload. */
void part_spawn_weather(VecQuad *position, int kind, VecQuad *velocity, float scale)
{
    VecQuad saved = *velocity;
    VecQuad *vp = &saved;
    Particle *particle = part_alloc(0x49);

    if (particle) {
        float life = 0.0f;
        int tint = 0;

        switch (kind) {
        case 0:
            math_random_float_range(0.25f, 0.25f);
            life = 0.12f;
            tint = 0x20;
            break;
        case 1:
            math_random_float_range(1.0f, 1.0f);
            life = 0.5f;
            tint = 0xD;
            break;
        }
        particle->size = 0x37;
        particle->color = (tint << 24) | 0xFFFFFF;
        particle->alpha = FloatToInt(4.0f) + 0x20;
        particle->b1 = 0;
        particle->b3 = 0x48;
        particle->b2 = g_burst_particle_color_table[kind];
        particle->life = life * 210000.0f;
        particle->seed = math_random_float_range(0.0f, 360.0f);
        particle->position.q = *position;
        *(VecQuad *)particle->payload = *vp;
        particle->payload[3] = scale;
    }
}

/* Stores in each point of a closed path the length of the segment to the next point and returns
   the total length. A null path reports an error and returns -1. */
float path_compute_segment_lengths_l01(unsigned char *path) {
    unsigned char *points;
    unsigned char *point;
    int index, next_index, count;
    float total;
    float segment_length;

    points = path;
    total = 0.0f;
    if (points == 0) {
        STUB_printf(g_path_segment_data);
        return -1.0f;
    }
    count = *(int *)points;
    if (count <= 0)
        return total;
    index = 0;
    do {
        next_index = index + 1;
        segment_length = fast_vec_dist(points + 0x10 + (index << 4), points + 0x10 + ((next_index % count) << 4));
        point = points + (index << 4);
        *(float *)(point + 0x1C) = segment_length;
        total += segment_length;
        index = next_index;
        count = *(int *)points;
    } while (index < count);
    return total;
}

typedef struct PathPoint {
    float v[4];
} PathPoint;

/* A closed path: the point count, then the points from offset 0x10. */
typedef struct AdvancePointAlongPath {
    int count;
    int pad04[3];
    PathPoint points[1];
} AdvancePointAlongPath;

typedef struct PathFollower {
    char pad00[0x10];
    PathPoint position;
} PathFollower;

/* Moves distance further along the closed path from the given segment, walking forward or
   back by direction; writes the point reached to out and returns the segment it lies on. */
int AdvancePointAlongPolyline(PathFollower *follower, AdvancePointAlongPath *path, PathPoint *out, int segment, int direction, float distance)
{
    float toNext[4];
    float toFollower[4];
    int next;
    int last;
    float length;
    float step = distance;

    last = path->count - 1;
    if (segment == last)
        next = direction > 0 ? 0 : last - 1;
    else if (segment == 0) {
        next = last;
        if (direction > 0)
            next = 1;
    } else
        next = segment + direction;
    FastVecSub(toNext, &path->points[next], &path->points[segment]);
    length = FastVecLength(toNext);
    vec_scale_to_length(toNext, toNext, 1.0f);
    FastVecSub(toFollower, &follower->position, &path->points[segment]);
    distance = FastVecDot(toFollower, toNext);
    distance += step;
    if (length < distance) {
        last = path->count - 1;
        segment = next;
        if (segment == last)
            next = direction > 0 ? 0 : last - 1;
        else if (segment == 0) {
            next = last;
            if (direction > 0)
                next = 1;
        } else
            next = segment + direction;
        FastVecSub(toNext, &path->points[next], &path->points[segment]);
        distance -= length;
        vec_scale_to_length(toNext, toNext, 1.0f);
    }
    vec_scale_to_length(toNext, toNext, distance);
    FastVecAdd(out, toNext, &path->points[segment]);
    return segment;
}

/* Stores a value in a field of a sound slot. */
int snd_set_slot_field(int index, int value) {
    VoicePoolRow *sound = VOICE_ROW(index);
    sound->voice.volume = value;
    return 1;
}

/* Sets one bit in the flag table for the entry found for a key. */
void level_set_bit_in_flag_table(int key, int bit) {
    int slot = game_lookup_table_value_by_key(key);
    if (slot >= 0)
        g_level_flag_table[slot] |= (unsigned char)(1 << bit);
}

/* A moby class of type 0x12 is exempt from the trigger's visibility switches. */
#define SPATIAL_TRIGGER_EXEMPT(p) \
    ((p) && (p)->pclass && (p)->pclass->type == MOBY_TYPE_WATER)

/* Applies a trigger's settings to the moby at index: each switch is positive to turn its
   effect on, negative to turn it off; inactive reverses them. */
void ApplySpatialTriggerObjectSettings(int index, SpatialTriggerSettings *settings, int active)
{
    Moby *p = (Moby *)g_moby_pool_start_l01 + index;

    if (p) {
        if (active) {
            if (settings->updates > 0)
                p->flags &= ~MOBY_NO_UPDATE;
            else if (settings->updates < 0)
                p->flags |= MOBY_NO_UPDATE;
            if (settings->draws > 0 && !SPATIAL_TRIGGER_EXEMPT(p)) {
                p->in_view = 1;
                p->flags &= ~MOBY_HIDDEN;
            } else if (settings->draws < 0 && !SPATIAL_TRIGGER_EXEMPT(p)) {
                p->in_view = 0;
                p->flags |= MOBY_HIDDEN;
            }
            if (settings->collides > 0 && p->pclass) {
                p->collision = p->pclass->collision;
            } else if (settings->collides < 0 && p->pclass) {
                p->collision = 0;
            }
        } else {
            if (settings->updates > 0 && !SPATIAL_TRIGGER_EXEMPT(p)) {
                p->flags |= MOBY_NO_UPDATE;
            } else if (settings->updates < 0 && !SPATIAL_TRIGGER_EXEMPT(p)) {
                p->flags &= ~MOBY_NO_UPDATE;
            }
            if (settings->draws > 0 && !SPATIAL_TRIGGER_EXEMPT(p)) {
                p->in_view = 0;
                p->flags |= MOBY_HIDDEN;
            } else if (settings->draws < 0 && !SPATIAL_TRIGGER_EXEMPT(p)) {
                p->in_view = 1;
                p->flags &= ~MOBY_HIDDEN;
            }
            if (settings->collides > 0) {
                p->collision = 0;
            } else if (settings->collides < 0) {
                p->collision = p->pclass->collision;
            }
        }
    }
}

#undef SPATIAL_TRIGGER_EXEMPT

/* Applies a trigger's settings to every moby in a list of moby indices. */
void moby_apply_trigger_settings_to_list(int trigger, int settings, int list_index, int active) {
    unsigned short *cursor = g_moby_group_lists_l01[list_index];
    if (cursor != 0) {
        do {
            func_003907B8(*cursor & 0x7FFF, settings, active);
        } while (*(short *)cursor++ >= 0);
    }
}

/* Updates an area trigger: tests the hero's position (or another point, if a switch is set)
   against a radius, a flat polygon and up to six cuboids, unless the moby forces the result.
   When the result changes, and on the first run, it applies the trigger's settings to its lists
   of mobys and its single mobys. */
void UpdateSpatialTrigger(Moby *moby)
{
    SpatialTriggerSettings *settings;
    VecQuad test_point;
    int inside = 0;
    int i;
    int j;
    int k;
    int *mobys;
    int override;
    LevelPath *polygon;

    settings = moby->pvars;
    moby->update_dist = 0xFF;
    if (settings->tests_camera)
        qcopy(&test_point, g_camera_l01.pos);
    else
        qcopy(&test_point, g_hero_position);
    /* 0 tests the area, 1 forces inside, anything else forces outside. */
    override = moby->behavior;
    if (override == 0) {
        if (settings->radius > 0.0f && fast_vec_dist(moby->position, &test_point) < settings->radius)
            inside = 1;
        if (!inside) {
            if (settings->path != -1) {
                polygon = g_paths_l01[settings->path];
                inside = point_in_path_xy((float *)&test_point, polygon->points, polygon->count) != 0;
            }
        }
        if (!inside) {
            for (i = 0; ; i++) {
                if (i >= 6)
                    goto done;
                if (settings->volumes[i] == -1)
                    continue;
                if (IsPointInCuboid(&test_point, settings->volumes[i]))
                    break;
            }
            goto set;
        }
    } else {
        do {
            if (override == 1) {
set:
                inside = 1;
            } else {
                inside = 0;
            }
        } while (0);
    }
done:
    if ((inside && !moby->command) ||
        (!inside && moby->command) ||
        !moby->state) {
        if (inside)
            moby->command = 1;
        else
            moby->command = 0;
        moby->state = moby->command + 1;
        mobys = settings->mobys;
        for (j = 0; j < 12; j++) {
            if (settings->lists[j] != -1)
                moby_apply_trigger_settings_to_list((int)moby, (int)settings, settings->lists[j], inside);
        }
        for (k = 0; k < 11; k++) {
            if (mobys[k] != -1)
                ApplySpatialTriggerObjectSettings(mobys[k], settings, inside);
        }
    }
}

/* Copies the shown or hidden state of the moby this one points to onto itself. */
void moby_copy_owner_visibility(Moby *moby)
{
    Moby **vars = moby->pvars;
    Moby *owner;
    unsigned char owner_state;

    if (vars == 0)
        return;
    owner = *vars;
    if (owner == 0)
        return;
    owner_state = owner->state;
    if (owner_state == MOBY_FREE)
        return;
    if (owner_state == MOBY_DELETED)
        return;
    if (owner->flags & MOBY_HIDDEN)
        moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
    else
        moby->flags &= (u16)~(MOBY_HIDDEN | MOBY_NO_ANIM);
}

/* Lights up every thing in the group that is of one of two classes. */
void cutscene_scale_big_heads(void)
{
    Moby *thing;
    s32 i;

    if (g_current_game_mode_l01[0] != 2)
        return;
    if (g_cheats[CHEAT_BIG_HEAD_NPCS] == 0)
        return;
    for (i = 0; i < g_scene_playback_state_l01.count; i++) {
        thing = g_scene_playback_state_l01.objects[i];
        if (thing->oclass != 0x398 /* moby class 920 */ && thing->oclass != 0x1BF /* moby class 447 */)
            continue;
        if (g_cutscene_scratch_d_l01[1] != 0)
            continue;
        AttachManipulator((u8 *)thing, 0, g_cutscene_scratch_d_l01);
        g_effect_match_values[0] = 2.1f;
        g_effect_match_values[1] = 2.1f;
        g_effect_match_values[2] = 2.1f;
    }
}
