#include "include_asm.h"
#include "common.h"
#include "pvars/gorn_ship.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern void AttachManipulator(unsigned char *, int, unsigned char *);
extern void moby_set_record_callback(int, void *);

/* Measured prefixes with integer/float views of the same game records. */
typedef union { float f[0x660 / 4]; int i[0x660 / 4]; } GornState;
typedef union { float f[0x80 / 4]; unsigned short h[0x80 / 2]; unsigned char b[0x80]; } GornOwnerFields;

extern float FastSin(float);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);

extern void matrix_mul_vec3(void *, void *, void *);
extern void moby_transform_joint_point(void *, int, void *);
extern void FastVecScale(void *, void *, float);
extern float FastVecDot(void *, void *);
extern float FastVecLength(void *);
extern void FastVecAdd(void *, void *, void *);
extern float FastArcSin(float);
extern float FastCos(float);
extern char g_camera_l15_position[];

extern void DrawPath(char *, int, int, int, float, int);
extern int follower_has_reached_target(char *);
extern void follower_set_push_vector(char *, char *);
extern void follower_set_state(char *, int);
extern void moby_update_movement_state(char *);
extern int moby_process_collision_hit(char *, int, int, int);

extern char *g_path_l15_table[];
extern void gorn_path_mover_init(char *);
extern void path_start_following(void);

/* ---- shared declarations ---- */

extern char *moby_get_motion_data(unsigned char *owner);
extern void moby_init_spawned_sub_object_pal(char *object, int flag);
extern void level_set_object_state_field(int arg0, int value);
extern void gfx_add_draw_callback_second(void *, void *);
extern void gfx_add_draw_callback_first(void *a0, void *a1);
extern void gfx_add_draw_callback_third(void *, int);
extern void gfx_draw_scrolling_grid_if_enabled(void);
extern void backdrop_update_effects(void);
extern void backdrop_draw_fade_layers(void);

extern void VU1_addGSregister(int, int);
extern void gfx_draw_colored_rectangle(int, int, int, int, long);
extern int fast_dec_word_timer(void *);
extern void DrawGornRibbon(void *, int, int, float, float, float, int, int, int);
extern short g_screen_adjust_offsets[];
extern char g_part_channel_points[];

/* func_L15_00432A60 is in L15_00432A60-ribbon.c. */

extern float IntToFloat(int);
extern int FloatToInt(float);
extern float math_random_float_range(float, float);
extern float FastAddRotations(float, float);
extern void *state_get_stored_pointer_value(void);
extern void level_append_object(void *, void *, int, int);
extern void moby_reset_action_state(void *);
extern void gorn_ship_init_pal(Moby *);
extern void gorn_ship_update_flight(void *, int);
extern void ResetGroupToPathStart(void);
extern void gorn_ship_spawn_damage_effects(void *);
extern char *part_spawn_shockwave_burst(void *, int, int, int, int, int, int, int, float, int, int, int);
extern int math_random_int_below(int);
extern void DeleteMoby(void *);
extern void euler_rotation_basis(void *, void *);

extern s32 g_ship_damage_effect_count[] __attribute__((sda));
extern s32 g_gorn_ship_damage_joints[] SDATA(D_L15_001B1780);
extern s32 g_gorn_ship_part_joints[] SDATA(D_L15_001B17B0);
extern u8 g_ship_sound_slots[];
extern s32 PlayMobySound(s32 a, s32 b, void *c);
extern s32 math_random_int_below(s32 a);
extern f32 math_random_float_range(f32 a, f32 b);
extern void *CreateEnergyStrip(void *a, void *b, s32 c, s32 d, f32 e, f32 f, f32 g, f32 h, s32 i, s32 j, s32 k, s32 l);
extern s32 FloatToInt(f32 a);
extern void gorn_part_spawn_puff(char *object, int a1, int joint, float radius);
/* The particle helper has a different catalogue body in PAL. */
extern void ref_L15_00434D28_00(char *object, int joint, int unused, float radius);

typedef struct GornEffectCamera {
    char pad00[0x140];
    float position[4];
} GornEffectCamera;
extern GornEffectCamera g_hero_l15_state_floats;
extern unsigned char *g_particle_l15_byte_ptr;
extern float fast_arc_tan(float, float);
extern float math_random_signed_float_range(float, float);
extern float math_random_float_range(float, float);
extern float FastAddRotations(float, float);
extern void vec_build_spherical_offset(void *, float, float, float);
extern unsigned char *SpawnSpinningSparkParticle(float, float, float, float,
                                   void *, int, void *, int, int);
extern int math_random_int_range(int, int);
extern int FloatToInt(float);
extern float IntToFloat(int);

/* First-time setup of the Gorn ship: health, joint offsets and the eight manipulators on its parts. */
void gorn_ship_init_pal(Moby *object)
{
    Moby *fields = (GornOwnerFields *)object;
    GornShipVars *state = object->pvars;
    char *motion;
    char *part_a = (char *)state + 0x2B0;
    char *part_b = (char *)state + 0x2F0;
    char *part_c = (char *)state + 0x330;
    char *part_d = (char *)state + 0x370;
    char *part_e = (char *)state + 0x3B0;
    char *part_f = (char *)state + 0x3F0;
    char *position = object->position;
    motion = (char *)moby_get_motion_data((unsigned char *)object);
    *(int *)(motion + 0x148) = FloatToInt(150.0f);
    moby_init_spawned_sub_object_pal(object, 1);
    (state->info.health) = 150.0f;
    object->state = 1;
    object->update_dist = 255;
    object->draw_dist = 0x1FF;
    object->scale = 0.675f;
    object->flags |= MOBY_OWN_MATRIX;
    object->parts_left = 63;
    (state->sound) = -1;
    (state->unk_268) = 1;
    (*(int *)((u8 *)state + 0x270)) = 0;
    (*(int *)&state->unk_27C) = 0;
    (state->unk_45C) = 0;
    (state->unk_278) = 0;
    moby_transform_joint_point(object, 14, (char *)state + 0x280);
    moby_transform_joint_point(object, 16, (char *)state + 0x2C0);
    moby_transform_joint_point(object, 18, (char *)state + 0x300);
    moby_transform_joint_point(object, 15, (char *)state + 0x340);
    moby_transform_joint_point(object, 17, (char *)state + 0x380);
    moby_transform_joint_point(object, 19, (char *)state + 0x3C0);
    FastVecSub(part_a, part_a, position);
    FastVecSub(part_d, part_d, position);
    FastVecSub(part_d, part_d, part_a);
    FastVecScale(part_a, part_a, 1.0f / fields->scale);
    FastVecScale(part_d, part_d, 1.0f / fields->scale);
    FastVecSub(part_b, part_b, position);
    FastVecSub(part_e, part_e, position);
    FastVecSub(part_e, part_e, part_b);
    FastVecScale(part_b, part_b, 1.0f / fields->scale);
    FastVecScale(part_e, part_e, 1.0f / fields->scale);
    FastVecSub(part_c, part_c, position);
    FastVecSub(part_f, part_f, position);
    FastVecSub(part_f, part_f, part_c);
    FastVecScale(part_c, part_c, 1.0f / fields->scale);
    FastVecScale(part_f, part_f, 1.0f / fields->scale);
    AttachManipulator((unsigned char *)object, 12, (unsigned char *)((char *)state + 0x460));
    AttachManipulator((unsigned char *)object, 13, (unsigned char *)((char *)state + 0x4A0));
    AttachManipulator((unsigned char *)object, 14, (unsigned char *)((char *)state + 0x4E0));
    AttachManipulator((unsigned char *)object, 15, (unsigned char *)((char *)state + 0x520));
    AttachManipulator((unsigned char *)object, 16, (unsigned char *)((char *)state + 0x560));
    AttachManipulator((unsigned char *)object, 17, (unsigned char *)((char *)state + 0x5A0));
    AttachManipulator((unsigned char *)object, 18, (unsigned char *)((char *)state + 0x5E0));
    AttachManipulator((unsigned char *)object, 19, (unsigned char *)((char *)state + 0x620));
    (*(float *)((u8 *)state + 0x510)) = (*(float *)((u8 *)state + 0x2B0)) * 1024.0f;
    (*(float *)((u8 *)state + 0x514)) = (*(float *)((u8 *)state + 0x2B4)) * 1024.0f;
    (*(float *)((u8 *)state + 0x518)) = (*(float *)((u8 *)state + 0x2B8)) * 1024.0f;
    (*(float *)((u8 *)state + 0x550)) = (*(float *)((u8 *)state + 0x370)) * 1024.0f;
    (*(float *)((u8 *)state + 0x554)) = (*(float *)((u8 *)state + 0x374)) * 1024.0f;
    (*(float *)((u8 *)state + 0x558)) = (*(float *)((u8 *)state + 0x378)) * 1024.0f;
    (*(float *)((u8 *)state + 0x590)) = (*(float *)((u8 *)state + 0x2F0)) * 1024.0f;
    (*(float *)((u8 *)state + 0x594)) = (*(float *)((u8 *)state + 0x2F4)) * 1024.0f;
    (*(float *)((u8 *)state + 0x598)) = (*(float *)((u8 *)state + 0x2F8)) * 1024.0f;
    (*(float *)((u8 *)state + 0x5D0)) = (*(float *)((u8 *)state + 0x3B0)) * 1024.0f;
    (*(float *)((u8 *)state + 0x5D4)) = (*(float *)((u8 *)state + 0x3B4)) * 1024.0f;
    state->unk_4E3 = 1;
    state->unk_523 = 1;
    state->unk_563 = 1;
    state->unk_5A3 = 1;
    (*(float *)((u8 *)state + 0x4EC)) = 1.0f;
    (*(float *)((u8 *)state + 0x51C)) = 1.0f;
    (*(float *)((u8 *)state + 0x52C)) = 1.0f;
    (*(float *)((u8 *)state + 0x55C)) = 1.0f;
    (*(float *)((u8 *)state + 0x56C)) = 1.0f;
    (*(float *)((u8 *)state + 0x59C)) = 1.0f;
    (*(float *)((u8 *)state + 0x5AC)) = 1.0f;
    (*(float *)((u8 *)state + 0x5D8)) = (*(float *)((u8 *)state + 0x3B8)) * 1024.0f;
    (*(float *)((u8 *)state + 0x5DC)) = 1.0f;
    state->unk_5E3 = 1;
    (*(float *)((u8 *)state + 0x610)) = (*(float *)((u8 *)state + 0x330)) * 1024.0f;
    (*(float *)((u8 *)state + 0x614)) = (*(float *)((u8 *)state + 0x334)) * 1024.0f;
    (*(float *)((u8 *)state + 0x618)) = (*(float *)((u8 *)state + 0x338)) * 1024.0f;
    (*(float *)((u8 *)state + 0x650)) = (*(float *)((u8 *)state + 0x3F0)) * 1024.0f;
    (*(float *)((u8 *)state + 0x654)) = (*(float *)((u8 *)state + 0x3F4)) * 1024.0f;
    (*(float *)((u8 *)state + 0x658)) = (*(float *)((u8 *)state + 0x3F8)) * 1024.0f;
    state->unk_623 = 1;
    (*(float *)((u8 *)state + 0x5EC)) = 1.0f;
    (*(float *)((u8 *)state + 0x61C)) = 1.0f;
    (*(float *)((u8 *)state + 0x62C)) = 1.0f;
    (*(float *)((u8 *)state + 0x65C)) = 1.0f;
    (state->timer_444) = 250;
    (state->unk_440) = 0;
    level_set_object_state_field((int)object, 0xFFFF);
    moby_set_record_callback((int)object, (void *)1);
}

/* func_L15_004360D8 is in L15_004360D8.c. */

extern int PlayMobySound(int, int, void *);
extern void SpawnSpaceProjectile(void *, int, int, float, int, float, float, float,
                              int, int, int);

/* func_L15_00438260 is in L15_00438260-g8.c. */

/* func_L15_00438518 is in L15_00438518-g8.c. */

extern int g_tether_l15_active[] __attribute__((sda));
extern int math_random_int_below(int);
extern int func_001163B0(void);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern unsigned char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

/* The level's id lists: the number of groups, the table of the groups' lists (part_a pointer, read
   through $gp in part_a branch delay slot and as part_a bare lui/lw elsewhere: `sda` arrays of unknown size
   give that), the base of the 64-byte records of the first walk, the base of the 32-byte records
   of the second, and the table that maps part_a motion's byte at +0x1D to part_a class. */
extern int g_gorn_group_count[] __attribute__((sda));
extern unsigned short **g_gorn_group_paths[] __attribute__((sda));
extern unsigned char *g_gorn_group_record_base[] __attribute__((sda));
extern unsigned char *g_gorn_aim_record_base[] __attribute__((sda));
extern short g_gorn_group_class_table[];

extern float vec_distance_xy(void *, void *);
extern float math_random_angle(void);
extern float FastSin(float);
extern void math_update_wrapped_angle_offset(void *, void *, void *, float, float, float);
extern void BuildObjectAttachmentTransforms(void *, void *, int, int, int, int, int, int);
extern void level_set_record_payload_by_key(void *, int, int, void *);
extern void moby_update_attached_transforms(void *, void *);
extern void DeleteMoby(void *);
extern void euler_rotation_basis(void *, void *);