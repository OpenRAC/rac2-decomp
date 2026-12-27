#include "common.h"
#include "moby_classes.h"
#include "kill_counts.h"
#include "structs/camera.h"
#include "enums/level.h"
#include "enums/game_mode.h"
#include "enums/hero_anim.h"
#include "structs/checkpoint.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/save.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "pvars/infiltrator_lock.h"
#include "enums/item_id.h"

extern CheckpointState g_level_checkpoint_l30;

extern unsigned char g_moby_kill_counts[];
extern int g_current_map_index MACRO_ADDR;
extern unsigned char g_has_infiltrator;

extern WeaponRow g_weapon_table_l30[];
extern int g_hero_focus_frame_count;
extern Moby *g_moby_pool_start_l30;
extern char g_str_unused_label_a_gp[] SDATA(D_L30_001B1FC0), g_str_unused_label_b_gp[] SDATA(D_L30_001B1FD0), g_str_unused_label_c_gp[] SDATA(D_L30_001B1FE0);
extern CameraSystem g_camera_l30;
extern float g_museum_angle_scale NOT_SDA, g_white_fade_l30 MACRO_ADDR;
extern int g_current_game_mode_l30;
extern int g_path_puzzle_step_count_l30 MACRO_ADDR, g_path_puzzle_timer_max_l30 MACRO_ADDR, g_path_puzzle_duration_l30 MACRO_ADDR, g_path_puzzle_limit_l30 MACRO_ADDR;
extern int g_path_entries_l30[][4];
extern char g_str_effect_settings[];
extern char g_str_effect_duration[];
extern char g_str_effect_limit[];
extern char g_str_track_id_a[];
extern char g_str_track_id_b[];
extern char g_str_track_id_c[];
extern char g_str_track_id_d[];
extern char g_str_track_id_e[];
extern char g_str_track_id_f[];
extern char g_str_track_id_g[];
extern char g_str_track_id_h[];
extern char g_str_track_id_i[];
extern char g_str_track_id_j[];
extern char g_str_track_id_k[];
extern char g_str_track_id_l[];
extern char g_str_track_id_m[];
extern char g_str_track_id_n[];
extern void museum_effect_object_spawn(char *),museum_effect_holder_update(char *),museum_effect_object_release(char *);
extern s32 hero_set_move_state_l00_pal(int,int);
extern void set_hero_animation_pal(int,int,float);
extern char *museum_tweak_menu_spawn(char *);
extern void MuseumTweakMenuAddItem(char *,void *,void *,int,int,int);
static __inline__ unsigned int AdvanceMuseumTimer(Moby *moby) {
    unsigned int ticks = moby->state_time;
    unsigned int old = ticks++;
    moby->state_time = ticks;
    return old;
}
typedef struct MuseumDisplayVars { char pad[0x6C]; unsigned short settings; } MuseumDisplayVars;
typedef struct MuseumDisplay { char pad[0x68]; MuseumDisplayVars *vars; } MuseumDisplay;
typedef struct MuseumExhibit {
    int child_ids[2];
    int cleanup_id;
    int track_ids[14];
    unsigned short settings;
    char pad46[2];
    int duration, limit;
    MuseumDisplay *display;
    char *menu;
    int completed, saved;
    int pad60;
    float fade;
} MuseumExhibit;

/* Updates a museum exhibit: the hero walks up to it, the camera moves in, an effect object plays with the saved track settings, and the exhibit counts as seen afterwards (PAL version). */
void museum_effect_exhibit_update_pal(Moby *obj) {
    MuseumExhibit *exhibit = (MuseumExhibit *)obj->pvars;
    float vec[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    float rot[4] __attribute__((aligned(16)));
    float target[4] __attribute__((aligned(16)));
    switch (obj->state) {
    case 0: {
        int j, state;
        unsigned short id = (unsigned short)obj->uid;
        char *display_moby;
        if (g_level_checkpoint_l30.mobys.gone[(short)id]
            || (state = KILL_COUNT_BYTE(id), (id & 1) ? (state>>4)&7 : state&7)) {
            moby_set_state(obj,INFILTRATOR_LOCK_IS_OPEN,-1);
            moby_switch(obj,1);
            for (j=0;j<2;j++) if (exhibit->child_ids[j]!=-1) moby_switch(&g_moby_pool_start_l30[exhibit->child_ids[j]],1);
        } else {
            moby_set_state(obj,INFILTRATOR_LOCK_WAITS,-1);
            museum_effect_object_spawn(obj);
            display_moby=(char *)exhibit->display;
            qcopy(display_moby+0x10,obj->position);
            *(float *)((u8 *)display_moby + 0x18)+=1.0f;
            ((Moby *)exhibit->display)->flags|=1;
            ((Moby *)exhibit->display)->in_view=0;
        }
        break;
    }
    case INFILTRATOR_LOCK_WAITS:
        if (g_hero.ground_moby!=obj || g_hero_focus_frame_count<16 || !g_has_infiltrator) break;
        ForceClaimNotice(12,0x1BC9,1);
        if (!load_is_class_cached((&g_weapon_table_l30[g_item_slot_to_record[ITEM_INFILTRATOR]])->moby_class[0])) {
            LoadClassIntoFreeCacheSlot((&g_weapon_table_l30[g_item_slot_to_record[ITEM_INFILTRATOR]])->moby_class[0]);
            break;
        }
        if ((unsigned int)g_pad_state.pressed&PAD_TRIANGLE) {
            exhibit->saved=g_hero.items[0].item_id;
            g_hero.pending_item[0]=ITEM_INFILTRATOR;
            moby_set_state(obj,INFILTRATOR_LOCK_TAKES_HERO,-1);
        } else if ((g_current_map_index==21 || g_current_map_index==LEVEL_INSOMNIAC_MUSEUM) && ((*(unsigned long long *)&g_pad_state.held&(PAD_L2 | PAD_R2))==3)) moby_set_state(obj,INFILTRATOR_LOCK_SHOWS_MENU,-1);
        break;
    case INFILTRATOR_LOCK_TAKES_HERO: {
        unsigned int camera_state;
        if (moby_enters_state(obj)) {
            matrix_mul_vec3(vec,g_str_unused_label_a_gp,obj->rot_rows);
            FastVecAdd(vec,vec,obj->position);
            hero_start_target_state(vec,0,FastAddRotations(obj->rot[2],3.1415927f));
        }
        camera_state=hero_get_target_state_kind();
        if (camera_state==2) moby_set_state(obj,INFILTRATOR_LOCK_TURNS_VIEW,-1);
        else if ((AdvanceMuseumTimer(obj)>=251)) {hero_start_loader_state(0);moby_set_state(obj,INFILTRATOR_LOCK_WAITS,-1);}
        else if (!camera_state) moby_set_state(obj,INFILTRATOR_LOCK_WAITS,-1);
        break;
    }
    case INFILTRATOR_LOCK_TURNS_VIEW:
        if (moby_enters_state(obj)) {
            hero_set_move_state_l00_pal(HERO_STATE_STAND_STILL,0);set_hero_animation_pal(HERO_ANIM_INFILTRATOR_START,0,17.0f);
            FastVecSub(vec,(char *)g_camera_l30.pos,g_hero.motion.pos);
            matrix_mul_vec3(vec,vec,g_hero.inv_rot_matrix);
            SetCamera5Pose((char *)g_camera_l30.pos,(char *)g_camera_l30.pos,3,100,0);
            exhibit->fade=0;
        }
        matrix_mul_vec3(vec,g_str_unused_label_a_gp,obj->rot_rows);
        FastVecAdd(vec,vec,obj->position);
        FastVecSub(g_hero.motion.platform_delta,vec,g_hero.motion.pos);
        g_hero.motion.platform_delta[2]=0;
        vec_clamp_length(g_hero.motion.platform_delta,0.015000001f);
        StepAngleTowardTarget((&g_hero.motion.rot[2]),0,FastAddRotations(obj->rot[2],3.1415927f),0.020943955f);
        g_hero.gadget_hold_timer=3;
        if ((g_hero.anim_flags&2) && g_hero.moby->next_seq==HERO_ANIM_INFILTRATOR_START) set_hero_animation_pal(HERO_ANIM_INFILTRATOR_LOOP,0,6.0f);
        if (g_hero.state.current!=HERO_STATE_STAND_STILL) moby_set_state(obj,INFILTRATOR_LOCK_WAITS,-1);
        matrix_mul_vec3(pos,g_str_unused_label_b_gp,((Hero *)&g_hero));
        FastVecAdd(pos,pos,g_hero.motion.pos);
        qzero_nc(rot);
        matrix_mul_vec3(target,g_str_unused_label_c_gp,((Hero *)&g_hero));
        FastVecAdd(target,target,g_hero.motion.pos);
        rot[2]=fast_arc_tan(target[0]-pos[0],target[1]-pos[1]);
        rot[1]=-fast_arc_tan(vec_distance_xy(pos,target),target[2]-pos[2]);
        cam_set_pose_position(pos);cam_set_pose_rotation(rot);
        if ((AdvanceMuseumTimer(obj)>=51)) moby_set_state(obj,INFILTRATOR_LOCK_STARTS_PUZZLE,-1);
        break;
    case INFILTRATOR_LOCK_STARTS_PUZZLE: {
        unsigned int elapsed;
        if (moby_enters_state(obj)) {
            g_camera_l30.fov_goal=0.017453294f;
            cam_set_fov(25,CAM_FOV_LINEAR,0.017453294f,0.005f,0.2f,0.0f);
        }
        g_hero.gadget_hold_timer=3;
        if ((AdvanceMuseumTimer(obj)<18)) break;
        ApproachValue(&exhibit->fade,1.0f,0.14000002f);
        elapsed=obj->state_time;
        g_white_fade_l30=exhibit->fade;
        if (elapsed<26) break;
        g_camera_l30.fov_goal=CAM_DEFAULT_FOV;
        cam_set_fov(1,CAM_FOV_SET,CAM_DEFAULT_FOV,0.005f,0.2f,0.0f);
        if (!game_mode_begin(GAME_MODE_PUZZLE, GAME_MODE_COMES_BACK,obj,0,0)) moby_set_state(obj,INFILTRATOR_LOCK_WAITS_FOR_PUZZLE,-1);
        break;
    }
    case INFILTRATOR_LOCK_WAITS_FOR_PUZZLE:
        if (g_current_game_mode_l30==7) {
            int i;
            museum_effect_object_spawn(obj);
            g_path_puzzle_step_count_l30=0;
            /* Pointer arithmetic, not track_ids[i]: an array field of a BLKmode struct would form exhibit+0xC in its own
             * register ahead of the loop's duplicated exit test. The scalar globals leave the loop through load_mems. */
            for (i=0;i<14&&*(exhibit->track_ids+i)>=0;i++) {
                g_path_entries_l30[i][0]=*(exhibit->track_ids+i);
                g_path_puzzle_step_count_l30++;
                g_path_puzzle_duration_l30=exhibit->duration;
                g_path_puzzle_timer_max_l30=exhibit->duration+100;
                g_path_puzzle_limit_l30=exhibit->limit;
                exhibit->display->vars->settings=exhibit->settings;
            }
            ((Moby *)exhibit->display)->flags&=~1;
            ((Moby *)exhibit->display)->in_view=1;
            ((Moby *)exhibit->display)->flags&=~0x80;
            set_identity_rotation_rows((char *)g_camera_l30.matrix[0]);
            vec_clear_128((char *)exhibit->display+0xF0);
            ((Moby *)exhibit->display)->rot[1]=-1.5707964f;
            euler_rotation_basis((char *)exhibit->display+0xC0,(char *)exhibit->display+0xF0);
            moby_set_state(obj,INFILTRATOR_LOCK_PUZZLE_RUNS,-1);
        } else if ((AdvanceMuseumTimer(obj)>=5)) moby_set_state(obj,INFILTRATOR_LOCK_WAITS,-1);
        break;
    case INFILTRATOR_LOCK_PUZZLE_RUNS:
        if (g_current_game_mode_l30==7) {set_identity_rotation_rows((char *)g_camera_l30.matrix[0]);museum_effect_holder_update(obj);break;}
        museum_effect_object_release(obj);
        if (exhibit->cleanup_id!=-1) cam_reset_entry(exhibit->cleanup_id);
        if (exhibit->completed) {
            unsigned short id;
            unsigned char *save_byte;
            moby_set_state(obj,INFILTRATOR_LOCK_IS_SOLVED,-1);
            if (obj->mission==MISSION_NONE) break;
            id=(unsigned short)obj->uid;
            if (id&1) {save_byte=&KILL_COUNT_BYTE(id);if (((*save_byte>>4)&7)!=7) *save_byte+=16;}
            else {save_byte=&KILL_COUNT_BYTE(id);if ((*save_byte&7)!=7) ++*save_byte;}
        } else {hero_start_loader_state(0);moby_set_state(obj,INFILTRATOR_LOCK_WAITS,-1);}
        break;
    case INFILTRATOR_LOCK_IS_SOLVED: {
        int j;
        moby_switch(obj,1);
        for (j=0;j<2;j++) if (exhibit->child_ids[j]!=-1) moby_switch(&g_moby_pool_start_l30[exhibit->child_ids[j]],1);
        hero_start_loader_state(0);moby_set_state(obj,INFILTRATOR_LOCK_IS_OPEN,-1);
        break;
    }
    case INFILTRATOR_LOCK_IS_OPEN:
        if ((*(unsigned long long *)&g_pad_state.held&(PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1))==15) moby_set_state(obj,INFILTRATOR_LOCK_SHOWS_MENU,-1);
        break;
    case INFILTRATOR_LOCK_SHOWS_MENU:
        if (moby_enters_state(obj)) {
            exhibit->menu=museum_tweak_menu_spawn(obj);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->settings,g_str_effect_settings,0,0,10000);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->duration,g_str_effect_duration,0,30,1000);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->limit,g_str_effect_limit,0,15,1000);
            MuseumTweakMenuAddItem(exhibit->menu,exhibit->track_ids,g_str_track_id_a,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->track_ids[1],g_str_track_id_b,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->track_ids[2],g_str_track_id_c,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->track_ids[3],g_str_track_id_d,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->track_ids[4],g_str_track_id_e,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->track_ids[5],g_str_track_id_f,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->track_ids[6],g_str_track_id_g,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->track_ids[7],g_str_track_id_h,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->track_ids[8],g_str_track_id_i,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->track_ids[9],g_str_track_id_j,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->track_ids[10],g_str_track_id_k,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->track_ids[11],g_str_track_id_l,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->track_ids[12],g_str_track_id_m,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->track_ids[13],g_str_track_id_n,0,-1,3);
            exhibit->completed=0;
        }
        ForceClaimNotice(1,0,1);
        if (!exhibit->menu || ((Moby *)(exhibit->menu))->oclass!=MOBY_CLASS_MUSEUM_TWEAK_MENU || ((Moby *)(exhibit->menu))->state==254 || ((Moby *)(exhibit->menu))->state==253) moby_set_state(obj,INFILTRATOR_LOCK_WAITS,-1);
        break;
    }
}
