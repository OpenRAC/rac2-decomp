#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void ref_L00_00428560_00(char *);

extern void ref_L00_0042ABF8_00(char *);

extern void ref_L00_0042B688_00(char *);

/* Calls this level's own setup routine for the object. */
void lancer_call_setup(char *object)
{
    ref_L00_00428560_00(object);
}

/* Calls this level's own setup routine for the object. */
void moby_call_setup_b(char *object)
{
    ref_L00_0042ABF8_00(object);
}

/* Calls this level's own setup routine for the object. */
void moby_call_setup_c(char *object)
{
    ref_L00_0042B688_00(object);
}
extern char g_moby_init_table_a[4] __attribute__((sda));

extern char g_moby_init_table_b[4] __attribute__((sda));

extern void func_L00_0042B408(char *);

/* Stores the first shared data pointer in the object and then runs its common setup. */
void moby_init_with_table_a(char *object)
{
    *(char **)object = g_moby_init_table_a;
    func_L00_0042B408(object);
}

/* Stores the second shared data pointer in the object and then runs its common setup. */
void moby_init_with_table_b(char *object)
{
    *(char **)object = g_moby_init_table_b;
    func_L00_0042B408(object);
}

/* The global this one writes sits at a different address from level to level, and it is
 * not the one func_L00_004272A0 reads in every level, so it takes a name of its own. */
extern int ref_L00_00427290_00 __attribute__((sda));

/* Turns on a flag that other code checks later. */
void level_set_flag(void)
{
    ref_L00_00427290_00 = 1;
}


extern int g_hud_coord_active __attribute__((sda));

extern int g_level_l00_saved_value __attribute__((sda));

/* Returns a saved value from this level. */
int level_get_saved_value(void)
{
    return g_level_l00_saved_value;
}

/* Returns another saved value from this level. */
int level_get_saved_value_b(void)
{
    return g_hud_coord_active;
}

extern float g_hero_linked_object_values __attribute__((sda));

extern char g_hero_linked_object_params[];


extern int g_control_mode_option;

extern float g_cam_rotation_param;

extern int g_hero_locked_flag;

extern void FastVecAdd(char *, char *, char *);

extern float FastAddRotations(float, float);

extern void TranslateObjectAndView(char *, float *);

extern void cam_follow_update(char *);

extern void cam_follow_update_collision(char *);

extern void cam_follow_run_frame(int);

extern void weapon_reset_view_state(char *);

/* Builds the hero's 16-byte block from the hero record and the parameter block, stores the
   table's current blend weight in the global, refines the block's last float with the
   parameter block's own float (the hero's own float only when the global allows it) and
   hands the block to the object's own refresh, which then runs the five owner helpers.
   The retail reaches the blend table through $gp, so this body needs the small-data
   profile (-G8, from this file's name). */
void hero_refresh_linked_object(char *camera)
{
    char movement[16];
    char *velocity = g_hero.motion.platform_carry;
    char *self = camera;
    char *extra_movement = g_hero_linked_object_params;
    float rotation_param = (&g_hero_linked_object_values)[g_control_mode_option];
    float yaw_step;

    g_cam_rotation_param = rotation_param;
    FastVecAdd(movement, velocity, extra_movement);
    yaw_step = *(float *)(velocity + 0xC);
    if (g_hero_locked_flag != 0) {
        yaw_step = 0.0f;
    }
    *(float *)(movement + 0xC) = FastAddRotations(yaw_step, *(float *)(extra_movement + 0xC));
    TranslateObjectAndView(self, (float *)movement);
    cam_follow_update(self);
    cam_follow_update_collision(self);
    cam_follow_run_frame((int)self);
    weapon_reset_view_state(self);
}


typedef struct {
    char pad0[0xE0];
    float mE0[4];
} Model;

typedef struct {
    char pad0[0x20];
    Model *moby;
    int f24;
    float f28;
    float f2C;
    float distance;
    float height;
    char pad38[0x60 - 0x38];
    float smoothed_up[4];
} Ent;

typedef struct {
    char pad0[0x1C];
    Ent *ent;
} RecordView;

typedef struct {
    float m0[4];
    float m10[4];
    float m20[4];
    float m30[4];
    char pad40[0x84 - 0x40];
    short idx;
} Self;

extern int tracked_moby_get_flag(void *);
extern int tracked_moby_is_active(void);
extern int global_object_is_busy(void);
extern int global_object_get_flag(void);
extern void vec_clear_or_compute(void *, void *);
extern void cam_clamp_segment_by_collision(void *, void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern float FastVecDot(void *, void *);
extern void lerp_vector(void *, void *, void *, float);
extern void mat_build_rotation_toward_vector(void *, void *, void *, int, float);

extern RecordView *g_camera_def_table;
extern float g_follow_position_param_a __attribute__((sda));
extern float g_follow_position_param_b __attribute__((sda));

/* Keeps a camera looking at a moby: aims it at a point just above the moby, holds it at a set
   height and distance from that point, shortens that line where collision is in the way and
   eases the camera toward the result. */
void moby_update_follow_position(Self *camera)
{
    float up[4];
    float look_target[4];
    float to_target[4];
    float vertical[4];
    float flat[4];
    float moby_up[4];
    float offset[4];
    float wanted_position[4];
    float clamped_position[4];
    Ent *follow;
    float *camera_position;
    float height;

    follow = g_camera_def_table[camera->idx].ent;
    if (tracked_moby_get_flag(camera) != 0 || global_object_get_flag() != 0) {
        qcopy(up, follow->moby->mE0);
    } else {
        vec_clear_or_compute(camera->m30, up);
    }
    camera_position = camera->m30;
    if (tracked_moby_is_active() != 0 || global_object_is_busy() != 0) {
        follow->f28 = g_follow_position_param_a;
        follow->f2C = g_follow_position_param_b;
    }
    vec_scale_to_length(look_target, follow->moby->mE0, 0.25f);
    FastVecAdd((char *)look_target, (char *)follow->moby + 0x10, (char *)look_target);
    FastVecSub(to_target, look_target, camera_position);
    vec_scale_to_length(camera, to_target, 1.0f);
    FastVecCross(camera->m10, camera, up);
    vec_scale_to_length(camera->m10, camera->m10, 1.0f);
    FastVecCross(camera->m20, camera->m10, camera);
    qcopy(moby_up, follow->moby->mE0);
    mat_build_rotation_toward_vector(follow->smoothed_up, follow->smoothed_up, moby_up, 0, 0.125f);
    FastVecScale(to_target, to_target, -1.0f);
    height = FastVecDot(to_target, follow->smoothed_up);
    FastVecScale(vertical, follow->smoothed_up, height);
    FastVecSub(flat, to_target, vertical);
    vec_scale_to_length(vertical, vertical, follow->height);
    vec_scale_to_length(offset, flat, follow->distance);
    FastVecAdd((char *)offset, (char *)vertical, (char *)offset);
    FastVecAdd((char *)wanted_position, (char *)look_target, (char *)offset);
    cam_clamp_segment_by_collision(camera, clamped_position, look_target, wanted_position);
    lerp_vector(camera_position, camera_position, clamped_position, 0.1f);
}
