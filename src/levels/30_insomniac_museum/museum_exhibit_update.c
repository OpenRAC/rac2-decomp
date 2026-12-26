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
extern char g_museum_completion[];
typedef struct MuseumSound { char pad[0x14]; int handle; char rest[0xC8]; } MuseumSound;
extern char g_item_l30_material_table[];
extern int g_hero_focus_frame_count;
extern char *g_moby_l30_table;
extern char D_L30_001B1FC0_gp[] SDATA(D_L30_001B1FC0), D_L30_001B1FD0_gp[] SDATA(D_L30_001B1FD0), D_L30_001B1FE0_gp[] SDATA(D_L30_001B1FE0);
extern char g_camera_l30_position[], g_camera_rotation_rows[];
extern float g_museum_angle_scale NOT_SDA, g_museum_fade_value MACRO_ADDR;
extern int g_museum_effect_mode;
extern int g_museum_effect_timer MACRO_ADDR, g_museum_effect_end_time MACRO_ADDR, g_museum_effect_duration MACRO_ADDR, g_museum_effect_limit MACRO_ADDR;
extern int g_track_slot_table[][4];
extern char g_str_effect_settings[],g_str_effect_duration[],g_str_effect_limit[],g_str_track_id_a[],g_str_track_id_b[],g_str_track_id_c[],g_str_track_id_d[],g_str_track_id_e[],g_str_track_id_f[],g_str_track_id_g[],g_str_track_id_h[],g_str_track_id_i[],g_str_track_id_j[],g_str_track_id_k[],g_str_track_id_l[],g_str_track_id_m[],g_str_track_id_n[];
extern void moby_set_state(char *,int,int), moby_set_flag_bit(char *,int);
extern int flag_set_first_pending(char *);
extern void museum_effect_object_spawn(char *),museum_effect_holder_update(char *),museum_effect_object_release(char *);
extern int ForceClaimNotice(int,int,int);
extern int load_is_class_cached(int);
extern void LoadClassIntoFreeCacheSlot(int), hero_start_loader_state(int);
extern s32 hero_l00_set_move_state(int,int);
extern void matrix_mul_vec3(void *,void *,void *),FastVecAdd(void *,void *,void *),FastVecSub(void *,void *,void *);
extern float FastAddRotations(float,float),fast_arc_tan(float,float),vec_distance_xy(void *,void *);
extern void hero_start_target_state(void *,int,float);
extern int hero_get_target_state_kind(void);
extern void set_hero_animation(int,int,float),cam_set_value_target(int,int,float,float,float,float);
extern void func_L30_0042BEB8(void *,void *,int,int,int),func_L30_0042BDF0(void *),func_L30_0042BE48(void *);
extern void vec_clamp_length(void *,float);
extern void StepAngleTowardTarget(void *,int,float,float);
extern float ApproachValue(float *,float,float);
extern int request_begin_slot(int,int,char *,int,int);
extern void set_identity_rotation_rows(void *),vec_clear_128(void *),euler_rotation_basis(void *,void *),func_L30_0042E658(int);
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
        char *display_moby;
        if (((MuseumCompletion *)g_museum_completion)->complete[(short)uid]
            || (save_bits = g_moby_nibble_table[((short)uid>>1)+(g_current_map_index<<10)], (uid & 1) ? (save_bits>>4)&7 : save_bits&7)) {
            moby_set_state(moby,8,-1);
            moby_set_flag_bit(moby,1);
            for (j=0;j<2;j++) if (exhibit->childIds[j]!=-1) moby_set_flag_bit(g_moby_l30_table+(exhibit->childIds[j]<<8),1);
        } else {
            moby_set_state(moby,1,-1);
            museum_effect_object_spawn(moby);
            display_moby=(char *)exhibit->display;
            qcopy(display_moby+0x10,moby->position);
            *(float *)((u8 *)display_moby + 0x18)+=1.0f;
            *(unsigned short *)((u8 *)exhibit->display + 0x34)|=1;
            *(unsigned char *)((u8 *)exhibit->display + 0x31)=0;
        }
        break;
    }
    case 1:
        if (g_hero.ground_moby!=moby || g_hero_focus_frame_count<16 || !g_focus_lock_flag) break;
        ForceClaimNotice(12,0x2803,1);
        if (!load_is_class_cached(((MuseumSound *)g_item_l30_material_table)[g_item_slot_to_record.mode].handle)) {
            LoadClassIntoFreeCacheSlot(((MuseumSound *)g_item_l30_material_table)[g_item_slot_to_record.mode].handle);
            break;
        }
        if (g_pad_state.buttons.words.high&0x10) {
            exhibit->saved=g_hero.items[0].item_id;
            g_hero.pending_item[0]=0x33;
            moby_set_state(moby,2,-1);
        } else if ((g_current_map_index==21 || g_current_map_index==30) && ((g_pad_state.buttons.mask&3)==3)) moby_set_state(moby,9,-1);
        break;
    case 2: {
        unsigned int move_result;
        if (flag_set_first_pending(moby)) {
            matrix_mul_vec3(point,D_L30_001B1FC0_gp,moby->rot_rows);
            FastVecAdd(point,point,moby->position);
            hero_start_target_state(point,0,FastAddRotations(moby->rot[2],3.1415927f));
        }
        move_result=hero_get_target_state_kind();
        if (move_result==2) moby_set_state(moby,3,-1);
        else if ((AdvanceMuseumTimer(moby)>=301)) {hero_start_loader_state(0);moby_set_state(moby,1,-1);}
        else if (!move_result) moby_set_state(moby,1,-1);
        break;
    }
    case 3:
        if (flag_set_first_pending(moby)) {
            hero_l00_set_move_state(HERO_STATE_STAND_STILL,0);set_hero_animation(0x54,0,20.0f);
            FastVecSub(point,g_camera_l30_position,(&g_hero.motion));
            matrix_mul_vec3(point,point,(g_hero.inv_rot_matrix));
            func_L30_0042BEB8(g_camera_l30_position,g_camera_l30_position,3,120,0);
            exhibit->fade=0;
        }
        matrix_mul_vec3(point,D_L30_001B1FC0_gp,moby->rot_rows);
        FastVecAdd(point,point,moby->position);
        FastVecSub((g_hero.motion.platform_delta),point,(&g_hero.motion));
        g_hero.motion.platform_delta[2]=0;
        vec_clamp_length((g_hero.motion.platform_delta),0.012500001f);
        StepAngleTowardTarget((&g_hero.motion.rot[2]),0,FastAddRotations(moby->rot[2],3.1415927f),0.017453296f);
        g_hero.unk_222=3;
        if ((g_hero.anim_flags&2) && g_hero.moby->next_seq==0x54) set_hero_animation(0x55,0,7.0f);
        if (g_hero.state.current!=HERO_STATE_STAND_STILL) moby_set_state(moby,1,-1);
        matrix_mul_vec3(camera_pos,D_L30_001B1FD0_gp,((MuseumPlayer *)&g_hero));
        FastVecAdd(camera_pos,camera_pos,(&g_hero.motion));
        qzero_nc(camera_rot);
        matrix_mul_vec3(look_at,D_L30_001B1FE0_gp,((MuseumPlayer *)&g_hero));
        FastVecAdd(look_at,look_at,(&g_hero.motion));
        camera_rot[2]=fast_arc_tan(look_at[0]-camera_pos[0],look_at[1]-camera_pos[1]);
        camera_rot[1]=-fast_arc_tan(vec_distance_xy(camera_pos,look_at),look_at[2]-camera_pos[2]);
        func_L30_0042BDF0(camera_pos);func_L30_0042BE48(camera_rot);
        if ((AdvanceMuseumTimer(moby)>=61)) moby_set_state(moby,4,-1);
        break;
    case 4: {
        unsigned int elapsed;
        if (flag_set_first_pending(moby)) {
            g_museum_angle_scale=0.017453294f;
            cam_set_value_target(30,1,0.017453294f,0.005f,0.2f,0.0f);
        }
        g_hero.unk_222=3;
        if ((AdvanceMuseumTimer(moby)<21)) break;
        ApproachValue(&exhibit->fade,1.0f,0.116666675f);
        elapsed=moby->state_time;
        g_museum_fade_value=exhibit->fade;
        if (elapsed<31) break;
        g_museum_angle_scale=1.1243411f;
        cam_set_value_target(1,0,1.1243411f,0.005f,0.2f,0.0f);
        if (!request_begin_slot(7,1,moby,0,0)) moby_set_state(moby,5,-1);
        break;
    }
    case 5:
        if (g_museum_effect_mode==7) {
            int i;
            museum_effect_object_spawn(moby);
            g_museum_effect_timer=0;
            /* Pointer arithmetic, not trackIds[i]: an array field of a BLKmode struct would form st+0xC in its own
             * register ahead of the loop's duplicated exit test. The scalar globals leave the loop through load_mems. */
            for (i=0;i<14&&*(exhibit->trackIds+i)>=0;i++) {
                g_track_slot_table[i][0]=*(exhibit->trackIds+i);
                g_museum_effect_timer++;
                g_museum_effect_duration=exhibit->duration;
                g_museum_effect_end_time=exhibit->duration+120;
                g_museum_effect_limit=exhibit->limit;
                exhibit->display->vars->settings=exhibit->settings;
            }
            *(unsigned short *)((u8 *)exhibit->display + 0x34)&=~1;
            *(unsigned char *)((u8 *)exhibit->display + 0x31)=1;
            *(unsigned short *)((u8 *)exhibit->display + 0x34)&=~0x80;
            set_identity_rotation_rows(g_camera_rotation_rows);
            vec_clear_128((char *)exhibit->display+0xF0);
            *(float *)((u8 *)exhibit->display + 0xF4)=-1.5707964f;
            euler_rotation_basis((char *)exhibit->display+0xC0,(char *)exhibit->display+0xF0);
            moby_set_state(moby,6,-1);
        } else if ((AdvanceMuseumTimer(moby)>=6)) moby_set_state(moby,1,-1);
        break;
    case 6:
        if (g_museum_effect_mode==7) {set_identity_rotation_rows(g_camera_rotation_rows);museum_effect_holder_update(moby);break;}
        museum_effect_object_release(moby);
        if (exhibit->cleanupId!=-1) func_L30_0042E658(exhibit->cleanupId);
        if (exhibit->completed) {
            unsigned short uid;
            unsigned char *save_byte;
            moby_set_state(moby,7,-1);
            if (moby->mission==MISSION_NONE) break;
            uid=(unsigned short)moby->uid;
            if (uid&1) {save_byte=g_moby_nibble_table+(((short)uid>>1)+(g_current_map_index<<10));if (((*save_byte>>4)&7)!=7) *save_byte+=16;}
            else {save_byte=g_moby_nibble_table+(((short)uid>>1)+(g_current_map_index<<10));if ((*save_byte&7)!=7) ++*save_byte;}
        } else {hero_start_loader_state(0);moby_set_state(moby,1,-1);}
        break;
    case 7: {
        int j;
        moby_set_flag_bit(moby,1);
        for (j=0;j<2;j++) if (exhibit->childIds[j]!=-1) moby_set_flag_bit(g_moby_l30_table+(exhibit->childIds[j]<<8),1);
        hero_start_loader_state(0);moby_set_state(moby,8,-1);
        break;
    }
    case 8:
        if ((g_pad_state.buttons.mask&15)==15) moby_set_state(moby,9,-1);
        break;
    case 9:
        if (flag_set_first_pending(moby)) {
            exhibit->menu=museum_tweak_menu_spawn(moby);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->settings,g_str_effect_settings,0,0,10000);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->duration,g_str_effect_duration,0,30,1000);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->limit,g_str_effect_limit,0,15,1000);
            MuseumTweakMenuAddItem(exhibit->menu,&exhibit->trackIds[0],g_str_track_id_a,0,-1,3);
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
        if (!exhibit->menu || *(short *)((u8 *)exhibit->menu + 0xAA)!=0x118A || *(unsigned char *)((u8 *)exhibit->menu + 0x20)==254 || *(unsigned char *)((u8 *)exhibit->menu + 0x20)==253) moby_set_state(moby,1,-1);
        break;
    }
}
