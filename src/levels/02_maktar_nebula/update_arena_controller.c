#include "common.h"
#include "enums/text_id.h"
#include "enums/progress_flag.h"
#include "structs/cuboid.h"
#include "structs/level_chunks.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/music.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/text.h"
#include "game/collision.h"
#include "game/animation.h"
#include "game/camera.h"
#include "game/particles.h"
#include "game/render.h"
#include "structs/camera.h"
/* UpdateArenaController in its own unit (-G8 -Wa,-G64 with the qcopy profile: the class table
 * and the loadout bytes are small data reached through $gp).
 * The Maktar arena's encounter driver, the counterpart of Joba's arena_controller_update
 * (src/levels/11_joba/arena_controller_update.c), and matched with the same idioms:
 * - The state block and the object are real structs (MaktarState, MaktarObj): struct
 *   accesses let the scheduler move global stores past them as retail does.
 * - The 0x284/0x288 owner record is a struct view, owner stored before timer.
 * - The sound-slot blocks read st->owner before the slot test; 0x001B3774 is element 1 of
 *   the slot pair at g_boss_owner_slots (an incomplete sda array: symbol+offset never fills a
 *   slot; a sized one goes to $gp everywhere) and the second slot's buffer is passed as a
 *   pointer plus 0xE0.
 * - 0x1A7A00 is the word at +0x10 of the player-progress block g_current_map_index, read as an
 *   element of it: retail never puts it in a delay slot (symbol+offset is length 2).
 * - The hero's 0x24A4 float is stored through the HeroView view of g_hero, as in Joba; the
 *   early bare %hi(g_hero) orders gcse's insertions in the case 8 setup as retail has them.
 * - Case 8's clear loops count up; the counts loop has a counter of its own, the marks and
 *   loadout loops share one. Its wave end reads the class into cls1 and (u16) cls3 first.
 * - Case 7 clears the choice only when it is non-zero, and indexes the selection table
 *   index-first (g_arena_choice_enabled[g_weapon_table_l02]), as retail adds the index first.
 */

extern int sprintf(char *, const char *, ...);
extern void chainblade_reset_to_idle(char *);
extern void chainblade_set_helper(char *, char *);
extern void chainblade_advance_health_phase(char *);
extern void brawler_set_watched_entity(char *, char *);
extern int arena_get_challenge_progress_index(int);
extern int arena_get_challenge_save_index(int);
extern void blast_call_helper_no_args(char *);
extern void arena_tick_controller(char *);
extern void arena_reset_controller(char *);
extern void arena_start_enemy_tally(char *);
extern void arena_update_enemy_tally(char *);
extern int arena_claim_enemy(char *, int);
extern char * arena_claim_boss(char *, int, int);
extern void actor_pick_watched_entity(char *);
extern void arena_activate_spawn_slots(char *);
extern void arena_clear_spawn_slots(char *);
extern void arena_reset_group_enemies(char *);
extern void arena_pick_nearest_attackers(char *);
extern char * arena_get_camera_point(char *);
extern void arena_match_active_count_a(char *, int);
extern void arena_match_active_count_b(char *, int);
extern void arena_update_group_enemies(char *);
extern void actor_update_camera_override(char *);
extern int arena_is_wave_complete_l02(char *);
extern void scene_start_count_views(char *, int);
extern void arena_run_scenery_setup(char *);
extern void arena_command_group_attacks(char *);
extern void cutscene_setup_camera(char *);
extern void arena_check_hero_at_console(char *);
extern void arena_update_challenge_menu(char *);
extern void DrawMaktarChallengeHud(char *);
extern void menu_select_next_usable(char *);
extern void DrawRadialQuadEffect(char *);
extern void gfx_draw_screen_wipe_l02(char *);
extern int arena_start_announcer_message(char *, int);
extern void actor_pick_watched_message(char *);
extern void arena_notify_mobys_challenge_start(void);
extern unsigned char g_arena_choice_enabled __attribute__((section(".data")));
extern unsigned char g_gravity_bomb_weapon_index __attribute__((section(".data")));
extern unsigned char g_game_flag_table[] __attribute__((section(".data")));
extern int g_arena_timer_a __attribute__((section(".data")));
extern int g_arena_timer_b __attribute__((section(".data")));
extern MusicStreamState g_music_state __attribute__((section(".data")));
extern unsigned short g_arena_fade_value __attribute__((section(".data")));
extern int g_frame_counter[] __attribute__((sda));
extern int g_arena_state_flag[] __attribute__((sda));
extern int g_frame_counter_2[] __attribute__((sda));
extern int g_current_game_mode_l02[] __attribute__((sda));
extern Vec4 g_zero_vector_l02 __attribute__((section(".sdata")));
extern int g_arena_active_l02 __attribute__((sda));
extern int g_arena_challenge_index_l02[] __attribute__((sda));
extern char *g_arena_challenge_table_2[14] __attribute__((sda));
extern unsigned char g_arena_default_loadout[4] __attribute__((sda));
extern int g_saved_hero_flag __attribute__((sda));
extern char g_str_arena_panel_format[] __attribute__((section(".data")));
extern float g_black_fade_l02 __attribute__((sda));
extern Moby *g_moby_pool_start_l02[] __attribute__((sda));
extern char * g_moby_list_head_l02[] __attribute__((sda));
extern int g_arena_result_frame[] __attribute__((sda));
extern Cuboid *g_cuboids_l02[] __attribute__((sda));
extern char * g_boss_owner_slots[] __attribute__((sda));
extern CameraSystem g_camera_l02 __attribute__((section(".data")));
extern LevelChunks g_level_chunks_l02 __attribute__((section(".data")));
extern char g_boss_damage_totals[] __attribute__((section(".data")));

/* The controller's state block (the object's 0x68 pointer). */
typedef struct MaktarState {
    u8 pad000[0x50];
    s32 quota[4];        /* 0x50 */
    s32 alive_count;     /* 0x60 */
    u8 pad064[0xC];
    s32 console_cuboid;  /* 0x70 */
    s32 trigger2;        /* 0x74 */
    u8 pad078[4];
    s32 arena_volume;            /* 0x7C */
    u8 pad080[0xC];
    s32 camera;            /* 0x8C */
    s32 spawned_counts[6]; /* 0x90 */
    char *slots[10];       /* 0xA8 */
    char *boss;            /* 0xD0 */
    s32 frames;            /* 0xD4 */
    s32 spawn_slot;        /* 0xD8 */
    u8 pad0DC[0x108 - 0xDC];
    s32 gate1;           /* 0x108 */
    s32 gate2;           /* 0x10C */
    u8 pad110[8];
    s16 menu_choice;          /* 0x118 */
    u8 pad11A[6];
    s16 challenge;       /* 0x120 */
    s16 wave;            /* 0x122 */
    s16 fade;            /* 0x124 */
    u8 pad126[0x1D0 - 0x126];
    s16 message_played[40]; /* 0x1D0 */
    s32 music;              /* 0x220 */
    u8 pad224[4];
    s32 volume;          /* 0x228 */
    u8 pad22C[4];
    s32 track;           /* 0x230 */
    s32 trackVolume;     /* 0x234 */
} MaktarState;

/* The persistent player-progress block starts at g_current_map_index (the level index); its word at
   +0x10 (0x1A7A00) is read here as an element of it. */
extern int g_current_map_index[] __attribute__((sda));

extern WeaponRow g_weapon_table_l02[] __attribute__((section(".data")));

/* The hero block at g_hero; 0x80 is the position read as g_hero.motion.pos elsewhere. */

#define OBJ ((Moby *)actor)
typedef struct {
    /* 0x00 */ u8 pad_00[0x2];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ u16 unk_10;
} UpdateArenaControllerWaveRow;

/* Per-frame update of the Maktar arena controller (moby class 2905). It runs the challenge menu, starts each wave of enemies, and ends the challenge. */
void UpdateArenaController(char *actor) {
    MaktarState *arena = OBJ->pvars;
    float fadeLevel;
    float camera_pos[4];
    char message[112];
    blast_call_helper_no_args(actor);
    g_arena_active_l02 = 1;
    g_game_flag_table[PROGRESS_ENERGY_BRIDGES_SEEN] = g_game_flag_table[arena_get_challenge_save_index(0)] != 0;
    switch (OBJ->state) {
    case 0:
        arena_reset_controller(actor);
        arena_run_scenery_setup(actor);
        if (g_arena_state_flag[0] == 2) {
            g_arena_state_flag[0] = 0;
            moby_set_state(actor,2,-1);
            state_set_flag_one();
            arena->fade = g_arena_fade_value;
            gfx_add_draw_callback_first(gfx_draw_screen_wipe_l02,actor);
            OBJ->state_time = 31;
        }
        break;
    case 1:
        if (coll_point_inside_record_volume(g_hero.motion.pos,arena->arena_volume)) moby_set_state(actor,4,-1);
        else if (IsPointInCuboid(g_hero.motion.pos,arena->console_cuboid)) {
            TryClaimNotice(4,TEXT_ENTER_THE_BATTLE_ARENA,1);
            moby_try_alloc_enter_state2(actor);
        } else if (g_game_flag_table[arena_get_challenge_save_index(0)] && coll_point_inside_record_volume(g_hero.motion.pos,arena->trigger2)) {
            TryClaimNotice(4,TEXT_ENTER_THE_BATTLE_ARENA,1);
            moby_try_alloc_enter_state2(actor);
        }
        if (g_arena_state_flag[0] == 2) {
            g_arena_state_flag[0] = 0;
            moby_set_state(actor,2,-1);
            state_set_flag_one();
            arena->fade = g_arena_fade_value;
            gfx_add_draw_callback_first(gfx_draw_screen_wipe_l02,actor);
            OBJ->state_time = 31;
        }
        g_arena_active_l02 = 0;
        break;
    case 2: {
        Cuboid *a;
        if (moby_enters_state(actor)) {
            arena_match_active_count_a(actor,0); arena_match_active_count_b(actor,0); OBJ->command=0;
            break;
        }
        if (OBJ->command==0) {
            if (OBJ->state_time<31) {
                fadeLevel=IntToFloat(OBJ->state_time)*0.05f;
                if (fadeLevel<1.0f) fadeLevel=IntToFloat(OBJ->state_time)*0.05f;
                else fadeLevel=1.0f;
                g_black_fade_l02=fadeLevel;
                break;
            }
            arena->fade=g_arena_fade_value;
            gfx_add_draw_callback_first(gfx_draw_screen_wipe_l02,actor);
            if (g_level_chunks_l02.current!=1) level_load_chunk(1,arena->music);
            a=&g_cuboids_l02[0][arena->camera];
            hero_reset_position_and_direction(a->position,a->rotation,0x6f,1);
            level_capture_checkpoint_state(g_hero.motion.pos,g_hero.motion.rot);
            script_queue_keyed_request(arena->music,arena->volume);
            vec_copy(camera_pos, g_cuboids_l02[0][arena->camera].position);
            camera_pos[2]+=2.0f;
            SetCamera5Pose(camera_pos,g_cuboids_l02[0][arena->camera].rotation,1,0,0);
            OBJ->command=2;
        } else if (OBJ->command==2) {
            gfx_add_draw_callback_first(gfx_draw_screen_wipe_l02,actor);
            g_black_fade_l02=0;
            if (arena->fade>0) break;
            if (!g_game_flag_table[PROGRESS_MAKTAR_ARENA_ENTERED]) {
                g_game_flag_table[PROGRESS_MAKTAR_ARENA_ENTERED]=1; OBJ->command=1;
                moby_switch(&g_moby_pool_start_l02[0][arena->gate1],1);
                OBJ->state_time=0;
                break;
            }
            goto beginApproach;
        } else if (OBJ->command==1 && OBJ->state_time>=61 && g_current_game_mode_l02[0]!=2) {
        beginApproach:
            OBJ->command=3;
            hero_start_loader_state(0);
            hero_start_target_state(arena_get_camera_point(actor),0,0.0f);
        } else if (OBJ->command==3) {
            if (g_game_flag_table[arena_get_challenge_save_index(0)]) {
                if (vec_distance_xy(g_hero.motion.pos,arena_get_camera_point(actor))<10.0f) moby_set_state(actor,4,-1);
                else if (OBJ->state_time>=61) cam_set_mode_state(2);
            } else {
                arena->challenge=0; arena->wave=0;
                g_game_flag_table[PROGRESS_MAKTAR_ARENA_CHOICE]=arena->menu_choice;
                moby_set_state(actor,8,-1);
                cam_set_mode_state(2); hero_start_loader_state(0);
            }
        }
        break;
    }
    case 5:
        if (OBJ->state_time<180) {
            arena_match_active_count_a(actor,0); arena_match_active_count_b(actor,0);
            g_hero.reach_distance=200.0f;
            arena_update_group_enemies(actor); gfx_add_draw_callback_first(DrawRadialQuadEffect,actor);
            break;
        }
    case 4:
        if (moby_enters_state(actor)) {
            if (OBJ->state==5) scene_start_count_views(actor,arena->challenge);
            arena_run_scenery_setup(actor); arena_reset_group_enemies(actor);
            arena_match_active_count_a(actor,0); arena_match_active_count_b(actor,0);
            hero_reset_position_and_direction(arena_get_camera_point(actor),&g_zero_vector_l02,0x6f,1);
            level_capture_checkpoint_state(g_hero.motion.pos,g_hero.motion.rot);
            cutscene_setup_camera(actor);
        }
        arena_check_hero_at_console(actor); g_hero.reach_distance=200.0f;
        break;
    case 10:
        if (OBJ->state_time<360) {
            arena_match_active_count_a(actor,0); arena_match_active_count_b(actor,0);
            if (OBJ->state_time>180) g_hero.reach_distance=200.0f;
            arena_update_group_enemies(actor); gfx_add_draw_callback_first(DrawRadialQuadEffect,actor);
            break;
        }
        moby_set_state(actor,4,-1);
        break;
    case 11:
        if (moby_enters_state(actor)) { arena_match_active_count_a(actor,0); arena_match_active_count_b(actor,0); OBJ->command=0; }
        if (!OBJ->command) {
            if (OBJ->state_time<180) {
                g_hero.reach_distance=200.0f;
                arena_update_group_enemies(actor); gfx_add_draw_callback_first(DrawRadialQuadEffect,actor);
            } else { moby_switch(&g_moby_pool_start_l02[0][arena->gate2],1); OBJ->command=1; }
        } else if (g_hero.health.hp>0 && g_current_game_mode_l02[0]!=2 && OBJ->state_time>=241) {
            OBJ->state=5; OBJ->state_flags&=~MOBY_STATE_STARTED;
        }
        break;
    case 6:
        if (moby_enters_state(actor) && !g_game_flag_table[arena_get_challenge_save_index(arena->challenge)]) {
            switch(arena->challenge) {
            case 0: arena_start_announcer_message(actor,10); break;
            case 3: arena_start_announcer_message(actor,13); break;
            case 1: case 2: case 4: case 5: case 6: case 10: arena_start_announcer_message(actor,math_random_int_below(2)+11); break;
            }
        }
        menu_select_next_usable(actor);
        break;
    case 7: {
        int choice;
        if (moby_enters_state(actor)) {
            choice=g_game_flag_table[PROGRESS_MAKTAR_ARENA_CHOICE];
            if (choice && (!g_game_flag_table[arena_get_challenge_save_index(*(int *)((g_arena_challenge_table_2[choice]) + 8))] ||
                           (choice>=12 && !is_challenge_mode()) ||
                           (choice==7 && !g_arena_choice_enabled[(WeaponRow *)&g_weapon_table_l02[0].is_weapon].level) ||
                           (choice==8 && !g_gravity_bomb_weapon_index[(WeaponRow *)&g_weapon_table_l02[0].is_weapon].level))) choice=0;
            arena->menu_choice=choice;
            arena_start_announcer_message(actor,math_random_int_below(2));
        }
        arena_update_challenge_menu(actor);
        break;
    }
    case 8: {
        char *wave_row;
        Moby *entity;
        int elapsed_frames, spawned, out_of_ammo;
        arena_get_challenge_save_index(0);
        if (moby_enters_state(actor)) {
            int i, k;
            char *wave_row;
            arena->wave=0;
            for(k=0;k<6;k++) arena->spawned_counts[k]=0;
            arena->frames=0; arena->alive_count=0;
            arena_run_scenery_setup(actor); arena_start_enemy_tally(actor); arena_command_group_attacks(actor);
            /* Each wave is a 20-byte row: enemy counts per class at +0 to +6, two object-group
               counts at +8 and +10, and the two boss flags at +16 and +17. */
            wave_row=*(char **)((g_arena_challenge_table_2[arena->challenge]) + 4);
            wave_row+=arena->wave*20;
            arena_match_active_count_a(actor,((UpdateArenaControllerWaveRow *)wave_row)->unk_0A); arena_match_active_count_b(actor,((UpdateArenaControllerWaveRow *)wave_row)->unk_08);
            for(i=39;i>=0;i--) arena->message_played[i]=0;
            for(i=0;i<4;i++) arena->quota[i]=g_arena_default_loadout[i];
            if (arena->challenge==7) { Hero *g=&g_hero; g_arena_timer_a=300; g_saved_hero_flag=g->beam_hit; g->beam_hit=0; }
            else if(arena->challenge==8) { Hero *g=&g_hero; g_arena_timer_b=8; g_saved_hero_flag=g->beam_hit; g->beam_hit=0; }
            if(arena->challenge==13) { Hero *g=&g_hero; g_saved_hero_flag=g->beam_hit; g->beam_hit=0; }
            { Hero *g=&g_hero; g->health.hp=g_current_map_index[4]; }
            arena_notify_mobys_challenge_start();
        }
        arena_update_enemy_tally(actor);
        if (arena_is_wave_complete_l02(actor)) {
            int i, challenge;
            unsigned int challenge_u16;
            char *wave_row;
            arena->wave++;
            for(i=5;i>=0;i--) arena->spawned_counts[i]=0;
            arena->alive_count=0;
            { CameraSystem *g=&g_camera_l02; if((char *)g->follow.look_moby==arena->boss) g->follow.look_moby=0; }
            challenge=arena->challenge;
            challenge_u16=(u16)arena->challenge;
            arena->boss=0;
            if(arena->wave>=*(short *)((g_arena_challenge_table_2[challenge]))) {
                if(challenge_u16-7<2 || challenge==13) g_hero.beam_hit=g_saved_hero_flag;
                tracked_moby_set_state(1,-1); spider_bot_start(1,-1);
                if(!arena->challenge && !g_game_flag_table[arena_get_challenge_save_index(0)]) moby_set_state(actor,11,-1);
                else moby_set_state(actor,5,-1);
                arena->menu_choice=arena->challenge;
                return;
            }
            if(challenge>=14) arena->challenge=13;
            arena_command_group_attacks(actor);
            wave_row=*(char **)((g_arena_challenge_table_2[arena->challenge]) + 4);
            wave_row+=arena->wave*20;
            arena_match_active_count_a(actor,((UpdateArenaControllerWaveRow *)wave_row)->unk_0A); arena_match_active_count_b(actor,((UpdateArenaControllerWaveRow *)wave_row)->unk_08);
        }
        elapsed_frames=++arena->frames;
        /* Challenges 3 and 5 end on a timer (30 and 60 seconds at 60 frames a second) and report
           the number of enemies beaten. */
        if((arena->challenge==3 && elapsed_frames>=1801) || (arena->challenge==5 && elapsed_frames>=3601)) {
            char *format, *buffer, *a, *b;
            int sum=0, j, count;
            buffer=message;
            for(j=0;j<6;j++) sum+=arena->spawned_counts[j];
            format=g_str_arena_panel_format;
            a=GetLocalizedString(TEXT_TIME_OUT);
            count=arena->wave*15+sum-arena->alive_count;
            b=GetLocalizedString(TEXT_ENEMIES_KILLED);
            sprintf(buffer,format,a,count,b);
            ui_show_help_short_l00(buffer,-1);
            moby_set_state(actor,10,-1); tracked_moby_set_state(1,-1); spider_bot_start(1,-1);
            return;
        }
        if(arena->challenge==7 && g_hero.items[0].item_id==ITEM_LANCER && g_arena_timer_a<=0) {
            out_of_ammo=1;
            for(entity=g_moby_list_head_l02[0];entity;entity=entity->next) {
                if(entity->state==0xfe) continue;
                if(entity->state==0xfd) continue;
                if(entity->oclass==MOBY_CLASS_HOMING_SHOT_2 || entity->oclass==MOBY_CLASS_HOMING_MISSILE) out_of_ammo=0;
            }
            if(out_of_ammo) {
                ui_show_help_short_l00(GetLocalizedString(TEXT_YOUVE_RUN_OUT_OF_AMMO),-1);
                moby_set_state(actor,10,-1); tracked_moby_set_state(1,-1); spider_bot_start(1,-1);
                return;
            }
        } else if(arena->challenge==8 && g_hero.items[0].item_id==ITEM_GRAVITY_BOMB && g_arena_timer_b<=0) {
            out_of_ammo=1;
            for(entity=g_moby_list_head_l02[0];entity;entity=entity->next) {
                if(entity->state==0xfe) continue;
                if(entity->state==0xfd) continue;
                if((unsigned short)((unsigned short)entity->oclass-0xc06)<=1) out_of_ammo=0;
            }
            if(out_of_ammo) {
                ui_show_help_short_l00(GetLocalizedString(TEXT_NO_AMMO_REMAINING),-1);
                moby_set_state(actor,10,-1); tracked_moby_set_state(1,-1); spider_bot_start(1,-1);
                return;
            }
        } else if(arena->challenge==12) {
            if(g_hero.health.hp<g_current_map_index[4]) {
                { CameraSystem *g=&g_camera_l02; if((char *)g->follow.look_moby==arena->boss) g->follow.look_moby=0; }
                arena->boss=0;
                ui_show_help_short_l00(GetLocalizedString(TEXT_YOUVE_BEEN_HIT),-1);
                moby_set_state(actor,10,-1); tracked_moby_set_state(1,-1); spider_bot_start(1,-1);
                return;
            }
            if(arena->frames>=7201) {
                part_queue_moby_for_glow(arena->boss,0,chainblade_reset_to_idle);
                { CameraSystem *g=&g_camera_l02; if((char *)g->follow.look_moby==arena->boss) g->follow.look_moby=0; }
                arena->boss=0;
                moby_set_state(actor,5,-1); tracked_moby_set_state(1,-1); spider_bot_start(1,-1);
                return;
            }
        } else if(arena->challenge==13 && g_hero.health.hp<g_current_map_index[4]) {
            ui_show_help_short_l00(GetLocalizedString(TEXT_YOUVE_BEEN_HIT),-1);
            moby_set_state(actor,10,-1); tracked_moby_set_state(1,-1); spider_bot_start(1,-1);
            return;
        }
        gfx_add_draw_callback_first(DrawMaktarChallengeHud,actor);
        wave_row=*(char **)((g_arena_challenge_table_2[arena->challenge]) + 4)+arena->wave*20;
        if (OBJ->state_time >= 61 || ((UpdateArenaControllerWaveRow *)wave_row)->unk_10) {
            arena_clear_spawn_slots(actor); spawned=0; actor_pick_watched_entity(actor);
            if(arena->slots[arena->spawn_slot] && moby_has_free_child_slot_state2(arena->slots[arena->spawn_slot])) {
                int i;
                for(i=arena->spawned_counts[3];i<((UpdateArenaControllerWaveRow *)wave_row)->unk_06;i++) spawned|=arena_claim_enemy(actor,MOBY_CLASS_PX6_BLADEBALL);
                for(i=arena->spawned_counts[1];i<((UpdateArenaControllerWaveRow *)wave_row)->unk_02;i++) spawned|=arena_claim_enemy(actor,MOBY_CLASS_MSR_CHAINSAW_MODEL);
                for(i=arena->spawned_counts[2];i<((UpdateArenaControllerWaveRow *)wave_row)->unk_04;i++) spawned|=arena_claim_enemy(actor,MOBY_CLASS_MEGACORP_SECURITY_ROBOT_FLAMETHROWER);
                for(i=arena->spawned_counts[0];i<*(short *)wave_row;i++) spawned|=arena_claim_enemy(actor,MOBY_CLASS_MEGACORP_GLADIATOR);
            }
            if(!arena->spawned_counts[4] && *(unsigned char *)(wave_row + 0x10) && !arena->spawned_counts[5] && *(unsigned char *)(wave_row + 0x11)) {
                char *a, *b;
                a=arena_claim_boss(actor,MOBY_CLASS_CHAINBLADE,0); b=arena_claim_boss(actor,MOBY_CLASS_B2_BRAWLER_LEGS,1);
                chainblade_set_helper(a,b); brawler_set_watched_entity(b,a); chainblade_advance_health_phase(a); arena->boss=a;
                { CameraSystem *g=&g_camera_l02; if(!(char *)g->follow.look_moby) { g->follow.look_moby=a; g->follow.look_frames=0; } }
                if(!g_boss_owner_slots[0]) { g_boss_owner_slots[0]=a; FastMemSet(g_boss_damage_totals,0,224); }
                if(!g_boss_owner_slots[1]) { char *buf=g_boss_damage_totals; g_boss_owner_slots[1]=b; FastMemSet(buf+224,0,224); }
                arena_start_announcer_message(actor,15); script_queue_keyed_request(arena->track,arena->trackVolume);
            } else if(!arena->spawned_counts[4] && *(unsigned char *)(wave_row + 0x10)) {
                char *a;
                a=arena_claim_boss(actor,MOBY_CLASS_CHAINBLADE,0); arena->boss=a;
                { CameraSystem *g=&g_camera_l02; if(!(char *)g->follow.look_moby) { g->follow.look_moby=a; g->follow.look_frames=0; } }
                { char *snd=arena->boss; if(!g_boss_owner_slots[0]) { g_boss_owner_slots[0]=snd; FastMemSet(g_boss_damage_totals,0,224); } }
                arena_start_announcer_message(actor,14); script_queue_keyed_request(arena->track,arena->trackVolume);
            } else if(!arena->spawned_counts[5] && *(unsigned char *)(wave_row + 0x11)) {
                char *a;
                a=arena_claim_boss(actor,MOBY_CLASS_B2_BRAWLER_LEGS,0); arena->boss=a;
                { CameraSystem *g=&g_camera_l02; if(!(char *)g->follow.look_moby) { g->follow.look_moby=a; g->follow.look_frames=0; } }
                { char *snd=arena->boss; if(!g_boss_owner_slots[1]) { char *buf=g_boss_damage_totals; g_boss_owner_slots[1]=snd; FastMemSet(buf+224,0,224); } }
                arena_start_announcer_message(actor,20); script_queue_keyed_request(arena->track,arena->trackVolume);
            }
            if(!((UpdateArenaControllerWaveRow *)wave_row)->unk_10) { MusicStreamState *g = &g_music_state; if(*(unsigned char *)&g->primary.track!=arena->music && *(unsigned char *)&g->requested_track!=arena->music) script_queue_keyed_request(arena->music,arena->volume); }
            if(spawned) arena_activate_spawn_slots(actor);
        }
        if(arena->challenge==7) hero_equip_item(ITEM_LANCER);
        else if(arena->challenge==8) hero_equip_item(ITEM_GRAVITY_BOMB);
        else if(arena->challenge==13) { hero_equip_item(ITEM_WRENCH); g_hero.item_select_blocked=1; }
        actor_update_camera_override(actor); actor_pick_watched_message(actor);
        if(!(g_frame_counter_2[0]&3)) arena_pick_nearest_attackers(actor);
        arena_update_group_enemies(actor); gfx_add_draw_callback_first(DrawRadialQuadEffect,actor);
        if(arena_get_challenge_progress_index(arena->challenge)!=-1) {
            g_arena_challenge_index_l02[0]=arena_get_challenge_progress_index(arena->challenge); g_arena_result_frame[0]=g_frame_counter[0];
        }
        break;
    }
    }
    arena_tick_controller(actor);
}
