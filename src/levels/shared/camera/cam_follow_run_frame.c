#include "common.h"
#include "structs/path.h"
#include "globals/view_params.h"
#include "units.h"
#include "enums/game_mode.h"
#include "structs/ui.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "structs/voice.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/collision.h"

extern ViewParams g_view_params_l00;
extern LevelPath *g_paths_l00[];
extern CameraSystem g_camera_l00;
/* Partial records follow only the fields used by the two path walks.
 * Retail reserves eight weight/index slots and assumes at most eight accepted
 * entries; it does not add a bounds check to the path scan. */
typedef struct {
    u8 unknown00[0x20];
    int camera_path;
    int aim_path;
    u8 unknown28[0x10];
    u8 locked;
    u8 unknown39;
    short duration;
    float speed;
    u8 unknown40[0xC];
    int keep_hero_state;
    int initialized;
    u8 unknown54[0xC];
    float fov_keys[8];
    int fov_key_nodes[8];
} PathConfig;
extern void math_blend_vector_sine_ease(char *, char *, char *, float);
extern void math_blend_vec3_sine_ease(char *, char *, char *, float);
extern int cam_compute_direction_angles(char *, char *, char *);
extern float math_blend_scalar_toward_target(float, float, float);

extern void coll_visit_grid_entries(int);

extern void follow_camera_keep_reach(int);

extern void ship_read_steer_and_throttle(int, float *, float *);

extern void cam_vehicle_update_turn(int, float, float);

extern void FollowCameraHideObstructions(int);

extern void cam_follow_move_eye(int);

extern void follow_camera_build_view(int);

extern void vec_spherical_to_vector(char *first, char *second, char *third);

extern void clear_vector_xyz(char *p);

extern void func_L00_00427B40_1(char *p);

extern char D_L00_001B8C80_1[];

typedef struct SmallConditional52Owner {
    unsigned char unknown_00[0x7d];
    unsigned char value_7d;
    short value_7e;
    unsigned char unknown_80[6];
    short identity_86;
} SmallConditional52Owner;

extern void cam_swingshot_update_any(char *);

extern void cam_aim_at_hero_any(char *);

extern void UpdateCameraTransition(Camera *);

extern void ResolveCameraMovementCollisions(char *, float);

extern void cam_reset_mode_state(Camera *);

extern void cam_build_basis_from_hero(char *);

#define SDA_OBJ __attribute__((section(".sdata")))

extern CameraDef *g_camera_defs_l00 SDA_OBJ;

extern char g_sprite_vtable_l00[] SDA_OBJ;

extern char g_bar_vtable_l00[] SDA_OBJ;

extern char g_icon_vtable_l00[] SDA_OBJ;

extern char g_label_vtable_l00[] SDA_OBJ;

/* Runs one frame of the follow camera: sets it up, steers it, hides things in its way and builds the view. */
void cam_follow_run_frame(void *object)
{
    float x;
    float y;

    coll_visit_grid_entries(object);
    follow_camera_keep_reach(object);
    ship_read_steer_and_throttle(object, &x, &y);
    cam_vehicle_update_turn(object, x, y);
    FollowCameraHideObstructions(object);
    cam_follow_move_eye(object);
    follow_camera_build_view(object);
}
/* Camera mode hook that does nothing. */
void cam_mode_noop(void)
{
}

/* Works out where the camera should look from the hero position, with a different strength for each hero mode. */
void cam_build_aim_from_hero(Camera *camera)
{
    char direction[16];
    char scaled[16];
    unsigned char mode;

    vec_scale_to_length(direction, (char *)((int)g_hero.moby + 224), 1.0f);
    mode = g_hero.vehicle_mode;
    if (mode == HERO_AS_GIANT_CLANK) {
        FastVecScale(scaled, direction, 9.5f);
    } else if (mode == HERO_AS_CLANK) {
        FastVecScale(scaled, direction, 0.75f);
    } else {
        FastVecScale(scaled, direction, 1.6f);
    }
    FastVecAdd(camera->pos, g_hero.motion.pos, scaled);
    FastVecAdd(camera->pos, g_hero.motion.platform_carry, camera->pos);
}

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
} CamResetModeStateVars;

/* Clears the camera mode state and resets the camera to its starting view. */
void cam_reset_mode_state(Camera *camera)
{
    CamResetModeStateVars *vars = camera->state_buf;
    VolumeCameraInfo *entry;

    vars->unk_00 = 0;
    vars->unk_08 = 0;
    vars->unk_04 = 0;
    vars->unk_0C = 0;
    vars->unk_10 = 0;
    vars->unk_14 = 0;
    vars->unk_18 = 0;
    cam_build_basis_from_hero(camera);
    entry = g_camera_defs_l00[camera->def_index].info;
    entry->left = 0;
    camera->transition_state = CAMERA_TRANSITION_NONE;
}

/* Starts the aligned camera mode and clears its blend values. */
void cam_aligned_start(char *camera)
{
    CameraSystem *cam_state = D_L00_001B8C80_1;
    CameraSystem *cam_state_again;
    short phase = cam_state->blend.phase;

    if (phase != 0) {
        cam_state->blend.phase = CAM_BLEND_RESTART;
    } else {
        cam_state->blend.phase = CAM_BLEND_START;
    }
    cam_state_again = D_L00_001B8C80_1;
    cam_state_again->blend.next_kind = CAM_BLEND_LERP;
    cam_state_again->blend.lerp.pos_rate_cfg = 0.075f;
    cam_state_again->blend.lerp.rot_rate_cfg = 0.075f;
    cam_reset_mode_state(camera);
    if ((int)cam_state_again->follow.hero_coll_moby != 0) {
        PlayMobySound(0, 0, cam_state_again->follow.hero_coll_moby);
    }
}

/* Marks the camera entry as active when the hero is in one of two special modes. */
void cam_flag_entry_for_hero_mode(void)
{
    Camera *camera = g_camera_l00.current;
    short mode = camera->id;
    VolumeCameraInfo *entry;

    if (mode == 4 || mode == 0x51) {
        entry = g_camera_defs_l00[camera->def_index].info;
        entry->left = 1;
    }
}

/* Restores the owner's half-turn state: it measures the two world vectors of the table
   entry, compares the angle they make with a fixed threshold, and writes the owner's
   half-word at +0x7E and the entry's flag half-word at +0x290. The block at the end
   resets the entry's two small floats and the owner's state; the two tests jump to it,
   and it needs its own copy of the entry's address. */
/* Decides which camera state to switch to, based on how the hero and camera line up. */
void cam_choose_state_from_hero_angle(Camera *camera)
{
    char scaled[16];
    char camera_vec[16];
    char hero_vec[16];
    CameraSystem *cam_state;
    CameraSystem *cam_state_again;
    float camera_dot;
    float hero_dot;
    float length_product;
    float dot;
    float angle;

    if (g_hero.camera_id == HERO_CAMERA_LOOK_WITH_WEAPON) {
        return;
    }
    if (g_hero.camera_id == HERO_CAMERA_LOOK) {
        return;
    }
    cam_state = D_L00_001B8C80_1;
    if (cam_state->blend.phase == CAM_BLEND_NONE) {
        cam_state->blend.next_kind = CAM_BLEND_LERP;
        camera->transition_state = CAMERA_TRANSITION_BLEND;
        cam_state->blend.lerp.pos_rate_cfg = 0.018f;
        cam_state->blend.lerp.rot_rate_cfg = 0.018f;
        return;
    }
    camera_dot = FastVecDot(cam_state->follow.up_target, camera);
    FastVecScale(scaled, cam_state->follow.up_target, camera_dot);
    FastVecSub(camera_vec, camera, scaled);
    hero_dot = FastVecDot(cam_state->follow.up_target, g_hero.moby->rot_rows);
    FastVecScale(scaled, cam_state->follow.up_target, hero_dot);
    FastVecSub(hero_vec, g_hero.moby->rot_rows, scaled);
    length_product = FastVecLength(hero_vec);
    if (length_product != 0.0f) {
        length_product = length_product * FastVecLength(camera_vec);
        if (length_product != 0.0f) {
            dot = FastVecDot(hero_vec, camera_vec);
            angle = FastArcSin(dot / length_product);
            if (DEG(80) <= (PI / 2) - angle) {
                cam_state->blend.phase = CAM_BLEND_NONE;
                camera->transition_state = CAMERA_TRANSITION_CUT;
                return;
            }
        }
    }
    cam_state_again = D_L00_001B8C80_1;

    cam_state_again->blend.next_kind = CAM_BLEND_LERP;
    camera->transition_state = CAMERA_TRANSITION_BLEND;
    cam_state_again->blend.lerp.pos_rate_cfg = 0.018f;
    cam_state_again->blend.lerp.rot_rate_cfg = 0.018f;
}

/* Sets up the camera blend speeds and resets its position and turning state. */
/* rac1-decomp src/overlays/shared/camera_modes_and_scripts.c: initialize_camera_pose_springs() */
void cam_init_blend_settings(Camera *camera) {
    float rows[16];
    PoseCameraTurn *turn;
    PoseCameraState *state;
    ((PoseCameraState *)camera->state_buf)->unk_C0 = 4;
    turn = &((PoseCameraState *)camera->state_buf)->turn;
    turn->stiffness = 0.05f;
    turn->damping = 0.3f;
    turn->max_speed = 1.0f;
    turn->enabled = 1;
    vec_clear_128(turn->vel);
    state = camera->state_buf;
    state->pos_stiffness = 0.3f;
    state->pos_damping = 0.3f;
    state->pos_max_speed = 1.0f;
    state->pos_enabled = 1;
    vec_clear_128(state->pos_vel);
    euler_to_matrix(rows, camera->type_data);
    copy_matrix3x4(camera, rows);
    camera->transition_state = CAMERA_TRANSITION_NONE;
}

/* Blends the saved camera position and orientation, then rebuilds its matrix. */
void UpdateCameraTransition(Camera *object)
{
    char matrix[64];
    PoseCameraState *saved = object->state_buf;
    PoseCameraTurn *rotation = &saved->turn;
    PoseCameraGoal *target = &saved->goal;
    PoseCameraMove *transition = &saved->move;
    float x, y, delta, blend;

    if (object->mode == 1) {
        goto snap;
    } else if (object->mode == 2) {
        float fraction;

        fast_dec_word_timer(transition);
        fraction = (float)(transition->frames - saved->move.frames_left) /
                   IntToFloat(transition->frames);
        math_blend_vector_sine_ease(object->pos, object->pos, target, fraction);
        math_blend_vec3_sine_ease(object->type_data, object->type_data, saved->goal.rot, fraction);
        goto finish;
    } else if (object->mode == 3) {
        float fraction;

        if (fast_dec_word_timer(transition)) {
        snap:
            qcopy(object->pos, target);
            qcopy(object->type_data, saved->goal.rot);
            goto finish;
        }
        fraction = (float)(transition->frames - saved->move.frames_left) /
                   IntToFloat(transition->frames);
        cam_compute_direction_angles(saved->move.goal_polar, target, g_hero.motion.pos);
        x = fast_subtract_rotations(transition->goal_polar[0], transition->polar[0]);
        y = fast_subtract_rotations(target->rot[2], g_camera_l00.rot[2]);
        if ((x > DEG(20) && y < -DEG(20)) ||
            (x < -DEG(20) && y > DEG(20))) {
            float zero = 0.0f;

            delta = transition->goal_polar[0] - transition->polar[0];
            if (delta < zero && y > zero)
                delta = -delta;
            else if (delta > zero && y < zero)
                delta = -delta;
            transition->polar[0] += math_cosine_blend(0.0f, delta, fraction);
        } else {
            transition->polar[0] = math_blend_scalar_toward_target(
                transition->polar[0], transition->goal_polar[0], fraction);
        }
        blend = cubic_hermite_scalar(transition->start_slope, 0.0f, 1.0f,
                             transition->end_slope, fraction);
        transition->polar[2] +=
            (transition->goal_polar[2] - transition->polar[2]) * blend;
        transition->polar[1] = math_blend_scalar_toward_target(
            transition->polar[1], transition->goal_polar[1], fraction);
        math_blend_vector_sine_ease(transition->center, transition->center, g_hero.motion.pos, fraction);
        vec_spherical_to_vector(object->pos, transition->polar, transition->center);
        math_blend_vec3_sine_ease(object->type_data, object->type_data, target->rot, fraction);
        goto finish;
    }
    if (saved->pos_enabled == 1) {
        object->pos[0] = math_step_spring_damper_clamped(saved,
            object->pos[0], target->pos[0],
            saved->pos_stiffness, saved->pos_damping, saved->pos_max_speed);
        object->pos[1] = math_step_spring_damper_clamped(&saved->pos_vel[1],
            object->pos[1], target->pos[1],
            saved->pos_stiffness, saved->pos_damping, saved->pos_max_speed);
        object->pos[2] = math_step_spring_damper_clamped(&saved->pos_vel[2],
            object->pos[2], target->pos[2],
            saved->pos_stiffness, saved->pos_damping, saved->pos_max_speed);
    }
    if (rotation->enabled == 1) {
        *(float *)(object->type_data) = math_step_spring_damper_stored(rotation,
            *(float *)(object->type_data), target->rot[0],
            rotation->stiffness, rotation->damping, rotation->max_speed);
        *(float *)(&object->type_data[4]) = math_step_spring_damper_stored(&saved->turn.vel[1],
            *(float *)(&object->type_data[4]), target->rot[1],
            rotation->stiffness, rotation->damping, rotation->max_speed);
        *(float *)(&object->type_data[8]) = math_step_spring_damper_stored(&saved->turn.vel[2],
            *(float *)(&object->type_data[8]), target->rot[2],
            rotation->stiffness, rotation->damping, rotation->max_speed);
    }
finish:
    euler_to_matrix(matrix, object->type_data);
    copy_matrix3x4(object, matrix);
}

/* Camera hook that does nothing and returns 0. */
unsigned int cam_hook_return_zero(void)
{
    return 0;
}

/* When the sub-object at +0x70 gains its flag word at +0x40, clears the byte at +0x89 and
   fades the block at +0x30 to a half-turn target. */
/* Updates the camera transition and, when it finishes, fades the camera view back in. */
/* rac1-decomp src/overlays/shared/camera_modes_and_scripts.c: update_camera_pose_with_optional_collision() */
void cam_pose_update(Camera *camera) {
    PoseCameraMove *move = &((PoseCameraState *)camera->state_buf)->move;
    UpdateCameraTransition(camera);
    if (move->collide != 0) {
        camera->hit_wall = 0;
        ResolveCameraMovementCollisions(&camera->pos, 0.5f);
    }
}

/* Camera hook that does nothing. */
void cam_mode_noop_b(void)
{
}

/* Turns the camera angles toward their targets and rebuilds the camera matrix. */
void cam_update_angles_to_target(Camera *camera)
{
    float matrix_source[16];
    char *transition = camera->state_buf;

    transition += 176;
    vec_spherical_to_vector(camera->pos, &camera->type_data[16], transition);
    *(float *)&camera->type_data[16] = FastAddRotations(*(float *)&camera->type_data[16], ((PoseCameraState *)transition)->pos_max_speed);
    *(int *)camera->type_data = 0;
    *(float *)&camera->type_data[4] = FastAddRotations(*(float *)&camera->type_data[20], *(float *)&camera->type_data[28]);
    *(float *)&camera->type_data[8] = FastAddRotations(3.1415927f, *(float *)&camera->type_data[16]);
    *(float *)&camera->type_data[8] = FastAddRotations(*(float *)&camera->type_data[8], *(float *)&camera->type_data[32]);
    *(int *)&camera->type_data[12] = 0;
    euler_to_matrix(matrix_source, camera->type_data);
    copy_matrix3x4(camera, matrix_source);
}

/* 128-bit copies reach lq/sq only through TImode. */

/* Sets the camera blend speeds to their starting values and clears the camera state. */
void cam_orbit_init(Camera *camera)
{
    OrbitCameraOrigin *origin = &((OrbitCameraState *)camera->state_buf)->origin;
    OrbitCameraState *state;

    origin->unk_40 = 0;
    state = camera->state_buf;
    state->origin_stiffness = 0.3f;
    state->origin_damping = 0.3f;
    state->origin_snap = 0;
    state->origin_max_speed = 0.0f;
    origin->unk_44 = 0;
    state->roll = 0.0f;
    state->damping[ORBIT_VIEW_PITCH] = 0.99f;
    state->damping[ORBIT_YAW] = 0.04f;
    state->damping[ORBIT_PITCH] = 0.04f;
    state->damping[ORBIT_DIST] = 0.04f;
    state->stiffness[ORBIT_YAW] = 0.07f;
    state->stiffness[ORBIT_PITCH] = 1.0f;
    state->damping[ORBIT_VIEW_YAW] = 0.04f;
    state->stiffness[ORBIT_DIST] = 0.07f;
    state->stiffness[ORBIT_VIEW_PITCH] = 1.0f;
    state->stiffness[ORBIT_VIEW_YAW] = 0.07f;

    moby_zero_five_words(state->max_speed);
    moby_zero_five_words(state->vel);
    clear_vector_xyz(state->origin_vel);
    func_L00_00427B40_1(camera);

    camera->transition_state = CAMERA_TRANSITION_NONE;
}

/* Checks how far the hero has turned from the camera and picks the next camera state. */
void cam_pick_state_from_hero_turn(Camera *camera)
{
    CameraSystem *cam_state = D_L00_001B8C80_1;
    Moby *hero_pos = g_hero.moby;
    float value = FastDiffRots(cam_state->rot[2],
                      fast_arc_tan(hero_pos->position[0] - cam_state->pos[0],
                              hero_pos->position[1] - cam_state->pos[1]));

    if (value < DEG(32)) {
        value = fast_vec_dist(g_hero.motion.pos, cam_state->pos);
        if (value < 8.0f) {
            cam_state->blend.next_kind = CAM_BLEND_LERP;
            camera->transition_state = CAMERA_TRANSITION_BLEND;
            cam_state->blend.lerp.pos_rate_cfg = 0.018f;
            cam_state->blend.lerp.rot_rate_cfg = 0.018f;
        } else {
            camera->transition_state = CAMERA_TRANSITION_CUT;
        }
    } else {
        camera->transition_state = CAMERA_TRANSITION_CUT;
    }
    camera->handoff_state = 0;
}

/* Camera hook that does nothing and returns 0. */
int cam_hook_return_zero_b(void) {
    return 0;
}

/* Camera hook that does nothing. */
void cam_mode_noop_c(void)
{
}

/* Updates the swingshot camera and aims it at the hero. */
void cam_update_swingshot(char *camera)
{
    cam_swingshot_update_any(camera);
    cam_aim_at_hero_any(camera);
}

/* A method that does nothing and returns 0, reached through a data pointer in every
   level that has it. Its entry is 24 bytes into the catalogued row, after linker fill. */
int cam_hook_return_zero_c(void) {
    return 0;
}

/* Switches the camera to state 3 if the hero has changed and is not in mode 6. */
void cam_switch_state_on_hero_change(SmallConditional52Owner *owner)
{
    if (g_hero.camera_id != owner->identity_86 &&
        g_hero.state.current != HERO_STATE_FALL) {
        owner->value_7d = 0;
        owner->value_7e = 3;
    }
}

#define MACRO_ADDR __attribute__((section(".sdata")))

extern CameraDef *level_camera_defs MACRO_ADDR;

extern CameraDef *level_camera_defs MACRO_ADDR;

/* rac1-decomp src/overlays/shared/vendor_00299AF0.c: func_L10_002F6E10 */
/* Adapted from Lombyte (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/overlays/shared/gameplay_vendor_002e3de8.c, FUN_L10_002f5a50. */
/* Marks the camera entry as locked. */
/* rac1-decomp src/overlays/shared/rocket_and_path_camera.c: start_path_camera() */
void cam_start_path(int index) {
    PathCameraInfo *info;
    info = (PathCameraInfo *)level_camera_defs[index].info;
    info->started = 1;
    info->finished = 0;
}

extern char * level_paths[];

/* rac1-decomp src/overlays/shared/rocket_and_path_camera.c: func_L00_004290C0 */
/* Adapted from Lombyte's project (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/overlays/shared/gameplay_vendor_002e3de8.c, FUN_L10_002f5a78. */
/* Checks whether the hero is inside the area that triggers this camera. */
int cam_is_hero_in_trigger(Camera *camera, char *unused)
{
    PathCameraInfo *entry = level_camera_defs[camera->def_index].info;

    if (entry->clip_volume >= 0) {
        if (IsPointInCuboid(g_hero.motion.pos, entry->clip_volume)) return 1;
    } else if (entry->cylinder >= 0) {
        if (coll_point_inside_record_volume(g_hero.motion.pos, entry->cylinder)) return 1;
    } else if (entry->sphere >= 0) {
        if (coll_is_point_inside_unit_sphere(g_hero.motion.pos, entry->sphere)) return 1;
    } else if (entry->area_path >= 0) {
        int node_index = entry->area_path;
        if (point_in_path_xy(g_hero.motion.pos,
                                  (float *)(level_paths[node_index] + 0x10),
                                  *(int *)level_paths[node_index])) return 1;
    } else if (entry->started != 0 && entry->finished == 0) {
        return 1;
    }
    return 0;
}

/* Starts the path camera: resets its progress along the path, reads the field-of-view keys
   stored in the path points, replaces each point's fourth value with the length of the segment
   that follows it, and copies the active view matrix into the camera. Unless the settings say
   otherwise, the hero is put into move state 0x6F. */
void InitPathMotion(Camera *camera)
{
    PathConfig *settings = g_camera_defs_l00[camera->def_index].info;
    PathCameraRun *run;
    PathCameraZoom *zoom;
    float *fov_keys = settings->fov_keys;
    int key_count;
    float segment_length;
    Camera *view_matrix;
    settings->locked = 1;
    run = &((PathCameraState *)camera->state_buf)->run;
    run->segment = 0;
    run->segment_dist = 0;
    run->path_length = 0;
    run->look_path_length = 0;
    run->dist = 0;
    run->stage = PATH_CAMERA_START;
    run->timer = settings->duration;
    zoom = &((PathCameraState *)camera->state_buf)->zoom;
    {
        int i;
        for (i = 0; i < 8; i++) {
            settings->fov_keys[i] = 0.0f;
            settings->fov_key_nodes[i] = -1;
        }
    }
    key_count = 0;
    /* Save the current field of view (radians) so it can be restored when the path ends. */
    zoom->old_fov = fast_arc_tan(1.0f, g_view_params_l00.fov) * 2.0f;
    if (settings->initialized == 0 && settings->camera_path >= 0) {
        int i;
        LevelPath *path = g_paths_l00[settings->camera_path];
        for (i = 0; i < path->count; i++) {
            float weight = path->points[i].w;
            if (weight > 0.0f) {
                fov_keys[key_count] = weight;
                if (weight > 180.0f)
                    fov_keys[key_count] = zoom->old_fov * 57.295776f;
                settings->fov_key_nodes[key_count] = i;
                key_count++;
            }
            segment_length = fast_vec_dist(&path->points[i], &path->points[(i + 1) % path->count]);
            path->points[i].w = segment_length;
            if (i < path->count - 1)
                run->path_length += segment_length;
        }
    }
    if (settings->duration > 0)
        settings->speed = (run->path_length / IntToFloat(settings->duration)) * 60.0f;
    if (settings->aim_path >= 0) {
        int i;
        LevelPath *path = g_paths_l00[settings->aim_path];
        for (i = 0; i < path->count; i++) {
            segment_length = fast_vec_dist(&path->points[i], &path->points[(i + 1) % path->count]);
            path->points[i].w = segment_length;
            if (i < path->count - 1)
                run->look_path_length += segment_length;
        }
    }
    {
        PathCameraState *state = camera->state_buf;

        state->spring[0].stiffness = 0.03f;
        state->spring[0].damping = 0.2f;
        vec_clear_128(state->spring[0].vel);
    }
    {
        PathCameraState *state = camera->state_buf;

        state->spring[1].stiffness = 0.03f;
        state->spring[1].damping = 0.2f;
        vec_clear_128(state->spring[1].vel);
    }
    view_matrix = g_camera_l00.previous;
    qcopy(camera->pos, view_matrix->pos);
    qcopy(camera, view_matrix);
    qcopy(camera->basis[1], view_matrix->basis[1]);
    qcopy(camera->basis[2], view_matrix->basis[2]);
    if (settings->keep_hero_state == 0)
        hero_set_move_state_l00(HERO_STATE_STAND_STILL, 1);
    settings->initialized = 1;
}

extern int cam_is_hero_in_trigger(Camera *, char *);

/* The parameters of camera cam in the level's table. */
#define CAMERA_INFO(type, table, cam) ((type *)((CameraDef *)(table))[((Camera *)(cam))->def_index].info)
#define CAMERA_ID_PATH 19          /* flies along a path (PathCameraState) */

/* Decides whether this camera should take over, stay as it is, or give up control. */
/* rac1-decomp src/overlays/shared/rocket_and_path_camera.c: path_camera_may_start() */
int cam_decide_takeover(Camera *camera, Camera *current) {
    PathCameraInfo *info = CAMERA_INFO(PathCameraInfo, g_camera_defs_l00, camera);
    int mode;
    int state;
    if (info->finished != 0) {
        return CAMERA_CHECK_NEVER;
    }
    if (info->started != 0 && current->id != CAMERA_ID_PATH) {
        return CAMERA_CHECK_ALWAYS;
    }
    if (current != 0 && current->transition_state == CAMERA_TRANSITION_NONE &&
        (unsigned char)current->priority >= (unsigned char)camera->priority) {
        return CAMERA_CHECK_RULE_DECIDES;
    }
    if (cam_is_hero_in_trigger(camera, current) == 0) {
        return CAMERA_CHECK_RULE_DECIDES;
    }
    mode = info->required_control_mode;
    if (mode >= 0 && g_hero.state.control_mode != mode) {
        return CAMERA_CHECK_RULE_DECIDES;
    }
    state = info->required_hero_state;
    if (state >= 0 && g_hero.state.current != state) {
        return CAMERA_CHECK_RULE_DECIDES;
    }
    return CAMERA_CHECK_ALWAYS;
}

/* Camera hook that does nothing. */
void cam_mode_noop_d(void)
{
}

extern int g_current_game_mode_l00 __attribute__((sda));

extern int cam_test_trigger_volumes(char *);

extern void UpdateVolumeAimCamera(char *);

/* Updates the camera entry and resets it when the trigger is no longer valid. */
int cam_update_entry_reset(Camera *camera)
{
    VolumeCameraInfo *entry = g_camera_defs_l00[camera->def_index].info;

    if (entry->left != 0) {
        return 0;
    }
    if (g_current_game_mode_l00 != GAME_MODE_PLAY) {
        if (cam_test_trigger_volumes(camera) != 0) {
            entry->left = 0;
            entry->ticks = 0;
            return 0;
        }
    }
    UpdateVolumeAimCamera(camera);
    return 0;
}

/* Empty camera callback. */
void cam_callback_noop_a(void) {}
/* Empty camera callback. */
void cam_callback_noop_b(void) {}
/* Empty camera callback. */
void cam_callback_noop_c(void) {}

/* Resets the camera entry so it is no longer active. */
void cam_reset_entry(int index)
{
    VolumeCameraInfo *entry = g_camera_defs_l00[index].info;

    entry->left = 0;
    entry->ticks = 0;
}

/* The actor hook receives its owner even when this implementation returns no index. */
/* Camera hook that does nothing and returns -1. */
int cam_hook_return_minus_one(char *owner) {
    return -1;
}

/* Camera hook that does nothing. */
void cam_mode_noop_e(void)
{
}

extern void snd_set_reverb(void *a, int b, int c, int d, int e);

/* rac1-decomp src/overlays/shared/music_box_voices.c: func_L00_0042B038 */
/* The echo of a place: it gets stronger from one side of the box to the other. Behind the far side it stays, behind
 * the near side it is over. */
void snd_update_reverb_box(SoundUpdater *box)
{
    float local_pos[4];
    float box_pos[4];
    ReverbBoxVars *vars = box->vars;

    FastVecSub(local_pos, g_hero.motion.pos, box->box.position);
    local_pos[3] = 0;
    matrix_mul_vec3(box_pos, local_pos, box->box.inverse);
    if (math_fabs(box_pos[0]) <= 1.0f && math_fabs(box_pos[1]) <= 1.0f && math_fabs(box_pos[2]) <= 1.0f) {
        float blend = (box_pos[0] + 1.0f) * 0.5f;
        int depth = FloatToInt(IntToFloat(vars->depth) * blend);
        int limit = vars->depth;

        if (!(limit < depth))
            limit = depth;
        snd_set_reverb(box, vars->type, limit, vars->delay, vars->feedback);
        vars->is_on = 1;
    } else if (vars->is_on != 0) {
        if (box_pos[0] > 0.0f) {
            snd_set_reverb(0, vars->type, vars->depth, vars->delay, vars->feedback);
        } else {
            snd_set_reverb(box, 0, 0, 0, 0);
        }
        vars->is_on = 0;
    }
}

/* Sets up a sprite widget. */
char *sprite_construct_l00(UiSprite *object)
{
    widget_construct(object);
    object->base.vtable = g_sprite_vtable_l00;
    return object;
}

/* Sets up a bar widget. */
char *bar_construct_l00(UiBar *object)
{
    widget_construct(object);
    object->base.vtable = g_bar_vtable_l00;
    return object;
}

/* Sets up an icon widget. */
char *icon_construct_l00(UiIcon *object)
{
    widget_construct(object);
    object->base.vtable = g_icon_vtable_l00;
    return object;
}

/* Sets up a text widget. */
char *label_construct_l00(UiLabel *object)
{
    widget_construct(object);
    object->base.vtable = g_label_vtable_l00;
    return object;
}

/* Sets where a line of text starts: 0 left, 1 centre, 2 right. */
void label_set_alignment_l00(UiLabel *label, int alignment)
{
    label->alignment = alignment;
}

/* Sets the text of a label. */
void label_set_text_l00(UiLabel *label, char *text)
{
    label->text = text;
}

/* Sets the value at which a bar is full. */
void bar_set_max_l00(UiBar *bar, int max)
{
    bar->max = max;
}

/* Sets the colour of the empty part of a bar. */
void bar_set_back_color_l00(UiBar *bar, int color)
{
    bar->back_color = color;
}

/* Empty callback. */
void noop_callback(void)
{
}

/* Returns the value it was given. */
unsigned long ui_use_cell_l00(unsigned long value)
{
  return value;
}
