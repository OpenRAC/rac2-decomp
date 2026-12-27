#include "common.h"
#include "enums/text_id.h"
#include "kill_counts.h"
#include "structs/camera.h"
#include "units.h"
#include "enums/level.h"
#include "enums/game_mode.h"
#include "enums/hero_anim.h"
#include "structs/checkpoint.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "pvars/infiltrator_lock.h"
#include "enums/item_id.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/animation.h"
#include "game/save.h"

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
extern char *museum_tweak_menu_spawn(char *);
extern void MuseumTweakMenuAddItem(char *,void *,void *,int,int,int);
/* Increments the moby's 16-bit state timer at +0x96 and returns the value it had before. */
static __inline__ unsigned int AdvanceMuseumTimer(Moby *moby) {
    unsigned int ticks = moby->state_time;
    unsigned int old_ticks = ticks++;
    moby->state_time = ticks;
    return old_ticks;
}
typedef struct MuseumDisplayVars { char pad[0x6C]; unsigned short settings; } MuseumDisplayVars;
typedef struct MuseumDisplay { char pad[0x68]; MuseumDisplayVars *vars; } MuseumDisplay;
typedef struct MuseumExhibit {
    int childIds[2];
    int cleanupId;
    int trackIds[14];
    unsigned short settings;
    char pad46[2];
    int duration, limit;
    MuseumDisplay *display;
    char *menu;
    int completed, saved;
    int pad60;
    float fade;
} MuseumExhibit;
/* Update for a museum exhibit: waits for the player to use it, walks the hero into place, plays
   the camera move and fade, runs the exhibit's effect tracks, then records it as completed. A
   button combination opens a tweak menu for its settings. */
void museum_exhibit_update(Moby *moby) {
    MuseumExhibit *exhibit = (MuseumExhibit *)moby->pvars;
    float point[4] __attribute__((aligned(16)));
    float camera_pos[4] __attribute__((aligned(16)));
    float camera_rot[4] __attribute__((aligned(16)));
    float look_at[4] __attribute__((aligned(16)));
    /* States: 0 set up, 1 wait for use, 2-4 approach and camera, 5-6 exhibit running, 7-8 done,
       9 tweak menu. */
    switch (moby->state) {
    case 0: {
        int j, save_bits;
        unsigned short uid = (unsigned short)moby->uid;
        Moby *display_moby;
        if (g_level_checkpoint_l30.mobys.gone[(short)uid]
            || (save_bits = KILL_COUNT_BYTE(uid), (uid & 1) ? (save_bits>>4)&7 : save_bits&7)) {
            moby_set_state(moby,INFILTRATOR_LOCK_IS_OPEN,-1);
            moby_switch(moby,1);
            for (j=0;j<2;j++) if (exhibit->childIds[j]!=-1) moby_switch(&g_moby_pool_start_l30[exhibit->childIds[j]],1);
        } else {
            moby_set_state(moby,INFILTRATOR_LOCK_WAITS,-1);
            museum_effect_object_spawn(moby);
            display_moby=(char *)exhibit->display;
            qcopy(display_moby->position,moby->position);
            display_moby->position[2]+=1.0f;
            ((Moby *)exhibit->display)->flags|=1;
            ((Moby *)exhibit->display)->in_view=0;
        }
        break;
    }
    case INFILTRATOR_LOCK_WAITS:
        if (g_hero.ground_moby!=moby || g_hero_focus_frame_count<16 || !g_has_infiltrator) break;
        ForceClaimNotice(12,TEXT_CREATE_YOUR_OWN_INFILTRATOR_PUZZLE,1);
        if (!load_is_class_cached((&g_weapon_table_l30[g_item_slot_to_record[ITEM_INFILTRATOR]])->moby_class[0])) {
            LoadClassIntoFreeCacheSlot((&g_weapon_table_l30[g_item_slot_to_record[ITEM_INFILTRATOR]])->moby_class[0]);
            break;
        }
        if ((unsigned int)g_pad_state.pressed&PAD_TRIANGLE) {
            exhibit->saved=g_hero.items[0].item_id;
            g_hero.pending_item[0]=ITEM_INFILTRATOR;
            moby_set_state(moby,INFILTRATOR_LOCK_TAKES_HERO,-1);
        } else if ((g_current_map_index==21 || g_current_map_index==LEVEL_INSOMNIAC_MUSEUM) && ((*(unsigned long long *)&g_pad_state.held&(PAD_L2 | PAD_R2))==3)) moby_set_state(moby,INFILTRATOR_LOCK_SHOWS_MENU,-1);
        break;
    case INFILTRATOR_LOCK_TAKES_HERO: {
        unsigned int move_result;
        if (moby_enters_state(moby)) {
            matrix_mul_vec3(point,g_str_unused_label_a_gp,moby->rot_rows);
            FastVecAdd(point,point,moby->position);
            hero_start_target_state(point,0,FastAddRotations(moby->rot[2],PI));
        }
        move_result=hero_get_target_state_kind();
        if (move_result==2) moby_set_state(moby,INFILTRATOR_LOCK_TURNS_VIEW,-1);
        else if ((AdvanceMuseumTimer(moby)>=301)) {hero_start_loader_state(0);moby_set_state(moby,INFILTRATOR_LOCK_WAITS,-1);}
        else if (!move_result) moby_set_state(moby,INFILTRATOR_LOCK_WAITS,-1);
        break;
    }
    case INFILTRATOR_LOCK_TURNS_VIEW:
        if (moby_enters_state(moby)) {
            hero_set_move_state_l00(HERO_STATE_STAND_STILL,0);set_hero_animation(HERO_ANIM_INFILTRATOR_START,0,20.0f);
            FastVecSub(point,(char *)g_camera_l30.pos,g_hero.motion.pos);
            matrix_mul_vec3(point,point,g_hero.inv_rot_matrix);
            SetCamera5Pose((char *)g_camera_l30.pos,(char *)g_camera_l30.pos,3,120,0);
            exhibit->fade=0;
        }
        matrix_mul_vec3(point,g_str_unused_label_a_gp,moby->rot_rows);
        FastVecAdd(point,point,moby->position);
        FastVecSub(g_hero.motion.platform_delta,point,g_hero.motion.pos);
        g_hero.motion.platform_delta[2]=0;
        vec_clamp_length(g_hero.motion.platform_delta,PER_SEC(0.75f));
        StepAngleTowardTarget((&g_hero.motion.rot[2]),0,FastAddRotations(moby->rot[2],PI),PER_SEC(DEG(60)));
        g_hero.gadget_hold_timer=3;
        if ((g_hero.anim_flags&2) && g_hero.moby->next_seq==HERO_ANIM_INFILTRATOR_START) set_hero_animation(HERO_ANIM_INFILTRATOR_LOOP,0,7.0f);
        if (g_hero.state.current!=HERO_STATE_STAND_STILL) moby_set_state(moby,INFILTRATOR_LOCK_WAITS,-1);
        matrix_mul_vec3(camera_pos,g_str_unused_label_b_gp,((Hero *)&g_hero));
        FastVecAdd(camera_pos,camera_pos,g_hero.motion.pos);
        qzero_nc(camera_rot);
        matrix_mul_vec3(look_at,g_str_unused_label_c_gp,((Hero *)&g_hero));
        FastVecAdd(look_at,look_at,g_hero.motion.pos);
        camera_rot[2]=fast_arc_tan(look_at[0]-camera_pos[0],look_at[1]-camera_pos[1]);
        camera_rot[1]=-fast_arc_tan(vec_distance_xy(camera_pos,look_at),look_at[2]-camera_pos[2]);
        object_copy_vector_to_selected(camera_pos);cam_set_state_rotation(camera_rot);
        if ((AdvanceMuseumTimer(moby)>=61)) moby_set_state(moby,INFILTRATOR_LOCK_STARTS_PUZZLE,-1);
        break;
    case INFILTRATOR_LOCK_STARTS_PUZZLE: {
        unsigned int elapsed;
        if (moby_enters_state(moby)) {
            g_camera_l30.fov_goal=DEG(1);
            cam_set_fov(30,CAM_FOV_LINEAR,DEG(1),0.005f,0.2f,0.0f);
        }
        g_hero.gadget_hold_timer=3;
        if ((AdvanceMuseumTimer(moby)<21)) break;
        ApproachValue(&exhibit->fade,1.0f,PER_SEC(7));
        elapsed=moby->state_time;
        g_white_fade_l30=exhibit->fade;
        if (elapsed<31) break;
        g_camera_l30.fov_goal=CAM_DEFAULT_FOV;
        cam_set_fov(1,CAM_FOV_SET,CAM_DEFAULT_FOV,0.005f,0.2f,0.0f);
        if (!game_mode_begin(GAME_MODE_PUZZLE, GAME_MODE_COMES_BACK,moby,0,0)) moby_set_state(moby,INFILTRATOR_LOCK_WAITS_FOR_PUZZLE,-1);
        break;
    }
    case INFILTRATOR_LOCK_WAITS_FOR_PUZZLE:
        if (g_current_game_mode_l30==7) {
            int i;
            museum_effect_object_spawn(moby);
            g_path_puzzle_step_count_l30=0;
            /* Pointer arithmetic, not trackIds[i]: an array field of a BLKmode struct would form st+0xC in its own
             * register ahead of the loop's duplicated exit test. The scalar globals leave the loop through load_mems. */
            for (i=0;i<14&&*(exhibit->trackIds+i)>=0;i++) {
                g_path_entries_l30[i][0]=*(exhibit->trackIds+i);
                g_path_puzzle_step_count_l30++;
                g_path_puzzle_duration_l30=exhibit->duration;
                g_path_puzzle_timer_max_l30=exhibit->duration+120;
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
            moby_set_state(moby,INFILTRATOR_LOCK_PUZZLE_RUNS,-1);
        } else if ((AdvanceMuseumTimer(moby)>=6)) moby_set_state(moby,INFILTRATOR_LOCK_WAITS,-1);
        break;
    case INFILTRATOR_LOCK_PUZZLE_RUNS:
        if (g_current_game_mode_l30==7) {set_identity_rotation_rows((char *)g_camera_l30.matrix[0]);museum_effect_holder_update(moby);break;}
        museum_effect_object_release(moby);
        if (exhibit->cleanupId!=-1) cam_reset_entry(exhibit->cleanupId);
        if (exhibit->completed) {
            unsigned short uid;
            unsigned char *save_byte;
            moby_set_state(moby,INFILTRATOR_LOCK_IS_SOLVED,-1);
            if (moby->mission==MISSION_NONE) break;
            uid=(unsigned short)moby->uid;
            if (uid&1) {save_byte=&KILL_COUNT_BYTE(uid);if (((*save_byte>>4)&7)!=7) *save_byte+=16;}
            else {save_byte=&KILL_COUNT_BYTE(uid);if ((*save_byte&7)!=7) ++*save_byte;}
        } else {hero_start_loader_state(0);moby_set_state(moby,INFILTRATOR_LOCK_WAITS,-1);}
        break;
    case INFILTRATOR_LOCK_IS_SOLVED: {
        int j;
        moby_switch(moby,1);
        for (j=0;j<2;j++) if (exhibit->childIds[j]!=-1) moby_switch(&g_moby_pool_start_l30[exhibit->childIds[j]],1);
        hero_start_loader_state(0);moby_set_state(moby,INFILTRATOR_LOCK_IS_OPEN,-1);
        break;
    }
    case INFILTRATOR_LOCK_IS_OPEN:
        if ((*(unsigned long long *)&g_pad_state.held&(PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1))==15) moby_set_state(moby,INFILTRATOR_LOCK_SHOWS_MENU,-1);
        break;
    case INFILTRATOR_LOCK_SHOWS_MENU:
        if (moby_enters_state(moby)) {
            exhibit->menu=museum_tweak_menu_spawn(moby);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->settings,g_str_effect_settings,0,0,10000);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->duration,g_str_effect_duration,0,30,1000);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->limit,g_str_effect_limit,0,15,1000);
            MuseumTweakMenuAddItem(exhibit->menu,exhibit->trackIds,g_str_track_id_a,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->trackIds[1],g_str_track_id_b,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->trackIds[2],g_str_track_id_c,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->trackIds[3],g_str_track_id_d,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->trackIds[4],g_str_track_id_e,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->trackIds[5],g_str_track_id_f,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->trackIds[6],g_str_track_id_g,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->trackIds[7],g_str_track_id_h,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->trackIds[8],g_str_track_id_i,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->trackIds[9],g_str_track_id_j,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->trackIds[10],g_str_track_id_k,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->trackIds[11],g_str_track_id_l,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->trackIds[12],g_str_track_id_m,0,-1,3);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->trackIds[13],g_str_track_id_n,0,-1,3);
            exhibit->completed=0;
        }
        ForceClaimNotice(1,0,1);
        if (!exhibit->menu || ((Moby *)(exhibit->menu))->oclass!=0x118A || ((Moby *)(exhibit->menu))->state==254 || ((Moby *)(exhibit->menu))->state==253) moby_set_state(moby,INFILTRATOR_LOCK_WAITS,-1);
        break;
    }
}
