#include "common.h"
#include "kill_counts.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "enums/level.h"
#include "enums/game_mode.h"
#include "enums/hero_anim.h"
#include "structs/checkpoint.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/save.h"
#include "structs/music.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "pvars/infiltrator_lock.h"
#include "enums/item_id.h"

extern CheckpointState g_level_checkpoint_l03;
/* infiltrator_lock_update_pal, the PAL copy of infiltrator_lock_update: the same C, where rename hero_set_move_state_l03 becomes hero_set_move_state_l03_pal; rename set_hero_animation becomes set_hero_animation_pal. */
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/render.h"
#include "game/audio.h"

typedef struct MuseumDisplayVars { char pad[0x6C]; unsigned short settings; } MuseumDisplayVars;

typedef struct MuseumDisplay { char pad[0x68]; MuseumDisplayVars *vars; } MuseumDisplay;

typedef struct MuseumExhibit {
    int childIds[2];
    int cleanupId;
    int trackIds[14];
    unsigned short settings;
    char pad46[2];
    int duration, limit;
    int music, volume;
    MuseumDisplay *display;
    char *pad5C;
    int completed, saved;
    int pad68;
    float fade;
    int resume;
} MuseumExhibit;

extern unsigned char g_moby_kill_counts[];
extern int g_current_map_index MACRO_ADDR;
extern unsigned char g_has_infiltrator;

extern WeaponRow g_weapon_table_l03[];
extern int g_infiltrator_lock_timer;
extern Moby *g_moby_pool_start_l03;
extern char g_level_data_block_d_gp[] SDATA(D_L03_001B0C70), g_level_data_block_e_gp[] SDATA(D_L03_001B0C80), g_level_data_block_f_gp[] SDATA(D_L03_001B0C90);
extern CameraSystem g_camera_l03;
extern float g_infiltrator_lock_angle NOT_SDA, g_white_fade_l03 MACRO_ADDR;
extern int g_current_game_mode_l03;
extern int g_path_puzzle_step_count MACRO_ADDR, g_path_puzzle_timer_max MACRO_ADDR, g_path_puzzle_duration MACRO_ADDR, g_path_puzzle_limit MACRO_ADDR;
extern int g_path_entries[][4];
extern void infiltrator_ball_spawn_for_moby(char *),moby_update_attached_child(char *),gadget_reset_state(char *);
extern int hero_set_move_state_l03_pal(int,int);
extern void set_hero_animation_pal(int,int,float);
extern voidSetCamera5Pose(void *,void *,int,int,int);
static __inline__ unsigned int AdvanceMuseumTimer(Moby *moby) {
    unsigned int ticks = moby->state_time;
    unsigned int old = ticks++;
    moby->state_time = ticks;
    return old;
}
/* Runs the Infiltrator lock: waits for the player to press the button, plays the camera move, starts the puzzle and marks the lock as opened when it is solved (PAL: 50 Hz timings). */
void infiltrator_lock_update_pal(Moby *obj) {
    MuseumExhibit *lock_vars = (MuseumExhibit *)obj->pvars;
    float vec[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    float rot[4] __attribute__((aligned(16)));
    float target[4] __attribute__((aligned(16)));
    switch (obj->state) {
    case 0: {
        int j, state;
        unsigned short id = (unsigned short)obj->uid;
        Moby *display_moby;
        if (g_level_checkpoint_l03.mobys.gone[(short)id]
            || (state = KILL_COUNT_BYTE(id), (id & 1) ? (state>>4)&7 : state&7)) {
            moby_set_state(obj,INFILTRATOR_LOCK_IS_OPEN,-1);
            moby_switch(obj,1);
            for (j=0;j<2;j++) if (lock_vars->childIds[j]!=-1) moby_switch(&g_moby_pool_start_l03[lock_vars->childIds[j]],1);
        } else {
            moby_set_state(obj,INFILTRATOR_LOCK_WAITS,-1);
            infiltrator_ball_spawn_for_moby(obj);
            display_moby=(char *)lock_vars->display;
            qcopy(display_moby->position,obj->position);
            display_moby->position[2]+=1.0f;
            ((Moby *)lock_vars->display)->flags|=1;
            ((Moby *)lock_vars->display)->in_view=0;
        }
        break;
    }
    case INFILTRATOR_LOCK_WAITS:
        if (g_hero.ground_moby!=obj || g_infiltrator_lock_timer<16 || !g_has_infiltrator) break;
        ForceClaimNotice(12,0x1342,1);
        if (!load_is_class_cached((&g_weapon_table_l03[g_item_slot_to_record[ITEM_INFILTRATOR]])->moby_class[0])) {
            LoadClassIntoFreeCacheSlot((&g_weapon_table_l03[g_item_slot_to_record[ITEM_INFILTRATOR]])->moby_class[0]);
            break;
        }
        if ((unsigned int)g_pad_state.pressed&PAD_TRIANGLE) {
            lock_vars->saved=g_hero.items[0].item_id;
            g_hero.pending_item[0]=ITEM_INFILTRATOR;
            moby_set_state(obj,INFILTRATOR_LOCK_TAKES_HERO,-1);
        }
        break;
    case INFILTRATOR_LOCK_TAKES_HERO: {
        unsigned int cameraState;
        if (moby_enters_state(obj)) {
            matrix_mul_vec3(vec,g_level_data_block_d_gp,obj->rot_rows);
            FastVecAdd(vec,vec,obj->position);
            hero_start_target_state(vec,0,FastAddRotations(obj->rot[2],PI));
        }
        cameraState=hero_get_target_state_kind();
        if (cameraState==2) moby_set_state(obj,INFILTRATOR_LOCK_TURNS_VIEW,-1);
        else if ((AdvanceMuseumTimer(obj)>=251)) {gadget_reset_state(obj);hero_start_loader_state(0);moby_set_state(obj,INFILTRATOR_LOCK_WAITS,-1);}
        else if (!cameraState) {gadget_reset_state(obj);moby_set_state(obj,INFILTRATOR_LOCK_WAITS,-1);}
        break;
    }
    case INFILTRATOR_LOCK_TURNS_VIEW:
        if (moby_enters_state(obj)) {
            PlayMobySound(0,0,obj);
            hero_set_move_state_l03_pal(HERO_STATE_STAND_STILL,0);set_hero_animation_pal(HERO_ANIM_INFILTRATOR_START,0,17.0f);
            FastVecSub(vec,(char *)g_camera_l03.pos,g_hero.motion.pos);
            matrix_mul_vec3(vec,vec,g_hero.inv_rot_matrix);
            SetCamera5Pose((char *)g_camera_l03.pos,(char *)g_camera_l03.pos,3,100,0);
            lock_vars->fade=0;
        }
        matrix_mul_vec3(vec,g_level_data_block_d_gp,obj->rot_rows);
        FastVecAdd(vec,vec,obj->position);
        FastVecSub(g_hero.motion.platform_delta,vec,g_hero.motion.pos);
        g_hero.motion.platform_delta[2]=0;
        vec_clamp_length(g_hero.motion.platform_delta,0.015000001f);
        StepAngleTowardTarget((&g_hero.motion.rot[2]),0,FastAddRotations(obj->rot[2],PI),PAL_SPEED(DEG(1)));
        g_hero.gadget_hold_timer=3;
        if ((g_hero.anim_flags&2) && g_hero.moby->next_seq==HERO_ANIM_INFILTRATOR_START) set_hero_animation_pal(HERO_ANIM_INFILTRATOR_LOOP,0,6.0f);
        if (g_hero.state.current!=HERO_STATE_STAND_STILL) {gadget_reset_state(obj);moby_set_state(obj,INFILTRATOR_LOCK_WAITS,-1);}
        matrix_mul_vec3(pos,g_level_data_block_e_gp,((Hero *)&g_hero));
        FastVecAdd(pos,pos,g_hero.motion.pos);
        qzero_nc(rot);
        matrix_mul_vec3(target,g_level_data_block_f_gp,((Hero *)&g_hero));
        FastVecAdd(target,target,g_hero.motion.pos);
        rot[2]=fast_arc_tan(target[0]-pos[0],target[1]-pos[1]);
        rot[1]=-fast_arc_tan(vec_distance_xy(pos,target),target[2]-pos[2]);
        object_copy_vector_to_selected(pos);cam_set_state_rotation(rot);
        if ((AdvanceMuseumTimer(obj)>=51)) {
            moby_set_state(obj,INFILTRATOR_LOCK_STARTS_PUZZLE,-1);
            lock_vars->resume=g_music_state.requested_track==-1?g_music_state.primary.track:g_music_state.requested_track;
            script_queue_keyed_request(lock_vars->music,lock_vars->volume);
        }
        break;
    case INFILTRATOR_LOCK_STARTS_PUZZLE: {
        unsigned int elapsed;
        if (moby_enters_state(obj)) {
            PlayMobySound(0,0,obj);
            g_camera_l03.fov_goal=DEG(1);
            cam_set_fov(25,CAM_FOV_LINEAR,DEG(1),0.005f,0.2f,0.0f);
        }
        g_hero.gadget_hold_timer=3;
        if (g_hero.state.current!=HERO_STATE_STAND_STILL) {gadget_reset_state(obj);moby_set_state(obj,INFILTRATOR_LOCK_WAITS,-1);break;}
        if ((AdvanceMuseumTimer(obj)<18)) break;
        ApproachValue(&lock_vars->fade,1.0f,PAL_SPEED(PER_SEC(7)));
        elapsed=obj->state_time;
        g_white_fade_l03=lock_vars->fade;
        if (elapsed<26) break;
        g_camera_l03.fov_goal=CAM_DEFAULT_FOV;
        cam_set_fov(1,CAM_FOV_SET,CAM_DEFAULT_FOV,0.005f,0.2f,0.0f);
        if (!game_mode_begin(GAME_MODE_PUZZLE, GAME_MODE_COMES_BACK,obj,0,0)) moby_set_state(obj,INFILTRATOR_LOCK_WAITS_FOR_PUZZLE,-1);
        break;
    }
    case INFILTRATOR_LOCK_WAITS_FOR_PUZZLE:
        if (g_current_game_mode_l03==GAME_MODE_PUZZLE) {
            int i;
            qzero_nc((char *)g_camera_l03.pos);
            infiltrator_ball_spawn_for_moby(obj);
            g_path_puzzle_step_count=0;
            /* Pointer arithmetic, not trackIds[i]: an array field of a BLKmode struct would form lockVars+0xC in its own
             * register ahead of the loop's duplicated exit test. The scalar globals leave the loop through load_mems. */
            for (i=0;i<14&&*(lock_vars->trackIds+i)>=0;i++) {
                g_path_entries[i][0]=*(lock_vars->trackIds+i);
                g_path_puzzle_step_count++;
                g_path_puzzle_duration=lock_vars->duration;
                g_path_puzzle_timer_max=lock_vars->duration+100;
                g_path_puzzle_limit=lock_vars->limit;
                lock_vars->display->vars->settings=lock_vars->settings;
            }
            ((Moby *)lock_vars->display)->flags&=~1;
            ((Moby *)lock_vars->display)->in_view=1;
            ((Moby *)lock_vars->display)->flags&=~0x80;
            set_identity_rotation_rows((char *)g_camera_l03.matrix[0]);
            vec_clear_128((char *)lock_vars->display+0xF0);
            ((Moby *)lock_vars->display)->rot[1]=-1.5707964f;
            euler_rotation_basis((char *)lock_vars->display+0xC0,(char *)lock_vars->display+0xF0);
            moby_set_state(obj,INFILTRATOR_LOCK_PUZZLE_RUNS,-1);
        } else if ((AdvanceMuseumTimer(obj)>=5)) {
            gadget_reset_state(obj);
            script_queue_keyed_request(lock_vars->resume,lock_vars->volume);
            moby_set_state(obj,INFILTRATOR_LOCK_WAITS,-1);
        }
        break;
    case INFILTRATOR_LOCK_PUZZLE_RUNS:
        if (g_current_game_mode_l03==GAME_MODE_PUZZLE) {set_identity_rotation_rows((char *)g_camera_l03.matrix[0]);moby_update_attached_child(obj);break;}
        gadget_reset_state(obj);
        script_queue_keyed_request(lock_vars->resume,lock_vars->volume);
        if (lock_vars->cleanupId!=-1) cam_reset_entry(lock_vars->cleanupId);
        if (lock_vars->completed) {
            moby_set_state(obj,INFILTRATOR_LOCK_IS_SOLVED,-1);
            if (obj->mission!=MISSION_NONE) {
                unsigned short id;
                unsigned char *saved_byte;
                id=(unsigned short)obj->uid;
                if (id&1) {saved_byte=&KILL_COUNT_BYTE(id);if (((*saved_byte>>4)&7)!=7) *saved_byte+=16;}
                else {saved_byte=&KILL_COUNT_BYTE(id);if ((*saved_byte&7)!=7) ++*saved_byte;}
            }
            if (g_current_map_index==LEVEL_GRELBIN) {
                int j;
                for (j=0;j<2;j++) if (lock_vars->childIds[j]!=-1) moby_switch(&g_moby_pool_start_l03[lock_vars->childIds[j]],1);
            }
        } else {hero_start_loader_state(0);moby_set_state(obj,INFILTRATOR_LOCK_WAITS,-1);}
        break;
    case INFILTRATOR_LOCK_IS_SOLVED: {
        int j;
        moby_switch(obj,1);
        for (j=0;j<2;j++) if (lock_vars->childIds[j]!=-1) moby_switch(&g_moby_pool_start_l03[lock_vars->childIds[j]],1);
        hero_start_loader_state(0);moby_set_state(obj,INFILTRATOR_LOCK_IS_OPEN,-1);
        break;
    }
    }
}
