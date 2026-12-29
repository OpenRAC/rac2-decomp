#include "enums/item_id.h"
#include "names.h"
#include "kill_counts.h"
#include "globals/view_params.h"
#include "structs/cuboid.h"
/* challenge_controller_update_pal, the PAL copy of challenge_controller_update: the same C with PAL's values and
 * callees, plus one addition: just before the move to state 9, _01's float at 0xB0 is saved in _00
 * and replaced by sin(a) / cos(a) with a = 0.56217057f, then UpdateViewContext runs. Only the
 * buttons.word.high & 0x10 path back to state 1 restores it and runs UpdateViewContext again; the
 * other paths that restore savedBrightness leave it alone. */
#include "common.h"
#include "pvars/challenge_controller.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
#include "enums/hero_anim.h"
#include "structs/music.h"
#include "structs/weapon_row.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "enums/hero_state.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/save.h"
#include "game/hero.h"
#include "game/animation.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/particles.h"
#include "structs/checkpoint.h"
#include "structs/hero.h"
#include "pal_frames.h"
#include "pal_units.h"
#include "structs/gameplay/gate_move_along_path.h"

typedef struct { Vec4 row[4]; } Matrix;

typedef struct {
    u8 unknown00[0x80];
    Vec4 position;
    float unknown90[2], heading;
    u8 unknown9C[0x100 - 0x9C];
    Vec4 velocity;
    u8 unknown110[0x222 - 0x110];
    u16 controlMode;
    u8 unknown224[0xC28 - 0x224];
    u32 flags;
    u8 unknownC2C[0x1248 - 0xC2C];
    int camera;
    u8 unknown124C[0x2290 - 0x124C];
    u8 *object;
    u8 unknown2294[0x22C8 - 0x2294];
    int cameraRequest;
} PlayerView;

typedef struct { u8 unknown00[0x380]; Matrix transform; } ChallengeGlobals;

extern Hero g_hero;
typedef void (*DrawCallback)(void *);

extern u8 g_moby_kill_counts[];
extern int g_current_map_index;
extern u8 g_has_electrolyzer;
extern WeaponRow g_weapon_table_l02[];
extern CheckpointState g_level_checkpoint_l02;
extern int g_challenge_pad_flags __attribute__((nosda));
extern int g_current_game_mode_l02;
extern Moby *g_moby_pool_start_l02;
extern Cuboid *g_cuboids_l02;
extern u16 *g_moby_group_lists_l02[];
extern Vec4 g_challenge_row_vector __attribute__((sda));
extern Vec4 g_challenge_axis_vector __attribute__((sda));
extern float g_challenge_height_offset __attribute__((sda));
extern CollisionHit g_collision_hit_l02 __attribute__((nosda));
extern ChallengeGlobals g_directional_lights_l02;
extern CameraSystem g_camera_l02;
extern float g_fog_near_intensity_l02, g_fog_far_intensity_l02;
extern ViewParams g_view_params;
extern float ref_PAL_L02_003C6394_00;
extern char g_str_challenge_debug_a_2_l02[], g_str_challenge_debug_b_2_l02[], g_str_challenge_debug_c_2_l02[];
extern char g_str_challenge_debug_a_l02[], g_str_challenge_debug_b_l02[], g_str_challenge_debug_c_l02[], g_str_challenge_debug_d[];

extern void STUB_printf(const char *, ...);
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int,
                         float, float, int, int, int, void *);
extern void hero_set_move_state_by_speed_pal(void);
extern int gate_move_along_path_pal(char *);
extern void moby_flip_element_turn_directions(void *);

extern int hero_set_move_state_l00_pal(int, int);
extern void set_hero_animation_pal(int, int, float);
extern void advance_path_follower_pal(char *, int);
extern void menu_draw_challenge_pal(void *);
extern void puzzle_reset_linked_part_group_pal(char *);
extern void part_spawn_spinning_pairs_l02_pal(void *, int);
extern void part_update_pulsing_glow_tint_pal(char *), spark_emitter_update_pal(char *);
extern void pulse_group_moby_colors_pal(char *, u32, u32);
extern void spawn_opposed_particles_pal(void *, int, u32, int, u32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u8 *unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 *unk_18;
} ChallengeControllerVars2;

/* Runs the challenge controller's state machine: places the gates, platforms and rotators,
   starts and times the run and handles the player's result. */
void challenge_controller_update_pal(Moby *object)
{
    ChallengeControllerVars *state = object->pvars;
    Vec4 position, target, rotation;
    Matrix transform;
    u32 status;
    Cuboid *record;

    switch ((u8)object->state) {
    case 0: {
        Moby *actor;
        Cuboid *records;
        u16 *list;
        u16 id;
        int i;
        int status;
        object->update_dist = 0x40;
        if (state->disabled != 0) {
            object->collision = 0;
            object->flags = (object->flags | 0x41) & 0xEFFF;
        } else {
            for (i = 0; i < 2; i++)
                state->angles[i] = math_random_angle();
            moby_transform_joint_to_world(object, 1, &position);
            qcopy(&target, &position);
            target.f[2] += 1.0f;
            qcopy(&rotation, &position);
            rotation.f[2] -= 1.0f;
            if (CollLine(&target, &rotation, 2, object, 0))
                object->position[2] += (g_collision_hit_l02.point.f[2] - position.f[2]) + g_challenge_height_offset;
        }
        state->wait_timer = 60;
        state->gate_count = 0;
        state->platform_count = 0;
        state->rotator_count = 0;
        state->completed = 0;
        state->decoration = 0;
        records = g_cuboids_l02;
        *(float *)((u8 *)records + 0x38 + (state->record) * 128) += 2.0f;
        qcopy(&g_directional_lights_l02.transform.row[1], (char *)&records->position[state->record * 32]);
        qcopy(g_directional_lights_l02.transform.row, &g_challenge_row_vector);
        qzero_nc(&g_directional_lights_l02.transform.row[3]);
        qzero_nc(&g_directional_lights_l02.transform.row[2]);
        g_directional_lights_l02.transform.row[1].f[3] = 0.0f;
        if (moby_count_group_not_in_state((u8)object->group, -1) >= 2) {
            list = g_moby_group_lists_l02[(u8)object->group];
            do {
                actor = &g_moby_pool_start_l02[*list & 0x7FFF];
                if (actor->oclass != MOBY_CLASS_CHALLENGE_CONTROLLER)
                    gfx_pack_render_command_fields(actor, 0x505010, 14, 14, 14);
                if (actor->oclass == MOBY_CLASS_TABLE_POSITIONED && state->gate_count < 20) {
                    state->gates[state->gate_count] = actor;
                    *(float *)((actor->pvars) + 0x10) = (float)state->turn_speed * PAL_SPEED(0.016666668f);
                    actor->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                    state->gate_count++;
                }
                if (actor->oclass == MOBY_CLASS_TABLE_POSITIONED_B && state->platform_count < 20) {
                    state->platforms[state->platform_count] = actor;
                    *(float *)((actor->pvars) + 4) = (float)state->turn_speed * PAL_SPEED(0.016666668f);
                    actor->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
                    state->platform_count++;
                }
                if (actor->oclass == MOBY_CLASS_ROTATING_PIECE && state->rotator_count < 20) {
                    state->rotators[state->rotator_count] = actor;
                    state->rotator_count++;
                }
            } while (*(short *)list++ >= 0);
        }
        if (state->gate_count >= 20)
            STUB_printf(g_str_challenge_debug_a_2_l02, object->uid);
        if (state->platform_count >= 20)
            STUB_printf(g_str_challenge_debug_b_2_l02, object->uid);
        if (state->rotator_count >= 20)
            STUB_printf(g_str_challenge_debug_c_2_l02, object->uid);
        if (state->rotator_count == 0)
            STUB_printf(g_str_challenge_debug_a_l02, object->uid);
        if (state->gate_count == 0)
            STUB_printf(g_str_challenge_debug_b_l02, object->uid);
        if (state->platform_count == 0)
            STUB_printf(g_str_challenge_debug_c_l02, object->uid);
        id = (u16)object->uid;
        if (g_level_checkpoint_l02.mobys.gone[(short)id] != 0
            || (status = KILL_COUNT_BYTE(id),
                (id & 1) ? ((status >> 4) & 7) != 0 : (status & 7) != 0)) {
                moby_switch(object, 1);
            for (i = 0; i < 2; i++) {
                if (state->linked[i] != -1)
                    moby_switch(&g_moby_pool_start_l02[state->linked[i]], 1);
            }
            moby_set_state(object, 5, -1);
        } else {
            moby_set_state(object, 1, -1);
        }
        object->update_dist = 0xFF;
        break;

    }
    case 1: {
        u8 *ids;
        WeaponRow *slots;
        int nearby = moby_is_hero_inside_trigger_boxes(object);
        int mode = g_current_game_mode_l02;

        if (nearby && g_has_electrolyzer) {
            ForceClaimNotice(12, 0x130F, 1);
            ids = g_item_slot_to_record;
            slots = (WeaponRow *)&g_weapon_table_l02[0].is_weapon;
            if (load_is_class_cached(slots[ids[0x26]].moby_class[0]) == 0) {
                LoadClassIntoFreeCacheSlot(slots[ids[0x26]].moby_class[0]);
            } else if (g_pad_state.pressed & PAD_TRIANGLE) {
                state->saved_item = g_hero.items[0].item_id;
                g_hero.pending_item[0] = ITEM_ELECTROLYZER;
                moby_show_angles_debug(object);
                moby_set_state(object, 4, -1);
            }
            mode = g_current_game_mode_l02;
        }
        if (mode != 2)
            spark_emitter_update_pal(object);
        break;

    }
    case 4: {
        int status;
        ForceClaimNotice(1, 0, 1);
        g_hero.gadget_hold_timer = 3;
        status = hero_get_target_state_kind();
        if (status == 2 && ((PlayerView *)&g_hero)->object[0x42] == ((PlayerView *)&g_hero)->object[0x43]) {
            hero_set_move_state_l00_pal(HERO_STATE_STAND_STILL, 0);
            set_hero_animation_pal(HERO_ANIM_INFILTRATOR_START, 0, 6.0f);
            position.f[0] = FastCos(object->rot[2]) * 3.0f;
            position.f[1] = FastSin(object->rot[2]) * 3.0f;
            position.f[2] = 0.0f;
            moby_transform_joint_to_world(object, 0, &target);
            FastVecAdd(&position, &target, &position);
            qcopy(&rotation, object->rot);
            rotation.f[2] = FastAddRotations(object->rot[2], DEG(180));
            SetCamera5Pose(g_camera_l02.pos, g_camera_l02.rot, 3, 300, 0);
            cam_set_pose_position(&position);
            cam_set_pose_rotation(&rotation);
            PlayMobySound(0, 0, object);
            object->update_dist = 0xFF;
            moby_set_state(object, 2, -1);
        } else {
            if (status != 0) {
                unsigned int timer = object->state_time;
                unsigned int previous = timer++;
                object->state_time = timer;
                if (previous < PAL_FRAMES(241))
                    break;
            }
            hero_set_move_state_by_speed_pal();
            moby_set_state(object, 1, -1);
        }
        break;

    }
    case 2: {
        float angle;
        ForceClaimNotice(1, 0, 1);
        moby_transform_joint_point(object, 1, &transform);
        transform_vector(&rotation, &g_challenge_axis_vector, &transform);
        FastVecSub(g_hero.motion.platform_delta, &rotation, g_hero.motion.pos);
        g_hero.motion.platform_delta[2] = 0.0f;
        vec_clamp_length(g_hero.motion.platform_delta, 0.030000001f);
        angle = FastAddRotations(object->rot[2], PI);
        StepAngleTowardTarget(&g_hero.motion.rot[2], 0, angle, 0.020943955f);
        if (g_hero.anim_flags & MOBY_ANIM_ENDED)
            set_hero_animation_pal(HERO_ANIM_INFILTRATOR_LOOP, 0, 6.0f);
        position.f[0] = FastCos(object->rot[2]) * 3.0f;
        position.f[1] = FastSin(object->rot[2]) * 3.0f;
        position.f[2] = 0.0f;
        moby_transform_joint_to_world(object, 0, &target);
        FastVecAdd(&position, &target, &position);
        g_hero.gadget_hold_timer = 3;
        if (fast_vec_dist(g_camera_l02.pos, &position) <= 0.05f) {
            SetCamera5Pose(g_camera_l02.pos, g_camera_l02.rot, 2, 300, 0);
            cam_set_pose_position(&target);
            cam_set_pose_rotation(g_camera_l02.rot);
            PlayMobySound(0, 0, object);
            object->update_dist = 0xFF;
            moby_set_state(object, 3, -1);
        }
        break;

    }
    case 3: {
        u8 *decoration;
        int status;
        ForceClaimNotice(1, 0, 1);
        g_hero.gadget_hold_timer = 3;
        if (g_hero.anim_flags & MOBY_ANIM_ENDED)
            set_hero_animation_pal(HERO_ANIM_INFILTRATOR_LOOP, 0, 0.0f);
        moby_transform_joint_to_world(object, 0, &position);
        if (fast_vec_dist(g_camera_l02.pos, &position) <= 0.5f) {
            record = &g_cuboids_l02[state->record];
            qcopy(&target, record->position);
            qcopy(&rotation, record->rotation);
            qcopy(transform.row, &target);
            transform.row[0].f[2] += 30.0f;
            SetCamera5Pose(&transform, &rotation, 2, 480, 0);
            *(int *)(g_camera_l02.current->state_buf + 0xE0) = 0x1C2;
            cam_set_pose_position(&target);
            cam_set_pose_rotation(&rotation);
            state->decoration = CreateMoby(0xB12 /* moby class 2834 */);
            if (state->decoration != 0) {
                state->decoration->update_dist = 0x80;
                state->decoration->draw_dist = 0x80;
                state->decoration->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
                decoration = state->decoration;
                qcopy(decoration + 0x10, record->position);
                *(float *)(decoration + 0x18) += 15.0f;
                state->decoration->flags &= ~MOBY_HIDDEN_BY_SCENE;
            } else {
                STUB_printf(g_str_challenge_debug_d);
            }
            state->saved_brightness = g_fog_near_intensity_l02;
            state->saved_alpha = g_fog_far_intensity_l02;
            g_fog_near_intensity_l02 = 100.0f;
            g_fog_far_intensity_l02 = 255.0f;
            state->previous_selector = g_music_state.requested_track != -1 ? g_music_state.requested_track : g_music_state.primary.track;
            script_queue_keyed_request(state->selector, state->selector_mode);
            {
                float angle = 0.56217057f;
                ref_PAL_L02_003C6394_00 = g_view_params.fov;
                g_view_params.fov = FastSin(angle) / FastCos(angle);
                UpdateViewContext();
            }
            moby_set_state(object, 9, -1);
        }
        break;

    }
    case 9: {
        Moby *actor;
        Moby *actors;
        u16 *list;
        ForceClaimNotice(1, 0, 1);
        hero_set_move_state_l00_pal(HERO_STATE_STAND_STILL, 1);
        record = &g_cuboids_l02[state->record];
        if (fast_vec_dist(g_camera_l02.pos, record->position) <= 1.0f) {
            if (g_current_game_mode_l02 == 7) {
                object->flags &= ~MOBY_HIDDEN_BY_SCENE;
                if (moby_count_group_not_in_state((u8)object->group, -1) >= 2) {
                    list = g_moby_group_lists_l02[(u8)object->group];
                    actors = g_moby_pool_start_l02;
                    do {
                        actor = (char *)&actors->bsphere[((*list & 0x7FFF)) * 64];
                        actor->flags &= ~MOBY_HIDDEN_BY_SCENE;
                        if (actor->oclass == MOBY_CLASS_ROTATING_PIECE) {
                            *(u16 *)(*(char **)((actor->pvars) + 0x1C) + 0x34) &= 0xFF7F;
                        }
                    } while (*(short *)list++ >= 0);
                }
                moby_set_state(object, 6, -1);
            } else {
                if (game_mode_begin(GAME_MODE_PUZZLE, GAME_MODE_COMES_BACK, (int)object, 1, 0) == 0)
                    break;
                cam_set_mode_state(3);
                g_hero.pending_item[0] = state->saved_item;
                hero_set_move_state_l00_pal(HERO_STATE_IDLE, 1);
                g_hero.pending_item[0] = state->saved_item;
                if (state->restore_mode != -1)
                    cam_reset_entry(state->restore_mode);
                moby_set_state(object, 1, -1);
            }
        }
        break;

    }
    case 6: {
        Moby *other;
        char *data;
        Moby *actor;
        Gate2Vars *vars;
        int i1, i2, i3, m;
        int status;
        if (g_current_game_mode_l02 == 7) {
            gfx_add_draw_callback_first(menu_draw_challenge_pal, object);
            if (((u64)((PadDwords *)&g_pad_state)->held_pressed.l) & PAD_IN_PRESSED(PAD_CIRCLE | PAD_CROSS | PAD_SQUARE)) {
                moby_flip_element_turn_directions(object);
            } else if (g_pad_state.pressed & PAD_TRIANGLE) {
                g_hero.pending_item[0] = state->saved_item;
                cam_set_mode_state(3);
                g_hero.pending_item[0] = state->saved_item;
                hero_set_move_state_l00_pal(HERO_STATE_IDLE, 1);
                object->update_dist = 0x40;
                if (state->decoration) {
                    DeleteMoby(state->decoration);
                    state->decoration = 0;
                }
                puzzle_reset_linked_part_group_pal(object);
                for (i1 = 0; i1 < state->rotator_count; i1++) {
                    state->rotators[i1]->rot[2] = *(float *)(((char *)state->rotators[i1]->pvars) + 0x10);
                    euler_rotation_basis(state->rotators[i1]->rot_rows, state->rotators[i1]->rot);
                }
                g_fog_near_intensity_l02 = state->saved_brightness;
                g_fog_far_intensity_l02 = state->saved_alpha;
                g_view_params.fov = ref_PAL_L02_003C6394_00;
                UpdateViewContext();
                game_mode_end(0, 0);
                if (state->restore_mode != -1)
                    cam_reset_entry(state->restore_mode);
                script_queue_keyed_request(state->previous_selector, state->selector_mode);
                moby_set_state(object, 1, -1);
            } else if (g_challenge_pad_flags && PadPressedWithin(PAD_L2, PAL_FRAMES(60), 0)) {
                if (PadPressedWithin(PAD_R2, PAL_FRAMES(60), 0)) {
                    if (state->platform_count > 0)
                        snd_play_from_class_bank(5, 0, state->platforms[0], MOBY_CLASS_CHALLENGE_CONTROLLER);
                    moby_set_state(object, 8, -1);
                }
            }
            for (i2 = 0; i2 < state->platform_count; i2++) {
                advance_path_follower_pal(state->platforms[i2], 0);
                position.q = *(VecQuad *)state->platforms[i2]->position;
                spawn_opposed_particles_pal(&position, 6, 0x88802020, 4, 0x7F6F6FFF);
            }
            for (i3 = 0; i3 < state->gate_count; i3++) {
                status = gate_move_along_path_pal(state->gates[i3]);
                switch (status) {
                case 0:
                    position.q = *(VecQuad *)(state->gates[i3]->position);
                    spawn_opposed_particles_pal(&position, 6, 0x88802020, 4, 0x7F6F6FFF);
                    break;
                case 2:
                    data = ((char **)state->gates[i3]->pvars);
                    other = &g_moby_pool_start_l02[*(int *)data];
                    state->completed++;
                    qcopy(&position, other->position);
                    part_spawn_spinning_pairs_l02_pal(&position, 50);
                    part_spawn_spinning_pairs_l02_pal(&position, 50);
                    position.f[2] += 1.0f;
                    spawn_opposed_particles_pal(&position, 6, 0x88FF1010, 4, 0x7F6F6FFF);
                    break;
                case 3:
                    vars = ((char **)state->gates[i3]->pvars);
                    actor = &g_moby_pool_start_l02[*(int *)vars];
                    if (*(int *)(vars->controller + 8) != 0) {
                        qcopy(&position, actor->position);
                        position.f[2] += 1.0f;
                        spawn_opposed_particles_pal(&position, 6, 0x88FF1010, 4, 0x7F6F6FFF);
                        --*(int *)(vars->controller + 8);
                    }
                    break;
                case 1:
                    moby_set_state(object, 7, -1);
                    break;
                }
            }
            if (state->completed == state->gate_count) {
                if (state->platform_count > 0)
                    snd_play_from_class_bank(5, 0, state->platforms[0], MOBY_CLASS_CHALLENGE_CONTROLLER);
                moby_set_state(object, 8, -1);
            }
        } else {
            if (object->state_time < 6)
                break;
            cam_set_mode_state(3);
            g_hero.pending_item[0] = state->saved_item;
            hero_set_move_state_l00_pal(HERO_STATE_IDLE, 1);
            object->update_dist = 0x40;
            if (state->decoration) {
                DeleteMoby(state->decoration);
                state->decoration = 0;
            }
            puzzle_reset_linked_part_group_pal(object);
            for (m = 0; m < state->rotator_count; m++) {
                state->rotators[m]->rot[2] = *(float *)(((char *)state->rotators[m]->pvars) + 0x10);
                euler_rotation_basis(state->rotators[m]->rot_rows, state->rotators[m]->rot);
            }
            g_fog_near_intensity_l02 = state->saved_brightness;
            g_fog_far_intensity_l02 = state->saved_alpha;
            script_queue_keyed_request(state->previous_selector, state->selector_mode);
            moby_set_state(object, 1, -1);
        }
        break;

    }
    case 8: {
        u16 id;
        int i, j, k;
        if (g_current_game_mode_l02 == 7) {
            gfx_add_draw_callback_first(menu_draw_challenge_pal, object);
            for (i = 0; i < state->platform_count; i++) {
                advance_path_follower_pal(state->platforms[i], 1);
                position.q = *(VecQuad *)state->platforms[i]->position;
                spawn_opposed_particles_pal(&position, 60, 0x8800FF00, 4, 0x7F6F6FFF);
            }
            if (!(g_pad_state.pressed & PAD_TRIANGLE) && object->state_time < 241)
                break;
            id = (u16)object->uid;
            if (id & 1) {
                if (((KILL_COUNT_BYTE(id) >> 4) & 7) != 7)
                    KILL_COUNT_BYTE(id) += 16;
            } else {
                if ((KILL_COUNT_BYTE(id) & 7) != 7)
                    KILL_COUNT_BYTE(id) += 1;
            }
            mission_set_done((u8)object->mission);
            moby_switch(object, 1);
            for (j = 0; j < 2; j++) {
                if (state->linked[j] != -1)
                    moby_switch(&g_moby_pool_start_l02[state->linked[j]], 1);
            }
            cam_set_mode_state(3);
            g_hero.pending_item[0] = state->saved_item;
            hero_set_move_state_l00_pal(HERO_STATE_IDLE, 1);
            object->update_dist = 0x40;
            if (state->decoration) {
                DeleteMoby(state->decoration);
                state->decoration = 0;
            }
            g_fog_near_intensity_l02 = state->saved_brightness;
            g_fog_far_intensity_l02 = state->saved_alpha;
            game_mode_end(0, 0);
            if (state->restore_mode != -1)
                cam_reset_entry(state->restore_mode);
            script_queue_keyed_request(state->previous_selector, state->selector_mode);
            moby_set_state(object, 5, -1);
        } else {
            if (object->state_time < 6)
                break;
            id = (u16)object->uid;
            if (id & 1) {
                if (((KILL_COUNT_BYTE(id) >> 4) & 7) != 7)
                    KILL_COUNT_BYTE(id) += 16;
            } else {
                if ((KILL_COUNT_BYTE(id) & 7) != 7)
                    KILL_COUNT_BYTE(id) += 1;
            }
            mission_set_done((u8)object->mission);
            moby_switch(object, 1);
            for (k = 0; k < 2; k++) {
                if (state->linked[k] != -1)
                    moby_switch(&g_moby_pool_start_l02[state->linked[k]], 1);
            }
            cam_set_mode_state(3);
            g_hero.pending_item[0] = state->saved_item;
            hero_set_move_state_l00_pal(HERO_STATE_IDLE, 1);
            object->update_dist = 0x40;
            if (state->decoration) {
                DeleteMoby(state->decoration);
                state->decoration = 0;
            }
            g_fog_near_intensity_l02 = state->saved_brightness;
            g_fog_far_intensity_l02 = state->saved_alpha;
            script_queue_keyed_request(state->previous_selector, state->selector_mode);
            moby_set_state(object, 5, -1);
        }
        break;

    }
    case 7: {
        Moby *actor;
        char *vars;
        int i;
        if (g_current_game_mode_l02 == 7) {
            gfx_add_draw_callback_first(menu_draw_challenge_pal, object);
            if (state->wait_timer != 0) {
                state->wait_timer--;
            } else if (g_pad_state.pressed & PAD_TRIANGLE) {
                cam_set_mode_state(3);
                g_hero.pending_item[0] = state->saved_item;
                hero_set_move_state_l00_pal(HERO_STATE_IDLE, 1);
                object->update_dist = 0x40;
                if (state->decoration) {
                    DeleteMoby(state->decoration);
                    state->decoration = 0;
                }
                puzzle_reset_linked_part_group_pal(object);
                for (i = 0; i < state->rotator_count; i++) {
                    state->rotators[i]->rot[2] = *(float *)(((char *)state->rotators[i]->pvars) + 0x10);
                    euler_rotation_basis(state->rotators[i]->rot_rows, state->rotators[i]->rot);
                }
                g_fog_near_intensity_l02 = state->saved_brightness;
                g_fog_far_intensity_l02 = state->saved_alpha;
                script_queue_keyed_request(state->previous_selector, state->selector_mode);
                game_mode_end(0, 0);
                moby_set_state(object, 1, -1);
            } else if (((u64)((PadDwords *)&g_pad_state)->held_pressed.l) & PAD_IN_PRESSED(PAD_CIRCLE | PAD_CROSS | PAD_SQUARE)) {
                puzzle_reset_linked_part_group_pal(object);
                moby_set_state(object, 10, -1);
            }
            for (i = 0; i < state->gate_count; i++) {
                actor = state->gates[i];
                vars = actor->pvars;
                if (*(int *)(((ChallengeControllerVars2 *)vars)->unk_08 + 4) != 1) {
                    if (((ChallengeControllerVars2 *)vars)->unk_14 >= *((ChallengeControllerVars2 *)vars)->unk_18 - 1) {
                        position.q = *(VecQuad *)actor->position;
                        spawn_opposed_particles_pal(&position, 6, 0x5026A883, 4, 0x7F6F6FFF);
                        if (object->state_time < 2) {
                            SpawnExplosion_pal(state->gates[i]->position, 0, 0, 0, 0, 0, 0, 1,
                                         1.0f, 20.0f, 0, 0, 0, 0);
                            part_spawn_ripple(state->gates[i]->position, 0, 0x5026A883, 2.0f, 10500.0f);
                        }
                    } else {
                        position.q = *(VecQuad *)actor->position;
                        spawn_opposed_particles_pal(&position, 6, 0x88802020, 4, 0x7F6F6FFF);
                    }
                }
            }
            for (i = 0; i < state->platform_count; i++) {
                position.q = *(VecQuad *)state->platforms[i]->position;
                spawn_opposed_particles_pal(&position, 6, 0x88802020, 4, 0x7F6F6FFF);
            }
        } else {
            if (object->state_time < 6)
                break;
            cam_set_mode_state(3);
            g_hero.pending_item[0] = state->saved_item;
            hero_set_move_state_l00_pal(HERO_STATE_IDLE, 1);
            object->update_dist = 0x40;
            if (state->decoration) {
                DeleteMoby(state->decoration);
                state->decoration = 0;
            }
            puzzle_reset_linked_part_group_pal(object);
            for (i = 0; i < state->rotator_count; i++) {
                state->rotators[i]->rot[2] = *(float *)(((char *)state->rotators[i]->pvars) + 0x10);
                euler_rotation_basis(state->rotators[i]->rot_rows, state->rotators[i]->rot);
            }
            g_fog_near_intensity_l02 = state->saved_brightness;
            g_fog_far_intensity_l02 = state->saved_alpha;
            script_queue_keyed_request(state->previous_selector, state->selector_mode);
            moby_set_state(object, 1, -1);
        }
        break;

    }
    case 10: {
        Moby *actor;
        char *vars;
        int i1, i2;
        int completed;
        float angle;
        gfx_add_draw_callback_first(menu_draw_challenge_pal, object);
        completed = 0;
        for (i1 = 0; i1 < state->rotator_count; i1++) {
            vars = ((char *)state->rotators[i1]->pvars);
            angle = FastDiffRots(((ChallengeControllerVars2 *)vars)->unk_10, state->rotators[i1]->rot[2]);
            if (math_fabs(angle) >= 0.08f) {
                state->rotators[i1]->rot[2] = FastAddRotations(state->rotators[i1]->rot[2], 0.052359883f);
                euler_rotation_basis(state->rotators[i1]->rot_rows, state->rotators[i1]->rot);
            } else {
                completed++;
            }
        }
        if (completed == state->rotator_count) {
            for (i2 = 0; i2 < state->rotator_count; i2++) {
                vars = ((char *)state->rotators[i2]->pvars);
                state->rotators[i2]->rot[2] = ((ChallengeControllerVars2 *)vars)->unk_10;
                euler_rotation_basis(state->rotators[i2]->rot_rows, state->rotators[i2]->rot);
            }
            moby_set_state(object, 6, -1);
        }
        break;
    }
    case 5:
        break;
    }

    status = (u8)object->state;
    if (status >= 6) {
        if (status == 8)
            pulse_group_moby_colors_pal(object, 0xDD107010, 0xDD105010);
        else if (status == 7)
            pulse_group_moby_colors_pal(object, 0xFF0000DD, 0xFF000090);
        else
            pulse_group_moby_colors_pal(object, 0xFF000070, 0xFF000050);
    }
    if (object->in_view != 0)
        part_update_pulsing_glow_tint_pal(object);
    ++(s16)object->state_time;
}
