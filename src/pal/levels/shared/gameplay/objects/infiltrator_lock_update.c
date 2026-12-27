#include "common.h"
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
#include "enums/item_id.h"

extern CheckpointState g_level_l03_checkpoint;
/* infiltrator_lock_update_pal, the PAL copy of infiltrator_lock_update: the same C, where rename hero_l03_set_move_state becomes hero_l03_set_move_state_pal; rename set_hero_animation becomes set_hero_animation_pal. */
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/render.h"
#include "game/audio.h"
extern unsigned char g_moby_nibble_table[];
extern int g_current_map_index MACRO_ADDR;
extern unsigned char g_focus_lock_flag;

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
extern void hero_start_loader_state(int);
extern int hero_l03_set_move_state_pal(int,int);
extern void set_hero_animation_pal(int,int,float);
extern void euler_rotation_basis(void *,void *);
extern voidSetCamera5Pose(void *,void *,int,int,int);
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
        if (g_level_l03_checkpoint.mobys.gone[(short)id]
            || (state = g_moby_nibble_table[((short)id>>1)+(g_current_map_index<<10)], (id & 1) ? (state>>4)&7 : state&7)) {
            moby_set_state(moby,8,-1);
            moby_set_flag_bit(moby,1);
            for (j=0;j<2;j++) if (exhibit->child_ids[j]!=-1) moby_set_flag_bit(&g_moby_pool_start_l03[exhibit->child_ids[j]],1);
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
        if (!load_is_class_cached((&g_weapon_table_l03[g_item_slot_to_record[ITEM_INFILTRATOR]])->moby_class[0])) {
            LoadClassIntoFreeCacheSlot((&g_weapon_table_l03[g_item_slot_to_record[ITEM_INFILTRATOR]])->moby_class[0]);
            break;
        }
        if ((unsigned int)g_pad_state.pressed&PAD_TRIANGLE) {
            exhibit->saved=g_hero.items[0].item_id;
            g_hero.pending_item[0]=ITEM_INFILTRATOR;
            moby_set_state(moby,2,-1);
        }
        break;
    case 2: {
        unsigned int camera_state;
        if (flag_set_first_pending(moby)) {
            matrix_mul_vec3(vec,g_level_data_block_d_gp,moby->rot_rows);
            FastVecAdd(vec,vec,moby->position);
            hero_start_target_state(vec,0,FastAddRotations(moby->rot[2],PI));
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
            hero_l03_set_move_state_pal(HERO_STATE_STAND_STILL,0);set_hero_animation_pal(HERO_ANIM_INFILTRATOR_START,0,17.0f);
            FastVecSub(vec,(char *)g_camera_l03.pos,g_hero.motion.pos);
            matrix_mul_vec3(vec,vec,g_hero.inv_rot_matrix);
            SetCamera5Pose((char *)g_camera_l03.pos,(char *)g_camera_l03.pos,3,100,0);
            exhibit->fade=0;
        }
        matrix_mul_vec3(vec,g_level_data_block_d_gp,moby->rot_rows);
        FastVecAdd(vec,vec,moby->position);
        FastVecSub(g_hero.motion.platform_delta,vec,g_hero.motion.pos);
        g_hero.motion.platform_delta[2]=0;
        vec_clamp_length(g_hero.motion.platform_delta,0.015000001f);
        StepAngleTowardTarget((&g_hero.motion.rot[2]),0,FastAddRotations(moby->rot[2],PI),PAL_SPEED(DEG(1)));
        g_hero.gadget_hold_timer=3;
        if ((g_hero.anim_flags&2) && g_hero.moby->next_seq==HERO_ANIM_INFILTRATOR_START) set_hero_animation_pal(HERO_ANIM_INFILTRATOR_LOOP,0,6.0f);
        if (g_hero.state.current!=HERO_STATE_STAND_STILL) {gadget_reset_state(moby);moby_set_state(moby,1,-1);}
        matrix_mul_vec3(pos,g_level_data_block_e_gp,((Hero *)&g_hero));
        FastVecAdd(pos,pos,g_hero.motion.pos);
        qzero_nc(rot);
        matrix_mul_vec3(target,g_level_data_block_f_gp,((Hero *)&g_hero));
        FastVecAdd(target,target,g_hero.motion.pos);
        rot[2]=fast_arc_tan(target[0]-pos[0],target[1]-pos[1]);
        rot[1]=-fast_arc_tan(vec_distance_xy(pos,target),target[2]-pos[2]);
        object_copy_vector_to_selected(pos);cam_set_state_rotation(rot);
        if ((AdvanceMuseumTimer(moby)>=51)) {
            moby_set_state(moby,4,-1);
            exhibit->resume=g_music_state.requested_track==-1?g_music_state.primary.track:g_music_state.requested_track;
            script_queue_keyed_request(exhibit->music,exhibit->volume);
        }
        break;
    case 4: {
        unsigned int elapsed;
        if (flag_set_first_pending(moby)) {
            PlayMobySound(0,0,moby);
            g_camera_l03.unk_3D4=DEG(1);
            cam_set_value_target(25,1,DEG(1),0.005f,0.2f,0.0f);
        }
        g_hero.gadget_hold_timer=3;
        if (g_hero.state.current!=HERO_STATE_STAND_STILL) {gadget_reset_state(moby);moby_set_state(moby,1,-1);break;}
        if ((AdvanceMuseumTimer(moby)<18)) break;
        ApproachValue(&exhibit->fade,1.0f,PAL_SPEED(PER_SEC(7)));
        elapsed=moby->state_time;
        g_white_fade_l03=exhibit->fade;
        if (elapsed<26) break;
        g_camera_l03.unk_3D4=1.1243411f;
        cam_set_value_target(1,0,1.1243411f,0.005f,0.2f,0.0f);
        if (!game_mode_begin(GAME_MODE_PUZZLE, GAME_MODE_COMES_BACK,moby,0,0)) moby_set_state(moby,5,-1);
        break;
    }
    case 5:
        if (g_current_game_mode_l03==GAME_MODE_PUZZLE) {
            int i;
            qzero_nc((char *)g_camera_l03.pos);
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
            set_identity_rotation_rows((char *)g_camera_l03.matrix[0]);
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
        if (g_current_game_mode_l03==GAME_MODE_PUZZLE) {set_identity_rotation_rows((char *)g_camera_l03.matrix[0]);moby_update_attached_child(moby);break;}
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
            if (g_current_map_index==LEVEL_GRELBIN) {
                int j;
                for (j=0;j<2;j++) if (exhibit->child_ids[j]!=-1) moby_set_flag_bit(&g_moby_pool_start_l03[exhibit->child_ids[j]],1);
            }
        } else {hero_start_loader_state(0);moby_set_state(moby,1,-1);}
        break;
    case 7: {
        int j;
        moby_set_flag_bit(moby,1);
        for (j=0;j<2;j++) if (exhibit->child_ids[j]!=-1) moby_set_flag_bit(&g_moby_pool_start_l03[exhibit->child_ids[j]],1);
        hero_start_loader_state(0);moby_set_state(moby,8,-1);
        break;
    }
    }
}
