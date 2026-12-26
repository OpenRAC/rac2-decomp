#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/vector.h"

typedef struct { u8 pad[0xB0]; float scale; } PathView;
extern PathView g_hud_float_params;
extern u8 *g_launch_path_table[];
typedef struct { u8 pad[0x194]; VecQuad *transform; } PathCamera;
extern PathCamera g_camera_l00_state;
extern float fast_arc_tan(float x, float y);
extern void vec_clear_128(VecQuad *v);
extern int hero_l00_set_move_state(int event, int value);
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
typedef struct {
    int segment;
    int segment_progress;
    float path_length;
    float aim_path_length;
    int travelled;
    short phase;
    short frames_left;
} MotionPrefix;

extern void euler_to_matrix(char *, char *);
extern int fast_dec_word_timer(char *);
extern float IntToFloat(int);
extern void math_blend_vector_sine_ease(char *, char *, char *, float);
extern void math_blend_vec3_sine_ease(char *, char *, char *, float);
extern int cam_compute_direction_angles(char *, char *, char *);
extern float fast_subtract_rotations(float, float);
extern float math_cosine_blend(float, float, float);
extern float math_blend_scalar_toward_target(float, float, float);
extern float cubic_hermite_scalar(float, float, float, float, float);
extern float math_step_spring_damper_clamped(char *, float, float, float, float, float);
extern float math_step_spring_damper_stored(char *, float, float, float, float, float);
extern float g_camera_target_rotation;





extern void coll_visit_grid_entries(int);

extern void func_L00_00425490_1(int);

extern void ship_read_steer_and_throttle(int, float *, float *);

extern void cam_vehicle_update_turn(int, float, float);

extern void FollowCameraHideObstructions(int);

extern void cam_follow_move_eye(int);

extern void follow_camera_build_view(int);

extern void func_00282F20_1(char *a0, char *a1, float f);

extern void func_00282D30_5(char *a0, char *a1, float f);

extern void func_00282CC0_4(char *a0, char *a1, char *a2);



extern void vec_spherical_to_vector(char *first, char *second, char *third);

extern float func_00283B98_6(float value, float reference);

extern void func_00283410_5(char *out, char *source);

extern void copy_matrix3x4(char *object, char *out);

extern void func_L00_002D7940_1(char *p);

extern void func_L00_002EE0C0(char *p);

extern void func_L00_00427B40_1(char *p);

extern char D_L00_001B8C80_1[];


extern float func_00283248_1(float a, float b);

extern float FastDiffRots(float a, float b);

extern float fast_vec_dist(char *a, char *b);

/* Measured partial layouts; original type and game roles are unknown. */
typedef struct SmallConditional52Owner {
    unsigned char unknown_00[0x7d];
    unsigned char value_7d;
    short value_7e;
    unsigned char unknown_80[6];
    short identity_86;
} SmallConditional52Owner;

extern void ref_L00_00428EB0_00(char *);

extern void ref_L00_00428EB0_01(char *);

extern void UpdateCameraTransition(char *);

extern void ResolveCameraMovementCollisions(char *, float);

extern void cam_reset_mode_state(Camera *);

extern void func_0035F3A8(int, int, int);

extern void *object_init_base(void *);

extern void cam_build_basis_from_hero(char *);

#define SDA_OBJ __attribute__((section(".sdata")))

extern char *g_camera_def_table SDA_OBJ;

extern char *g_follow_camera_object;

extern char g_cam_object_table_a[] SDA_OBJ;

extern char g_cam_object_table_b[] SDA_OBJ;

extern char g_cam_object_table_c[] SDA_OBJ;

extern char g_cam_object_table_d[] SDA_OBJ;



/* runs a fixed sequence of seven callees on one object handle, passing the address of two stack floats to the third callee and then their values to the fourth */
/* Runs one frame of the follow camera: sets it up, steers it, hides things in its way and builds the view. */
void cam_follow_run_frame(int object)
{
    float x;
    float y;

    coll_visit_grid_entries(object);
    func_L00_00425490_1(object);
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

/* selects one of three scale factors from a flag byte in a fixed global table, builds two 16-byte stack values through two callees, then applies two transforms rooted at object+48 against two fixed global tables */
/* Works out where the camera should look from the hero position, with a different strength for each hero mode. */
void cam_build_aim_from_hero(char *camera)
{
    char direction[16];
    char scaled[16];
    Hero *hero = &g_hero;
    unsigned char mode;

    func_00282F20_1(direction, (char *)((int)hero->moby + 224), 1.0f);
    mode = hero->vehicle_mode;
    if (mode == HERO_AS_GIANT_CLANK) {
        func_00282D30_5(scaled, direction, 9.5f);
    } else if (mode == HERO_AS_CLANK) {
        func_00282D30_5(scaled, direction, 0.75f);
    } else {
        func_00282D30_5(scaled, direction, 1.6f);
    }
    func_00282CC0_4(camera + 48, &g_hero.motion, scaled);
    func_00282CC0_4(camera + 48, ((char *)&g_hero + 0x80) + 208, camera + 48);
}

/* func_L00_00426560 is defined in L00_00426560-helpers.c. */

/* clears the seven words of the sub-object at +0x70 (the last after a refresh call), then
   clears the flag word and the identity word-16 of the table entry and the owner's +0x7E. */
/* Clears the camera mode state and resets the camera to its starting view. */
void cam_reset_mode_state(Camera *camera)
{
    char *vars = camera->state_buf;
    char *entry;

    *(int *)(vars + 0x0) = 0;
    *(int *)(vars + 0x8) = 0;
    *(int *)(vars + 0x4) = 0;
    *(int *)(vars + 0xC) = 0;
    *(int *)(vars + 0x10) = 0;
    *(int *)(vars + 0x14) = 0;
    *(int *)(vars + 0x18) = 0;
    cam_build_basis_from_hero(camera);
    entry = *(char **)(g_camera_def_table + camera->def_index * 0x20 + 0x1C);
    *(short *)(entry + 0x26) = 0;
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
        func_0035F3A8(0, 0, (int)cam_state_again->follow.hero_coll_moby);
    }
}

/* when the mode halfword at +0x86 is 4 or 0x51, raises the flag halfword of the table entry
   selected by the owner's index halfword at +0x84. */
/* Marks the camera entry as active when the hero is in one of two special modes. */
void cam_flag_entry_for_hero_mode(void)
{
    Camera *camera = g_follow_camera_object;
    short mode = camera->id;
    char *entry;

    if (mode == 4 || mode == 0x51) {
        entry = *(char **)(g_camera_def_table + camera->def_index * 0x20 + 0x1C);
        *(short *)(entry + 0x26) = 1;
    }
}

extern float FastVecDot(char *a0, char *a1);

extern void FastVecScale(char *a0, char *a1, float f);

extern void FastVecSub(char *a0, char *a1, char *a2);

extern float FastVecLength(char *a0);

extern float FastArcSin(float f);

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
    if (length_product == 0.0f) {
        goto small;
    }
    length_product = length_product * FastVecLength(camera_vec);
    if (length_product == 0.0f) {
        goto small;
    }
    dot = FastVecDot(hero_vec, camera_vec);
    angle = FastArcSin(dot / length_product);
    if (1.3962636f <= 1.5707964f - angle) {
        cam_state->blend.phase = CAM_BLEND_NONE;
        camera->transition_state = CAMERA_TRANSITION_CUT;
        return;
    }
small:
    cam_state_again = D_L00_001B8C80_1;

    cam_state_again->blend.next_kind = CAM_BLEND_LERP;
    camera->transition_state = CAMERA_TRANSITION_BLEND;
    cam_state_again->blend.lerp.pos_rate_cfg = 0.018f;
    cam_state_again->blend.lerp.rot_rate_cfg = 0.018f;
}

extern void func_002EE0D0(void *);
extern void func_002EE970(void *, void *);
extern void func_002EEBD8(void *, void *);

/* Sets up the camera blend speeds and resets its position and turning state. */
void cam_init_blend_settings(Camera *camera) {
    unsigned char rotation[0x40];
    PoseCameraTurn *position_settings;

    *(int *)(((unsigned char *)camera->state_buf) + 0xC0) = 4;
    position_settings = ((unsigned char *)camera->state_buf) + 0x30;
    position_settings->stiffness = 0.05f;
    position_settings->damping = 0.3f;
    position_settings->max_speed = 1.0f;
    position_settings->enabled = 1;
    func_002EE0D0(position_settings);
    {
        PoseCameraState *vars = camera->state_buf;

        vars->pos_stiffness = 0.3f;
        vars->pos_damping = 0.3f;
        vars->pos_max_speed = 1.0f;
        vars->pos_enabled = 1;
        func_002EE0D0(vars);
    }
    func_002EE970(rotation, camera->type_data);
    func_002EEBD8(camera, rotation);
    camera->transition_state = CAMERA_TRANSITION_NONE;
}

/* Blends the saved camera position and orientation, then rebuilds its matrix. */
void UpdateCameraTransition(char *object)
{
    char matrix[64];
    PoseCameraState *saved = *(char **)(object + 0x70);
    PoseCameraTurn *rotation = &saved->turn;
    char *target = &saved->goal;
    PoseCameraMove *transition = &saved->move;
    float x, y, delta, blend;

    if (*(unsigned char *)(object + 0x88) == 1) {
        goto snap;
    } else if (*(unsigned char *)(object + 0x88) == 2) {
        float fraction;

        fast_dec_word_timer(transition);
        fraction = (float)(transition->frames - saved->move.frames_left) /
                   IntToFloat(transition->frames);
        math_blend_vector_sine_ease(object + 0x30, object + 0x30, target, fraction);
        math_blend_vec3_sine_ease(object + 0x40, object + 0x40, saved->goal.rot, fraction);
        goto finish;
    } else if (*(unsigned char *)(object + 0x88) == 3) {
        float fraction;

        if (fast_dec_word_timer(transition)) {
        snap:
            qcopy(object + 0x30, target);
            qcopy(object + 0x40, saved->goal.rot);
            goto finish;
        }
        fraction = (float)(transition->frames - saved->move.frames_left) /
                   IntToFloat(transition->frames);
        cam_compute_direction_angles(saved->move.goal_polar, target, &g_hero.motion);
        x = fast_subtract_rotations(transition->goal_polar[0], transition->polar[0]);
        y = fast_subtract_rotations(*(float *)(target + 0x18), g_camera_target_rotation);
        if ((x > 0.3490659f && y < -0.3490659f) ||
            (x < -0.3490659f && y > 0.3490659f)) {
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
        math_blend_vector_sine_ease(transition->center, transition->center, &g_hero.motion, fraction);
        vec_spherical_to_vector(object + 0x30, transition->polar, transition->center);
        math_blend_vec3_sine_ease(object + 0x40, object + 0x40, target + 0x10, fraction);
        goto finish;
    }
    if (saved->pos_enabled == 1) {
        *(float *)(object + 0x30) = math_step_spring_damper_clamped(saved,
            *(float *)(object + 0x30), *(float *)target,
            saved->pos_stiffness, saved->pos_damping, saved->pos_max_speed);
        *(float *)(object + 0x34) = math_step_spring_damper_clamped(&saved->pos_vel[1],
            *(float *)(object + 0x34), *(float *)(target + 4),
            saved->pos_stiffness, saved->pos_damping, saved->pos_max_speed);
        *(float *)(object + 0x38) = math_step_spring_damper_clamped(&saved->pos_vel[2],
            *(float *)(object + 0x38), *(float *)(target + 8),
            saved->pos_stiffness, saved->pos_damping, saved->pos_max_speed);
    }
    if (rotation->enabled == 1) {
        *(float *)(object + 0x40) = math_step_spring_damper_stored(rotation,
            *(float *)(object + 0x40), *(float *)(target + 0x10),
            rotation->stiffness, rotation->damping, rotation->max_speed);
        *(float *)(object + 0x44) = math_step_spring_damper_stored(&saved->turn.vel[1],
            *(float *)(object + 0x44), *(float *)(target + 0x14),
            rotation->stiffness, rotation->damping, rotation->max_speed);
        *(float *)(object + 0x48) = math_step_spring_damper_stored(&saved->turn.vel[2],
            *(float *)(object + 0x48), *(float *)(target + 0x18),
            rotation->stiffness, rotation->damping, rotation->max_speed);
    }
finish:
    euler_to_matrix(matrix, object + 0x40);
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
void cam_update_transition_and_fade(Camera *camera)
{
    PoseCameraMove *transition = ((char *)camera->state_buf) + 0xE0;

    UpdateCameraTransition(camera);
    if (transition->collide) {
        camera->hit_wall = 0;
        ResolveCameraMovementCollisions(camera->pos, 0.5f);
    }
}

/* Camera hook that does nothing. */
void cam_mode_noop_b(void)
{
}

/* Refreshes a child sub-structure through a setup helper, folds four float pairs (one measured against a fixed half-turn constant) through a shared two-float helper, and hands the resulting four-field block to a second helper. */
/* Turns the camera angles toward their targets and rebuilds the camera matrix. */
void cam_update_angles_to_target(Camera *camera)
{
    float matrix_source[16];
    char *transition = camera->state_buf;

    transition += 176;
    vec_spherical_to_vector(camera->pos, &camera->type_data[16], transition);
    *(float *)&camera->type_data[16] = func_00283B98_6(*(float *)&camera->type_data[16], *(float *)(transition + 24));
    *(int *)camera->type_data = 0;
    *(float *)&camera->type_data[4] = func_00283B98_6(*(float *)&camera->type_data[20], *(float *)&camera->type_data[28]);
    *(float *)&camera->type_data[8] = func_00283B98_6(3.14159265f, *(float *)&camera->type_data[16]);
    *(float *)&camera->type_data[8] = func_00283B98_6(*(float *)&camera->type_data[8], *(float *)&camera->type_data[32]);
    *(int *)&camera->type_data[12] = 0;
    func_00283410_5((char *)matrix_source, camera->type_data);
    copy_matrix3x4(camera, (char *)matrix_source);
}

extern void func_L00_002D7958_1(float *, void *, float);

/* 128-bit copies reach lq/sq only through TImode. */

/* func_L00_00427BE8 is defined in L00_00427BE8-helpers.c. */

/* resets a sub-object reached through field +112 of its argument: two int zeros through a pointer 176 bytes in, twelve float constants (0.3/0.04/0.07/1.0/0.99) and three int zeros over offsets 40..172, then four calls (sub-object, +80, +144, the argument) and a 16-bit zero at +126 */
/* Sets the camera blend speeds to their starting values and clears the camera state. */
void cam_l00_init_blend_values_2(Camera *camera)
{
    char *transition = (char *)((int *)camera->state_buf) + 176;
    float *vars;

    *(int *)(transition + 64) = 0;
    vars = (float *)camera->state_buf;
    vars[40] = 3.0000001192092895507812e-01f;
    vars[41] = 3.0000001192092895507812e-01f;
    vars[39] = 0.0f;
    vars[42] = 0.0f;
    *(int *)(transition + 68) = 0;
    vars[43] = 0.0f;
    vars[18] = 9.9000000953674316406250e-01f;
    vars[15] = 3.9999999105930328369141e-02f;
    vars[16] = 3.9999999105930328369141e-02f;
    vars[17] = 3.9999999105930328369141e-02f;
    vars[10] = 7.0000000298023223876953e-02f;
    vars[11] = 1.0000000000000000000000e+00f;
    vars[19] = 3.9999999105930328369141e-02f;
    vars[12] = 7.0000000298023223876953e-02f;
    vars[13] = 1.0000000000000000000000e+00f;
    vars[14] = 7.0000000298023223876953e-02f;

    func_L00_002D7940_1((char *)vars + 80);
    func_L00_002D7940_1((char *)vars);
    func_L00_002EE0C0((char *)vars + 144);
    func_L00_00427B40_1(camera);

    camera->transition_state = CAMERA_TRANSITION_NONE;
}

/* func_L00_00427D50 is defined in L00_00427D50-g8.c. */


/* func_L00_004282F0 is defined in L00_004282F0-spawn.c. */

/* Reads two floats from a data block, differences them against two globals, calls a two-float helper with the difference pair, refines the returned float through a second helper, then selects one of two small state codes and clears a flag byte according to two float thresholds. */
/* Checks how far the hero has turned from the camera and picks the next camera state. */
void cam_pick_state_from_hero_turn(Camera *camera)
{
    CameraSystem *cam_state = D_L00_001B8C80_1;
    Hero *hero = &g_hero;
    float *hero_pos = hero->moby;
    float value = FastDiffRots(cam_state->rot[2],
                      func_00283248_1(hero_pos[4] - cam_state->pos[0],
                              hero_pos[5] - cam_state->pos[1]));

    if (value < 0.5585054f) {
        value = fast_vec_dist(hero->motion.pos, cam_state->pos);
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

/* func_L00_004284B0 is defined in L00_004284B0-helpers.c. */

/* Camera hook that does nothing. */
void cam_mode_noop_c(void)
{
}

/* func_L00_00428588 is in L00_00428588.c. */



/* runs a fixed pair of callees on the same object handle */
/* Runs the two camera setup steps on the same camera. */
void cam_run_setup_steps(char *camera)
{
    ref_L00_00428EB0_00(camera);
    ref_L00_00428EB0_01(camera);
}

/* A method that does nothing and returns 0, reached through a data pointer in every
   level that has it. Its entry is 24 bytes into the catalogued row, after linker fill. */
int cam_hook_return_zero_c(void) {
    return 0;
}


/* When the global identity differs from the signed owner identity at offset 0x86 and the global mode is not 6, clear the owner byte at offset 0x7D and write signed short value 3 at offset 0x7E. */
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

extern char * r1_D_L10_0015F050 MACRO_ADDR;

extern char *r1_D_L10_0015F050 MACRO_ADDR;

/* rac1-decomp src/overlays/shared/vendor_00299AF0.c: func_L10_002F6E10 */
/* Adapted from Lombyte (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/overlays/shared/gameplay_vendor_002e3de8.c, FUN_L10_002f5a50. */
/* Marks the camera entry as locked. */
void cam_lock_entry(int index) {
    unsigned char *entry;
    entry = *(unsigned char **)(r1_D_L10_0015F050 + index * 0x20 + 0x1C);
    entry[0x38] = 1;
    entry[0x39] = 0;
}


extern char * r1_D_L10_001B0C30[];
extern int r1_func_00215570(void *, int);
extern int r1_func_L00_00260AB0(void *, int);
extern int r1_func_L00_00260B68(float *, int);
extern int r1_func_L00_0025A778(float *, float *, int);

/* rac1-decomp src/overlays/shared/rocket_and_path_camera.c: func_L00_004290C0 */
/* Adapted from Lombyte's project (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/overlays/shared/gameplay_vendor_002e3de8.c, FUN_L10_002f5a78. */
/* Checks whether the hero is inside the area that triggers this camera. */
int cam_is_hero_in_trigger(Camera *camera, char *unused)
{
    PathCameraInfo *entry = *(unsigned char **)(r1_D_L10_0015F050 + camera->def_index * 32 + 0x1C);

    if (entry->clip_volume >= 0) {
        if (r1_func_00215570(&g_hero.motion, entry->clip_volume)) return 1;
    } else if (entry->cylinder >= 0) {
        if (r1_func_L00_00260AB0(&g_hero.motion, entry->cylinder)) return 1;
    } else if (entry->sphere >= 0) {
        if (r1_func_L00_00260B68(&g_hero.motion, entry->sphere)) return 1;
    } else if (entry->area_path >= 0) {
        int node_index = entry->area_path;
        if (r1_func_L00_0025A778(&g_hero.motion,
                                  (float *)(r1_D_L10_001B0C30[node_index] + 0x10),
                                  *(int *)r1_D_L10_001B0C30[node_index])) return 1;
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
    PathConfig *settings = *(PathConfig **)(g_camera_def_table + camera->def_index * 32 + 0x1c);
    MotionPrefix *follow;
    u8 *fov_state;
    float *fov_keys = settings->fov_keys;
    int key_count;
    float segment_length;
    VecQuad *view_matrix;
    settings->locked = 1;
    follow = (MotionPrefix *)(((u8 *)camera->state_buf) + 0x40);
    follow->segment = 0;
    follow->segment_progress = 0;
    follow->path_length = 0;
    follow->aim_path_length = 0;
    follow->travelled = 0;
    follow->phase = 0;
    follow->frames_left = settings->duration;
    fov_state = ((u8 *)camera->state_buf) + 0x58;
    {
        int i;
        for (i = 0; i < 8; i++) {
            settings->fov_keys[i] = 0.0f;
            settings->fov_key_nodes[i] = -1;
        }
    }
    key_count = 0;
    /* Save the current field of view (radians) so it can be restored when the path ends. */
    *(float *)(fov_state + 0x30) = fast_arc_tan(1.0f, g_hud_float_params.scale) * 2.0f;
    if (settings->initialized == 0 && settings->camera_path >= 0) {
        int i;
        u8 *path = g_launch_path_table[settings->camera_path];
        for (i = 0; i < *(int *)path; i++) {
            float weight = *(float *)(path + (i << 4) + 0x1C);
            if (weight > 0.0f) {
                fov_keys[key_count] = weight;
                if (weight > 180.0f)
                    fov_keys[key_count] = *(float *)(fov_state + 0x30) * 57.2957763671875f;
                settings->fov_key_nodes[key_count] = i;
                key_count++;
            }
            segment_length = fast_vec_dist((char *)(path + (i * 16 + 0x10)), (char *)(path + 0x10 + ((i + 1) % *(int *)path) * 16));
            *(float *)(path + (i << 4) + 0x1C) = segment_length;
            if (i < *(int *)path - 1)
                follow->path_length += segment_length;
        }
    }
    if (settings->duration > 0)
        settings->speed = (follow->path_length / IntToFloat(settings->duration)) * 60.0f;
    if (settings->aim_path >= 0) {
        int i;
        u8 *path = g_launch_path_table[settings->aim_path];
        for (i = 0; i < *(int *)path; i++) {
            int byteOffset = i * 16;
            segment_length = fast_vec_dist((char *)(path + (byteOffset + 0x10)), (char *)(path + 0x10 + ((i + 1) % *(int *)path) * 16));
            *(float *)(path + byteOffset + 0x1C) = segment_length;
            if (i < *(int *)path - 1)
                follow->aim_path_length += segment_length;
        }
    }
    { u8 *vars = camera->state_buf;
    *(float *)vars = 0.03f;
    *(float *)(vars + 4) = 0.2f;
    vec_clear_128((VecQuad *)(vars + 0x10));
    }
    { u8 *vars = camera->state_buf;
    *(float *)(vars + 0x20) = 0.03f;
    *(float *)(vars + 0x24) = 0.2f;
    vec_clear_128((VecQuad *)(vars + 0x30));
    }
    view_matrix = g_camera_l00_state.transform;
    qcopy(camera->pos, view_matrix + 3);
    qcopy(camera, view_matrix);
    qcopy(camera->basis[1], view_matrix + 1);
    qcopy(camera->basis[2], view_matrix + 2);
    if (settings->keep_hero_state == 0)
        hero_l00_set_move_state(HERO_STATE_STAND_STILL, 1);
    settings->initialized = 1;
}

extern int cam_is_hero_in_trigger(Camera *, char *);

/* Decides whether this camera should take over, stay as it is, or give up control. */
int cam_decide_takeover(Camera *camera, Camera *other)
{
    PathCameraInfo *entry = *(char **)(g_camera_def_table + camera->def_index * 0x20 + 0x1C);

    if (entry->finished != 0) {
        return -1;
    }
    if (entry->started != 0 && other->id != 0x13) {
        return 1;
    }
    if (other != 0 && other->transition_state == CAMERA_TRANSITION_NONE &&
        other->priority >= camera->priority) {
        return 0;
    }
    if (cam_is_hero_in_trigger(camera, other) == 0) {
        return 0;
    }
    if (entry->required_control_mode >= 0 && g_hero.state.control_mode != entry->required_control_mode) {
        return 0;
    }
    if (entry->required_hero_state >= 0 && g_hero.state.current != entry->required_hero_state) {
        return 0;
    }
    return 1;
}

/* Camera hook that does nothing. */
void cam_mode_noop_d(void)
{
}

/* func_L00_00429CE8 is defined in L00_00429CE8.c. */

/* func_L00_00429F68 is defined in L00_00429F68.c. */

extern int g_game_l00_mode __attribute__((sda));

extern int cam_test_trigger_volumes(char *);

extern void UpdateVolumeAimCamera(char *);

/* Looks the owner's table entry up (index half-word at +0x84, 0x20 bytes per entry, the
   entry's own pointer at +0x1C) and clears its flag half-word at +0x26 and its word at
   +0x20, but only when the entry is still idle, the global gate allows it and the extra
   check accepts the owner. */
/* Updates the camera entry and resets it when the trigger is no longer valid. */
int cam_update_entry_reset(Camera *camera)
{
    char *entry = *(char **)(g_camera_def_table + camera->def_index * 0x20 + 0x1C);

    if (*(short *)(entry + 0x26) != 0) {
        return 0;
    }
    if (g_game_l00_mode != 0) {
        if (cam_test_trigger_volumes(camera) != 0) {
            *(short *)(entry + 0x26) = 0;
            *(int *)(entry + 0x20) = 0;
            return 0;
        }
    }
    UpdateVolumeAimCamera(camera);
    return 0;
}

/* Distinct empty callbacks, each independently entered from dispatch data. */
/* Empty camera callback. */
void cam_callback_noop_a(void) {}
/* Empty camera callback. */
void cam_callback_noop_b(void) {}
/* Empty camera callback. */
void cam_callback_noop_c(void) {}

/* clears the word at +0x20 and the halfword at +0x26 of the table entry selected by the
   index argument. */
/* Resets the camera entry so it is no longer active. */
void cam_reset_entry(int index)
{
    char *entry = *(char **)(g_camera_def_table + index * 0x20 + 0x1C);

    *(short *)(entry + 0x26) = 0;
    *(int *)(entry + 0x20) = 0;
}


/* func_L00_0042A698 is defined in L00_00426340-g8.c. */

/* func_L00_0042A908 is defined in L00_0042A908-g8.c. */

/* The actor hook receives its owner even when this implementation returns no index. */
/* Camera hook that does nothing and returns -1. */
int cam_hook_return_minus_one(char *owner) {
    return -1;
}

/* Camera hook that does nothing. */
void cam_mode_noop_e(void)
{
}

/* func_L00_0042AC18 is defined in L00_0042AC18.c. */

/* func_L00_0042AD98 is defined in L00_0042AD98.c. */


extern void r1_func_001F9BF0(void *, void *, void *);
extern void r1_func_001F9EC0(void *, void *, void *);
extern float r1_func_001F9B88(float);
extern float r1_func_001FA888(int);
extern int r1_func_001FA898(float);
extern void r1_func_L01_002A2C90(int a, int b, int c, int d, int e);
extern char g_reverb_box_data[];


/* rac1-decomp src/overlays/shared/music_box_voices.c: func_L00_0042B038 */
/* reverb box sound update: starts or stops the sound as the listener enters or leaves the box */
void snd_update_reverb_box(char *moby) {
    float local_pos[4];
    float box_pos[4];
    unsigned char *sound_data = *(unsigned char **)(moby + 8);
    r1_func_001F9BF0(local_pos, g_reverb_box_data + 0xE9D, moby + 0x40);
    local_pos[3] = 0;
    r1_func_001F9EC0(box_pos, local_pos, moby + 0x50);
    if (r1_func_001F9B88(box_pos[0]) <= 1.0f && r1_func_001F9B88(box_pos[1]) <= 1.0f && r1_func_001F9B88(box_pos[2]) <= 1.0f) {
        float blend = (box_pos[0] + 1.0f) * 0.5f;
        int volume = r1_func_001FA898(r1_func_001FA888(*(int *)(sound_data + 4)) * blend);
        int limit = *(int *)(sound_data + 4);
        if (!(limit < volume)) limit = volume;
        r1_func_L01_002A2C90((int)moby, sound_data[0], limit, sound_data[1], sound_data[2]);
        sound_data[3] = 1;
    } else if (sound_data[3] != 0) {
        if (box_pos[0] > 0.0f) {
            r1_func_L01_002A2C90(0, sound_data[0], *(int *)(sound_data + 4), sound_data[1], sound_data[2]);
        } else {
            r1_func_L01_002A2C90((int)moby, 0, 0, 0, 0);
        }
        sound_data[3] = 0;
    }
}


/* refreshes the object, installs the block at +0x30 and returns the object. */
/* Sets up the camera object with the first camera data table. */
char *cam_init_object_table_a(char *object)
{
    object_init_base(object);
    *(char **)(object + 0x30) = g_cam_object_table_a;
    return object;
}


/* Sets up the camera object with the second camera data table. */
char *cam_init_object_table_b(char *object)
{
    object_init_base(object);
    *(char **)(object + 0x30) = g_cam_object_table_b;
    return object;
}

/* Sets up the camera object with the third camera data table. */
char *cam_init_object_table_c(char *object)
{
    object_init_base(object);
    *(char **)(object + 0x30) = g_cam_object_table_c;
    return object;
}


/* Sets up the camera object with the fourth camera data table. */
char *cam_init_object_table_d(char *object)
{
    object_init_base(object);
    *(char **)(object + 0x30) = g_cam_object_table_d;
    return object;
}


/* Store the supplied unsigned 32-bit word at owner byte offset 0x 44. */
/* Stores a value in the object. */
void moby_set_field_44_a(int owner, unsigned int value)
{
  *(unsigned int*)(owner + 0x44) = value;
  return;
}

/* Store the supplied unsigned 32-bit word at owner byte offset 0x 40. */
/* Stores a value in the object. */
void moby_set_field_40_a(int owner, unsigned int value)
{
  *(unsigned int *)(owner + 0x40) = value;
  return;
}


/* Store the supplied unsigned 32-bit word at owner byte offset 0x 40. */
/* Stores a value in the object. */
void moby_set_field_40_b(int owner, unsigned int value)
{
  *(unsigned int *)(owner + 0x40) = value;
  return;
}

/* Store the supplied unsigned 32-bit word at owner byte offset 0x 44. */
/* Stores a value in the object. */
void moby_set_field_44_b(int owner, unsigned int value)
{
  *(unsigned int*)(owner + 0x44) = value;
  return;
}

/* Empty callback. */
void noop_callback(void)
{
}

/* Return the complete supplied unsigned-long 64-bit value unchanged. */
/* Target: FUN_003427B0 â€” identity function returning its first argument */
/* Disassembly: jr ra; move v0,a0 (MIPS delay slot) */
/* Compiled with: -O2 -G0 -ffunction-sections */

/* Returns the value it was given. */
unsigned long return_argument_64(unsigned long value)
{
  return value;
}
