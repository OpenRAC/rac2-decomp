#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "pvars/robot.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PartVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
} PartVars;

/* The private data of the object, as far as this file uses it. */
typedef struct PadVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x18];
    /* 0x30 */ f32 unk_30;
} PadVars;

extern long long GetEffectTextureDescriptor(int id);
extern float math_random_angle(void);
extern void FastVecScale(char *dst, char *src, float scale);
extern float fast_arc_tan(float x, float y);
extern float vec_distance_xy(char *p, float *v);
extern void euler_to_matrix(float *matrix, float *quat);
extern void FastVecSub(float *off, float *v, char *p);
extern void vec_scale_to_length(float *dst, float *src, float angle);
extern void draw_world_quad(char *pkt, float *matrix, int mode);
/* Camera position used by the facing-vector helpers. */
typedef struct {
    char pad_000[0x140];
    float x_140;
    float y_144;
    float z_148;
} BootAimVector;

extern signed char g_active_camera[];




extern void func_00282C88_1(float *buf);

extern float FastVecLength(float *buf);

extern void mat_build_rotation_from_angles(void *, float *);

/* func_0031F210 is in 0031F210-ribbon.c. */


/* func_0031FC28 is in 0031F210-pickup-g8.c. */

/* func_003202E8 is in 0031F210-g8.c. */

extern void moby_set_state(unsigned char *, unsigned char, int);
extern void func_002A0F48(void *);
extern void group_alert_peers_type_a(char *);
extern void robot_destroy_child_cleanup(Moby *);
extern void vec_clear_128(void *);
extern int FloatToInt(float);
extern int math_random_int_below(int);
extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern int CollLine(void *, void *, int, char *, int);
extern float coll_probe_ground_height_below(void *, int, float);
extern void anim_start_blended(char *, int, int, int);
extern int moby_count_group_not_in_state(int, int);
extern int weapon_select_aim_target(char *, int, float, float, int, int);
extern void part_spawn_explosion_with_sparks(char *, void *, int, float, float);
extern void SetDeathBits(char *, int, int);
extern void moby_update_ground_check(char *);
extern void moby_transform_joint_point(char *, int, float *);
extern void transform_vector(void *, void *, void *);
extern void FastVecAdd(float *, float *, float *);
extern int moby_apply_damage_to_object(char *, void *, int);
extern float fast_vec_dist(void *, void *);
extern float g_coll_hit_position[];
extern char *g_vec_record_table MACRO_ADDR;
extern char g_camera_eye_state[];
extern int g_moby_group_count MACRO_ADDR;
extern short *g_moby_group_lists[];
extern char *g_moby_pool_start MACRO_ADDR;
/* Sets up the robot enemy on its first frame, then each frame checks hits and damage. Returns 1 when the enemy should be removed. */
int robot_init_check_health(Moby *object)
{
    float matrix[16];
    HoveringRobotVars *data = object->pvars;
    int status, special;
    char *child;
    short *list;
    Moby *other;
    if (!object->state) {
        object->scale *= 1.1f;
        object->unk_7E |= 1;
        data->blocks.move=&data->move;
        data->approach_angle *= 0.017453294f;
        data->info.look_range=FloatToInt(20.0f);
        data->info.look_height=FloatToInt(16.0f);
        if(math_random_int_below(2)==1) object->flags|=0x8000;
        data->reaction.radius=0.5f;
        data->reaction.height=0.5f;
        data->move.clearance=0.5f;
        data->reaction.state=15;
        data->reaction.behavior=5;
        data->reaction.small_anim=19;
        data->reaction.big_anim=21;
        data->reaction.death_anim=23;
        data->reaction.tumble_anim=24;
        data->reaction.speed=0.10000001f;
        data->reaction.rise_speed=1.0f/15.0f;
        data->reaction.gravity=1.0f/240.0f;
        data->reaction.fall_gravity=1.0f/120.0f;
        data->reaction.drag=1.0f/240.0f;
        data->reaction.bounce=0.4f;
        data->reaction.small_top_time=-1;data->reaction.small_land_time=-1;data->reaction.big_top_time=-1;data->reaction.big_land_time=-1;data->reaction.death_top_time=-1;data->reaction.death_land_time=-1;
        data->fall_sound=-1;
        data->move.radius=0.8f;
        data->move.max_step_up=0.4f;
        data->move.max_step_down=0.4f;
        data->move.max_slope=1.134464144706726f;
        data->move.walk_angle=0.52359885f;
        data->move.gravity=0.0055555557f;
        data->move.body_turns[0]=&data->left_turn;
        data->move.body_turns[1]=&data->right_turn;
        moby_set_controller_speed_limits(object,0.0044444446f,1.0f/7.5f,0.0011635529808700085f,0.10471977f);
        qcopy(data->wander.home,object->position);
        data->info.morph=1;
        data->fall_velocity=0;
        data->wander.height=1.0f;
        data->wander.home_radius=5.0f;
        data->wander.hero_radius=10.0f;
        data->flame_damage=(float)data->info.damage;
        data->info.weight=3;
        moby_transform_joint_to_world(object,0,data->drop_position);
        data->drop_position[2]+=20.0f;
        moby_transform_joint_to_world(object,0,data->glow_position);
        if(CollLine(data->glow_position,data->drop_position,0,object,0)) qcopy(data->drop_position,g_coll_hit_position);
        if(!data->starts_high && data->drop_point==-1) {
            object->position[2]=coll_probe_ground_height_below(object->position,0,0.5f);
            moby_set_state((unsigned char *)object,1,0);
            if(object->next_seq) anim_start_blended(object,0,0,0);
        } else {
            moby_set_state((unsigned char *)object,3,2);
            if(object->next_seq!=11) anim_start_blended(object,11,0,0);
            object->collision=0;data->info.aim_height=2.5f;
            child=CreateMoby(0xab7 /* moby class 2743 */);
            data->hit_box=child;
            if(!child) return 1;
            *(unsigned char *)(child + 0x30)=object->update_dist;
            data->hit_box->draw_dist=(unsigned short)object->draw_dist;
            data->hit_box->in_view=1;
            *(long long *)&data->hit_box->light=*(long long *)&object->light;
            data->hit_box->flags|=0x41;
            qcopy_nc(data->hit_box->position,object->position);
            func_002A0F48(data->hit_box);
        }
        if(data->drop_point!=-1) {
            moby_set_state((unsigned char *)object,2,0);
            qcopy(data->drop_position,g_vec_record_table+(data->drop_point<<7)+0x30);
            object->update_dist=0x80;
        }
    }
    if(object->in_view && fast_vec_dist(object->position,g_camera_eye_state)<24.0f) {
        moby_update_ground_check(object);object->shadow_range=22;
    }
    moby_transform_joint_to_world(object,0,data->glow_position);
    moby_transform_joint_to_world(object,1,data->glow_position[1]);
    moby_transform_joint_to_world(object,2,data->glow_position[2]);
    moby_transform_joint_point(object,3,matrix);
    vec_clear_128(data->eye_position);
    data->eye_position[2]=0;data->eye_position[0]=0.25f;
    transform_vector(data->eye_position,data->eye_position,matrix);
    FastVecAdd(data->eye_position,data->eye_position,matrix+12);
    special=0;
    if(data->info.morph==2) special=1;
    status=moby_apply_damage_to_object(object,&data->reaction,0);
    if(status || special) {
        data->info.aim_height=0.5f;
        if(status==5) {data->reaction.spin[0]=0;data->reaction.spin[1]=0.8377582f;}
        group_alert_peers_type_a(object);
        if((status==4 || status==5 || special) && g_moby_group_count>=object->group && moby_count_group_not_in_state(object->group,-1)>=2) {
            list=g_moby_group_lists[object->group];
            for (;;) {
                other=(char *)(g_moby_pool_start+((*list & 0x7fff)<<8));
                if (other->oclass==0xb0a /* moby class 2826 */) {
                    HoveringRobotVars *d=other->pvars;
                    if (!d->may_fight) {d->may_fight=1;break;}
                } else if (other->oclass==0xb0b /* moby class 2827 */) {
                    HoveringRobotVars *d=other->pvars;
                    if (!d->may_fight) {
                        d->may_fight=1;
                        if (!data->calls_all) break;
                    }
                }
                if (*list++ < 0) break;
            }
        }
    }
    data->target_near=weapon_select_aim_target(object,data->near_area,data->near_range,10.0f,0,0);
        data->target_far=weapon_select_aim_target(object,data->far_area,data->far_range,10.0f,0,0);
        if(object->position[2]<90.0f) {
            part_spawn_explosion_with_sparks(object,object->position,-1,0.5f,13.0f);
            SetDeathBits(object,0,3);return 1;
        }
    if(special) {robot_destroy_child_cleanup(object);return 1;}
    return 0;
}


extern void DeleteMoby(void *);
extern void group_alert_peers_type_a(char *);

/* Removes the enemy's attached child object, then runs the shared cleanup. */
void robot_destroy_child_cleanup(Moby *object)
{
    HoveringRobotVars *data = object->pvars;
    Moby *child = data->hit_box;
    if (child != 0 && child->oclass == 0xAB7 /* moby class 2743 */) {
        DeleteMoby(child);
        data->hit_box = 0;
    }
    group_alert_peers_type_a(object);
}

extern void gfx_update_color_fade(char *, char *);
extern int FastDecTimer(void *);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern void value_set_and_smooth(char *, char *, int, int, float);

/* Does per-frame upkeep for the enemy: counts its timers down, moves its two limb chains and adds one to its age. */
void robot_update_timers_limbs(Moby *object)
{
    HoveringRobotVars *data = object->pvars;
    char *first;
    gfx_update_color_fade(object, &data->fade);
    first = &data->left_turn;
    FastDecTimer(&data->alert_timer);
    FastDecTimer(&data->unk_272);
    moby_update_eased_node(object, first, 5, 0.03f, 0.3f);
    moby_update_eased_node(object, &data->right_turn, 6, 0.03f, 0.3f);
    if (object->state_time < 65535)
        (object->state_time)++;
    value_set_and_smooth(object, first, 5, 1, 2.5f);
}

/* func_00321FE0 is in the -G8 sibling. */

/* Fills in a blank square picture packet with default corners, texture coordinates and colours. */
void gfx_init_quad_packet_defaults(char *packet)
{
    *(long long *)(packet + 112) = 0LL;
    *(int *)(packet + 80) = 0;
    *(int *)(packet + 84) = 0;
    *(float *)(packet + 88) = 1.0f;
    *(int *)(packet + 92) = 0;
    *(int *)(packet + 96) = 0;
    *(float *)(packet + 100) = 1.0f;
    *(float *)(packet + 104) = 1.0f;
    *(float *)(packet + 108) = 1.0f;
    *(float *)(packet + 8) = -2.0f;
    *(float *)(packet + 24) = 2.0f;
    *(float *)(packet + 40) = -2.0f;
    *(float *)(packet + 56) = 2.0f;
    *(float *)(packet + 4) = -2.0f;
    *(float *)(packet + 36) = 2.0f;
    *(int *)(packet + 0) = 0;
    *(int *)(packet + 16) = 0;
    *(int *)(packet + 32) = 0;
    *(int *)(packet + 48) = 0;
    *(float *)(packet + 12) = 1.0f;
    *(float *)(packet + 28) = 1.0f;
    *(float *)(packet + 44) = 1.0f;
    *(long long *)(packet + 128) = 0x0000FF9000000260LL;
    *(float *)(packet + 20) = -2.0f;
    *(float *)(packet + 52) = 2.0f;
    *(float *)(packet + 60) = 1.0f;
}

/* func_00322138 is in 0031F210-q.c. */

/* Draws a flat flash facing the camera at a spot, first full size and then at half size in a second colour. */
void gfx_draw_camera_facing_flash(int unused, char *pos, int color, int first, int second, float scale)
{
    char packet[144];
    float matrix[16];
    float angles[4];
    float offset[4];
    long long texture;
    float dx, dy;

    gfx_init_quad_packet_defaults(packet);
    *(int *)(packet + 80) = 0;
    *(float *)(packet + 92) = 1.0f;
    *(float *)(packet + 96) = 1.0f;
    *(float *)(packet + 104) = 1.0f;
    *(float *)(packet + 108) = 1.0f;
    *(int *)(packet + 84) = 0;
    *(int *)(packet + 88) = 0;
    *(int *)(packet + 100) = 0;
    texture = GetEffectTextureDescriptor(11);
    *(long long *)(packet + 112) = 0;
    *(long long *)(packet + 120) = texture;
    *(long long *)(packet + 128) = 0xFF9000000260LL;
    *(long long *)(packet + 136) = 0x8000000048LL;
    dx = ((BootAimVector *)g_active_camera)->x_140 - *(float *)pos;
    dy = ((BootAimVector *)g_active_camera)->y_144 - *(float *)(pos + 4);
    *(int *)(packet + 76) = color + first;
    *(int *)(packet + 72) = color + first;
    *(int *)(packet + 68) = color + first;
    *(int *)(packet + 64) = color + first;
    angles[3] = 0;
    angles[2] = fast_arc_tan(dx, dy);
    angles[1] = -fast_arc_tan(vec_distance_xy(pos, &((BootAimVector *)g_active_camera)->x_140),
                              ((BootAimVector *)g_active_camera)->z_148 - *(float *)(pos + 8));
    angles[0] = math_random_angle();
    euler_to_matrix(matrix, angles);
    FastVecSub(offset, &((BootAimVector *)g_active_camera)->x_140, pos);
    vec_scale_to_length(offset, offset, 0.5f);
    matrix[12] = *(float *)(pos) + offset[0];
    matrix[13] = *(float *)(pos + 4) + offset[1];
    matrix[14] = *(float *)(pos + 8) + offset[2];
    matrix[15] = 1.0f;
    FastVecScale(packet, packet, scale);
    FastVecScale(packet + 16, packet + 16, scale);
    FastVecScale(packet + 32, packet + 32, scale);
    FastVecScale(packet + 48, packet + 48, scale);
    draw_world_quad(packet, matrix, 0);
    *(int *)(packet + 76) = color + second;
    *(int *)(packet + 72) = color + second;
    *(int *)(packet + 68) = color + second;
    *(int *)(packet + 64) = color + second;
    FastVecScale(packet, packet, 0.5f);
    FastVecScale(packet + 16, packet + 16, 0.5f);
    FastVecScale(packet + 32, packet + 32, 0.5f);
    FastVecScale(packet + 48, packet + 48, 0.5f);
    draw_world_quad(packet, matrix, 0);
}



typedef unsigned int JointEffectQuad __attribute__((mode(TI)));
extern void moby_transform_joint_point(char *, int, float *);
extern void FastVecAdd(float *, float *, float *);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern int math_random_int_range(int, int);
extern void vec_add_random_offset(float *, float);
/* Integer and FP arguments keep their order in the separate EE banks. */
extern int coll_sweep_from_object(char *, float *, float, int, float, float, int, int, int);
extern void *part_spawn_gravity_fade(float *, float *, float, float, float, int, int, int, int, int, int);
extern unsigned char *part_spawn_cloud(float *, float *, int, int, int, int,
                                    float, float, float, float, float);
extern unsigned char *g_particle_texture_table[];

/* Effect at an object's joint: func_002A8C28 at the joint and at two points along its axis,
   three grey func_002C65A0 particles at the joint and one func_002C16C0 particle at the near
   point, which at random takes flags 0x48 and the 0x707070 tint. */
void part_spawn_joint_hit_effects(char *object, float *position, int joint, float intensity)
{
    float matrix[16] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float base[4] __attribute__((aligned(16)));
    float near[4] __attribute__((aligned(16)));
    float far[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float drift[4] __attribute__((aligned(16)));
    int i, j;
    float start, end, gravity;
    unsigned char *particle;

    moby_transform_joint_point(object, joint, matrix);
    qcopy(axis, matrix + 4);
    FastVecSub(base, matrix + 12, (char *)position);
    vec_scale_to_length(near, axis, 0.85f);
    vec_scale_to_length(far, axis, 1.6f);
    FastVecAdd(near, near, base);
    FastVecAdd(far, far, base);
    near[2] -= 0.1f;
    far[2] -= 0.1f;
    vec_scale_to_length(velocity, matrix + 4, 0.25f);
    FastVecAdd(velocity, velocity, position);
    coll_sweep_from_object(object, base, 0.3f, 1, intensity, 1.0f, 0, 1, 0);
    coll_sweep_from_object(object, near, 0.3f, 1, intensity, 1.0f, 0, 1, 0);
    coll_sweep_from_object(object, far, 0.3f, 1, intensity, 1.0f, 0, 1, 0);
    for (i = 0; i < 3; i++) {
        vec_add_random_offset(base, 0.1f);
        start = math_random_float_range(0.2f, 0.4f) * 210000.0f;
        end = math_random_float_range(1.0f, 1.5f) * 210000.0f;
        gravity = math_random_signed_float_range(0.0f, 0.01f);
        part_spawn_gravity_fade(base, velocity, start, end, gravity, 7, 0x808080, 30, 127, 32, 0);
    }
    *(JointEffectQuad *)drift = 0;
    drift[2] = 0.1f;
    drift[3] = 1.0f;
    FastVecAdd(drift, drift, position);
    for (j = 0; j < 1; j++) {
        particle = part_spawn_cloud(near, drift, 15, 60, 0x606060, 3,
                                 105000.0f, 21000.0f, 1.0f, -0.0002f, 0.0f);
        if (particle) {
            particle[2] = *g_particle_texture_table[23];
            particle[3] = 0x44;
            if (math_random_int_range(0, 1)) {
                unsigned char *payload;
                unsigned short alpha;
                particle[3] = 0x48;
                alpha = 127;
                *(unsigned int *)(particle + 4) = 0x70707F;
                payload = particle + 0x20;
                payload[0x11] = 0x70;
                payload[0x12] = 0x70;
                payload[0x13] = 0x70;
                *(unsigned short *)(payload + 0x1E) = alpha;
            }
        }
    }
}



extern int cam_moby_update(char *);
extern void moby_set_state(unsigned char *, unsigned char, int);
/* Updates a short-lived effect: waits for its animation, then fades out and removes itself. */
void part_update_fading_debris(Moby *object)
{
    PartVars *data = object->pvars;
    data->unk_04 -= 1.0f / 120.0f;
    switch (object->state) {
    case 0:
        if (cam_moby_update(object)) {
            moby_set_state((unsigned char *)object, 1, -1);
            object->flags |= 0x2800;
        }
        break;
    case 1:
        cam_moby_update(object);
        if (object->alpha < 2)
            DeleteMoby(object);
        else
            object->alpha -= 2;
        break;
    }
}

/* func_003248A8 is in 0031F210-init.c. */

extern void group_destroy_attached_parts(char *, char *);
extern void group_alert_peers_type_b(char *);

/* Removes the enemy's attached child object, then runs the shared cleanup. */
void enemy_destroy_child_cleanup_b(Moby *object)
{
    RobotVars *data = object->pvars;
    Moby *child;
    group_destroy_attached_parts(object, data->blades);
    child = data->hit_box;
    if (child != 0 && child->oclass == 0xAB7 /* moby class 2743 */) {
        DeleteMoby(child);
        data->hit_box = 0;
    }
    group_alert_peers_type_b(object);
}

/* func_00325158 is in 0031F210-turn-g8.c. */

/* func_00325320 is in the -G8 sibling. */

/* Fills in a blank square picture packet with default corners, texture coordinates and colours. */
void gfx_init_quad_packet_defaults_b(char *packet)
{
    *(long long *)(packet + 112) = 0LL;
    *(int *)(packet + 80) = 0;
    *(int *)(packet + 84) = 0;
    *(float *)(packet + 88) = 1.0f;
    *(int *)(packet + 92) = 0;
    *(int *)(packet + 96) = 0;
    *(float *)(packet + 100) = 1.0f;
    *(float *)(packet + 104) = 1.0f;
    *(float *)(packet + 108) = 1.0f;
    *(float *)(packet + 8) = -2.0f;
    *(float *)(packet + 24) = 2.0f;
    *(float *)(packet + 40) = -2.0f;
    *(float *)(packet + 56) = 2.0f;
    *(float *)(packet + 4) = -2.0f;
    *(float *)(packet + 36) = 2.0f;
    *(int *)(packet + 0) = 0;
    *(int *)(packet + 16) = 0;
    *(int *)(packet + 32) = 0;
    *(int *)(packet + 48) = 0;
    *(float *)(packet + 12) = 1.0f;
    *(float *)(packet + 28) = 1.0f;
    *(float *)(packet + 44) = 1.0f;
    *(long long *)(packet + 128) = 0x0000FF9000000260LL;
    *(float *)(packet + 20) = -2.0f;
    *(float *)(packet + 52) = 2.0f;
    *(float *)(packet + 60) = 1.0f;
}


/* Draws a flat flash facing the camera at a spot, first full size and then at half size in a second colour. */
void gfx_draw_camera_facing_flash_b(int unused, char *pos, int color, int first, int second, float scale)
{
    char packet[144];
    float matrix[16];
    float angles[4];
    float offset[4];
    long long texture;
    float dx, dy;

    gfx_init_quad_packet_defaults_b(packet);
    *(int *)(packet + 80) = 0;
    *(float *)(packet + 92) = 1.0f;
    *(float *)(packet + 96) = 1.0f;
    *(float *)(packet + 104) = 1.0f;
    *(float *)(packet + 108) = 1.0f;
    *(int *)(packet + 84) = 0;
    *(int *)(packet + 88) = 0;
    *(int *)(packet + 100) = 0;
    texture = GetEffectTextureDescriptor(11);
    *(long long *)(packet + 112) = 0;
    *(long long *)(packet + 120) = texture;
    *(long long *)(packet + 128) = 0xFF9000000260LL;
    *(long long *)(packet + 136) = 0x8000000048LL;
    dx = ((BootAimVector *)g_active_camera)->x_140 - *(float *)pos;
    dy = ((BootAimVector *)g_active_camera)->y_144 - *(float *)(pos + 4);
    *(int *)(packet + 76) = color + first;
    *(int *)(packet + 72) = color + first;
    *(int *)(packet + 68) = color + first;
    *(int *)(packet + 64) = color + first;
    angles[3] = 0;
    angles[2] = fast_arc_tan(dx, dy);
    angles[1] = -fast_arc_tan(vec_distance_xy(pos, &((BootAimVector *)g_active_camera)->x_140),
                              ((BootAimVector *)g_active_camera)->z_148 - *(float *)(pos + 8));
    angles[0] = math_random_angle();
    euler_to_matrix(matrix, angles);
    FastVecSub(offset, &((BootAimVector *)g_active_camera)->x_140, pos);
    vec_scale_to_length(offset, offset, 0.5f);
    matrix[12] = *(float *)(pos) + offset[0];
    matrix[13] = *(float *)(pos + 4) + offset[1];
    matrix[14] = *(float *)(pos + 8) + offset[2];
    matrix[15] = 1.0f;
    FastVecScale(packet, packet, scale);
    FastVecScale(packet + 16, packet + 16, scale);
    FastVecScale(packet + 32, packet + 32, scale);
    FastVecScale(packet + 48, packet + 48, scale);
    draw_world_quad(packet, matrix, 0);
    *(int *)(packet + 76) = color + second;
    *(int *)(packet + 72) = color + second;
    *(int *)(packet + 68) = color + second;
    *(int *)(packet + 64) = color + second;
    FastVecScale(packet, packet, 0.5f);
    FastVecScale(packet + 16, packet + 16, 0.5f);
    FastVecScale(packet + 32, packet + 32, 0.5f);
    FastVecScale(packet + 48, packet + 48, 0.5f);
    draw_world_quad(packet, matrix, 0);
}



/* func_00325A88 (cursor bookkeeping and a 16-byte copy) is a near miss:
   nonmatching/game/func_00325A88.c */
/* Saves the enemy's current position into a ring of the four most recent positions, used for a trail. */
void enemy_record_position_trail(Moby *object) {
    RobotVars *state = object->pvars;

    state->trail_age = 0;
    state->trail_last = (state->trail_last + 1) % 4;
    if (state->trail_count < 4)
        (state->trail_count)++;
    mat_build_rotation_from_angles((u8 *)state + (state->trail_last * 16 + 0x420), object->rot);
    qcopy((u8 *)state + state->trail_last * 16 + 0x320,
          (char *)((int)state->blades[1] + 0x10));
}


/* func_00325B28 is in the -G8 sibling. */

extern void moby_init_child_from_parent(void *, void *);
extern void moby_copy_joint_transform_to_object(void *, void *, int, int);
extern void func_002A0F48(void *);

/* Creates the two child parts of the enemy and attaches them to it. */
void enemy_spawn_child_parts(Moby *self, char **children, int first, int second)
{
    int i;
    for (i = 0; i < 2; i++, children++) {
        *children = CreateMoby(0xAA2 /* moby class 2722 */);
        if (*children != 0) {
            moby_init_child_from_parent(*children, self);
            *(float *)(*children + 0x2C) *= 0.75f;
            {
                char *child = *children;
                if (i != 0)
                    child[0xBC] = second;
                else
                    child[0xBC] = first;
            }
            *(unsigned short *)(*children + 0x32) = (u16)self->draw_dist;
            moby_copy_joint_transform_to_object(self, *children, *(unsigned char *)(*children + 0xBC), 0);
            func_002A0F48(*children);
        }
    }
}


/* func_00325D30 and func_00325DA0 are in 0031F210-group-g8.c. */

/* func_00325EC0 is in 0031F210-effects-g8.c. */

/* func_00326198 is in 0031F210-state-g8.c. */





/* negates two floats read from a fixed global table, clamps each to [-1,1] into an object reached through the parameter's +104 pointer, packs the pair into a two-float stack buffer, passes it to two callees and stores the second callee's float return value at object+48 */
void pad_clamp_stick_to_vars(Moby *obj)
{
    float buf[2];
    Hero *pad_data = &g_hero;
    PadVars *vars = obj->pvars;
    float a, b, value;

    a = -pad_data->stick_x;
    vars->unk_14 = a;
    b = -pad_data->stick_y;
    vars->unk_10 = b;

    if (a > 1.0f) {
        vars->unk_14 = 1.0f;
    } else if (a < -1.0f) {
        vars->unk_14 = -1.0f;
    }

    value = vars->unk_10;
    if (value > 1.0f) {
        vars->unk_10 = 1.0f;
    } else if (value < -1.0f) {
        vars->unk_10 = -1.0f;
    }
    func_00282C88_1(buf);
    buf[0] = vars->unk_10;
    buf[1] = vars->unk_14;
    vars->unk_30 = FastVecLength(buf);
}



/* func_00326EC0 is in 0031F210-basis-g8.c. */
