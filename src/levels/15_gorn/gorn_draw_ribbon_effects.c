#include "include_asm.h"
#include "common.h"
#include "pvars/gorn_group.h"
#include "pvars/gorn_path_mover.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/gorn_ship.h"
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
typedef struct GornPathPoint {
    float position[3];
    float action;
} GornPathPoint;

typedef struct GornPath {
    int count;
    int pad[3];
    GornPathPoint points[1];
} GornPath;
extern char *g_path_l15_table[];
extern void gorn_path_mover_init(char *);
extern void path_start_following(void);

/* ---- shared declarations ---- */

extern char *moby_get_motion_data(unsigned char *owner);
extern void moby_init_spawned_sub_object(char *object, int flag);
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

/* Sets the level's four effect blocks up: the screen context first, then, when
   the level's own record says the object is idle, the four blocks of the
   effect data, each with its own size and colour. */
void gorn_draw_ribbon_effects(Moby *moby) {
    char *vars = moby->pvars;

    VU1_addGSregister(0x42, 0x48);
    gfx_draw_colored_rectangle(0, g_screen_adjust_offsets[0xA9], 0, g_screen_adjust_offsets[0xA8], 0x40404040);
    if (fast_dec_word_timer(vars + 0x50) == 0) {
        char *ribbon_data = g_part_channel_points;

        DrawGornRibbon(ribbon_data, 0x46, 0x46, 3.2f, 6.35f, 0.2f, 0x0A, 0x007F7F7F, 0x00FF1010);
        DrawGornRibbon(ribbon_data + 0xA0, 0x20, 0x20, 3.1f, 6.19f, 0.2f, 0x0A, 0x007F7F7F, 0x00FF1040);
        DrawGornRibbon(ribbon_data + 0x140, 0x20, 0x20, 3.1f, 6.19f, 0.2f, 0x0A, 0x007F7F7F, 0x00FF1040);
        DrawGornRibbon(ribbon_data + 0x1E0, 0x20, 0x20, 3.1f, 6.19f, 0.2f, 0x0A, 0x007F7F7F, 0x00FF1040);
    }
}

/* func_L15_00432A60 is in L15_00432A60-ribbon.c. */

extern float IntToFloat(int);
extern int FloatToInt(float);
extern float math_random_float_range(float, float);
extern float FastAddRotations(float, float);
extern void *state_get_stored_pointer_value(void);
extern void level_append_object(void *, void *, int, int);
extern void moby_reset_action_state(void *);
extern void gorn_ship_init(Moby *);
extern void gorn_ship_update_flight(void *, int);
extern void ResetGroupToPathStart(void);
extern void gorn_ship_spawn_damage_effects(void *);
extern char *part_spawn_shockwave_burst(void *, int, int, int, int, int, int, int, float, int, int, int);
extern int math_random_int_below(int);
extern void DeleteMoby(void *);
extern void euler_rotation_basis(void *, void *);
/* Per-frame update of the Gorn enemy ship moby (class 4625): arms it, runs its route, fades it in and out, and drops it when it falls out of the level. */
void gorn_ship_update(Moby *moby) {
    float point[4] __attribute__((aligned(16)));
    GornShipVars *vars = moby->pvars;
    float ratio;
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        if (!state_get_stored_pointer_value()) return;
        gorn_ship_init((char *)moby);
        if (vars->is_leaving)
            level_append_object(moby, ResetGroupToPathStart, 0, 0);
        qcopy(vars->last_position, moby->position);
        break;
    case 1:
        gorn_ship_update_flight(moby, 0);
        break;
    case 2:
        gorn_ship_update_flight(moby, 1);
        if (fast_dec_word_timer(&vars->timer_274)) {
            moby->state = 3;
            vars->timer_274 = 180;
        }
        break;
    case 3:
        gorn_ship_update_flight(moby, 1);
        ratio = IntToFloat(vars->timer_274) / IntToFloat(180);
        moby->alpha = FloatToInt((1.0f - ratio) * 95.0f) + 32;
        if (fast_dec_word_timer(&vars->timer_274)) {
            moby->collision = moby->pclass->collision;
            moby->state = 4;
            vars->timer_274 = 600;
            moby->alpha = 128;
            moby->flags &= 0xFFF7;
        }
        break;
    case 4:
        gorn_ship_update_flight(moby, 0);
        if (fast_dec_word_timer(&vars->timer_274)) {
            moby->collision = 0;
            moby->state = 5;
            vars->timer_274 = 180;
            moby->flags |= 8;
        }
        break;
    case 5:
        gorn_ship_update_flight(moby, 1);
        ratio = IntToFloat(vars->timer_274) / IntToFloat(180);
        moby->alpha = FloatToInt(ratio * 95.0f) + 32;
        if (fast_dec_word_timer(&vars->timer_274)) {
            moby->collision = moby->pclass->collision;
            moby->state = 2;
            vars->timer_274 = 480;
            moby->alpha = 32;
        }
        break;
    case 6:
        point[0] = moby->position[0] + math_random_float_range(-3.0f, 3.0f);
        point[1] = moby->position[1] + math_random_float_range(-3.0f, 3.0f);
        point[2] = moby->position[2] + math_random_float_range(-3.0f, 3.0f);
        if (vars->has_crashed == 0) {
            part_spawn_shockwave_burst(point, 1, 24, 24, 24, 24, 24, 0, 3.0f, 1, 1, 1);
            vars->has_crashed = 1;
        }
        if (math_random_int_below(12) == 0 && moby->position[2] > 350.0f)
            part_spawn_shockwave_burst(point, 0, 4, 4, 4, 4, 4, 0, 1.5f, 0, 0, 0);
        moby->position[2] -= vars->fall_speed;
        vars->fall_speed += 0.0005555555690079927f;
        vars->angles[1] = FastAddRotations(vars->angles[1], 0.0014544413425028324f);
        euler_rotation_basis(moby->rot_rows, vars->angles);
        gorn_ship_spawn_damage_effects(moby);
        if (moby->position[0] < 2.0f || moby->position[0] > 1021.0f ||
            moby->position[1] < 2.0f || moby->position[1] > 1021.0f ||
            moby->position[2] < 2.0f || moby->position[2] > 1021.0f)
            moby_reset_action_state(moby);
        break;
    case 7:
        FastVecAdd(moby->position, vars->velocity, moby->position);
        vars->velocity[2] -= 0.003055555745959282f;
        vars->angles[1] = FastAddRotations(vars->angles[1], 0.02617994323372841f);
        euler_rotation_basis(moby->rot_rows, vars->angles);
        if (moby->position[0] < 2.0f || moby->position[0] > 1021.0f ||
            moby->position[1] < 2.0f || moby->position[1] > 1021.0f ||
            moby->position[2] < 2.0f || moby->position[2] > 1021.0f) {
            DeleteMoby(moby);
            return;
        }
        break;
    }
    fast_dec_word_timer(&vars->fire_delay);
}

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

/* Adds damage effects to the Gorn ship: crackling sparks and puffs of smoke that grow as it loses parts. */
void gorn_ship_spawn_damage_effects(void *object)
{
    Moby *obj = (u8 *)object;
    GornShipVars *vars = obj->pvars;
    u8 *sound_slot = g_ship_sound_slots + vars->sound * 0x70;
    f32 from_point[4] __attribute__((aligned(16)));
    f32 to_point[4] __attribute__((aligned(16)));
    s32 burst_count;
    s32 remaining;
    s32 *joint_list;

    if (*(u8 **)(sound_slot + 0x88) != obj || sound_slot[0x74] == 0) {
        vars->sound = PlayMobySound(3, 4, obj);
    }
    if (math_random_int_below(0xF) == 0 && g_ship_damage_effect_count[0] < 4) {
        moby_transform_joint_to_world(obj, g_gorn_ship_damage_joints[math_random_int_below(0xB)], from_point);
        moby_transform_joint_to_world(obj, g_gorn_ship_damage_joints[math_random_int_below(0xB)], to_point);
        g_ship_damage_effect_count[0] = g_ship_damage_effect_count[0] + 1;
        CreateEnergyStrip(from_point, to_point, 0x19, 0, 0.5f, 0.2f, 0.4020000100135803f, 1.122249960899353f, 0x7F7F7F, 0xFF1010, 0x46, 0x46);
    }
    if (vars->parts_left < 7) {
        burst_count = FloatToInt(8.0f - (f32)vars->parts_left);
        if (burst_count > 0) {
            remaining = burst_count;
            joint_list = g_gorn_ship_part_joints;
            while (1) {
                if (math_random_int_below(2) != 0) {
                    gorn_part_spawn_puff((char *)obj, *joint_list, 0, math_random_float_range(2.0f, 3.0f));
                    ref_L15_00434D28_00((char *)obj, *joint_list, 0, math_random_float_range(0.5f, 1.5f));
                }
                remaining--;
                joint_list++;
                if (remaining == 0) break;
            }
        }
    }
    if (math_random_int_below(2) != 0 && vars->parts_left < 2) {
        gorn_part_spawn_puff((char *)obj, 0x14, 1, 7.0f);
        ref_L15_00434D28_00((char *)obj, 0x14, 0, math_random_float_range(3.0f, 4.5f));
    }
}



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



/* Spawns one drifting smoke particle near a joint of the object. */
void gorn_part_spawn_smoke(char *object, int joint, int unused, float radius) {
    float initial[4], point[4], velocity[4];
    float heading, speed, tilt, yaw;
    unsigned char *particle;
    unsigned char *data;

    moby_transform_joint_to_world(object, joint, initial);
    heading = fast_arc_tan(g_hero_l15_state_floats.position[0] - *(float *)(object + 0x10),
                            g_hero_l15_state_floats.position[1] - *(float *)(object + 0x14));
    point[0] = initial[0] + math_random_signed_float_range(0, radius);
    point[1] = initial[1] + math_random_signed_float_range(0, radius);
    point[2] = initial[2] + math_random_signed_float_range(0, radius);
    speed = math_random_float_range(radius * 0.008333333767950535f,
                          radius * 0.01666666753590107f);
    tilt = math_random_signed_float_range(0, 1.396263599395752f);
    yaw = FastAddRotations(heading, math_random_signed_float_range(0, 1.5707964897155762f));
    vec_build_spherical_offset(velocity, speed, yaw, tilt);
    particle = SpawnSpinningSparkParticle(0, 1.0f, 1.01f, radius * 210000.0f,
                            point, -1, velocity, 0x307F7F7F, 0);
    if (particle != 0) {
        particle[3] = 0x48;
        *(short *)(particle + 0xA) = math_random_int_range(40, 70);
        particle[9] = FloatToInt(4.0f) + 0x60;
        data = particle + 0x20;
        *(float *)(data + 0x1C) = IntToFloat(math_random_int_range(1, 10));
        *(int *)(data + 4) = 3;
        data[0xA] = 0x7F;
        data[0xB] = particle[0xA];
        particle[2] = *g_particle_l15_byte_ptr;
    }
}

/* Sets up the Gorn ship the first time: its health, joint positions and the table of part positions. */
void gorn_ship_init(Moby *moby)
{
    Moby *moby_fields = (GornOwnerFields *)moby;
    GornShipVars *state = moby->pvars;
    char *motion_data;
    char *joint14_offset = &state->joint14_matrix[12];
    char *joint16_offset = &state->joint16_matrix[12];
    char *joint18_offset = &state->joint18_matrix[12];
    char *joint15_offset = &state->joint15_matrix[12];
    char *joint17_offset = &state->joint17_matrix[12];
    char *joint19_offset = &state->joint19_matrix[12];
    char *position = moby->position;
    motion_data = (char *)moby_get_motion_data((unsigned char *)moby);
    *(int *)(motion_data + 0x148) = FloatToInt(150.0f);
    moby_init_spawned_sub_object(moby, 1);
    (state->info.health) = 150.0f;
    moby->state = 1;
    moby->update_dist = 255;
    moby->draw_dist = 0x1FF;
    moby->scale = 0.675f;
    moby->flags |= 0x100;
    moby->parts_left = 63;
    (state->sound) = -1;
    (state->unk_268) = 1;
    (state->parts_ready) = 0;
    (*(int *)&state->fall_speed) = 0;
    (state->is_silent) = 0;
    (state->has_crashed) = 0;
    moby_transform_joint_point(moby, 14, state->joint14_matrix);
    moby_transform_joint_point(moby, 16, state->joint16_matrix);
    moby_transform_joint_point(moby, 18, state->joint18_matrix);
    moby_transform_joint_point(moby, 15, state->joint15_matrix);
    moby_transform_joint_point(moby, 17, state->joint17_matrix);
    moby_transform_joint_point(moby, 19, state->joint19_matrix);
    /* Joints 14, 16 and 18 are stored relative to the moby, joints 15, 17 and 19 relative to the
       joint before; all are divided by the moby's scale. */
    FastVecSub(joint14_offset, joint14_offset, position);
    FastVecSub(joint15_offset, joint15_offset, position);
    FastVecSub(joint15_offset, joint15_offset, joint14_offset);
    FastVecScale(joint14_offset, joint14_offset, 1.0f / moby_fields->scale);
    FastVecScale(joint15_offset, joint15_offset, 1.0f / moby_fields->scale);
    FastVecSub(joint16_offset, joint16_offset, position);
    FastVecSub(joint17_offset, joint17_offset, position);
    FastVecSub(joint17_offset, joint17_offset, joint16_offset);
    FastVecScale(joint16_offset, joint16_offset, 1.0f / moby_fields->scale);
    FastVecScale(joint17_offset, joint17_offset, 1.0f / moby_fields->scale);
    FastVecSub(joint18_offset, joint18_offset, position);
    FastVecSub(joint19_offset, joint19_offset, position);
    FastVecSub(joint19_offset, joint19_offset, joint18_offset);
    FastVecScale(joint18_offset, joint18_offset, 1.0f / moby_fields->scale);
    FastVecScale(joint19_offset, joint19_offset, 1.0f / moby_fields->scale);
    AttachManipulator((unsigned char *)moby, 12, (unsigned char *)(&state->joint12_part));
    AttachManipulator((unsigned char *)moby, 13, (unsigned char *)(&state->joint13_part));
    AttachManipulator((unsigned char *)moby, 14, (unsigned char *)(&state->joint14_part));
    AttachManipulator((unsigned char *)moby, 15, (unsigned char *)(&state->joint15_part));
    AttachManipulator((unsigned char *)moby, 16, (unsigned char *)(&state->joint16_part));
    AttachManipulator((unsigned char *)moby, 17, (unsigned char *)(&state->joint17_part));
    AttachManipulator((unsigned char *)moby, 18, (unsigned char *)(&state->joint18_part));
    AttachManipulator((unsigned char *)moby, 19, (unsigned char *)(&state->joint19_part));
    /* Copy each joint offset, times 1024, into the translation of that joint's manipulator. */
    (state->joint14_part.offset[0]) = (state->joint14_matrix[12]) * 1024.0f;
    (state->joint14_part.offset[1]) = (state->joint14_matrix[13]) * 1024.0f;
    (state->joint14_part.offset[2]) = (state->joint14_matrix[14]) * 1024.0f;
    (state->joint15_part.offset[0]) = (state->joint15_matrix[12]) * 1024.0f;
    (state->joint15_part.offset[1]) = (state->joint15_matrix[13]) * 1024.0f;
    (state->joint15_part.offset[2]) = (state->joint15_matrix[14]) * 1024.0f;
    (state->joint16_part.offset[0]) = (state->joint16_matrix[12]) * 1024.0f;
    (state->joint16_part.offset[1]) = (state->joint16_matrix[13]) * 1024.0f;
    (state->joint16_part.offset[2]) = (state->joint16_matrix[14]) * 1024.0f;
    (state->joint17_part.offset[0]) = (state->joint17_matrix[12]) * 1024.0f;
    (state->joint17_part.offset[1]) = (state->joint17_matrix[13]) * 1024.0f;
    state->joint14_part.absolute = 1;
    state->joint15_part.absolute = 1;
    state->joint16_part.absolute = 1;
    state->joint17_part.absolute = 1;
    (state->joint14_part.blend) = 1.0f;
    (state->joint14_part.offset[3]) = 1.0f;
    (state->joint15_part.blend) = 1.0f;
    (state->joint15_part.offset[3]) = 1.0f;
    (state->joint16_part.blend) = 1.0f;
    (state->joint16_part.offset[3]) = 1.0f;
    (state->joint17_part.blend) = 1.0f;
    (state->joint17_part.offset[2]) = (state->joint17_matrix[14]) * 1024.0f;
    (state->joint17_part.offset[3]) = 1.0f;
    state->joint18_part.absolute = 1;
    (state->joint18_part.offset[0]) = (state->joint18_matrix[12]) * 1024.0f;
    (state->joint18_part.offset[1]) = (state->joint18_matrix[13]) * 1024.0f;
    (state->joint18_part.offset[2]) = (state->joint18_matrix[14]) * 1024.0f;
    (state->joint19_part.offset[0]) = (state->joint19_matrix[12]) * 1024.0f;
    (state->joint19_part.offset[1]) = (state->joint19_matrix[13]) * 1024.0f;
    (state->joint19_part.offset[2]) = (state->joint19_matrix[14]) * 1024.0f;
    state->joint19_part.absolute = 1;
    (state->joint18_part.blend) = 1.0f;
    (state->joint18_part.offset[3]) = 1.0f;
    (state->joint19_part.blend) = 1.0f;
    (state->joint19_part.offset[3]) = 1.0f;
    (state->timer_444) = 300;
    (state->gun_side) = 0;
    level_set_object_state_field((int)moby, 0xFFFF);
    moby_set_record_callback((int)moby, (void *)1);
}

/* Turns the ship's eight parts toward the camera by building a rotation for each joint pair. */
void gorn_ship_aim_parts(Moby *moby) {
    float forward[4], up[4], side[4], axis1[4], axis2[4];
    float matrix1[16], matrix2[16], to_camera[4], projection[4];
    float angle, dot;
    GornShipVars *state = moby->pvars;
    char *motion_data = (char *)moby_get_motion_data((unsigned char *)moby);
    *(VecQuad *)forward = 0; *(VecQuad *)up = 0; *(VecQuad *)side = 0;
    *(VecQuad *)axis1 = 0; *(VecQuad *)axis2 = 0;
    forward[0] = 1.0f; up[2] = 1.0f; side[1] = 1.0f;
    axis1[2] = 1.0f; axis2[1] = 1.0f;
    if (*(int *)(motion_data + 0x120) == 0) return;
    matrix_mul_vec3(forward, forward, moby->rot_rows);
    matrix_mul_vec3(up, up, moby->rot_rows);
    matrix_mul_vec3(side, side, moby->rot_rows);
    moby_transform_joint_point(moby, 14, matrix1);
    moby_transform_joint_point(moby, 15, matrix2);
    FastVecSub(to_camera, g_camera_l15_position, matrix1 + 12);
    dot = FastVecDot(to_camera, up);
    FastVecScale(projection, up, dot);
    FastVecSub(to_camera, to_camera, projection);
    vec_scale_to_length(to_camera, to_camera, 1.0f);
    angle = (1.5707963705062866f - FastArcSin(FastVecDot(forward, to_camera))) * 0.5f;
    if (FastVecDot(to_camera, side) > 0.0f) angle = -angle;
    FastVecScale(state->joint14_part.quat, axis1, FastSin(angle));
    state->joint14_part.quat[3] = FastCos(angle);
    FastVecSub(to_camera, g_camera_l15_position, matrix2 + 12);
    FastVecScale(projection, up, FastVecDot(to_camera, up));
    FastVecSub(to_camera, to_camera, projection);
    vec_scale_to_length(to_camera, forward, FastVecLength(to_camera));
    FastVecAdd(to_camera, projection, to_camera);
    vec_scale_to_length(to_camera, to_camera, 1.0f);
    dot = FastVecDot(to_camera, up);
    if (dot <= 0.3142099976539612f) dot = 0.3142099976539612f;
    angle = (1.5707963705062866f - FastArcSin(dot)) * 0.5f;
    FastVecScale(state->joint15_part.quat, axis2, -FastSin(angle));
    state->joint15_part.quat[3] = FastCos(angle);
    moby_transform_joint_point(moby, 16, matrix1);
    moby_transform_joint_point(moby, 17, matrix2);
    FastVecSub(to_camera, g_camera_l15_position, matrix1 + 12);
    FastVecScale(projection, side, FastVecDot(to_camera, side));
    FastVecSub(to_camera, to_camera, projection);
    vec_scale_to_length(to_camera, to_camera, 1.0f);
    angle = (1.5707963705062866f - FastArcSin(FastVecDot(forward, to_camera))) * 0.5f;
    if (FastVecDot(to_camera, up) > 0.0f) angle = -angle;
    FastVecScale(state->joint16_part.quat, axis2, -FastSin(angle));
    state->joint16_part.quat[3] = FastCos(angle);
    FastVecSub(to_camera, g_camera_l15_position, matrix2 + 12);
    FastVecScale(projection, side, FastVecDot(to_camera, side));
    FastVecSub(to_camera, to_camera, projection);
    vec_scale_to_length(to_camera, forward, FastVecLength(to_camera));
    FastVecAdd(to_camera, projection, to_camera);
    vec_scale_to_length(to_camera, to_camera, 1.0f);
    dot = FastVecDot(to_camera, side);
    if (dot <= 0.3142099976539612f) dot = 0.3142099976539612f;
    angle = (1.5707963705062866f - FastArcSin(dot)) * 0.5f;
    FastVecScale(state->joint17_part.quat, axis1, FastSin(angle));
    state->joint17_part.quat[3] = FastCos(angle);
    moby_transform_joint_point(moby, 18, matrix1);
    moby_transform_joint_point(moby, 19, matrix2);
    FastVecScale(side, side, -1.0f);
    FastVecSub(to_camera, g_camera_l15_position, matrix1 + 12);
    FastVecScale(projection, side, FastVecDot(to_camera, side));
    FastVecSub(to_camera, to_camera, projection);
    vec_scale_to_length(to_camera, to_camera, 1.0f);
    angle = (1.5707963705062866f - FastArcSin(FastVecDot(forward, to_camera))) * 0.5f;
    if (FastVecDot(to_camera, up) > 0.0f) angle = -angle;
    FastVecScale(state->joint18_part.quat, axis2, -FastSin(angle));
    state->joint18_part.quat[3] = FastCos(angle);
    FastVecSub(to_camera, g_camera_l15_position, matrix2 + 12);
    FastVecScale(projection, side, FastVecDot(to_camera, side));
    FastVecSub(to_camera, to_camera, projection);
    vec_scale_to_length(to_camera, forward, FastVecLength(to_camera));
    FastVecAdd(to_camera, projection, to_camera);
    vec_scale_to_length(to_camera, to_camera, 1.0f);
    dot = FastVecDot(to_camera, side);
    if (dot <= 0.3142099976539612f) dot = 0.3142099976539612f;
    angle = (1.5707963705062866f - FastArcSin(dot)) * 0.5f;
    FastVecScale(state->joint19_part.quat, axis1, -FastSin(angle));
    state->joint19_part.quat[3] = FastCos(angle);
}


/* func_L15_00435E80 is in L15_00435E80.c. */

/* Puts the object into its falling state with a long timer and full health value. */
void gorn_ship_start_falling(Moby *moby) {
    GornShipVars *vars = moby->pvars;

    vars->parts_ready = 1;
    vars->timer_274 = 0x1E0;
    moby->alpha = 0x20;
    moby->state = 2;
    moby->flags |= 8;
    vars->info.health = 450.0f;
    moby->collision = 0;
}

/* func_L15_004360D8 is in L15_004360D8.c. */

extern int PlayMobySound(int, int, void *);
extern void SpawnSpaceProjectile(void *, int, int, float, int, float, float, float,
                              int, int, int);

/* The mover's own state decides whether the shot happens: the level's record
   must exist and be ready, and the mover's own counter must be idle.  The two
   shots take the slots after the counter, and the counter wraps at three. */
void gorn_path_mover_fire_shots(char *moby) {
    Moby *mover = moby;
    GornShipVars *vars;
    char *owner;
    int shot_index;

    vars = mover->pvars;
    owner = (char *)moby_get_motion_data(moby);
    if (owner == 0) {
        return;
    }
    if (*(int *)(owner + 0x120) == 0) {
        return;
    }
    if (vars->fire_delay != 0) {
        return;
    }
    PlayMobySound(2, 0, mover);
    SpawnSpaceProjectile(mover, 0x600000CF, 1, 1.0f, 0, 2.0f, 1.5f, 1.5f, 0x1E,
                     vars->shot_index * 2 + 4, 0);
    SpawnSpaceProjectile(mover, 0x600000CF, 1, 1.0f, 0, 2.0f, 1.5f, 1.5f, 0x1E,
                     vars->shot_index * 2 + 5, 0);
    vars->fire_delay = math_random_int_range(0x14, 0x3C);
    shot_index = vars->shot_index + 1;
    vars->shot_index = shot_index;
    if (shot_index >= 3) {
        vars->shot_index = 0;
    }
}

/* func_L15_004363C8 is in L15_004363C8-g8.c. */

/* Advance through the path points, pausing when an odd encoded action supplies
   a duration in seconds. The path has a 16-byte header and 16-byte points. */
void UpdateGornPathMover(char *object) {
    Moby *mover = object;
    GornPathMoverVars *state = mover->pvars;

    switch (mover->state) {
    case 0:
        mover->update_dist = 0xFF;
        if (state_get_stored_pointer_value() == 0) {
            return;
        }
        gorn_path_mover_init(mover);
        if (state->is_dying != 0) {
            level_append_object(mover, (void *)path_start_following, 0, 0);
        }
        DrawPath(mover, state->path, 0x8000FF00, 0x81, 0.75f, 1);
        break;
    case 1: {
        GornPath *path;
        char *owner;
        int index;

        DrawPath(mover, state->path, 0x8000FF00, 0x81, 0.75f, 1);
        owner = (char *)moby_get_motion_data(mover);
        path = (GornPath *)g_path_l15_table[state->path];
        if (follower_has_reached_target(mover) != 0) {
            index = state->point_index;
            state->point_index = index + 1;
            if (index + 1 == path->count - 1) {
                mover->state = 3;
            } else {
                float action = path->points[index].action;

                if (action != -1.0f) {
                    if ((FloatToInt(action) & 1) != 0) {
                        state->fire_delay = (FloatToInt(action) >> 1) * 0x3C;
                        mover->state = 2;
                    }
                }
                follower_set_push_vector(mover, (char *)&path->points[state->point_index]);
                *(int *)(owner + 0x130) = 0x1E8480;
            }
        }
        follower_set_state(mover, 0xC);
        moby_update_movement_state(mover);
        moby_process_collision_hit(mover, 0, 1, 1);
        break;
    }
    case 2:
        if (fast_dec_word_timer((int *)&state->fire_delay) != 0) {
            mover->state = 1;
        }
        break;
    }
}


/* Sets up the Gorn path mover the first time: health, size and starting path counters. */
void gorn_path_mover_init(char *moby) {
    Moby *mover = moby;
    GornPathMoverVars *vars = mover->pvars;
    char *owner = (char *)moby_get_motion_data((unsigned char *)moby);

    *(int *)(owner + 0x148) = 100;
    moby_init_spawned_sub_object(mover, 1);
    vars->info.health = 100.0f;
    mover->state = 1;
    mover->update_dist = 0xFF;
    mover->draw_dist = 0x1FF;
    mover->flags |= 0x100;
    mover->scale = 0.20000000298023224f;
    vars->target_distance = 10.0f;
    vars->point_index = 0;
    vars->unk_270 = 0;
    vars->fire_delay = 0;
    *(int *)(owner + 0x154) = (int)&vars->target_distance;
    level_set_object_state_field((int)mover, 0xFFFF);
}


/* Registers the three scrolling grid draw callbacks for the object. */
void gorn_register_grid_draw_callbacks(void *moby) {
    gfx_add_draw_callback_second((void *)gfx_draw_scrolling_grid_if_enabled, moby);
    gfx_add_draw_callback_first((void *)backdrop_update_effects, moby);
    gfx_add_draw_callback_third((void *)backdrop_draw_fade_layers, moby);
}

/* func_L15_00437B68 is in L15_00437B68-g8.c. */

/* func_L15_00438260 is in L15_00438260-g8.c. */

/* func_L15_00438518 is in L15_00438518-g8.c. */

extern int g_tether_l15_active[] __attribute__((sda));
extern int math_random_int_below(int);
extern int func_001163B0(void);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern unsigned char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);
/* Spawns a burst of spinning spark particles at a position. */
void gorn_part_spawn_spark_burst(char *pos, int count, int mode) {
    float velocity[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float extra[4] __attribute__((aligned(16)));
    int i, sign;
    float size, angle, speed;
    u8 *particle;

    FastVecSub(direction, g_camera_l15_position, (float *)pos);
    if (g_tether_l15_active[0] == 0) {
        direction[2] = 0.0f;
        axis[0] = 0.0f; axis[1] = 0.0f; axis[2] = 1.0f; axis[3] = 1.0f;
    } else {
        FastVecSub(extra, pos, g_hero.motion.gravity_point);
        vec_scale_to_length(axis, extra, 1.0f);
        FastVecScale(extra, axis, FastVecDot(axis, direction));
        FastVecSub(direction, direction, extra);
    }
    for (i = 0; i < count; i++) {
        size = math_random_float_range(0.75f, 2.0f);
        sign = math_random_int_below(2);
        if (sign == 0)
            sign--;
        angle = math_random_float_range(-1.0471977f, 1.0471977f);
        math_apply_axis_rotation_to_quat(velocity, direction, axis, angle);
        speed = math_random_float_range(0.05f, 3.0f) * (1.0f / 60.0f);
        vec_scale_to_length((char *)velocity, (char *)velocity, speed);
        velocity[2] = math_random_float_range(1.0f, 5.0f) * (1.0f / 60.0f);
        qcopy(point, pos);
        point[0] += math_random_signed_float_range(0.0f, 0.15f);
        point[1] += math_random_signed_float_range(0.0f, 0.15f);
        point[2] += math_random_signed_float_range(0.0f, 0.15f);
        if (mode == 0) {
            if (!(func_001163B0() & 1)) {
                FastVecScale(velocity, velocity, 1.5f);
                particle = part_spawn_ground_effect(point, 60, size * 0.35f, size, 0x7F800000, 0, sign, velocity, 0, 0.002f);
                if (particle)
                    particle[9] = FloatToInt(4.0f) + 0x70;
                particle = part_spawn_ground_effect(point, 60, size * 0.245f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, 0.002f);
            } else {
                FastVecSub(extra, g_camera_l15_position, point);
                vec_scale_to_length((char *)extra, (char *)extra, speed);
                FastVecAdd((char *)velocity, (char *)velocity, (char *)extra);
                particle = part_spawn_ground_effect(point, 40, size * 2.05f, size, 0x7F800000, 0, sign, velocity, 0, 0.002f);
                if (particle)
                    particle[9] = FloatToInt(4.0f) + 0x70;
                particle = part_spawn_ground_effect(point, 40, size * 1.43500006f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, 0.002f);
            }
        } else {
            if (!(func_001163B0() & 1)) {
                FastVecScale(velocity, velocity, 1.5f);
                particle = part_spawn_ground_effect(point, 60, size * 0.3f, size, 0x7F800000, 0, sign, velocity, 0, 0.002f);
                if (particle)
                    particle[9] = FloatToInt(4.0f) + 0x70;
                particle = part_spawn_ground_effect(point, 60, size * 0.21000000834465027f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, 0.002f);
            } else {
                FastVecSub(extra, g_camera_l15_position, point);
                vec_scale_to_length((char *)extra, (char *)extra, speed);
                FastVecAdd((char *)velocity, (char *)velocity, (char *)extra);
                particle = part_spawn_ground_effect(point, 40, size * 0.25f, size, 0x7F800000, 0, sign, velocity, 0, 0.002f);
                if (particle)
                    particle[9] = FloatToInt(4.0f) + 0x70;
                particle = part_spawn_ground_effect(point, 40, size * 0.175f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, 0.002f);
            }
        }
        if (particle)
            particle[9] = FloatToInt(4.0f) + 0x70;
    }
}


/* The level's id lists: the number of groups, the table of the groups' lists (a pointer, read
   through $gp in a branch delay slot and as a bare lui/lw elsewhere: `sda` arrays of unknown size
   give that), the base of the 64-byte records of the first walk, the base of the 32-byte records
   of the second, and the table that maps a record's byte at +0x1D to a class. */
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

/* State 0 looks for the group of the level's id lists that holds the 64-byte record closest to
   the object (first walk, distances below 9999.0; the group index goes to the state's first word
   and the function ends when there is none), sets the object's aim from two random values
   (func_002A7878, func_002A7940) and the record list at state + 0x40, removes the object when the
   state's byte at +0x8A is zero, and otherwise walks the chosen group's 32-byte records
   (second walk): records of class 0xD34 and 0xD33 get their id written into the record list with
   the payload at state + 0x680 and state + 0x6A0 (func_L00_00323E48).  It then picks two random
   angular speeds (the second gets the sign opposite to the first) and goes to state 1, which
   keeps aiming and turns the two angles at +0x688 and +0x6A8.  Both walks keep the second
   `p != 0` guard before the `p[-1]` read and the second walk has a pointer variable of its own
   (one shared variable swaps two callee-saved registers).  Measured: a0 + 0xC0 and a0 + 0xF0
   formed in locals ahead of the second walk make loop.c hoist the two class constants out of it
   (two more saved registers); written at their use after the walk, as below, they stay in the
   loop.  The sign test is a store followed by a conditional store, which gives retail's
   `bc1f` with the first store in its slot and lets the constant 1 be shared by both stores. */
/* Per-frame update of a Gorn moby (class 4729): finds the nearest group, aims at it and spins its parts. */
void gorn_group_aim_update(Moby *moby)
{
    GornGroupVars *vars = moby->pvars;
    unsigned short *p;
    unsigned short *q;
    unsigned char *record;
    int i;
    int best_group;
    short cls;
    float best_distance;
    float distance;
    float turn_b;

    switch (moby->state) {
    case 0:
        best_group = -1;
        best_distance = 9999.0f;
        for (i = 0; i < g_gorn_group_count[0]; i++) {
            for (p = g_gorn_group_paths[0][i];
                 p != 0 && ((p != 0 && (short)p[-1] >= 0) || p == g_gorn_group_paths[0][i]);
                 p++) {
                record = g_gorn_group_record_base[0] + ((*p & 0x7FFF) << 6);
                if (record == 0)
                    break;
                distance = vec_distance_xy(record + 0x30, moby->position);
                if (distance < best_distance) {
                    best_distance = distance;
                    best_group = i;
                }
            }
        }
        vars->best_group = best_group;
        if (best_group == -1)
            return;
        vars->amplitude = 12.0f;
        vars->wobble_width = math_random_float_range(30.0f, 37.0f);
        vars->angle = math_random_angle();
        vars->wobble = FastSin(vars->angle) * vars->amplitude;
        math_update_wrapped_angle_offset(moby, &vars->angle, &vars->wobble, vars->amplitude,
                      vars->wobble_width * 0.000290888245f, -1.0f);
        moby->update_dist = 0xFF;
        BuildObjectAttachmentTransforms(moby, vars->record, 20, vars->moby_group, vars->best_group,
                          vars->shrub_group, 7, 0);
        if (vars->is_locked == 0) {
            DeleteMoby(moby);
            return;
        }
        for (q = g_gorn_group_paths[0][vars->best_group];
             q != 0 && ((q != 0 && (short)q[-1] >= 0) || q == g_gorn_group_paths[0][vars->best_group]);
             q++) {
            record = g_gorn_aim_record_base[0] + ((*q & 0x7FFF) << 5);
            if (record == 0)
                break;
            cls = g_gorn_group_class_table[record[0x1D]];
            if (cls == 0xD34 /* moby class 3380 */)
                level_set_record_payload_by_key(vars->record, 1, (short)*q, (unsigned char *)vars + 0x680);
            if (cls == 0xD33 /* moby class 3379 */)
                level_set_record_payload_by_key(vars->record, 1, (short)*q, (unsigned char *)vars + 0x6A0);
        }
        vars->unk_08D = 1;
        moby->flags |= 0x104;
        euler_rotation_basis(moby->rot_rows, moby->rot);
        vars->spin_speed = math_random_signed_float_range(27.0f, 52.0f) * 0.000290888245f;
        turn_b = math_random_signed_float_range(25.0f, 37.0f) * 0.000290888245f;
        vars->turn_b = turn_b;
        if (0.0f <= vars->spin_speed * turn_b)
            vars->turn_b = -turn_b;
        moby->state = 1;
        break;
    case 1:
        math_update_wrapped_angle_offset(moby, &vars->angle, &vars->wobble, vars->amplitude,
                      vars->wobble_width * 0.000290888245f, -1.0f);
        vars->spin = FastAddRotations(vars->spin, vars->spin_speed);
        vars->spin_2 = FastAddRotations(vars->spin_2, vars->turn_b);
        moby_update_attached_transforms(moby, vars->record);
        break;
    }
}
