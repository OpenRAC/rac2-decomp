/* Museum vehicle update: collision damage, activation, driving and respawn.
 * func_PAL_L30_00410A38, the PAL copy of func_L30_0040B9D8: the same C, where the hit timer,
 * the throttle steps, the speed threshold, the turn rate and the respawn delay are scaled to
 * 50 Hz and the activation prompt id becomes 0x12EA. */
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
extern int g_vehicle_hit_timer_reset __attribute__((sda));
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
extern void gfx_start_color_fade_pal(char *,void *), gfx_update_color_fade_pal(char *,void *);
extern float vec_length_xy(void *), func_002A0558(char *,char *), FastAddRotations(float,float), FastSin(float), fast_vec_dist(void *,void *);
extern int TryClaimNotice(int,int,int), math_random_int_below(int), flag_set_first_pending(char *);
extern int hero_l00_set_move_state_pal(int,int);
extern void UpdateHoverVehicleMotion_pal(char *,int), set_hero_animation_pal(int,int,float), moby_mark_in_range(char *);
extern void moby_set_state(char *,int,int), moby_update_ground_check(char *), gfx_add_draw_callback_third(void (*)(char *),void *);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern void moby_scale_owner_words_by_angles(char *,void *,void *,float,float,float);
extern void *memcpy(void *,const void *,unsigned int);
typedef struct {
 float velocity[4]; char pad10[16]; float pitch,yaw,roll,pad2C;
 float spawn[4]; char pad40[8]; float phase, bob, yaw_rate, pitch_rate, height, pad5C, health;
 int class_index; union { float throttle; int bits; } power;
 char pad6C[2]; unsigned char hit_timer; char pad6F[0x80-0x6F];
 unsigned char flash[16]; char *last_hit; int flags, alpha, count;
} VehicleVars;
typedef struct {
 char pad0[0x10]; float position[4]; unsigned char state; char pad21[3];
 char *class_data; char pad28[4]; float damage; unsigned char color, visible;
 char pad32[0x68-0x32]; VehicleVars *vars; char pad6C[3]; unsigned char delay;
 char pad70[0x96-0x70]; unsigned short timer; int flags, animation;
 char padA0[8]; unsigned char hit_flag; char padA9[0xF0-0xA9]; float rotation[4];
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

void MuseumVehicleUpdate_pal(MuseumVehicle *obj) {
    VehicleVars *vars; char *hit;

    char activate;
    float angle_scale, scaled, roll_rate, yaw_rate, pitch_rate, bob;
    unsigned int pos[4] __attribute__((aligned(16)));
    vars=obj->vars;
    if (obj->state) {
        obj->position[2]=vars->height;
        hit=moby_get_hit(obj,1,0);
        if (hit && P(hit,0x20) && *(short *)(P(hit,0x20)+0xAA)!=0xF2F && *(short *)(P(hit,0x20)+0xAA)!=0x942) {
            if (*(short *)(P(hit,0x20)+0xAA)!=0xFFF && (P(hit,0x20)!=vars->last_hit || !vars->hit_timer)) {
                B(vars,0x87)=0xD2;B(vars,0x88)=0xD2;B(vars,0x89)=0xD2;
                gfx_start_color_fade_pal(obj,&vars->flash);
                vars->health-=F(hit,0x2C);
                g_hero.ship_hp=vars->health;
                if (vars->health<=0.0f) obj->state=5;
                vars->last_hit=P(hit,0x20);
                vars->hit_timer=((s32)(g_vehicle_hit_timer_reset) * 5 + 2) / 6;
            }
        }
        obj->hit_flag=0xFF;
    } else vars->height=obj->position[2];
    gfx_update_color_fade_pal(obj,&vars->flash);

    obj->damage=F(obj->class_data,0x24)*g_vehicle_damage_scale;
    if (g_hero.ship_moby==obj) g_hero.ship_hp_percent=(int)(g_hero.ship_hp/g_vehicle_max_health*200.0f);
    activate=0;
    switch (obj->state) {
    case 0: {
        char *palette; int copied;
        palette=g_class_palette_data+((PaletteRow *)((vars->class_index+g_effect_texture_offset)*16+(char *)g_palette_row_table))->offset*16;
        g_gauge_palette_ptr=palette;copied=g_gauge_palette_loaded;
        vars->alpha=255; vars->flags=0;
        if (!copied) memcpy(g_palette_copy,palette,0x400);
        g_gauge_palette_loaded=1;
        qcopy(&vars->spawn,obj->position); qzero_nc(vars);
        g_hero.ship_hp_max=g_hero.ship_hp=vars->health=initial_health();
        obj->state=1;
        vars->power.bits=0;vars->count=0;
        break; }
    case 1:
        if (vec_length_xy(vars)>0.0050000004f) UpdateHoverVehicleMotion_pal(obj,0);
        if (g_hero.state.current==HERO_STATE_VISIBOMB || g_hero.state.current==HERO_STATE_HURT || g_hero.state.current==HERO_STATE_DYING || g_hero.state.current==HERO_STATE_STAND_STILL ||
            g_hero.state.control_mode==HERO_MODE_FALL || g_hero.state.control_mode==HERO_MODE_JUMP || g_hero.state.control_mode==HERO_MODE_LEDGE || g_hero.state.control_mode>=13 ||
            g_hero.state.control_mode==HERO_MODE_HURT || g_hero.state.control_mode==HERO_MODE_PUSHBACK || g_hero.state.control_mode==HERO_MODE_SLIDE || g_hero.state.control_mode==HERO_MODE_GLIDE || g_hero.state.current==HERO_STATE_APPROACH_TARGET_POSE ||
            g_hero.health.hp<=0 || g_museum_effect_mode || !g_hero.grounded_frames) break;
        if (g_hero.ground_moby && (g_hero.ground_moby->oclass==0x13E || g_hero.ground_moby->oclass==0x46F)) break;
        if (func_002A0558(obj,g_hero.moby)<g_vehicle_near_distance && g_hero.state.current!=HERO_STATE_RIDE) {
            int prompt_shown=TryClaimNotice(7,0x12ea,1)!=0;
            if (g_pad_state.pressed&16) activate=prompt_shown;
        }
        if (activate) {
            hero_l00_set_move_state_pal(HERO_STATE_RIDE,0);set_hero_animation_pal(g_vehicle_animation_id,0,15.0f);
            qcopy(((unsigned int *)g_hero.motion.rot),obj->rotation);qcopy(((unsigned int *)&g_hero.motion),obj->position);
            g_hero.ship_moby=obj;obj->state=3;obj->flags=0;I((char *)g_hero.moby,0x9C)=-1;
        }
        break;
    case 3:
        if (g_pad_state.held&4) {
            vars->power.throttle-=g_vehicle_throttle_decay*1.2f;
            if (!math_random_int_below(9) || (g_pad_state.pressed&4)) moby_mark_in_range(obj);
        } else vars->power.throttle+=g_vehicle_throttle_gain*1.2f;
        if (g_vehicle_prev_animation_id!=g_vehicle_animation_id && g_vehicle_animation_id!=-1) set_hero_animation_pal(g_vehicle_animation_id,0,15.0f);
        UpdateHoverVehicleMotion_pal(obj,1);
        if (vars->power.throttle>1.0f) vars->power.throttle=1.0f; else if (vars->power.throttle<0.0f) vars->power.throttle=0.0f;
        if (g_hero.ship_moby==obj) {
            if (g_pad_state.pressed&16) moby_set_state(obj,4,-1);
            qcopy(((unsigned int *)g_hero.motion.near_ground_point),((unsigned int *)g_hero.motion.body_center));
        }
        break;
    case 4:
        if (flag_set_first_pending(obj)) {
            g_hero.stick_x=0;g_hero.stick_y=-1.0f;hero_l00_set_move_state_pal(HERO_STATE_HIGH_JUMP,1);
            g_hero.ship_moby=0;g_hero.ship_class=-1;
        }
        obj->flags=0;I((char *)g_hero.moby,0x9C)=0;UpdateHoverVehicleMotion_pal(obj,0);
        { unsigned int timer=obj->timer; unsigned int old=timer++; obj->timer=timer;
        if (old>=26) {obj->flags=I(obj->class_data,0x10);obj->state=1;} }
        break;
    case 6: break;
    case 5:
        obj->flags=I(obj->class_data,0x10);I((char *)g_hero.moby,0x9C)=0;
        hero_l00_set_move_state_pal(HERO_STATE_IDLE,1);moby_transform_joint_to_world(obj,0,pos);
        SpawnExplosionEffects_pal(obj,vars,pos,0.0f,0.0f,10,3,16,4.0f,2.0f,9.0f,1.0f,-1,15.0f,1,1,-1,0,0x810001);
        qcopy(obj->position,&vars->spawn);g_hero.ship_class=-1;g_hero.ship_moby=0;obj->state=0;
        break;
    }
    scaled=vars->power.throttle;
    angle_scale=0.0003490659f;
    scaled=g_vehicle_scale_factor*(scaled*angle_scale);
    vars->height=obj->position[2];
    vars->phase=FastAddRotations(vars->phase,scaled);
    bob=FastSin(vars->phase)*g_vehicle_l30_bob_amplitude_2*vars->power.throttle;
    roll_rate=g_vehicle_roll_rate; yaw_rate=g_vehicle_yaw_rate; pitch_rate=g_vehicle_pitch_rate;
    vars->bob=bob;
    obj->position[2]+=vars->bob*vars->power.throttle;
    moby_scale_owner_words_by_angles(obj,&vars->yaw_rate,&vars->pitch_rate,roll_rate*0.017453294f,yaw_rate*(vars->power.throttle*angle_scale),pitch_rate*(vars->power.throttle*angle_scale));
    obj->rotation[2]=vars->roll;obj->rotation[0]=FastAddRotations(obj->rotation[0],vars->pitch);obj->rotation[1]=FastAddRotations(obj->rotation[1],vars->yaw);
    if (obj->state==3) {moby_transform_joint_to_world(obj,(int)g_vehicle_joint_index,((unsigned int *)&g_hero.motion));{Hero *h = &g_hero;h->motion.pos[2]+=g_vehicle_hero_height_offset;}qcopy(((unsigned int *)g_hero.motion.rot),obj->rotation);
        gfx_add_draw_callback_third(DrawMuseumStatusGauge,obj);
    }
    if (obj->visible && fast_vec_dist(obj->position,g_camera_l30_position)<64.0f) {moby_update_ground_check(obj);obj->delay=60;}
}
