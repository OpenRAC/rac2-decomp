#include "names.h"
/* func_L30_003B3F70 updates a rideable hover moby: the prompt and boarding, turning, leaning,
 * thrust, ground height and collision, then the bobbing that runs in every state.
 * It needs -G8 for its small data, -ffast-math for min.s, and -g for the line label before
 * the first div.s, whose nop pair therefore depends on which statements share a source line. */
#include "common.h"
typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
#define F(p,o) (*(float *)((char *)(p)+(o)))
#define I(p,o) (*(int *)((char *)(p)+(o)))
#define P(p,o) (*(char **)((char *)(p)+(o)))
extern float g_vehicle_lean_rate __attribute__((sda));
extern float g_vehicle_drag_coeff __attribute__((sda));
extern float g_vehicle_ground_friction __attribute__((sda));
extern float g_vehicle_l30_speed_limit __attribute__((sda));
extern float g_vehicle_lean_scale __attribute__((sda));
extern float g_vehicle_l30_turn_rate __attribute__((sda));
extern float g_vehicle_tilt_y_rate __attribute__((sda));
extern float g_vehicle_l30_hover_spring __attribute__((sda));
extern float g_vehicle_l30_bob_amplitude __attribute__((sda));
extern float g_vehicle_pitch_rate_idle __attribute__((sda));
extern float g_vehicle_air_friction __attribute__((sda));
extern float g_vehicle_steer_scale __attribute__((sda));
extern float g_vehicle_l30_max_speed __attribute__((sda));
extern float g_vehicle_l30_min_speed __attribute__((sda));
extern float g_vehicle_amount_scale __attribute__((sda));
extern float g_vehicle_pitch_rate_moving __attribute__((sda));
extern float g_vehicle_speed_blend __attribute__((sda));
extern float g_vehicle_l30_vertical_damping __attribute__((sda));
extern float g_vehicle_bob_speed __attribute__((sda));
extern float g_vehicle_l30_probe_radius __attribute__((sda));
extern float g_vehicle_l30_ground_offset __attribute__((sda));
extern float g_vehicle_input_z_scale __attribute__((sda));
extern float g_vehicle_l30_gravity __attribute__((sda));
extern float g_vehicle_hover_height __attribute__((sda));
extern float g_vehicle_contact_damage __attribute__((sda));
extern float g_vehicle_tilt_x_degrees __attribute__((sda));
extern float g_vehicle_hit_damage __attribute__((sda));
extern float g_vehicle_radius_scale __attribute__((sda));
extern float g_vehicle_lean_blend __attribute__((sda));
extern float g_vehicle_start_health __attribute__((sda));
extern float g_vehicle_l30_velocity_damping __attribute__((sda));
extern float g_vehicle_tilt_z_rate __attribute__((sda));
extern float g_vehicle_pickup_distance __attribute__((sda));
extern float g_vehicle_reverse_scale __attribute__((sda));
extern int g_vehicle_idle_anim __attribute__((sda));
extern int g_vehicle_current_anim __attribute__((sda));
extern char * part_find_owned_effect_slot(void *,int,int);
extern float func_002A0558(void *,void *);
extern int TryClaimNotice(int,int,int);
extern s32 hero_l00_set_move_state(int,int);
extern void set_hero_animation(int,int,float);
extern float FastVecLength(void *);
extern float FastAddRotations(float,float);
extern float math_fast_sin_or_cos_a(float);
extern float math_fast_sin_or_cos_b(float);
extern float math_fabs(float);
extern float IntegerPower(int,float);
extern void FastVecAdd(void *,void *,void *);
extern float coll_probe_ground_height_below(void *,int,float);
extern float fast_subtract_rotations(float,float);
extern void FastVecScale(void *,void *,float);
extern void part_spawn_spark_effect(void *,void *,float);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecCross(void *,void *,void *);
extern void mat_get_euler_angles(void *,void *);
extern void matrix_from_basis_rows(void *,void *);
extern void transform_vector(void *,void *,void *);
extern void matrix_mul_vec3(void *,void *,void *);
extern void make_hit_descriptor(void *,void *,int,void *,float);
extern void moby_transform_joint_to_world(void *,int,void *);
extern void FastVecSub(void *,void *,void *);
extern int coll_test_point(void *,int,void *,float);
extern float FastVecDot(void *,void *);
extern int coll_process_hit(void *,int,void *,void *,float);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern void moby_mark_spawned(void *);
extern void moby_scale_owner_words_by_angles(void *,void *,void *,float,float,float);
extern void gfx_add_draw_callback_first(void (*)(char *),void *);
extern float fast_vec_dist(void *,void *);
extern void moby_update_ground_check(void *);
extern void hover_read_inputs_basic(float *,float *,float *,float *);
extern void hud_draw_vehicle_gauges(char *);
typedef struct {
    char pad00[0x80]; Vec position, rotation;
    char padA0[0x1830-0xA0]; void *vehicle;
    char pad1834[0x2290-0x1834]; char *moby; int mode;
} Hero;
typedef struct { char pad[0x18]; char *hit; int count; Vec vector, point, normal; } Collision;
extern Hero g_hero_state NOT_SDA;
extern Collision g_collision_l30_result NOT_SDA;
extern char g_held_object_ptr[] NOT_SDA;
extern int g_pad_held_flags NOT_SDA;
extern char g_camera_l30_position[] NOT_SDA;

typedef struct { char pad[0x10]; int flags; char pad14[0x10]; float radius; } MobyClass;
typedef struct {
    Vec velocity, other;
    float lean, pitch, heading;
    float gap2C[3];
    float phase, bob, tiltX, tiltY, baseHeight, throttle, health;
} HoverState;
typedef struct {
    char pad00[0x10]; Vec position;
    u8 state; char pad21[3]; MobyClass *mclass;
    char pad28[4]; float radius;
    u8 pad30, interaction; char pad32[0x68-0x32];
    HoverState *data; char pad6C[3]; u8 touchTimer;
    char pad70[0x98-0x70]; int flags;
    char pad9C[0xA8-0x9C]; u8 damageFlag;
    char padA9[0xC0-0xA9]; Vec basis[3]; Vec rotation;
} HoverMoby;
/* Per-frame update of a rideable hover vehicle: takes damage, offers the boarding prompt, drives
   it while ridden, keeps it above the ground with collision, handles leaving and exploding, then
   applies the hover bobbing. */
void UpdateHoverVehicleMoby(HoverMoby *moby) {
    struct {
        Vec dir, accel, old;
        Vec matrix[4];
        Vec pos;
        union { Vec inverse[4]; struct { Vec delta, normal; } contact; } scratch;
    } frame;
    struct { float x,y,z,w; int active; } input;
    float turn_speed_cap, speed, max_speed, steer_sign, thrust, ground_height, hover_z;
    HoverState *hover=moby->data;
    char *hit_slot;
    if (moby->state) {
        moby->position.f[2]=hover->baseHeight;
        hit_slot=part_find_owned_effect_slot(moby,0x30001,0);
        if (hit_slot && P(hit_slot,0x20) && *(short *)(P(hit_slot,0x20)+0xAA)!=0x853 /* moby class 2131 */) {
            hover->health-=F(hit_slot,0x2c);
            if(hover->health<=0) moby->state=5;
        }
        moby->damageFlag=255;
    } else {
        hover->baseHeight=moby->position.f[2];
    }
    {
        MobyClass *moby_class=moby->mclass;
        input.active=0;
        moby->radius=moby_class->radius*g_vehicle_radius_scale;
    }
    /* States: 0 set up, 1 idle, 3 ridden, 4 player leaving, 5 exploding. */
    switch(moby->state) {
    case 0:
        qzero(hover);
        hover->health=g_vehicle_start_health;
        moby->state=1;
        break;
    case 1:
        if(func_002A0558(moby,g_hero_state.moby)<g_vehicle_pickup_distance && g_hero_state.mode!=0x31) {
            int claimed = TryClaimNotice(7,0x2798,1)!=0;
            if(g_pad_held_flags&16) input.active=claimed;
        }
        if(input.active) {
            hero_l00_set_move_state(0x31,0);
            set_hero_animation(g_vehicle_idle_anim,0,15.0f);
            qcopy_nc(&g_hero_state.rotation,&moby->rotation);
            qcopy_nc(&g_hero_state.position,&moby->position);
            g_hero_state.vehicle=moby;
            moby->state=3;
            I(g_hero_state.moby,0x9c)=-1;
        }
        /* fall through */
    case 3:
        moby->flags=0;
        input.w=input.z=input.y=input.x=0.0f;
        if(moby->state==3) {
            if(g_vehicle_current_anim!=g_vehicle_idle_anim)set_hero_animation(g_vehicle_idle_anim,0,15.0f);
            hover_read_inputs_basic(&input.x,&input.y,&input.z,&input.w);
        }
        hover->throttle=input.y;
        input.z*=0.01745329424738884f;
        input.z*=g_vehicle_input_z_scale;
        speed=FastVecLength(hover);
        max_speed=g_vehicle_l30_max_speed*(1.0f/60.0f);
        turn_speed_cap=g_vehicle_l30_speed_limit*(1.0f/60.0f);
        {
            float amount=input.x*((speed<turn_speed_cap?speed:turn_speed_cap)/turn_speed_cap*g_vehicle_speed_blend+(1-g_vehicle_speed_blend));
            amount*=0.0002908882452175021f;
            hover->heading=FastAddRotations(hover->heading,g_vehicle_l30_turn_rate*amount);
        }
        {
            float steer_radians=input.x*0.01745329424738884f;
            float target_lean=g_vehicle_lean_scale*steer_radians;
            target_lean*=g_vehicle_lean_blend*input.y+(1-g_vehicle_lean_blend);
            hover->lean+=(target_lean-moby->rotation.f[0])*g_vehicle_lean_rate;
        }
        frame.dir.f[0]=math_fast_sin_or_cos_a(hover->heading);
        frame.dir.f[1]=math_fast_sin_or_cos_b(hover->heading);
        frame.dir.f[2]=0;
        if(input.y<0)input.y*=g_vehicle_reverse_scale;
        steer_sign=1.0f;
        if(input.y<0) steer_sign=-1.0f;
        {
            float steer_magnitude=math_fabs(input.x), speed_falloff=IntegerPower(2,(max_speed-speed)/max_speed);
            float amount=input.y+g_vehicle_steer_scale*steer_magnitude*steer_sign;
            amount*=0.00027777778450399637f;
            amount*=g_vehicle_amount_scale;
            thrust=amount*speed_falloff;
        }
        FastVecAdd(&frame.old,&moby->position,hover);
        ground_height=coll_probe_ground_height_below(&frame.old,0,0.5f);
        hover->velocity.f[2]-=g_vehicle_l30_gravity*0.00027777778450399637f;
        if(ground_height!=0) {
            hover_z=ground_height+g_vehicle_hover_height;
            if(hover_z<frame.old.f[2]) {
                hover->pitch=FastAddRotations(hover->pitch,fast_subtract_rotations(input.z,hover->pitch)*g_vehicle_pitch_rate_idle);
                goto physics;
            } else if(frame.old.f[2]+0.1f<ground_height) {
                frame.old.f[2]=ground_height;
                FastVecScale(hover,hover,g_vehicle_air_friction);
            } else {
                hover->velocity.f[2]+=((hover_z-frame.old.f[2])*g_vehicle_l30_hover_spring-hover->velocity.f[2])*g_vehicle_l30_hover_spring;
            }
            part_spawn_spark_effect(&g_collision_l30_result.vector,moby->basis,speed*0.9f);
            if(input.w>0) {
                float brake_factor=1-g_vehicle_drag_coeff*input.w;
                hover->velocity.f[0]*=brake_factor;
                hover->velocity.f[1]*=brake_factor;
            }
            {
                Vec *forward_axis=&frame.matrix[0], *side_axis, *ground_up=&frame.matrix[2];
                vec_scale_to_length(ground_up,&g_collision_l30_result.normal,1.0f);
                side_axis=&frame.matrix[1];
                FastVecCross(side_axis,moby->basis,ground_up);
                FastVecCross(forward_axis,side_axis,ground_up);
            }
            qzero_nc(&frame.matrix[3]);
            mat_get_euler_angles(&frame.matrix[0],&frame.pos);
            hover->pitch=FastAddRotations(hover->pitch,fast_subtract_rotations(FastAddRotations(-frame.pos.f[1],input.z),hover->pitch)*g_vehicle_pitch_rate_moving);
            FastVecScale(hover,hover,g_vehicle_l30_velocity_damping);
            matrix_from_basis_rows(frame.scratch.inverse,moby->basis);
            transform_vector(hover,hover,frame.scratch.inverse);
            hover->velocity.f[1]*=g_vehicle_l30_vertical_damping;
            matrix_mul_vec3(hover,hover,moby->basis);
            vec_scale_to_length(&frame.accel,moby->basis,thrust);
            FastVecAdd(hover,hover,&frame.accel);
        }
physics:
        make_hit_descriptor(&frame.matrix[0],moby,0x10000,hover,g_vehicle_hit_damage);
        qcopy_nc(&moby->position,&frame.old);
        moby_transform_joint_to_world(moby,0,&frame.matrix[3]);
        frame.matrix[3].f[2]+=g_vehicle_l30_probe_radius;
        FastVecSub(&frame.pos,&moby->position,&frame.matrix[3]);
        if(coll_test_point(&frame.matrix[3],0,moby,g_vehicle_l30_probe_radius) && g_collision_l30_result.hit!=g_hero_state.moby) {
            FastVecAdd(&moby->position,&g_collision_l30_result.point,&frame.pos);
            FastVecCross(&frame.scratch.contact.normal,&g_collision_l30_result.normal,hover);
            FastVecCross(&frame.scratch.contact.delta,&frame.scratch.contact.normal,&g_collision_l30_result.normal);
            vec_scale_to_length(&frame.scratch.contact.delta,&frame.scratch.contact.delta,1.0f);
            vec_scale_to_length(hover,&frame.scratch.contact.delta,FastVecDot(hover,&frame.scratch.contact.delta));
            FastVecScale(hover,hover,g_vehicle_ground_friction);
            part_spawn_spark_effect(&g_collision_l30_result.vector,moby->basis,0.0f);
        }
        speed = FastVecLength(hover);
        if(g_vehicle_l30_min_speed*(1.0f/60.0f)<speed) {
            frame.matrix[3].f[2]+=g_vehicle_l30_ground_offset;
            coll_process_hit(&frame.matrix[3],0,moby,&frame.matrix[0],g_vehicle_l30_probe_radius);
            moby_transform_joint_to_world(moby,3,&frame.scratch.contact.delta);
            coll_process_hit(&frame.scratch.contact.delta,0,moby,&frame.matrix[0],g_vehicle_contact_damage);
        }
        if(!input.active && P(g_held_object_ptr,0)==moby && (g_pad_held_flags&16))moby->state=4;
        break;
    case 4:
        moby->flags=moby->mclass->flags;
        I(g_hero_state.moby,0x9c)=0;
        hero_l00_set_move_state(0,1);
        g_hero_state.vehicle=0;
        moby->state=1;
        break;
    case 5:
        moby->flags=moby->mclass->flags;
        I(g_hero_state.moby,0x9c)=0;
        hero_l00_set_move_state(0,1);
        moby_transform_joint_to_world(moby,0,&frame.dir);
        SpawnExplosionEffects(moby,hover,&frame.dir,0.0f,0.0f,10,3,16,4.0f,2.0f,9.0f,1.0f,-1,15.0f,1,1,-1,0,0x810001);
        moby_mark_spawned(moby);
        return;
    case 2:
    case 6:
        break;
    }
    hover->baseHeight=moby->position.f[2];
    hover->phase=FastAddRotations(hover->phase,g_vehicle_bob_speed*0.0002908882452175021f);
    hover->bob=math_fast_sin_or_cos_b(hover->phase)*g_vehicle_l30_bob_amplitude;
    moby->position.f[2]+=hover->bob;
    moby_scale_owner_words_by_angles(moby,&hover->tiltX,&hover->tiltY,g_vehicle_tilt_x_degrees*0.01745329424738884f,g_vehicle_tilt_y_rate*0.0002908882452175021f,g_vehicle_tilt_z_rate*0.0002908882452175021f);
    moby->rotation.f[2]=hover->heading;
    moby->rotation.f[0]=FastAddRotations(moby->rotation.f[0],hover->lean);
    moby->rotation.f[1]=FastAddRotations(moby->rotation.f[1],hover->pitch);
    if(moby->state==3) {
        moby_transform_joint_to_world(moby,1,&g_hero_state.position);
        qcopy_nc(&g_hero_state.rotation,&moby->rotation);
        gfx_add_draw_callback_first(hud_draw_vehicle_gauges,moby);
    }
    moby->flags=moby->mclass->flags;
    if(moby->interaction && fast_vec_dist(&moby->position,g_camera_l30_position)<64.0f) {
        moby_update_ground_check(moby);
        moby->touchTimer=60;
    }
}
