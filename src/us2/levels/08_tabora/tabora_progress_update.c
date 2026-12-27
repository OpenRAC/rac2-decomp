#include "common.h"
#include "enums/progress_flag.h"
#include "globals/request_queue.h"
#include "structs/level_chunks.h"
#include "moby_classes.h"
#include "structs/checkpoint.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/ui.h"
#include "game/text.h"
#include "game/save.h"
#include "game/collision.h"
#include "globals/scene_played_bits.h"

extern CheckpointState g_level_state_l08;
extern CheckpointState g_level_checkpoint_l08;
/* tabora_progress_update_us2, the USA v2.00 copy of tabora_progress_update: the same C, where the 0x88 float
   is read as a member of g_hero and a block runs after TriggerSubtitleInCuboid while the mode word is
   0x31 and the level's object is class 0xEEF. D_00139568_1 is g_item_slot_to_record: gcse numbers its reaching
   registers by a hash of the symbol's name, and the tied $s4/$s5 pair follows that order. */
#include "pvars/progress.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/particles.h"
#include "enums/item_id.h"

extern Moby *g_moby_pool_start_l08;
extern u8 g_game_flag_table[], D_00139568_1[];
extern ScenePlayedBits g_scene_played_bits;
extern LevelChunks g_level_chunks_l08;
extern WeaponRow g_weapon_table_l08[];
extern u8 g_moby_group_flags[], g_moby_nibble_table[], g_level_progress_flags[];
extern u8 g_mission_flags_l08[] MACRO_ADDR;
extern int g_current_map_index, g_tabora_seen_mask NOT_SDA;
extern u8 g_item_owned_flags[] __attribute__((sda));
extern int g_tabora_progress_mode NOT_SDA, g_current_game_mode_l08, g_mode_change_flag_l08;
extern float g_black_fade_l08 __attribute__((sda));
extern float g_tabora_ground_height NOT_SDA;
extern RequestQueue g_request_queue_l08;
extern char g_str_tabora_debug[], g_str_tabora_progress_first[], g_str_tabora_progress_second[], g_str_tabora_progress_third[], g_str_tabora_progress_fourth[], g_str_tabora_progress_fifth[], g_str_tabora_progress_sixth[], g_str_tabora_progress_seventh[], g_str_tabora_progress_mode[], g_str_tabora_progress_eighth[], g_str_tabora_progress_ninth[], g_str_tabora_progress_tenth[], g_str_tabora_progress_eleventh[], g_str_tabora_progress_twelfth[];
extern void STUB_printf(char *, ...);
extern void moby_replace_tracked(void *);
extern float level_get_height_map_ground(void *);
extern void moby_set_far_target_point(void *);
extern void gfx_draw_lens_flare_l08(void *);
extern int g_voice_line_trigger_flag NOT_SDA;
extern float g_hud_scale_l08;

static __inline__ int TaboraStageComplete(void)
{
    int threshold;
    if (flag_is_byte_set()) threshold = 4;
    else threshold = 1;
    if (g_weapon_table_l08[D_00139568_1[ITEM_WRENCH]].level >= threshold) return 1;
    return 0;
}

/* Per-frame update of the level's progress controller moby (class 3114): checks which goals are done, plays the talk lines, moves between states and retires its helper mobys (USA v2.00). */
void tabora_progress_update_us2(Moby *moby)
{
    ProgressVars *vars = moby->pvars;
    Moby *other;
    int mode;
    int bits;
    unsigned int seen;
    switch ((u8)moby->state) {
    case 0:
        moby->update_dist=255;
        moby->state_time=0;
        if (!g_game_flag_table[PROGRESS_CRYSTALS_RETURNED]) state_set_flag_one();
        if (vars->second_index!=-1 && g_hero.motion.pos[2] < g_level_chunks_l08.plane_points[0][2]) {
            other=(g_moby_pool_start_l08+vars->second_index);
            if (other->state || (g_moby_group_flags[other->mission+(g_current_map_index<<4)]&128) ||
                g_level_checkpoint_l08.mobys.gone[other->uid])
                goto relocate_child;
            bits = g_moby_nibble_table[(other->uid>>1)+(g_current_map_index<<10)];
            if (((u16)other->uid & 1) ? ((bits >> 4) & 7) : (bits & 7)) {
relocate_child:
                STUB_printf(g_str_tabora_debug);
                hero_reset_position_and_direction(other->position,other->rot,0,1);
                moby_set_state(moby,5,-1);
            }
        }
        if (TaboraStageComplete()) {
            if (vars->extra_index!=-1) {
                DeleteMoby((g_moby_pool_start_l08+vars->extra_index));
                vars->extra_index=-1;
            }
            if (g_hero.motion.pos[2] < g_level_chunks_l08.plane_points[0][2]) {
                mode=0;
                STUB_printf(g_str_tabora_progress_first);
                g_tabora_progress_mode=0;
                state_set_flag_one();
                moby_set_state(moby,5,-1);
            } else {
                mode=1;
                STUB_printf(g_str_tabora_progress_second);
                g_tabora_progress_mode=mode;
                moby_set_state(moby,5,-1);
            }
            moby_replace_tracked(moby);
        } else if (!(g_scene_played_bits.flags[0]&0x80000) || !(g_scene_played_bits.flags[1]&0x100000)) {
            mode=1;
            STUB_printf(g_str_tabora_progress_third);
            if (req_push_queue(&g_request_queue_l08,0x53)) {
                req_push_queue(&g_request_queue_l08,0x54);
                req_launch_queued(&g_request_queue_l08);
                game_set_slowdown_factor();
                state_set_flag_one();
                moby_set_state(moby,1,-1);
            }
        } else if (g_scene_played_bits.flags[1]&0x200000) {
            mode=0;
            STUB_printf(g_str_tabora_progress_fourth);
            g_tabora_progress_mode=0;
            state_set_flag_one();
            moby_set_state(moby,3,-1);
        } else {
            mode=0;
            STUB_printf(g_str_tabora_progress_fifth);
            state_set_flag_one();
            moby_set_state(moby,1,-1);
            moby->state_time=6;
        }
        if (g_item_owned_flags[ITEM_GLIDER] && vars->replacement_index!=-1 &&
            (g_moby_pool_start_l08+vars->replacement_index)->state!=MOBY_FREE &&
            (g_moby_pool_start_l08+vars->replacement_index)->state!=MOBY_DELETED &&
            vars->bolt_index!=-1 &&
            (g_moby_pool_start_l08+vars->bolt_index)->state!=MOBY_FREE &&
            (g_moby_pool_start_l08+vars->bolt_index)->state!=MOBY_DELETED) {
            STUB_printf(g_str_tabora_progress_sixth);
            if (!g_level_progress_flags[*(int *)g_moby_pool_start_l08[vars->bolt_index].pvars+(g_current_map_index<<2)]) {
                mode=1;
                g_tabora_progress_mode=mode;
                STUB_printf(g_str_tabora_progress_seventh);
                {
                    Moby *replacement = g_moby_pool_start_l08 + vars->replacement_index;
                    hero_reset_position_and_direction(replacement->position,replacement->rot,0,1);
                }
                state_set_flag_one();
            }
            if (TaboraStageComplete()) {
                if (flag_is_byte_set()) menu_seek_chain_entry(10,4);
                else menu_seek_chain_entry(10,1);
                gfx_run_screen_update_steps(1);
            }
            moby_set_state(moby,5,-1);
        }
        STUB_printf(g_str_tabora_progress_mode,mode);
        load_scene_chunk(mode,0);
        moby_set_far_target_point(moby);
        lens_flare_init(moby);
        break;
    case 1:
        if (!game_is_either_mode_two() && moby->state_time>=6) {
            g_game_flag_table[PROGRESS_FIZZWIDGET_MET]=1;
            if (req_push_queue(&g_request_queue_l08,0x55)) {
                req_launch_queued(&g_request_queue_l08);
                g_tabora_progress_mode=0;
                STUB_printf(g_str_tabora_progress_eighth);
                game_set_slowdown_factor();
                g_mode_change_flag_l08=1;
                g_black_fade_l08=1.2f;
                moby_disable_object_list_flags();
                load_scene_chunk(0,0);
                moby_set_state(moby,2,-1);
            }
        }
        break;
    case 2:
        if (!game_is_either_mode_two() && moby->state_time>=6) {
            g_game_flag_table[PROGRESS_TABORA_SCENE_SEEN]=1;
            STUB_printf(g_str_tabora_progress_ninth);
            MemcardSave(0,-1);
            moby_set_state(moby,3,-1);
        }
        break;
    case 3:
        if (coll_point_inside_region(g_hero.motion.pos,vars->cuboid)) {
            if (req_push_queue(&g_request_queue_l08,0x56)) {
                req_launch_queued(&g_request_queue_l08);
                STUB_printf(g_str_tabora_progress_tenth);
                moby_set_state(moby,4,-1);
            }
        }
        break;
    case 4:
        if (g_current_game_mode_l08==2 && vars->extra_index!=-1) {
            DeleteMoby((g_moby_pool_start_l08+vars->extra_index));
            vars->extra_index=-1;
        }
        if (!game_is_either_mode_two() && moby->state_time>=6) {
            if (flag_is_byte_set()) menu_seek_chain_entry(10,4);
            else menu_seek_chain_entry(10,1);
            gfx_run_screen_update_steps(1);
            help_show_message_for_id(10);
            moby_replace_tracked(moby);
            if (vars->first_index!=-1) {
                other=g_moby_pool_start_l08 + vars->first_index;
                STUB_printf(g_str_tabora_progress_eleventh);
                g_level_state_l08.mobys.gone[other->uid]=other->mission+2;
                {
                    int id = other->mission;
                    if (id == 255 || (!(g_mission_flags_l08[(u8)id] & 128) &&
                        (g_moby_group_flags[(u8)id + (g_current_map_index << 4)] & 128)))
                        g_level_checkpoint_l08.mobys.gone[other->uid]=id+2;
                }
            }
            STUB_printf(g_str_tabora_progress_twelfth);
            MemcardSave(0,-1);
            moby_set_state(moby,5,-1);
        }
        break;
    }
    ++moby->state_time;
    if (g_game_flag_table[PROGRESS_CRYSTALS_RETURNED]) {
        seen = (unsigned)g_tabora_seen_mask & (1 << g_current_map_index);
        if (!seen) subtitle_request_voice_line(0x9F9,0x50);
    }
    TriggerSubtitleInCuboid(0xA3A,0x91,0,vars->area,-1);
    if (g_hero.state.current==HERO_STATE_RIDE && g_hero.ship_moby && g_hero.ship_moby->oclass==MOBY_CLASS_MINING_VEHICLE) {
        if (g_voice_line_trigger_flag>=0) subtitle_request_voice_line(0xA40,0x97);
        {
            float scale = -65.0f;
            subtitle_set_offset((int)(g_hud_scale_l08 * scale + 0.5f), 2);
        }
    }
    if (g_level_chunks_l08.current==1) {
        g_tabora_ground_height=level_get_height_map_ground(moby);
        gfx_add_draw_callback_first(gfx_draw_lens_flare_l08,moby);
    }
}
