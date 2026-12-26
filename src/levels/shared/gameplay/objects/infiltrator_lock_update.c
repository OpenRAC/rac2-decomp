#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef struct MuseumPlayer {
    char pad00[0x40];
    float matrix40[16];
    float position[4];
    char pad90[8];
    float rotation[4];
    char padA8[0x58];
    float velocity[4];
    char pad110[0x112];
    short mode;
    char pad224[0x118];
    char *focus;
    char pad340[0x8E8];
    int flags;
    char padC2C[0x61C];
    int saved;
    char pad124C[0x1044];
    char *animation;
    int animationId;
    char pad2298[0x30];
    int action;
} MuseumPlayer;
typedef struct MuseumInput {
    char pad[0x1A0];
    union { unsigned long long mask; struct { unsigned low, high; } words; } buttons;
} MuseumInput;
extern MuseumInput g_pad_state;
typedef struct MuseumGameState { char pad[0x33]; unsigned char mode; } MuseumGameState;
extern MuseumGameState g_item_slot_to_record;
extern unsigned char g_moby_nibble_table[];
extern int g_current_map_index MACRO_ADDR;
extern unsigned char g_focus_lock_flag;
typedef struct MuseumCompletion { char pad[0x464]; unsigned char complete[0]; } MuseumCompletion;
extern char g_trigger_l03_flags[];
typedef struct MuseumSound { char pad[0x14]; int handle; char rest[0xC8]; } MuseumSound;
extern char g_item_l03_record_table[];
extern int g_infiltrator_lock_timer;
extern char *g_moby_record_base;
extern char D_L03_001B0C70_gp[] SDATA(D_L03_001B0C70), D_L03_001B0C80_gp[] SDATA(D_L03_001B0C80), D_L03_001B0C90_gp[] SDATA(D_L03_001B0C90);
extern char g_camera_pose_buffer[], g_moby_basis_matrix[];
extern float g_infiltrator_lock_angle NOT_SDA, g_infiltrator_lock_fade MACRO_ADDR;
extern int g_hero_l03_mode;
extern int g_path_puzzle_step_count MACRO_ADDR, g_path_puzzle_timer_max MACRO_ADDR, g_path_puzzle_duration MACRO_ADDR, g_path_puzzle_limit MACRO_ADDR;
extern int g_path_entries[][4];
extern void moby_set_state(char *,int,int), moby_set_flag_bit(char *,int);
extern int flag_set_first_pending(char *);
extern void infiltrator_ball_spawn_for_moby(char *),moby_update_attached_child(char *),gadget_reset_state(char *);
extern int ForceClaimNotice(int,int,int);
extern int load_is_class_cached(int);
extern void LoadClassIntoFreeCacheSlot(int),hero_start_loader_state(int);
extern int hero_l03_set_move_state(int,int);
extern void matrix_mul_vec3(void *,void *,void *),FastVecAdd(void *,void *,void *),FastVecSub(void *,void *,void *);
extern float FastAddRotations(float,float),fast_arc_tan(float,float),vec_distance_xy(void *,void *);
extern void hero_start_target_state(void *,int,float);
extern int hero_get_target_state_kind(void);
extern void set_hero_animation(int,int,float),cam_set_value_target(int,int,float,float,float,float);
extern void SetCamera5Pose(void *,void *,int,int,int),object_copy_vector_to_selected(void *),cam_set_state_rotation(void *);
extern void vec_clamp_length(void *,float);
extern void StepAngleTowardTarget(void *,int,float,float);
extern float ApproachValue(float *,float,float);
extern int request_begin_slot(int,int,char *,int,int);
extern void set_identity_rotation_rows(void *),vec_clear_128(void *),euler_rotation_basis(void *,void *),cam_reset_entry(int);
extern int PlayMobySound(int,int,char *);
extern void script_queue_keyed_request(int,int);
extern void object_copy_vector_to_selected(void *),cam_set_state_rotation(void *),SetCamera5Pose(void *,void *,int,int,int);
typedef struct { char pad[0x3C]; short a; char p3e[10]; short b; } MenuState;
extern MenuState g_music_state;
/* Adds one to the moby's halfword timer at +0x96 and returns the value it had before. */
static __inline__ unsigned int AdvanceMuseumTimer(Moby *moby) {
    unsigned int ticks = moby->state_time;
    unsigned int previous_ticks = ticks++;
    moby->state_time = ticks;
    return previous_ticks;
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
    int music, volume;
    MuseumDisplay *display;
    char *pad5C;
    int completed, saved;
    int pad68;
    float fade;
    int resume;
} MuseumExhibit;
/* Runs the Infiltrator lock (moby class 2857): waits for the player to press the button, plays the camera move, starts the puzzle and marks the lock as opened when it is solved. */
void infiltrator_lock_update(Moby *obj) {
    MuseumExhibit *lock_vars = (MuseumExhibit *)obj->pvars;
    float vec[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    float rot[4] __attribute__((aligned(16)));
    float target[4] __attribute__((aligned(16)));
    switch (obj->state) {
    case 0: {
        int j, state;
        unsigned short id = (unsigned short)obj->uid;
        char *display_moby;
        if (((MuseumCompletion *)g_trigger_l03_flags)->complete[(short)id]
            || (state = g_moby_nibble_table[((short)id>>1)+(g_current_map_index<<10)], (id & 1) ? (state>>4)&7 : state&7)) {
            moby_set_state(obj,8,-1);
            moby_set_flag_bit(obj,1);
            for (j=0;j<2;j++) if (lock_vars->childIds[j]!=-1) moby_set_flag_bit(g_moby_record_base+(lock_vars->childIds[j]<<8),1);
        } else {
            moby_set_state(obj,1,-1);
            infiltrator_ball_spawn_for_moby(obj);
            display_moby=(char *)lock_vars->display;
            qcopy(display_moby+0x10,obj->position);
            *(float *)((u8 *)display_moby + 0x18)+=1.0f;
            *(unsigned short *)((u8 *)lock_vars->display + 0x34)|=1;
            *(unsigned char *)((u8 *)lock_vars->display + 0x31)=0;
        }
        break;
    }
    case 1:
        if (g_hero.ground_moby!=obj || g_infiltrator_lock_timer<16 || !g_focus_lock_flag) break;
        ForceClaimNotice(12,0x27F0,1);
        if (!load_is_class_cached(((MuseumSound *)g_item_l03_record_table)[g_item_slot_to_record.mode].handle)) {
            LoadClassIntoFreeCacheSlot(((MuseumSound *)g_item_l03_record_table)[g_item_slot_to_record.mode].handle);
            break;
        }
        if (g_pad_state.buttons.words.high&0x10) {
            lock_vars->saved=g_hero.items[0].item_id;
            g_hero.pending_item[0]=0x33;
            moby_set_state(obj,2,-1);
        }
        break;
    case 2: {
        unsigned int cameraState;
        if (flag_set_first_pending(obj)) {
            matrix_mul_vec3(vec,D_L03_001B0C70_gp,obj->rot_rows);
            FastVecAdd(vec,vec,obj->position);
            hero_start_target_state(vec,0,FastAddRotations(obj->rot[2],3.1415927f));
        }
        cameraState=hero_get_target_state_kind();
        if (cameraState==2) moby_set_state(obj,3,-1);
        else if ((AdvanceMuseumTimer(obj)>=301)) {gadget_reset_state(obj);hero_start_loader_state(0);moby_set_state(obj,1,-1);}
        else if (!cameraState) {gadget_reset_state(obj);moby_set_state(obj,1,-1);}
        break;
    }
    case 3:
        if (flag_set_first_pending(obj)) {
            PlayMobySound(0,0,obj);
            hero_l03_set_move_state(HERO_STATE_STAND_STILL,0);set_hero_animation(0x54,0,20.0f);
            FastVecSub(vec,g_camera_pose_buffer,(&g_hero.motion));
            matrix_mul_vec3(vec,vec,(g_hero.inv_rot_matrix));
            SetCamera5Pose(g_camera_pose_buffer,g_camera_pose_buffer,3,120,0);
            lock_vars->fade=0;
        }
        matrix_mul_vec3(vec,D_L03_001B0C70_gp,obj->rot_rows);
        FastVecAdd(vec,vec,obj->position);
        FastVecSub((g_hero.motion.platform_delta),vec,(&g_hero.motion));
        g_hero.motion.platform_delta[2]=0;
        vec_clamp_length((g_hero.motion.platform_delta),0.012500001f);
        StepAngleTowardTarget((&g_hero.motion.rot[2]),0,FastAddRotations(obj->rot[2],3.1415927f),0.017453296f);
        g_hero.unk_222=3;
        if ((g_hero.anim_flags&2) && g_hero.moby->next_seq==0x54) set_hero_animation(0x55,0,7.0f);
        if (g_hero.state.current!=HERO_STATE_STAND_STILL) {gadget_reset_state(obj);moby_set_state(obj,1,-1);}
        matrix_mul_vec3(pos,D_L03_001B0C80_gp,((MuseumPlayer *)&g_hero));
        FastVecAdd(pos,pos,(&g_hero.motion));
        qzero_nc(rot);
        matrix_mul_vec3(target,D_L03_001B0C90_gp,((MuseumPlayer *)&g_hero));
        FastVecAdd(target,target,(&g_hero.motion));
        rot[2]=fast_arc_tan(target[0]-pos[0],target[1]-pos[1]);
        rot[1]=-fast_arc_tan(vec_distance_xy(pos,target),target[2]-pos[2]);
        object_copy_vector_to_selected(pos);cam_set_state_rotation(rot);
        if ((AdvanceMuseumTimer(obj)>=61)) {
            moby_set_state(obj,4,-1);
            lock_vars->resume=g_music_state.a==-1?g_music_state.b:g_music_state.a;
            script_queue_keyed_request(lock_vars->music,lock_vars->volume);
        }
        break;
    case 4: {
        unsigned int elapsed;
        if (flag_set_first_pending(obj)) {
            PlayMobySound(0,0,obj);
            g_infiltrator_lock_angle=0.017453294f;
            cam_set_value_target(30,1,0.017453294f,0.005f,0.2f,0.0f);
        }
        g_hero.unk_222=3;
        if (g_hero.state.current!=HERO_STATE_STAND_STILL) {gadget_reset_state(obj);moby_set_state(obj,1,-1);break;}
        if ((AdvanceMuseumTimer(obj)<21)) break;
        ApproachValue(&lock_vars->fade,1.0f,0.116666675f);
        elapsed=obj->state_time;
        g_infiltrator_lock_fade=lock_vars->fade;
        if (elapsed<31) break;
        g_infiltrator_lock_angle=1.1243411f;
        cam_set_value_target(1,0,1.1243411f,0.005f,0.2f,0.0f);
        if (!request_begin_slot(7,1,obj,0,0)) moby_set_state(obj,5,-1);
        break;
    }
    case 5:
        if (g_hero_l03_mode==7) {
            int i;
            qzero_nc(g_camera_pose_buffer);
            infiltrator_ball_spawn_for_moby(obj);
            g_path_puzzle_step_count=0;
            /* Pointer arithmetic, not trackIds[i]: an array field of a BLKmode struct would form lockVars+0xC in its own
             * register ahead of the loop's duplicated exit test. The scalar globals leave the loop through load_mems. */
            for (i=0;i<14&&*(lock_vars->trackIds+i)>=0;i++) {
                g_path_entries[i][0]=*(lock_vars->trackIds+i);
                g_path_puzzle_step_count++;
                g_path_puzzle_duration=lock_vars->duration;
                g_path_puzzle_timer_max=lock_vars->duration+120;
                g_path_puzzle_limit=lock_vars->limit;
                lock_vars->display->vars->settings=lock_vars->settings;
            }
            *(unsigned short *)((u8 *)lock_vars->display + 0x34)&=~1;
            *(unsigned char *)((u8 *)lock_vars->display + 0x31)=1;
            *(unsigned short *)((u8 *)lock_vars->display + 0x34)&=~0x80;
            set_identity_rotation_rows(g_moby_basis_matrix);
            vec_clear_128((char *)lock_vars->display+0xF0);
            *(float *)((u8 *)lock_vars->display + 0xF4)=-1.5707964f;
            euler_rotation_basis((char *)lock_vars->display+0xC0,(char *)lock_vars->display+0xF0);
            moby_set_state(obj,6,-1);
        } else if ((AdvanceMuseumTimer(obj)>=6)) {
            gadget_reset_state(obj);
            script_queue_keyed_request(lock_vars->resume,lock_vars->volume);
            moby_set_state(obj,1,-1);
        }
        break;
    case 6:
        if (g_hero_l03_mode==7) {set_identity_rotation_rows(g_moby_basis_matrix);moby_update_attached_child(obj);break;}
        gadget_reset_state(obj);
        script_queue_keyed_request(lock_vars->resume,lock_vars->volume);
        if (lock_vars->cleanupId!=-1) cam_reset_entry(lock_vars->cleanupId);
        if (lock_vars->completed) {
            moby_set_state(obj,7,-1);
            if (obj->mission!=MISSION_NONE) {
                unsigned short id;
                unsigned char *saved_byte;
                id=(unsigned short)obj->uid;
                if (id&1) {saved_byte=g_moby_nibble_table+(((short)id>>1)+(g_current_map_index<<10));if (((*saved_byte>>4)&7)!=7) *saved_byte+=16;}
                else {saved_byte=g_moby_nibble_table+(((short)id>>1)+(g_current_map_index<<10));if ((*saved_byte&7)!=7) ++*saved_byte;}
            }
            if (g_current_map_index==19) {
                int j;
                for (j=0;j<2;j++) if (lock_vars->childIds[j]!=-1) moby_set_flag_bit(g_moby_record_base+(lock_vars->childIds[j]<<8),1);
            }
        } else {hero_start_loader_state(0);moby_set_state(obj,1,-1);}
        break;
    case 7: {
        int j;
        moby_set_flag_bit(obj,1);
        for (j=0;j<2;j++) if (lock_vars->childIds[j]!=-1) moby_set_flag_bit(g_moby_record_base+(lock_vars->childIds[j]<<8),1);
        hero_start_loader_state(0);moby_set_state(obj,8,-1);
        break;
    }
    }
}
