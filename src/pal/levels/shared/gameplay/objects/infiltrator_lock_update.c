/* func_PAL_L03_003E8C80, the PAL copy of func_L03_003E4680: the same C, where rename func_L03_002C6F08 becomes func_PAL_L03_002C7068; rename func_L00_002D2168 becomes func_PAL_L00_002D2668. */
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
    int animation_id;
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
extern int hero_l03_set_move_state_pal(int,int);
extern void matrix_mul_vec3(void *,void *,void *),FastVecAdd(void *,void *,void *),FastVecSub(void *,void *,void *);
extern float FastAddRotations(float,float),fast_arc_tan(float,float),vec_distance_xy(void *,void *);
extern void hero_start_target_state(void *,int,float);
extern int hero_get_target_state_kind(void);
extern void set_hero_animation_pal(int,int,float),cam_set_value_target(int,int,float,float,float,float);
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
static __inline__ unsigned int AdvanceMuseumTimer(Moby *moby) {
    unsigned int value = moby->state_time;
    unsigned int old = value++;
    moby->state_time = value;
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
    int music, volume;
    MuseumDisplay *display;
    char *pad5C;
    int completed, saved;
    int pad68;
    float fade;
    int resume;
} MuseumExhibit;
/* Runs the Infiltrator lock: waits for the player to press the button, plays the camera move, starts the puzzle and marks the lock as opened when it is solved (PAL: 50 Hz timings). */
void infiltrator_lock_update_pal(Moby *moby) {
    MuseumExhibit *exhibit = (MuseumExhibit *)moby->pvars;
    float vec[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    float rot[4] __attribute__((aligned(16)));
    float target[4] __attribute__((aligned(16)));
    switch (moby->state) {
    case 0: {
        int j, state;
        unsigned short id = (unsigned short)moby->uid;
        char *display_moby;
        if (((MuseumCompletion *)g_trigger_l03_flags)->complete[(short)id]
            || (state = g_moby_nibble_table[((short)id>>1)+(g_current_map_index<<10)], (id & 1) ? (state>>4)&7 : state&7)) {
            moby_set_state(moby,8,-1);
            moby_set_flag_bit(moby,1);
            for (j=0;j<2;j++) if (exhibit->child_ids[j]!=-1) moby_set_flag_bit(g_moby_record_base+(exhibit->child_ids[j]<<8),1);
        } else {
            moby_set_state(moby,1,-1);
            infiltrator_ball_spawn_for_moby(moby);
            display_moby=(char *)exhibit->display;
            qcopy(display_moby+0x10,moby->position);
            *(float *)((u8 *)display_moby + 0x18)+=1.0f;
            *(unsigned short *)((u8 *)exhibit->display + 0x34)|=1;
            *(unsigned char *)((u8 *)exhibit->display + 0x31)=0;
        }
        break;
    }
    case 1:
        if (g_hero.ground_moby!=moby || g_infiltrator_lock_timer<16 || !g_focus_lock_flag) break;
        ForceClaimNotice(12,0x1342,1);
        if (!load_is_class_cached(((MuseumSound *)g_item_l03_record_table)[g_item_slot_to_record.mode].handle)) {
            LoadClassIntoFreeCacheSlot(((MuseumSound *)g_item_l03_record_table)[g_item_slot_to_record.mode].handle);
            break;
        }
        if (g_pad_state.buttons.words.high&0x10) {
            exhibit->saved=g_hero.items[0].item_id;
            g_hero.pending_item[0]=0x33;
            moby_set_state(moby,2,-1);
        }
        break;
    case 2: {
        unsigned int camera_state;
        if (flag_set_first_pending(moby)) {
            matrix_mul_vec3(vec,D_L03_001B0C70_gp,moby->rot_rows);
            FastVecAdd(vec,vec,moby->position);
            hero_start_target_state(vec,0,FastAddRotations(moby->rot[2],3.1415927f));
        }
        camera_state=hero_get_target_state_kind();
        if (camera_state==2) moby_set_state(moby,3,-1);
        else if ((AdvanceMuseumTimer(moby)>=251)) {gadget_reset_state(moby);hero_start_loader_state(0);moby_set_state(moby,1,-1);}
        else if (!camera_state) {gadget_reset_state(moby);moby_set_state(moby,1,-1);}
        break;
    }
    case 3:
        if (flag_set_first_pending(moby)) {
            PlayMobySound(0,0,moby);
            hero_l03_set_move_state_pal(HERO_STATE_STAND_STILL,0);set_hero_animation_pal(0x54,0,17.0f);
            FastVecSub(vec,g_camera_pose_buffer,(&g_hero.motion));
            matrix_mul_vec3(vec,vec,(g_hero.inv_rot_matrix));
            SetCamera5Pose(g_camera_pose_buffer,g_camera_pose_buffer,3,100,0);
            exhibit->fade=0;
        }
        matrix_mul_vec3(vec,D_L03_001B0C70_gp,moby->rot_rows);
        FastVecAdd(vec,vec,moby->position);
        FastVecSub((g_hero.motion.platform_delta),vec,(&g_hero.motion));
        g_hero.motion.platform_delta[2]=0;
        vec_clamp_length((g_hero.motion.platform_delta),0.015000001f);
        StepAngleTowardTarget((&g_hero.motion.rot[2]),0,FastAddRotations(moby->rot[2],3.1415927f),0.020943955f);
        g_hero.unk_222=3;
        if ((g_hero.anim_flags&2) && g_hero.moby->next_seq==0x54) set_hero_animation_pal(0x55,0,6.0f);
        if (g_hero.state.current!=HERO_STATE_STAND_STILL) {gadget_reset_state(moby);moby_set_state(moby,1,-1);}
        matrix_mul_vec3(pos,D_L03_001B0C80_gp,((MuseumPlayer *)&g_hero));
        FastVecAdd(pos,pos,(&g_hero.motion));
        qzero_nc(rot);
        matrix_mul_vec3(target,D_L03_001B0C90_gp,((MuseumPlayer *)&g_hero));
        FastVecAdd(target,target,(&g_hero.motion));
        rot[2]=fast_arc_tan(target[0]-pos[0],target[1]-pos[1]);
        rot[1]=-fast_arc_tan(vec_distance_xy(pos,target),target[2]-pos[2]);
        object_copy_vector_to_selected(pos);cam_set_state_rotation(rot);
        if ((AdvanceMuseumTimer(moby)>=51)) {
            moby_set_state(moby,4,-1);
            exhibit->resume=g_music_state.a==-1?g_music_state.b:g_music_state.a;
            script_queue_keyed_request(exhibit->music,exhibit->volume);
        }
        break;
    case 4: {
        unsigned int elapsed;
        if (flag_set_first_pending(moby)) {
            PlayMobySound(0,0,moby);
            g_infiltrator_lock_angle=0.017453294f;
            cam_set_value_target(25,1,0.017453294f,0.005f,0.2f,0.0f);
        }
        g_hero.unk_222=3;
        if (g_hero.state.current!=HERO_STATE_STAND_STILL) {gadget_reset_state(moby);moby_set_state(moby,1,-1);break;}
        if ((AdvanceMuseumTimer(moby)<18)) break;
        ApproachValue(&exhibit->fade,1.0f,0.14000002f);
        elapsed=moby->state_time;
        g_infiltrator_lock_fade=exhibit->fade;
        if (elapsed<26) break;
        g_infiltrator_lock_angle=1.1243411f;
        cam_set_value_target(1,0,1.1243411f,0.005f,0.2f,0.0f);
        if (!request_begin_slot(7,1,moby,0,0)) moby_set_state(moby,5,-1);
        break;
    }
    case 5:
        if (g_hero_l03_mode==7) {
            int i;
            qzero_nc(g_camera_pose_buffer);
            infiltrator_ball_spawn_for_moby(moby);
            g_path_puzzle_step_count=0;
            /* Pointer arithmetic, not trackIds[i]: an array field of a BLKmode struct would form st+0xC in its own
             * register ahead of the loop's duplicated exit test. The scalar globals leave the loop through load_mems. */
            for (i=0;i<14&&*(exhibit->track_ids+i)>=0;i++) {
                g_path_entries[i][0]=*(exhibit->track_ids+i);
                g_path_puzzle_step_count++;
                g_path_puzzle_duration=exhibit->duration;
                g_path_puzzle_timer_max=exhibit->duration+100;
                g_path_puzzle_limit=exhibit->limit;
                exhibit->display->vars->settings=exhibit->settings;
            }
            *(unsigned short *)((u8 *)exhibit->display + 0x34)&=~1;
            *(unsigned char *)((u8 *)exhibit->display + 0x31)=1;
            *(unsigned short *)((u8 *)exhibit->display + 0x34)&=~0x80;
            set_identity_rotation_rows(g_moby_basis_matrix);
            vec_clear_128((char *)exhibit->display+0xF0);
            *(float *)((u8 *)exhibit->display + 0xF4)=-1.5707964f;
            euler_rotation_basis((char *)exhibit->display+0xC0,(char *)exhibit->display+0xF0);
            moby_set_state(moby,6,-1);
        } else if ((AdvanceMuseumTimer(moby)>=5)) {
            gadget_reset_state(moby);
            script_queue_keyed_request(exhibit->resume,exhibit->volume);
            moby_set_state(moby,1,-1);
        }
        break;
    case 6:
        if (g_hero_l03_mode==7) {set_identity_rotation_rows(g_moby_basis_matrix);moby_update_attached_child(moby);break;}
        gadget_reset_state(moby);
        script_queue_keyed_request(exhibit->resume,exhibit->volume);
        if (exhibit->cleanup_id!=-1) cam_reset_entry(exhibit->cleanup_id);
        if (exhibit->completed) {
            moby_set_state(moby,7,-1);
            if (moby->mission!=255) {
                unsigned short id;
                unsigned char *nibble_ptr;
                id=(unsigned short)moby->uid;
                if (id&1) {nibble_ptr=g_moby_nibble_table+(((short)id>>1)+(g_current_map_index<<10));if (((*nibble_ptr>>4)&7)!=7) *nibble_ptr+=16;}
                else {nibble_ptr=g_moby_nibble_table+(((short)id>>1)+(g_current_map_index<<10));if ((*nibble_ptr&7)!=7) ++*nibble_ptr;}
            }
            if (g_current_map_index==19) {
                int j;
                for (j=0;j<2;j++) if (exhibit->child_ids[j]!=-1) moby_set_flag_bit(g_moby_record_base+(exhibit->child_ids[j]<<8),1);
            }
        } else {hero_start_loader_state(0);moby_set_state(moby,1,-1);}
        break;
    case 7: {
        int j;
        moby_set_flag_bit(moby,1);
        for (j=0;j<2;j++) if (exhibit->child_ids[j]!=-1) moby_set_flag_bit(g_moby_record_base+(exhibit->child_ids[j]<<8),1);
        hero_start_loader_state(0);moby_set_state(moby,8,-1);
        break;
    }
    }
}
