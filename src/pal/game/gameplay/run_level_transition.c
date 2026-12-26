#include "common.h"
#include "enums/level.h"
#include "structs/draw.h"
#include "enums/game_mode.h"
#include "game/audio.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/particles.h"
#include "globals/fog_color.h"
#include "globals/loader_archives.h"
/* RunLevelTransition_pal, the PAL copy of RunLevelTransition: the same C, where rename mc_update_state becomes mc_update_state_pal; rename snd_pump_music_and_disc_read becomes snd_pump_music_and_disc_read_pal; rename InitializeLevelRuntime becomes InitializeLevelRuntime_pal; rename pad_poll_ports becomes pad_poll_ports_pal; rename UpdatePlaybackScene becomes update_playback_scene_pal; rename transition_draw_background becomes transition_draw_background_pal; rename func_00133710 becomes snd_set_reverb_ex; rename func_00132828 becomes snd_ResolveBankXREFS; rename func_001336D0 becomes snd_StreamSafeCdCallback. */
extern unsigned char g_map_unlocked_flags[] __attribute__((sda));
extern char g_sound_state[], g_scene_music_state[], g_hero_moby_default[], g_memcard_state[], g_view_params[], g_collision_hit[], g_visibility_bitmap[], g_str_transition_handle[], g_setup_entry_buffer[], g_effect_record_table_2[], D_001B8840_raw[] __asm__("D_001B8840");
extern int g_equipment_pieces[];
extern int g_transition_pending_sound __attribute__((sda)), g_transition_flag __attribute__((sda));
extern s16 snd_pump_music_and_disc_read_pal(int);
extern void *snd_StreamSafeCdCallback(void (*)(s32));
extern int sceGsSyncV(int), update_playback_scene_pal(void), ServiceLevelArchiveLoad(void);
extern void moby_clear_object_slots(), STUB_printf(), mc_update_state_pal(), gfx_remove_dma_handlers(), load_level_disc_table(), pad_poll_ports_pal(), InitializeLevelRuntime_pal(), transition_draw_background_pal();
extern int LoadLevelChunkFromDisc();
extern int g_small_data_value[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern int g_current_game_mode[] __attribute__((sda));
extern int g_progress_flags_d __attribute__((nosda));
extern int g_pad_button_mask __attribute__((nosda));
extern int g_progress_flags_a __attribute__((nosda));
extern int g_progress_flags_b __attribute__((nosda));
extern int g_progress_flags_c __attribute__((nosda));
extern LoaderArchives g_loader_archives __attribute__((sda));
extern int g_save_menu_flags[] __attribute__((sda));
extern int g_global_sound_bank_table[] __attribute__((sda));
extern int g_transition_effect_list[] __attribute__((sda));
extern unsigned char g_glow_marker_flag __attribute__((nosda));
extern unsigned char g_map_visited_flags[] __attribute__((sda));
extern int g_scene_sound_block_a[] MACRO_ADDR __attribute__((sda));
extern int g_frame_counter_3[] __attribute__((sda));

extern FogColor g_fog_color __attribute__((sda));
typedef struct { char pad[0x17a0]; int handles[6]; } TransitionEngine;
typedef struct { char pad[0x2c]; short phase, scene; } TransitionState;
typedef struct { char pad[0x18]; short requested; char pad1[0x142]; int state; int pad2; int request; char pad3[0x14]; int playing; } TransitionAudio;
typedef struct { char pad[0x218]; float near_plane, far_plane, pad2[2], near_intensity, far_intensity; int red, green, blue; } TransitionFog;
typedef struct { char pad[0x10]; unsigned flags; } TransitionArchive;
typedef struct { char pad[0x54]; char *current; } TransitionScene;

/* Runs the whole level transition: shows the transition scene until the next level is loaded. */
void RunLevelTransition_pal(void)
{
    int i,ready,done,scene_kind,previous_map_index;
    FastMemSet(g_visibility_bitmap,-1,0x80);
    g_current_game_mode[0]=GAME_MODE_SPACE;
    ((TransitionState *)g_hero_moby_default)->phase=0;
    ((TransitionState *)g_hero_moby_default)->scene=0;
    if(g_small_data_value[0]==22 || g_current_map_index[0]==LEVEL_DOBBO_ORBIT) ((TransitionState *)g_hero_moby_default)->scene=1;
    else if(g_small_data_value[0]==23 || g_current_map_index[0]==LEVEL_DAMOSEL_ORBIT) ((TransitionState *)g_hero_moby_default)->scene=1;
    else if(g_small_data_value[0]==26 || g_current_map_index[0]==LEVEL_JAMMING_ARRAY) ((TransitionState *)g_hero_moby_default)->scene=2;
    if(g_small_data_value[0]==14 && !g_glow_marker_flag) ((TransitionState *)g_hero_moby_default)->scene=3;
    if(g_map_unlocked_flags[0] && g_small_data_value[0] && !(g_progress_flags_d&0x200)) g_transition_pending_sound=0xa9;
    else if(g_map_unlocked_flags[1] && g_small_data_value[0]!=1 && !(g_progress_flags_a&0x800000))g_transition_pending_sound=23;
    else if(g_map_unlocked_flags[5] && g_small_data_value[0]!=5 && !(g_progress_flags_d&0x800))g_transition_pending_sound=0xab;
    else if(g_map_unlocked_flags[8] && g_small_data_value[0]!=8 && !(g_pad_button_mask&0x2000))g_transition_pending_sound=0xad;
    else if((g_map_visited_flags[10] || g_map_visited_flags[11]) && !(g_progress_flags_b&0x4000000))g_transition_pending_sound=26;
    else if(g_small_data_value[0]==13 && !(g_progress_flags_b&0x8000000))g_transition_pending_sound=27;
    else if(g_map_unlocked_flags[16] && g_small_data_value[0]!=16 && !(g_pad_button_mask&0x8000))g_transition_pending_sound=0xaf;
    ((TransitionArchive *)g_collision_hit)->flags|=0x80000000;
    moby_clear_object_slots();
    FlushCache(0);
    snd_set_reverb_ex(2,0,0,0,0);
    snd_release_command_batches();
    snd_Pump();
    snd_clear_all_voices();
    snd_wait_for_music_idle();
    g_scene_music_state[7]=1;
    for (i=0; i<6; i++)if(((TransitionEngine *)g_sound_state)->handles[i]){
        snd_UnloadBank(((TransitionEngine *)g_sound_state)->handles[i]);
        snd_ResolveBankXREFS();
        STUB_printf(g_str_transition_handle,((TransitionEngine *)g_sound_state)->handles[i]);
        g_global_sound_bank_table[0]=0;
        ((TransitionEngine *)g_sound_state)->handles[i]=0;
    }
    ((TransitionFog *)g_view_params)->red=0;
    ((TransitionFog *)g_view_params)->green=0;
    ((TransitionFog *)g_view_params)->blue=16;
    ((TransitionFog *)g_view_params)->near_plane=0;
    ((TransitionFog *)g_view_params)->far_plane=524288.0f;
    ((TransitionFog *)g_view_params)->near_intensity=255.0f;
    ((TransitionFog *)g_view_params)->far_intensity=128.0f;
    g_fog_color.r=*(unsigned char *)&((TransitionFog *)g_view_params)->red;
    g_fog_color.g=*(unsigned char *)&((TransitionFog *)g_view_params)->green;
    g_fog_color.b=*(unsigned char *)&((TransitionFog *)g_view_params)->blue;
    g_fog_color.near=((TransitionFog *)g_view_params)->near_plane;
    g_fog_color.far=((TransitionFog *)g_view_params)->far_plane;
    g_fog_color.near_value=((TransitionFog *)g_view_params)->near_intensity;
    g_fog_color.far_value=((TransitionFog *)g_view_params)->far_intensity;
    SetBackgroundColor(0,0,0);
    if(g_small_data_value[0]<0) {
        while(((TransitionAudio *)g_memcard_state)->state>=3 || ((TransitionAudio *)g_memcard_state)->request>=0){
            mc_update_state_pal();
            map_update_state_machine();
        }
        if(((TransitionAudio *)g_memcard_state)->playing)((TransitionAudio *)g_memcard_state)->playing=0;
        if(((TransitionAudio *)g_memcard_state)->requested>=0)((TransitionAudio *)g_memcard_state)->requested=-1;
        g_save_menu_flags[0]=g_save_menu_flags[0]&~0x200;
        snd_StreamSafeCdCallback(0);
        g_scene_music_state[7]=0;
        snd_pump_music_and_disc_read_pal(1);
        while(snd_Pump()){
        }
        g_scene_music_state[7]=1;
        FadeToBlack(5);
        g_current_map_index[0]=g_small_data_value[0];
        LoadLevelChunkFromDisc();
        snd_CheckLoadInProgress(0);
        g_scene_music_state[7]=0;
        gfx_remove_dma_handlers();
        return;
    }
    previous_map_index=g_current_map_index[0];
    if((unsigned)previous_map_index<19 && (previous_map_index || (g_progress_flags_c&2)) && previous_map_index<28)g_map_unlocked_flags[previous_map_index]=2;
    g_current_map_index[0]=g_small_data_value[0];
    g_loader_archives.stage=0;
    g_loader_archives.busy=1;
    ((TransitionArchive *)g_collision_hit)->flags|=0x80000000;
    ready=0;
    InitializeLevelRuntime_pal();
    load_level_disc_table(g_current_map_index[0],g_setup_entry_buffer);
    scene_kind=((TransitionState *)g_hero_moby_default)->scene;
    if(scene_kind==3){
        g_transition_effect_list[0]=CreateMoby(0x1342);
        *(unsigned short *)(((TransitionScene *)D_001B8840_raw)->current+0x34)|=1;
    }
    else if(scene_kind==1){
        g_transition_effect_list[0]=CreateMoby(0x128c);
        *(unsigned short *)(((TransitionScene *)D_001B8840_raw)->current+0x34)|=1;
    }
    else if(scene_kind==2){
        g_transition_effect_list[0]=CreateMoby(0x128d);
        *(unsigned short *)(((TransitionScene *)D_001B8840_raw)->current+0x34)|=1;
    }
    else{
        int i;
        for(i=0;g_equipment_pieces[i];i++)g_equipment_pieces[i]=0;
        SpawnEquipmentPieces(((TransitionScene *)D_001B8840_raw)->current);
    }
    part_init_effect_table(g_effect_record_table_2);
    do {
        VU1_sendChain();
        VU1_swapChain();
        PutDrawBufferSmall();
        gfx_queue_second_strip_packet();
        gfx_append_draw_list_header();
        pad_poll_ports_pal();
        done=update_playback_scene_pal();
        transition_draw_background_pal();
        mc_update_state_pal();
        map_update_state_machine();
        VU1_syncChain(CHAIN_END);
        sceGsSyncV(0);
        g_frame_counter_3[0]=g_frame_counter_3[0]+1;
        if(!g_transition_pending_sound && !ready)ready=ServiceLevelArchiveLoad();
    }
    while(!done);
    g_transition_flag=0;
    if(!ready){
        do{
            FlushCache(0);
            sceGsSyncV(0);
            mc_update_state_pal();
            map_update_state_machine();
        }
        while(!ServiceLevelArchiveLoad());
    }
    while(((TransitionAudio *)g_memcard_state)->state!=2 || ((TransitionAudio *)g_memcard_state)->request>=0){
        FlushCache(0);
        sceGsSyncV(0);
        mc_update_state_pal();
        map_update_state_machine();
    }
    if(g_scene_sound_block_a[2])snd_UnloadBank(g_scene_sound_block_a[2]);
    if(g_scene_sound_block_a[4])snd_UnloadBank(g_scene_sound_block_a[4]);
    while(snd_Pump()){
    }
    snd_ResolveBankXREFS();
    snd_StreamSafeCdCallback(0);
    snd_CheckLoadInProgress(0);
    snd_CheckLoadInProgress(0);
    g_scene_music_state[7]=0;
    gfx_remove_dma_handlers();
}
