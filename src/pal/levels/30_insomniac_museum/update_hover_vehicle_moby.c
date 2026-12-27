#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/pad.h"
#include "structs/collision.h"
#include "structs/impact.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/render.h"

#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby.h"
extern float g_vehicle_lean_rate __attribute__((sda));
extern float g_vehicle_drag_coeff __attribute__((sda));
extern float g_vehicle_ground_friction __attribute__((sda));
extern float g_vehicle_speed_limit_l30 __attribute__((sda));
extern float g_vehicle_lean_scale __attribute__((sda));
extern float g_vehicle_turn_rate_l30 __attribute__((sda));
extern float g_vehicle_tilt_y_rate __attribute__((sda));
extern float g_vehicle_hover_spring_l30 __attribute__((sda));
extern float g_vehicle_bob_amplitude_l30 __attribute__((sda));
extern float g_vehicle_pitch_rate_idle __attribute__((sda));
extern float g_vehicle_air_friction __attribute__((sda));
extern float g_vehicle_steer_scale __attribute__((sda));
extern float g_vehicle_max_speed_l30 __attribute__((sda));
extern float g_vehicle_min_speed_l30 __attribute__((sda));
extern float g_vehicle_amount_scale __attribute__((sda));
extern float g_vehicle_pitch_rate_moving __attribute__((sda));
extern float g_vehicle_speed_blend __attribute__((sda));
extern float g_vehicle_vertical_damping_l30 __attribute__((sda));
extern float g_vehicle_bob_speed __attribute__((sda));
extern float g_vehicle_probe_radius_l30 __attribute__((sda));
extern float g_vehicle_ground_offset_l30 __attribute__((sda));
extern float g_vehicle_input_z_scale __attribute__((sda));
extern float g_vehicle_gravity_l30 __attribute__((sda));
extern float g_vehicle_hover_height __attribute__((sda));
extern float g_vehicle_contact_damage __attribute__((sda));
extern float g_vehicle_tilt_x_degrees __attribute__((sda));
extern float g_vehicle_hit_damage __attribute__((sda));
extern float g_vehicle_radius_scale __attribute__((sda));
extern float g_vehicle_lean_blend __attribute__((sda));
extern float g_vehicle_start_health __attribute__((sda));
extern float g_vehicle_velocity_damping_l30 __attribute__((sda));
extern float g_vehicle_tilt_z_rate __attribute__((sda));
extern float g_vehicle_pickup_distance __attribute__((sda));
extern float g_vehicle_reverse_scale __attribute__((sda));
extern int g_vehicle_idle_anim __attribute__((sda));
extern int g_vehicle_current_anim __attribute__((sda));
extern s32 hero_set_move_state_l00_pal(int,int);
extern void set_hero_animation_pal(int,int,float);
extern void part_spawn_spark_effect_pal(void *,void *,float);
extern int coll_process_hit(void *,int,void *,void *,float);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern void hover_read_inputs_basic(float *,float *,float *,float *);
extern void hud_draw_vehicle_gauges_pal(char *);
extern CollisionHit g_collision_hit_l30 NOT_SDA;
extern CameraSystem g_camera_l30 NOT_SDA;
typedef struct {
    Vec4 velocity, other;
    float lean, pitch, heading;
    float gap2C[3];
    float phase, bob, tilt_x, tilt_y, base_height, throttle, health;
} HoverState;
typedef struct {
    char pad00[0x10]; Vec4 position;
    u8 state; char pad21[3]; MobyClass *mclass;
    char pad28[4]; float radius;
    u8 pad30, interaction; char pad32[0x68-0x32];
    HoverState *data; char pad6C[3]; u8 touch_timer;
    char pad70[0x98-0x70]; int flags;
    char pad9C[0xA8-0x9C]; u8 damage_flag;
    char padA9[0xC0-0xA9]; Vec4 basis[3]; Vec4 rotation;
} HoverMoby;

/* Updates the museum hover vehicle: damage, health, steering, bobbing and its states (PAL version). */
void UpdateHoverVehicleMoby_pal(HoverMoby *obj) {
    struct {
        Vec4 dir, accel, old;
        Vec4 matrix[4];
        Vec4 pos;
        union { Vec4 inverse[4]; struct { Vec4 delta, normal; } contact; } scratch;
    } frame;
    struct { float x,y,z,w; int active; } in;
    float turn_speed_cap, speed, max_speed, steer_sign, thrust, ground_height, hover_z;
    HoverState *hover=obj->data;
    Impact *hit_slot;
    if (obj->state) {
        obj->position.f[2]=hover->base_height;
        hit_slot=moby_get_hit(obj,0x30001,0);
        if (hit_slot && hit_slot->source && *(short *)(*(char **)(&hit_slot->source)+0xAA)!=0x853) {
            hover->health-=hit_slot->damage;
            if(hover->health<=0) obj->state=5;
        }
        obj->damage_flag=255;
    } else {
        hover->base_height=obj->position.f[2];
    }
    {
        MobyClass *moby_class=obj->mclass;
        in.active=0;
        obj->radius=moby_class->scale*g_vehicle_radius_scale;
    }
    switch(obj->state) {
    case 0:
        qzero(hover);
        hover->health=g_vehicle_start_health;
        obj->state=1;
        break;
    case 1:
        if(moby_bounds_distance(obj,g_hero.moby)<g_vehicle_pickup_distance && g_hero.state.current!=HERO_STATE_RIDE) {
            int claimed = TryClaimNotice(7,0x12EA,1)!=0;
            if(g_pad_state.pressed&PAD_TRIANGLE) in.active=claimed;
        }
        if(in.active) {
            hero_set_move_state_l00_pal(HERO_STATE_RIDE,0);
            set_hero_animation_pal(g_vehicle_idle_anim,0,15.0f);
            qcopy_nc(g_hero.motion.rot,&obj->rotation);
            qcopy_nc(g_hero.motion.pos,&obj->position);
            g_hero.ship_moby=obj;
            obj->state=3;
            g_hero.moby->ray_collision=-1;
        }
        /* fall through */
    case 3:
        obj->flags=0;
        in.w=in.z=in.y=in.x=0.0f;
        if(obj->state==3) {
            if(g_vehicle_current_anim!=g_vehicle_idle_anim)set_hero_animation_pal(g_vehicle_idle_anim,0,15.0f);
            hover_read_inputs_basic(&in.x,&in.y,&in.z,&in.w);
        }
        hover->throttle=in.y;
        in.z*=DEG(1);
        in.z*=g_vehicle_input_z_scale;
        speed=FastVecLength(hover);
        max_speed=g_vehicle_max_speed_l30*(0.020000001f);
        turn_speed_cap=g_vehicle_speed_limit_l30*(0.020000001f);
        {
            float amount=in.x*((speed<turn_speed_cap?speed:turn_speed_cap)/turn_speed_cap*g_vehicle_speed_blend+(1-g_vehicle_speed_blend));
            amount*=PAL_SPEED(DEG_PER_SEC(1));
            hover->heading=FastAddRotations(hover->heading,g_vehicle_turn_rate_l30*amount);
        }
        {
            float steer_radians=in.x*DEG(1);
            float target_lean=g_vehicle_lean_scale*steer_radians;
            target_lean*=g_vehicle_lean_blend*in.y+(1-g_vehicle_lean_blend);
            hover->lean+=(target_lean-obj->rotation.f[0])*g_vehicle_lean_rate;
        }
        frame.dir.f[0]=FastCos(hover->heading);
        frame.dir.f[1]=FastSin(hover->heading);
        frame.dir.f[2]=0;
        if(in.y<0)in.y*=g_vehicle_reverse_scale;
        steer_sign=1.0f;
        if(in.y<0) steer_sign=-1.0f;
        {
            float steer_magnitude=math_fabs(in.x), speed_falloff=IntegerPower(2,(max_speed-speed)/max_speed);
            float amount=in.y+g_vehicle_steer_scale*steer_magnitude*steer_sign;
            amount*=PAL_ACCEL(PER_SEC_SQ(1));
            amount*=g_vehicle_amount_scale;
            thrust=amount*speed_falloff;
        }
        FastVecAdd(&frame.old,&obj->position,hover);
        ground_height=coll_probe_ground_height_below(&frame.old,0,0.5f);
        hover->velocity.f[2]-=g_vehicle_gravity_l30*PAL_ACCEL(PER_SEC_SQ(1));
        if(ground_height!=0) {
            hover_z=ground_height+g_vehicle_hover_height;
            if(hover_z<frame.old.f[2]) {
                hover->pitch=FastAddRotations(hover->pitch,fast_subtract_rotations(in.z,hover->pitch)*g_vehicle_pitch_rate_idle);
                goto physics;
            } else if(frame.old.f[2]+0.1f<ground_height) {
                frame.old.f[2]=ground_height;
                FastVecScale(hover,hover,g_vehicle_air_friction);
            } else {
                hover->velocity.f[2]+=((hover_z-frame.old.f[2])*g_vehicle_hover_spring_l30-hover->velocity.f[2])*g_vehicle_hover_spring_l30;
            }
            part_spawn_spark_effect_pal(&g_collision_hit_l30.point,obj->basis,speed*0.9f);
            if(in.w>0) {
                float brake_factor=1-g_vehicle_drag_coeff*in.w;
                hover->velocity.f[0]*=brake_factor;
                hover->velocity.f[1]*=brake_factor;
            }
            {
                Vec4 *forward_axis=frame.matrix, *side_axis, *ground_up=&frame.matrix[2];
                vec_scale_to_length(ground_up,&g_collision_hit_l30.normal,1.0f);
                side_axis=&frame.matrix[1];
                FastVecCross(side_axis,obj->basis,ground_up);
                FastVecCross(forward_axis,side_axis,ground_up);
            }
            qzero_nc(&frame.matrix[3]);
            mat_get_euler_angles(frame.matrix,&frame.pos);
            hover->pitch=FastAddRotations(hover->pitch,fast_subtract_rotations(FastAddRotations(-frame.pos.f[1],in.z),hover->pitch)*g_vehicle_pitch_rate_moving);
            FastVecScale(hover,hover,g_vehicle_velocity_damping_l30);
            matrix_from_basis_rows(frame.scratch.inverse,obj->basis);
            transform_vector(hover,hover,frame.scratch.inverse);
            hover->velocity.f[1]*=g_vehicle_vertical_damping_l30;
            matrix_mul_vec3(hover,hover,obj->basis);
            vec_scale_to_length(&frame.accel,obj->basis,thrust);
            FastVecAdd(hover,hover,&frame.accel);
        }
physics:
        make_hit_descriptor(frame.matrix,obj,0x10000,hover,g_vehicle_hit_damage);
        qcopy_nc(&obj->position,&frame.old);
        moby_transform_joint_to_world(obj,0,&frame.matrix[3]);
        frame.matrix[3].f[2]+=g_vehicle_probe_radius_l30;
        FastVecSub(&frame.pos,&obj->position,&frame.matrix[3]);
        if(coll_test_point(&frame.matrix[3],0,obj,g_vehicle_probe_radius_l30) && g_collision_hit_l30.moby!=g_hero.moby) {
            FastVecAdd(&obj->position,&g_collision_hit_l30.pushed,&frame.pos);
            FastVecCross(&frame.scratch.contact.normal,&g_collision_hit_l30.normal,hover);
            FastVecCross(&frame.scratch.contact.delta,&frame.scratch.contact.normal,&g_collision_hit_l30.normal);
            vec_scale_to_length(&frame.scratch.contact.delta,&frame.scratch.contact.delta,1.0f);
            vec_scale_to_length(hover,&frame.scratch.contact.delta,FastVecDot(hover,&frame.scratch.contact.delta));
            FastVecScale(hover,hover,g_vehicle_ground_friction);
            part_spawn_spark_effect_pal(&g_collision_hit_l30.point,obj->basis,0.0f);
        }
        speed = FastVecLength(hover);
        if(g_vehicle_min_speed_l30*(0.020000001f)<speed) {
            frame.matrix[3].f[2]+=g_vehicle_ground_offset_l30;
            coll_process_hit(&frame.matrix[3],0,obj,frame.matrix,g_vehicle_probe_radius_l30);
            moby_transform_joint_to_world(obj,3,&frame.scratch.contact.delta);
            coll_process_hit(&frame.scratch.contact.delta,0,obj,frame.matrix,g_vehicle_contact_damage);
        }
        if(!in.active && *(char **)((u8 *)(&g_hero.ship_moby))==obj && (g_pad_state.pressed&PAD_TRIANGLE))obj->state=4;
        break;
    case 4:
        obj->flags=(int)obj->mclass->collision;
        g_hero.moby->ray_collision=0;
        hero_set_move_state_l00_pal(HERO_STATE_IDLE,1);
        g_hero.ship_moby=0;
        obj->state=1;
        break;
    case 5:
        obj->flags=(int)obj->mclass->collision;
        g_hero.moby->ray_collision=0;
        hero_set_move_state_l00_pal(HERO_STATE_IDLE,1);
        moby_transform_joint_to_world(obj,0,&frame.dir);
        SpawnExplosionEffects_pal(obj,hover,&frame.dir,0.0f,0.0f,10,3,16,4.0f,2.0f,9.0f,1.0f,-1,15.0f,1,1,-1,0,0x810001);
        DeleteMoby(obj);
        return;
    case 2:
    case 6:
        break;
    }
    hover->base_height=obj->position.f[2];
    hover->phase=FastAddRotations(hover->phase,g_vehicle_bob_speed*PAL_SPEED(DEG_PER_SEC(1)));
    hover->bob=FastSin(hover->phase)*g_vehicle_bob_amplitude_l30;
    obj->position.f[2]+=hover->bob;
    moby_wobble(obj,&hover->tilt_x,&hover->tilt_y,g_vehicle_tilt_x_degrees*DEG(1),g_vehicle_tilt_y_rate*PAL_SPEED(DEG_PER_SEC(1)),g_vehicle_tilt_z_rate*PAL_SPEED(DEG_PER_SEC(1)));
    obj->rotation.f[2]=hover->heading;
    obj->rotation.f[0]=FastAddRotations(obj->rotation.f[0],hover->lean);
    obj->rotation.f[1]=FastAddRotations(obj->rotation.f[1],hover->pitch);
    if(obj->state==3) {
        moby_transform_joint_to_world(obj,1,g_hero.motion.pos);
        qcopy_nc(g_hero.motion.rot,&obj->rotation);
        gfx_add_draw_callback_first(hud_draw_vehicle_gauges_pal,obj);
    }
    obj->flags=(int)obj->mclass->collision;
    if(obj->interaction && fast_vec_dist(&obj->position,(char *)g_camera_l30.pos)<64.0f) {
        moby_update_ground_check(obj);
        obj->touch_timer=60;
    }
}
