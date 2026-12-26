/* Museum vehicle update: collision damage, activation, driving and respawn. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#define F(p,o) (*(float *)((char *)(p)+(o)))
#define I(p,o) (*(int *)((char *)(p)+(o)))
#define P(p,o) (*(char **)((char *)(p)+(o)))
#define B(p,o) (*(unsigned char *)((char *)(p)+(o)))
#define H(p,o) (*(unsigned short *)((char *)(p)+(o)))
typedef struct { char pad[10]; unsigned short offset; char pad2[4]; } PaletteRow;
extern struct { char pad[0x1A0]; int held, pressed; } g_pad_state;
extern int g_pad_held_flags;
extern int g_museum_effect_mode __attribute__((sda));
extern unsigned char g_vehicle_hit_timer_reset __attribute__((sda));
extern float g_vehicle_damage_scale __attribute__((sda));
extern float g_vehicle_max_health __attribute__((sda));
extern float g_vehicle_near_distance __attribute__((sda));
extern float g_vehicle_l30_bob_amplitude_2 __attribute__((sda));
extern float g_vehicle_scale_factor __attribute__((sda));
extern float g_vehicle_roll_rate __attribute__((sda));
extern float g_vehicle_yaw_rate __attribute__((sda));
extern float g_vehicle_pitch_rate __attribute__((sda));
extern float g_vehicle_throttle_decay __attribute__((sda));
extern float g_vehicle_throttle_gain __attribute__((sda));
extern float g_vehicle_hero_height_offset __attribute__((sda));
extern float g_vehicle_turn_speed __attribute__((sda));
extern int g_effect_texture_offset __attribute__((sda));
extern int g_gauge_palette_loaded __attribute__((sda));
extern int g_vehicle_animation_id __attribute__((sda));
extern int g_vehicle_prev_animation_id __attribute__((sda));
extern char *g_vehicle_joint_index __attribute__((sda));
extern char *g_gauge_palette_ptr __attribute__((sda));
extern char *g_class_palette_data;
extern void DrawMuseumStatusGauge(char *);
extern unsigned short g_palette_row_table[][8];
extern char g_palette_copy[], g_camera_l30_position[];
extern char *moby_get_hit(char *,int,int);
extern void gfx_start_color_fade(char *,void *), gfx_update_color_fade(char *,void *);
extern float vec_length_xy(void *), func_002A0558(char *,char *), FastAddRotations(float,float), FastSin(float), fast_vec_dist(void *,void *);
extern int TryClaimNotice(int,int,int), math_random_int_below(int), flag_set_first_pending(char *);
extern int hero_l00_set_move_state(int,int);
extern void UpdateHoverVehicleMotion(char *,int), set_hero_animation(int,int,float), moby_mark_in_range(char *);
extern void moby_set_state(char *,int,int), moby_update_ground_check(char *), gfx_add_draw_callback_third(void (*)(char *),void *);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern void moby_scale_owner_words_by_angles(char *,void *,void *,float,float,float);
extern void *memcpy(void *,const void *,unsigned int);
typedef struct {
 float velocity[4]; char pad10[16]; float pitch,yaw,roll,pad2C;
 float spawn[4]; char pad40[8]; float phase, bob, yawRate, pitchRate, height, pad5C, health;
 int classIndex; union { float throttle; int bits; } power;
 char pad6C[2]; unsigned char hitTimer; char pad6F[0x80-0x6F];
 unsigned char flash[16]; char *lastHit; int gauge_health, gauge_fill, count;
} VehicleVars;
typedef struct {
 char pad0[0x10]; float position[4]; unsigned char state; char pad21[3];
 char *classData; char pad28[4]; float radius; unsigned char color, visible;
 char pad32[0x68-0x32]; VehicleVars *vars; char pad6C[3]; unsigned char delay;
 char pad70[0x96-0x70]; unsigned short timer; int flags, animation;
 char padA0[8]; unsigned char hitFlag; char padA9[0xF0-0xA9]; float rotation[4];
} MuseumVehicle;
/* dead-test helper allowed by owner ruling (master precedent).
 * As in label_y, the dead test preserves a block until reload; flow2 removes it.
 * The returned health is always the level's initial vehicle health. */
static __inline__ float initial_health(void)
{
    float health;
    if (g_museum_effect_mode)
        health = 1.0f;
    health = g_vehicle_max_health;
    return health;
}

/* Updates the museum hover vehicle (moby class 3887): damage, health, steering, bobbing and its states. */
void MuseumVehicleUpdate(MuseumVehicle *moby) {
    VehicleVars *vars; char *hit_slot;


    char activate;
    float deg_per_sec_to_rad_per_frame, bob_step, tilt_amplitude, tilt_x_rate, tilt_y_rate, bob;
    unsigned int explosion_pos[4] __attribute__((aligned(16)));
    vars=moby->vars;
    if (moby->state) {
        moby->position[2]=vars->height;
        hit_slot=moby_get_hit(moby,1,0);
        if (hit_slot && P(hit_slot,0x20) && *(short *)(P(hit_slot,0x20)+0xAA)!=0xF2F /* moby class 3887 */ && *(short *)(P(hit_slot,0x20)+0xAA)!=0x942 /* moby class 2370 */) {
            if (*(short *)(P(hit_slot,0x20)+0xAA)!=MOBY_CLASS_MUTANT_SANDFLY && (P(hit_slot,0x20)!=vars->lastHit || !vars->hitTimer)) {
                B(vars,0x87)=0xD2;B(vars,0x88)=0xD2;B(vars,0x89)=0xD2;
                gfx_start_color_fade(moby,&vars->flash);
                vars->health-=F(hit_slot,0x2C);
                g_hero.ship_hp=vars->health;
                if (vars->health<=0.0f) moby->state=5;
                vars->lastHit=P(hit_slot,0x20);
                vars->hitTimer=g_vehicle_hit_timer_reset;
            }
        }
        moby->hitFlag=0xFF;
    } else vars->height=moby->position[2];
    gfx_update_color_fade(moby,&vars->flash);

    moby->radius=F(moby->classData,0x24)*g_vehicle_damage_scale;
    if (g_hero.ship_moby==moby) g_hero.ship_hp_percent=(int)(g_hero.ship_hp/g_vehicle_max_health*200.0f);
    activate=0;
    /* States: 0 set up, 1 parked, 3 ridden, 4 player leaving, 5 destroyed (respawns at the saved
       spot). */
    switch (moby->state) {
    case 0: {
        char *class_palette; int palette_loaded;
        class_palette=g_class_palette_data+((PaletteRow *)((vars->classIndex+g_effect_texture_offset)*16+(char *)g_palette_row_table))->offset*16;
        g_gauge_palette_ptr=class_palette;palette_loaded=g_gauge_palette_loaded;
        vars->gauge_fill=255; vars->gauge_health=0;
        if (!palette_loaded) memcpy(g_palette_copy,class_palette,0x400);
        g_gauge_palette_loaded=1;
        qcopy(&vars->spawn,moby->position); qzero_nc(vars);
        g_hero.ship_hp_max=g_hero.ship_hp=vars->health=initial_health();
        moby->state=1;
        vars->power.bits=0;vars->count=0;
        break; }
    case 1:
        if (vec_length_xy(vars)>0.004166667f) UpdateHoverVehicleMotion(moby,0);
        if (g_hero.state.current==HERO_STATE_VISIBOMB || g_hero.state.current==HERO_STATE_HURT || g_hero.state.current==HERO_STATE_DYING || g_hero.state.current==HERO_STATE_STAND_STILL ||
            g_hero.state.control_mode==HERO_MODE_FALL || g_hero.state.control_mode==HERO_MODE_JUMP || g_hero.state.control_mode==HERO_MODE_LEDGE || g_hero.state.control_mode>=13 ||
            g_hero.state.control_mode==HERO_MODE_HURT || g_hero.state.control_mode==HERO_MODE_PUSHBACK || g_hero.state.control_mode==HERO_MODE_SLIDE || g_hero.state.control_mode==HERO_MODE_GLIDE || g_hero.state.current==HERO_STATE_APPROACH_TARGET_POSE ||
            g_hero.health.hp<=0 || g_museum_effect_mode || !g_hero.grounded_frames) break;
        if (g_hero.ground_moby && (g_hero.ground_moby->oclass==0x13E || g_hero.ground_moby->oclass==0x46F)) break;
        if (func_002A0558(moby,g_hero.moby)<g_vehicle_near_distance && g_hero.state.current!=HERO_STATE_RIDE) {
            int claimed=TryClaimNotice(7,0x2798,1)!=0;
            if (g_pad_state.pressed&16) activate=claimed;
        }
        if (activate) {
            hero_l00_set_move_state(HERO_STATE_RIDE,0);set_hero_animation(g_vehicle_animation_id,0,15.0f);
            qcopy(g_hero.motion.rot,moby->rotation);qcopy(g_hero.motion.pos,moby->position);
            g_hero.ship_moby=moby;moby->state=3;moby->flags=0;I((char *)g_hero.moby,0x9C)=-1;
        }
        break;
    case 3:
        if (g_pad_state.held&4) {
            vars->power.throttle-=g_vehicle_throttle_decay;
            if (!math_random_int_below(9) || (g_pad_state.pressed&4)) moby_mark_in_range(moby);
        } else vars->power.throttle+=g_vehicle_throttle_gain;
        if (g_vehicle_prev_animation_id!=g_vehicle_animation_id && g_vehicle_animation_id!=-1) set_hero_animation(g_vehicle_animation_id,0,15.0f);
        UpdateHoverVehicleMotion(moby,1);
        if (vars->power.throttle>1.0f) vars->power.throttle=1.0f; else if (vars->power.throttle<0.0f) vars->power.throttle=0.0f;
        if (g_hero.ship_moby==moby) {
            if (g_pad_state.pressed&16) moby_set_state(moby,4,-1);
            qcopy(g_hero.motion.near_ground_point,g_hero.motion.body_center);
        }
        break;
    case 4:
        if (flag_set_first_pending(moby)) {
            g_hero.stick_x=0;g_hero.stick_y=-1.0f;hero_l00_set_move_state(HERO_STATE_HIGH_JUMP,1);
            g_hero.ship_moby=0;g_hero.ship_class=-1;
        }
        moby->flags=0;I((char *)g_hero.moby,0x9C)=0;UpdateHoverVehicleMotion(moby,0);
        { unsigned int timer=moby->timer; unsigned int old_timer=timer++; moby->timer=timer;
        if (old_timer>=31) {moby->flags=I(moby->classData,0x10);moby->state=1;} }
        break;
    case 6: break;
    case 5:
        moby->flags=I(moby->classData,0x10);I((char *)g_hero.moby,0x9C)=0;
        hero_l00_set_move_state(HERO_STATE_IDLE,1);moby_transform_joint_to_world(moby,0,explosion_pos);
        SpawnExplosionEffects(moby,vars,explosion_pos,0.0f,0.0f,10,3,16,4.0f,2.0f,9.0f,1.0f,-1,15.0f,1,1,-1,0,0x810001);
        qcopy(moby->position,&vars->spawn);g_hero.ship_class=-1;g_hero.ship_moby=0;moby->state=0;
        break;
    }
    bob_step=vars->power.throttle;
    deg_per_sec_to_rad_per_frame=0.00029088824f;
    bob_step=g_vehicle_scale_factor*(bob_step*deg_per_sec_to_rad_per_frame);
    vars->height=moby->position[2];
    vars->phase=FastAddRotations(vars->phase,bob_step);
    bob=FastSin(vars->phase)*g_vehicle_l30_bob_amplitude_2*vars->power.throttle;
    tilt_amplitude=g_vehicle_roll_rate; tilt_x_rate=g_vehicle_yaw_rate; tilt_y_rate=g_vehicle_pitch_rate;
    vars->bob=bob;
    moby->position[2]+=vars->bob*vars->power.throttle;
    moby_scale_owner_words_by_angles(moby,&vars->yawRate,&vars->pitchRate,tilt_amplitude*0.017453294f,tilt_x_rate*(vars->power.throttle*deg_per_sec_to_rad_per_frame),tilt_y_rate*(vars->power.throttle*deg_per_sec_to_rad_per_frame));
    moby->rotation[2]=vars->roll;moby->rotation[0]=FastAddRotations(moby->rotation[0],vars->pitch);moby->rotation[1]=FastAddRotations(moby->rotation[1],vars->yaw);
    if (moby->state==3) {moby_transform_joint_to_world(moby,(int)g_vehicle_joint_index,&g_hero.motion);{Hero *hero_bytes = &g_hero;hero_bytes->motion.pos[2]+=g_vehicle_hero_height_offset;}qcopy(g_hero.motion.rot,moby->rotation);
        gfx_add_draw_callback_third(DrawMuseumStatusGauge,moby);
    }
    if (moby->visible && fast_vec_dist(moby->position,g_camera_l30_position)<64.0f) {moby_update_ground_check(moby);moby->delay=60;}
}
