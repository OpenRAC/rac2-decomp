#include "enums/text_id_us2.h"
#include "names.h"
/* MuseumVehicleUpdate_us2, the USA v2.00 copy of MuseumVehicleUpdate: the same C, where rename hero_set_move_state_l00 becomes hero_set_move_state_l00_us2. */
/* Museum vehicle update: collision damage, activation, driving and respawn. */
#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/render.h"
#include "structs/pad.h"

typedef struct { char pad[10]; unsigned short offset; char pad2[4]; } PaletteRow;

typedef struct {
 float velocity[4]; char pad10[16]; float pitch,yaw,roll,pad2C;
 float spawn[4]; char pad40[8]; float phase, bob, yawRate, pitchRate, height, pad5C, health;
 int classIndex; union { float throttle; int bits; } power;
 char pad6C[2]; unsigned char hitTimer; char pad6F[0x80-0x6F];
 unsigned char flash[16]; char *lastHit; int gauge_health, gauge_fill, count;
} VehicleVars;

extern int TryClaimNotice(int owner, int text_id, int style);
extern int moby_enters_state(struct Moby *moby);
extern PadState g_pad_state;
extern int g_current_game_mode_l30 __attribute__((sda));
extern unsigned char g_vehicle_hit_timer_reset __attribute__((sda));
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
extern int hero_set_move_state_l00_us2(int,int);
extern void UpdateHoverVehicleMotion(char *,int), moby_mark_in_range(char *);
extern void *memcpy(void *,const void *,unsigned int);
/* dead-test helper allowed by owner ruling (master precedent).
 * As in label_y, the dead test preserves a block until reload; flow2 removes it.
 * The returned health is always the level'vars initial vehicle health. */
static __inline__ float initial_health(void)
{
    float health;
    if (g_current_game_mode_l30)
        health = 1.0f;
    health = g_vehicle_max_health;
    return health;
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ u8 *unk_20;
    /* 0x24 */ u8 pad_24[0x8];
    /* 0x2C */ f32 unk_2C;
} MuseumVehicleUpdateHitSlot;

/* Updates the museum hover vehicle (moby class 3887): damage, health, steering, bobbing and its states. */
void MuseumVehicleUpdate_us2(Moby *moby) {
    VehicleVars *vars; MuseumVehicleUpdateHitSlot *hit_slot;

    char activate;
    float deg_per_sec_to_rad_per_frame, bob_step, tilt_amplitude, tilt_x_rate, tilt_y_rate, bob;
    unsigned int explosion_pos[4] __attribute__((aligned(16)));
    vars=moby->pvars;
    if (moby->state) {
        moby->position[2]=vars->height;
        hit_slot=moby_get_hit(moby,1,0);
        if (hit_slot && hit_slot->unk_20 && ((Moby *)hit_slot->unk_20)->oclass!=MOBY_CLASS_MUSEUM_VEHICLE && ((Moby *)hit_slot->unk_20)->oclass!=0x942 /* moby class 2370 */) {
            if (((Moby *)hit_slot->unk_20)->oclass!=MOBY_CLASS_MUTANT_SANDFLY && (hit_slot->unk_20!=vars->lastHit || !vars->hitTimer)) {
                *(unsigned char *)((char *)vars+0x87)=0xD2;*(unsigned char *)((char *)vars+0x88)=0xD2;*(unsigned char *)((char *)vars+0x89)=0xD2;
                gfx_start_color_fade(moby,&vars->flash);
                vars->health-=hit_slot->unk_2C;
                g_hero.ship_hp=vars->health;
                if (vars->health<=0.0f) moby->state=5;
                vars->lastHit=hit_slot->unk_20;
                vars->hitTimer=g_vehicle_hit_timer_reset;
            }
        }
        moby->hit_slot=0xFF;
    } else vars->height=moby->position[2];
    gfx_update_color_fade(moby,&vars->flash);

    moby->scale=moby->pclass->scale*g_vehicle_damage_scale;
    if (g_hero.ship_moby==moby) g_hero.ship_hp_percent=(int)(g_hero.ship_hp/g_vehicle_max_health*200.0f);
    activate=0;
    /* States: 0 set up, 1 parked, 3 ridden, 4 player leaving, 5 destroyed (respawns at the saved
       spot). */
    switch (moby->state) {
    case 0: {
        char *class_palette; int palette_loaded;
        class_palette=g_effect_texture_data_l30+((PaletteRow *)((vars->classIndex+g_effect_texture_offset)*16+(char *)g_palette_row_table))->offset*16;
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
        if (vec_length_xy(vars)>PER_SEC_SQ(15)) UpdateHoverVehicleMotion(moby,0);
        if (g_hero.state.current==HERO_STATE_VISIBOMB || g_hero.state.current==HERO_STATE_HURT || g_hero.state.current==HERO_STATE_DYING || g_hero.state.current==HERO_STATE_STAND_STILL ||
            g_hero.state.control_mode==HERO_MODE_FALL || g_hero.state.control_mode==HERO_MODE_JUMP || g_hero.state.control_mode==HERO_MODE_LEDGE || g_hero.state.control_mode>=13 ||
            g_hero.state.control_mode==HERO_MODE_HURT || g_hero.state.control_mode==HERO_MODE_PUSHBACK || g_hero.state.control_mode==HERO_MODE_SLIDE || g_hero.state.control_mode==HERO_MODE_GLIDE || g_hero.state.current==HERO_STATE_APPROACH_TARGET_POSE ||
            g_hero.health.hp<=0 || g_current_game_mode_l30 || !g_hero.grounded_frames) break;
        if (g_hero.ground_moby && (g_hero.ground_moby->oclass==MOBY_CLASS_TELEPORTER_3 || g_hero.ground_moby->oclass==MOBY_CLASS_TELEPORTER)) break;
        if (moby_bounds_distance(moby,g_hero.moby)<g_vehicle_near_distance && g_hero.state.current!=HERO_STATE_RIDE) {
            int claimed=TryClaimNotice(7,TEXT_ENTER_SHIP,1)!=0;
            if (g_pad_state.pressed&PAD_TRIANGLE) activate=claimed;
        }
        if (activate) {
            hero_set_move_state_l00_us2(HERO_STATE_RIDE,0);set_hero_animation(g_vehicle_animation_id,0,15.0f);
            qcopy(g_hero.motion.rot,moby->rot);qcopy(g_hero.motion.pos,moby->position);
            g_hero.ship_moby=moby;moby->state=3;moby->collision=0;g_hero.moby->ray_collision=-1;
        }
        break;
    case 3:
        if (g_pad_state.held&PAD_L1) {
            vars->power.throttle-=g_vehicle_throttle_decay;
            if (!math_random_int_below(9) || (g_pad_state.pressed&PAD_L1)) moby_mark_in_range(moby);
        } else vars->power.throttle+=g_vehicle_throttle_gain;
        if (g_vehicle_prev_animation_id!=g_vehicle_animation_id && g_vehicle_animation_id!=-1) set_hero_animation(g_vehicle_animation_id,0,15.0f);
        UpdateHoverVehicleMotion(moby,1);
        if (vars->power.throttle>1.0f) vars->power.throttle=1.0f; else if (vars->power.throttle<0.0f) vars->power.throttle=0.0f;
        if (g_hero.ship_moby==moby) {
            if (g_pad_state.pressed&PAD_TRIANGLE) moby_set_state(moby,4,-1);
            qcopy(g_hero.motion.near_ground_point,g_hero.motion.body_center);
        }
        break;
    case 4:
        if (moby_enters_state(moby)) {
            g_hero.stick_x=0;g_hero.stick_y=-1.0f;hero_set_move_state_l00_us2(HERO_STATE_HIGH_JUMP,1);
            g_hero.ship_moby=0;g_hero.ship_class=-1;
        }
        moby->collision=0;g_hero.moby->ray_collision=0;UpdateHoverVehicleMotion(moby,0);
        { unsigned int timer=moby->state_time; unsigned int old_timer=timer++; moby->state_time=timer;
        if (old_timer>=31) {moby->collision=moby->pclass->collision;moby->state=1;} }
        break;
    case 6: break;
    case 5:
        moby->collision=moby->pclass->collision;g_hero.moby->ray_collision=0;
        hero_set_move_state_l00_us2(HERO_STATE_IDLE,1);moby_transform_joint_to_world(moby,0,explosion_pos);
        SpawnExplosionEffects(moby,vars,explosion_pos,0.0f,0.0f,10,3,16,4.0f,2.0f,9.0f,1.0f,-1,15.0f,1,1,-1,0,0x810001);
        qcopy(moby->position,&vars->spawn);g_hero.ship_class=-1;g_hero.ship_moby=0;moby->state=0;
        break;
    }
    bob_step=vars->power.throttle;
    deg_per_sec_to_rad_per_frame=DEG_PER_SEC(1);
    bob_step=g_vehicle_scale_factor*(bob_step*deg_per_sec_to_rad_per_frame);
    vars->height=moby->position[2];
    vars->phase=FastAddRotations(vars->phase,bob_step);
    bob=FastSin(vars->phase)*g_vehicle_bob_amplitude_2_l30*vars->power.throttle;
    tilt_amplitude=g_vehicle_roll_rate; tilt_x_rate=g_vehicle_yaw_rate; tilt_y_rate=g_vehicle_pitch_rate;
    vars->bob=bob;
    moby->position[2]+=vars->bob*vars->power.throttle;
    moby_wobble(moby,&vars->yawRate,&vars->pitchRate,tilt_amplitude*DEG(1),tilt_x_rate*(vars->power.throttle*deg_per_sec_to_rad_per_frame),tilt_y_rate*(vars->power.throttle*deg_per_sec_to_rad_per_frame));
    moby->rot[2]=vars->roll;moby->rot[0]=FastAddRotations(moby->rot[0],vars->pitch);moby->rot[1]=FastAddRotations(moby->rot[1],vars->yaw);
    if (moby->state==3) {moby_transform_joint_to_world(moby,(int)g_vehicle_joint_index,g_hero.motion.pos);{g_hero.motion.pos[2]+=g_vehicle_hero_height_offset;}qcopy(g_hero.motion.rot,moby->rot);
        gfx_add_draw_callback_third(DrawMuseumStatusGauge,moby);
    }
    if (moby->in_view && fast_vec_dist(moby->position,g_camera_eye_l30)<64.0f) {moby_update_ground_check(moby);moby->shadow_range=60;}
}
