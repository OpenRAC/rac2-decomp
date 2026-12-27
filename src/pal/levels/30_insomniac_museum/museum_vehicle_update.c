#include "names.h"
/* Museum vehicle update: collision damage, activation, driving and respawn.
 * MuseumVehicleUpdate_pal, the PAL copy of MuseumVehicleUpdate: the same C, where the hit timer,
 * the throttle steps, the speed threshold, the turn rate and the respawn delay are scaled to
 * 50 Hz and the activation prompt id becomes 0x12EA. */
#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"
#include "structs/pad.h"

extern int TryClaimNotice(int owner, int text_id, int style);
extern int flag_set_first_pending(struct Moby *moby);
typedef struct { char pad[10]; unsigned short offset; char pad2[4]; } PaletteRow;
extern PadState g_pad_state;
extern int g_current_game_mode_l30 __attribute__((sda));
extern int g_vehicle_hit_timer_reset __attribute__((sda));
extern float g_vehicle_damage_scale __attribute__((sda));
extern float g_vehicle_max_health __attribute__((sda));
extern float g_vehicle_near_distance __attribute__((sda));
extern float g_vehicle_bob_amplitude_2_l30 __attribute__((sda));
extern float g_vehicle_scale_factor __attribute__((sda));
extern float g_vehicle_roll_rate __attribute__((sda));
extern float g_vehicle_yaw_rate __attribute__((sda));
extern float g_vehicle_pitch_rate __attribute__((sda));
extern float g_vehicle_throttle_decay __attribute__((sda));
extern float g_vehicle_throttle_gain __attribute__((sda));
extern float g_vehicle_hero_height_offset __attribute__((sda));
extern int g_effect_texture_offset __attribute__((sda));
extern int g_gauge_palette_loaded __attribute__((sda));
extern int g_vehicle_animation_id __attribute__((sda));
extern int g_vehicle_prev_animation_id __attribute__((sda));
extern char *g_vehicle_joint_index __attribute__((sda));
extern char *g_gauge_palette_ptr __attribute__((sda));
extern char *g_effect_texture_data_l30;
extern void DrawMuseumStatusGauge(char *);
extern unsigned short g_palette_row_table[][8];
extern char g_palette_copy[], g_camera_eye_l30[];
extern void gfx_start_color_fade_pal(char *,void *), gfx_update_color_fade_pal(char *,void *);
extern int hero_set_move_state_l00_pal(int,int);
extern void UpdateHoverVehicleMotion_pal(char *,int), set_hero_animation_pal(int,int,float), moby_mark_in_range(char *);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern void *memcpy(void *,const void *,unsigned int);
typedef struct {
 float velocity[4]; char pad10[16]; float pitch,yaw,roll,pad2C;
 float spawn[4]; char pad40[8]; float phase, bob, yaw_rate, pitch_rate, height, pad5C, health;
 int class_index; union { float throttle; int bits; } power;
 char pad6C[2]; unsigned char hit_timer; char pad6F[0x80-0x6F];
 unsigned char flash[16]; char *last_hit; int flags, alpha, count;
} VehicleVars;
/* dead-test helper allowed by owner ruling (master precedent).
 * As in label_y, the dead test preserves a block until reload; flow2 removes it.
 * The returned health is always the level's initial vehicle health. */
static __inline__ float initial_health(void)
{
    float health;
    if (g_current_game_mode_l30)
        health = 1.0f;
    health = g_vehicle_max_health;
    return health;
}

void MuseumVehicleUpdate_pal(Moby *obj) {
    VehicleVars *vars; char *hit;

    char activate;
    float deg_per_sec_to_rad_per_frame, bob_step, tilt_amplitude, tilt_x_rate, tilt_y_rate, bob;
    unsigned int explosion_pos[4] __attribute__((aligned(16)));
    vars=obj->pvars;
    if (obj->state) {
        obj->position[2]=vars->height;
        hit=moby_get_hit(obj,1,0);
        if (hit && *(char **)((char *)hit+0x20) && ((Moby *)*(char **)((char *)hit+0x20))->oclass!=MOBY_CLASS_MUSEUM_VEHICLE && ((Moby *)*(char **)((char *)hit+0x20))->oclass!=0x942) {
            if (((Moby *)*(char **)((char *)hit+0x20))->oclass!=MOBY_CLASS_MUTANT_SANDFLY && (*(char **)((char *)hit+0x20)!=vars->last_hit || !vars->hit_timer)) {
                *(unsigned char *)((char *)vars+0x87)=0xD2;*(unsigned char *)((char *)vars+0x88)=0xD2;*(unsigned char *)((char *)vars+0x89)=0xD2;
                gfx_start_color_fade_pal(obj,&vars->flash);
                vars->health-=*(float *)((char *)hit+0x2C);
                g_hero.ship_hp=vars->health;
                if (vars->health<=0.0f) obj->state=5;
                vars->last_hit=*(char **)((char *)hit+0x20);
                vars->hit_timer=PAL_FRAMES(g_vehicle_hit_timer_reset);
            }
        }
        obj->hit_slot=0xFF;
    } else vars->height=obj->position[2];
    gfx_update_color_fade_pal(obj,&vars->flash);

    obj->scale=*(float *)((char *)(obj->pclass)+0x24)*g_vehicle_damage_scale;
    if (g_hero.ship_moby==obj) g_hero.ship_hp_percent=(int)(g_hero.ship_hp/g_vehicle_max_health*200.0f);
    activate=0;
    switch (obj->state) {
    case 0: {
        char *class_palette; int copied;
        class_palette=g_effect_texture_data_l30+((PaletteRow *)((vars->class_index+g_effect_texture_offset)*16+(char *)g_palette_row_table))->offset*16;
        g_gauge_palette_ptr=class_palette;copied=g_gauge_palette_loaded;
        vars->alpha=255; vars->flags=0;
        if (!copied) memcpy(g_palette_copy,class_palette,0x400);
        g_gauge_palette_loaded=1;
        qcopy(&vars->spawn,obj->position); qzero_nc(vars);
        g_hero.ship_hp_max=g_hero.ship_hp=vars->health=initial_health();
        obj->state=1;
        vars->power.bits=0;vars->count=0;
        break; }
    case 1:
        if (vec_length_xy(vars)>PAL_SPEED(PER_SEC_SQ(15))) UpdateHoverVehicleMotion_pal(obj,0);
        if (g_hero.state.current==HERO_STATE_VISIBOMB || g_hero.state.current==HERO_STATE_HURT || g_hero.state.current==HERO_STATE_DYING || g_hero.state.current==HERO_STATE_STAND_STILL ||
            g_hero.state.control_mode==HERO_MODE_FALL || g_hero.state.control_mode==HERO_MODE_JUMP || g_hero.state.control_mode==HERO_MODE_LEDGE || g_hero.state.control_mode>=13 ||
            g_hero.state.control_mode==HERO_MODE_HURT || g_hero.state.control_mode==HERO_MODE_PUSHBACK || g_hero.state.control_mode==HERO_MODE_SLIDE || g_hero.state.control_mode==HERO_MODE_GLIDE || g_hero.state.current==HERO_STATE_APPROACH_TARGET_POSE ||
            g_hero.health.hp<=0 || g_current_game_mode_l30 || !g_hero.grounded_frames) break;
        if (g_hero.ground_moby && (g_hero.ground_moby->oclass==MOBY_CLASS_TELEPORTER_3 || g_hero.ground_moby->oclass==MOBY_CLASS_TELEPORTER)) break;
        if (moby_bounds_distance(obj,g_hero.moby)<g_vehicle_near_distance && g_hero.state.current!=HERO_STATE_RIDE) {
            int claimed=TryClaimNotice(7,0x12ea,1)!=0;
            if (g_pad_state.pressed&PAD_TRIANGLE) activate=claimed;
        }
        if (activate) {
            hero_set_move_state_l00_pal(HERO_STATE_RIDE,0);set_hero_animation_pal(g_vehicle_animation_id,0,15.0f);
            qcopy(((unsigned int *)g_hero.motion.rot),obj->rot);qcopy(((unsigned int *)g_hero.motion.pos),obj->position);
            g_hero.ship_moby=obj;obj->state=3;obj->collision=0;g_hero.moby->ray_collision=-1;
        }
        break;
    case 3:
        if (g_pad_state.held&PAD_L1) {
            vars->power.throttle-=g_vehicle_throttle_decay*1.2f;
            if (!math_random_int_below(9) || (g_pad_state.pressed&PAD_L1)) moby_mark_in_range(obj);
        } else vars->power.throttle+=g_vehicle_throttle_gain*1.2f;
        if (g_vehicle_prev_animation_id!=g_vehicle_animation_id && g_vehicle_animation_id!=-1) set_hero_animation_pal(g_vehicle_animation_id,0,15.0f);
        UpdateHoverVehicleMotion_pal(obj,1);
        if (vars->power.throttle>1.0f) vars->power.throttle=1.0f; else if (vars->power.throttle<0.0f) vars->power.throttle=0.0f;
        if (g_hero.ship_moby==obj) {
            if (g_pad_state.pressed&PAD_TRIANGLE) moby_set_state(obj,4,-1);
            qcopy(((unsigned int *)g_hero.motion.near_ground_point),((unsigned int *)g_hero.motion.body_center));
        }
        break;
    case 4:
        if (flag_set_first_pending(obj)) {
            g_hero.stick_x=0;g_hero.stick_y=-1.0f;hero_set_move_state_l00_pal(HERO_STATE_HIGH_JUMP,1);
            g_hero.ship_moby=0;g_hero.ship_class=-1;
        }
        obj->collision=0;g_hero.moby->ray_collision=0;UpdateHoverVehicleMotion_pal(obj,0);
        { unsigned int timer=obj->state_time; unsigned int old=timer++; obj->state_time=timer;
        if (old>=26) {obj->collision=*(int *)((char *)(obj->pclass)+0x10);obj->state=1;} }
        break;
    case 6: break;
    case 5:
        obj->collision=*(int *)((char *)(obj->pclass)+0x10);g_hero.moby->ray_collision=0;
        hero_set_move_state_l00_pal(HERO_STATE_IDLE,1);moby_transform_joint_to_world(obj,0,explosion_pos);
        SpawnExplosionEffects_pal(obj,vars,explosion_pos,0.0f,0.0f,10,3,16,4.0f,2.0f,9.0f,1.0f,-1,15.0f,1,1,-1,0,0x810001);
        qcopy(obj->position,&vars->spawn);g_hero.ship_class=-1;g_hero.ship_moby=0;obj->state=0;
        break;
    }
    bob_step=vars->power.throttle;
    deg_per_sec_to_rad_per_frame=PAL_SPEED(DEG_PER_SEC(1));
    bob_step=g_vehicle_scale_factor*(bob_step*deg_per_sec_to_rad_per_frame);
    vars->height=obj->position[2];
    vars->phase=FastAddRotations(vars->phase,bob_step);
    bob=FastSin(vars->phase)*g_vehicle_bob_amplitude_2_l30*vars->power.throttle;
    tilt_amplitude=g_vehicle_roll_rate; tilt_x_rate=g_vehicle_yaw_rate; tilt_y_rate=g_vehicle_pitch_rate;
    vars->bob=bob;
    obj->position[2]+=vars->bob*vars->power.throttle;
    moby_wobble(obj,&vars->yaw_rate,&vars->pitch_rate,tilt_amplitude*DEG(1),tilt_x_rate*(vars->power.throttle*deg_per_sec_to_rad_per_frame),tilt_y_rate*(vars->power.throttle*deg_per_sec_to_rad_per_frame));
    obj->rot[2]=vars->roll;obj->rot[0]=FastAddRotations(obj->rot[0],vars->pitch);obj->rot[1]=FastAddRotations(obj->rot[1],vars->yaw);
    if (obj->state==3) {moby_transform_joint_to_world(obj,(int)g_vehicle_joint_index,((unsigned int *)g_hero.motion.pos));{g_hero.motion.pos[2]+=g_vehicle_hero_height_offset;}qcopy(((unsigned int *)g_hero.motion.rot),obj->rot);
        gfx_add_draw_callback_third(DrawMuseumStatusGauge,obj);
    }
    if (obj->in_view && fast_vec_dist(obj->position,g_camera_eye_l30)<64.0f) {moby_update_ground_check(obj);obj->shadow_range=60;}
}
