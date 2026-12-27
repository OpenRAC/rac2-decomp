#include "common.h"
#include "moby_classes.h"
#include "structs/space_ship_ammo.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/math.h"
/* space_ship_init_and_update_pal, the PAL copy of space_ship_init_and_update: the same C, where rename anim_choose_next becomes anim_choose_next_pal; rename level_store_value_pair becomes level_store_value_pair_pal; rename moby_apply_damage_to_object becomes moby_apply_damage_to_object_pal; rename cancel_hero_item_animation becomes cancel_hero_item_animation_pal; rename hero_set_move_state_l22 becomes hero_set_move_state_l22_pal; expr 0.06666667f becomes 0.080000006f; expr 0.083333336f becomes 0.120000005f; expr 0.016666668f becomes 0.024f; expr 0.041666668f becomes 0.060000002f. */
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "game/render.h"
#include "structs/vehicles/space_ship_init_and_update.h"
struct SpaceShipInitAndVars;
extern int g_space_ship_difficulty __attribute__((sda)), g_space_ship_difficulty_threshold_b __attribute__((sda)), g_space_ship_difficulty_threshold_a __attribute__((sda));
extern int g_space_ship_timer __attribute__((sda)), g_space_ship_active_flag __attribute__((sda)), g_lane_check_index __attribute__((sda));
extern struct SpaceShipInitAndObj *g_player_ship_moby __attribute__((sda)); /* g_space_ship_owner_moby in level 22 */
extern struct SpaceShipInitAndObj *g_space_ship_target_moby __attribute__((sda));
extern float g_space_ship_part_scale_b __attribute__((sda)), g_space_ship_part_scale_a __attribute__((sda));
extern int g_lane_slot_list[5] __attribute__((sda));
extern int g_space_ship_max_health, g_flying_enemy_spawn_count, g_flying_enemy_spawn_blocked;
extern int g_space_ship_lane_count, g_pickup_message_kind, g_pickup_message_timer;
extern short g_space_ship_mode;
extern SpaceShipAmmo *g_space_ship_ammo;
extern float g_planet_radius;
extern SpaceShipAmmo g_space_ship_ammo_table[];
extern char g_camera_position_l22[];
extern char g_ship_init_params_template[] MACRO_ADDR;
extern char *g_ship_slot_array_start, *g_ship_slot_array_end;
extern void anim_choose_next_pal(void *);
extern void lane_build_connection_masks(void *),pickup_spawn_initial(char *);
extern void level_store_value_pair_pal(void *,void *);
extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern void cancel_hero_item_animation_pal(void);
extern s32 hero_set_move_state_l22_pal(int,int);

/* Space ship setup and upkeep (PAL: 50 Hz tuning). Sets the record up on the first update (health scaled by difficulty, the object table
   scan, then the tuning block) and keeps the three child objects in step. The tuning
   block's order matters to the scheduler: f11C is the 34th memory reference after the
   call, so it flushes the pending list, and f1F8 and f1F9 precede the second health read. */
void space_ship_init_and_update_pal(SpaceShipInitAndObj *obj) {
    SpaceShipInitAndVars *vars = obj->f68;
    SpaceShipInitAndObj *start_marker = 0;
    SpaceShipInitAndObj *part;
    int i;
    char *moby_array;
    union { VecQuad q; float f[4]; } vec;
    anim_choose_next_pal(obj);
    if (obj->f20 == 0) {
        float health_factor, health, damage_scale, range_scale;
        short random_delay;
        int eight, alpha;
        int difficulty=g_space_ship_difficulty;
        if (g_space_ship_difficulty_threshold_b < difficulty) health_factor = 0.6f;
        else if (g_space_ship_difficulty_threshold_a < difficulty) health_factor = 0.9f;
        else goto full_health;
        g_space_ship_max_health = (int)(vars->f326*health_factor);
        goto health_done;
full_health:
        g_space_ship_max_health = vars->f326;
health_done:
        cam_reset_entry(vars->f46C);
        g_space_ship_timer = 1;
        srand(T1_COUNT);
        vars->f4EC=1;
        g_flying_enemy_spawn_count=0; g_space_ship_ammo=g_space_ship_ammo_table;
        g_flying_enemy_spawn_blocked=0;
        vars->f460=0; vars->f41E=0;
        g_space_ship_active_flag=1; g_space_ship_mode=0;
        vars->f46A=0; vars->f468=0;
        vars->f464=0; vars->f344=0;
        g_space_ship_lane_count=5;
        { int *dst=g_lane_slot_list; int *src=(int *)g_ship_init_params_template; int count; for(count=5;count!=0;count--) *dst++=*src++; }
        g_pickup_message_kind=-1; g_lane_check_index=0; g_pickup_message_timer=0;
        vars->f34E=0; vars->f34C=0;
        i=0; moby_array=g_ship_slot_array_start;
        if(moby_array<g_ship_slot_array_end) do {
            int id;
            SpaceShipInitAndObj *part;
            part=(SpaceShipInitAndObj *)(moby_array+i*256);
            id=part->fAA;
            if(id==MOBY_CLASS_PROXIMITY_EFFECT) start_marker=part;
            if(id==MOBY_CLASS_SPACE_SHIP) g_player_ship_moby=part;
            if(id==MOBY_CLASS_TIMER_TRIGGER) part->f34|=0x41;
            if(part->fAA==MOBY_CLASS_TRIGGER_ZONE) {
                SpaceShipInitAndSub *sub;
                g_space_ship_target_moby=part; part->f30=255;
                sub=(SpaceShipInitAndSub *)g_space_ship_target_moby->f68;
                sub->f8=0; sub->fA=0; sub->fC=-1;
            }
            i++;
            moby_array=g_ship_slot_array_start;
        } while(moby_array+i*256<g_ship_slot_array_end);
        vec.q=0; vec.f[0]=0.00161f; vec.f[1]=0.29459f; vec.f[2]=1.57105f;
        qcopy((VecQuad *)g_hero.motion.rot,&vec); qcopy((VecQuad *)g_hero.motion.pos,(char *)start_marker+0x10);
        g_hero.vehicle_hud_time=vars->f324;
        FastVecSub(&vec,(char *)obj+0x10,g_hero.motion.gravity_point);
        g_planet_radius=FastVecLength(&vec);
        obj->f34|=0x100;
        random_delay=math_random_int_below(25);
        eight=8;
        vars->fD7=1; vars->f70=37; vars->f71=4;
        vars->f77=eight; vars->f72=eight; vars->f76=eight;
        vars->fCC=9; vars->fCD=18; vars->fCE=9; vars->fCF=18; vars->fD2=-1; vars->fD3=-1;
        health=(float)g_space_ship_max_health;
        range_scale=900.0f/health; damage_scale=9.0f/health;
        vars->f7C=PAL_SPEED(PER_SEC(35)); vars->f80=0.080000006f;
        vars->f84=0.060000002f; vars->f88=0.120000005f;
        vars->f8C=0.024f; vars->f90=3; vars->f94=4;
        vars->f9C=0.4f; vars->fA8=eight;
        vars->fBC=range_scale; vars->fB8=damage_scale;
        vars->f130=PAL_ACCEL(PER_SEC_SQ(16)); vars->f134=PAL_ACCEL(PER_SEC_SQ(16));
        vars->f138=0.24000001f; vars->f110=2.5f; vars->f114=0.75f;
        vars->f120=2; vars->f118=2.75f; vars->f144=0; vars->f380=random_delay;
        vars->f11C=2.75f; vars->f1F8=12; vars->f1F9=11;
        { float health=(float)g_space_ship_max_health;
        vars->f148|=1; vars->f140=DEG(45);
        vars->f28=3; vars->f26=50;
        vars->f20=health;
        vars->f24=(int)health; }
        alpha=255; obj->f32=alpha; obj->f30=alpha; obj->f48=1.0f;
        vars->f374=-1; vars->f382=-1; vars->f35C=-1; vars->f35A=-1; vars->f358=-1;
        vars->f3EC=-1; vars->f4E4=250;
        vars->f3E4=vars->f3E8=0.0f; vars->f388=0;
        vars->f378=0; vars->f37C=0; vars->f37A=0;
        vars->f35E=0; vars->f350=0;
        obj->f34|=0x4000;
        obj->f2C=obj->f24->f24*g_space_ship_part_scale_b;
        lane_build_connection_masks(obj); pickup_spawn_initial((char *)obj);
        vars->f440=CreateMoby(MOBY_CLASS_SPACE_SHIP_PART); set_identity_rotation_rows((char *)vars->f440+0xC0);
        vars->f444=CreateMoby(MOBY_CLASS_SPACE_SHIP_PART_2); vars->f448=CreateMoby(MOBY_CLASS_SPACE_SHIP_PART_3);
        vars->f384=25; vars->f43A=0;
    }
    level_store_value_pair_pal(level_call_helper_return_true,DrawSpaceCombatHud);
    if(vars->f440) {
        vars->f440->f32=obj->f32; vars->f440->f30=obj->f30;
        vars->f440->f38=obj->f38;
        vars->f440->f78=obj->f78;
        vars->f440->f31=1;
        part=vars->f440; part->f2C=part->f24->f24*g_space_ship_part_scale_b;
        part=vars->f440;
        if(part->f31 && fast_vec_dist((char *)part+0x10,g_camera_position_l22)<24.0f) {
            moby_update_ground_check(vars->f440); vars->f440->f6F=22;
        }
    }
    if(vars->f444) {
        vars->f444->f32=80; vars->f444->f30=obj->f30;
        vars->f444->f38=obj->f38;
        vars->f444->f78=obj->f78;
        vars->f444->f31=1;
        part=vars->f444; part->f2C=part->f24->f24*g_space_ship_part_scale_b;
    }
    if(vars->f448) {
        vars->f448->f32=80; vars->f448->f30=obj->f30;
        vars->f448->f38=obj->f38;
        vars->f448->f78=obj->f78;
        vars->f448->f31=1;
        part=vars->f448; part->f2C=part->f24->f24*g_space_ship_part_scale_a;
        refresh_moby_spatial_bounds(vars->f448);
    }
    gravity_get_up_direction((char *)obj+0x10,(char *)vars+0x200,0); vec_negate_and_forward((char *)obj+0xC0,(char *)vars+0x200,0); moby_apply_damage_to_object_pal(obj,(char *)vars+0x60,0);
    obj->f2C=obj->f24->f24*g_space_ship_part_scale_b;
    if(g_space_ship_timer) {
        if(++g_space_ship_timer>32000) g_space_ship_timer=1;
        g_hero.move_lock_timer=8;
        if(obj->f95!=1) {
            vars->f350=0; vars->f3E4=vars->f3E8=0.0f; moby_set_state(obj,1,1);
        }
        if(g_pad_state.pressed&(PAD_TRIANGLE | PAD_CROSS)) {
            g_space_ship_timer=0; moby_set_state(obj,5,0); g_pad_state.pressed=0; g_hero.move_lock_timer=17;
        } else if(g_space_ship_timer<30) {
            g_hero.state.current=HERO_STATE_IDLE; cancel_hero_item_animation_pal();
            release_moby_animation_slot(g_hero.moby,&g_hero.giant_clank_shoot_anim);
            g_hero.giant_clank_shoots=0; hero_set_move_state_l22_pal(HERO_STATE_IDLE,1);
        }
    } else if(g_hero.vehicle_hud_time<=0 && obj->f95!=1) {
        vars->f350=0; vars->f3E4=vars->f3E8=0.0f;
        moby_set_state(obj,2,1); vars->f384=25;
    }
    if(obj->f31 && fast_vec_dist((char *)obj+0x10,g_camera_position_l22)<24.0f) {
        moby_update_ground_check(obj); obj->f6F=22;
    }
}
