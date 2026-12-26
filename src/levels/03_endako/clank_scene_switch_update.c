#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/clank_scene.h"
#include "enums/item_id.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/particles.h"


typedef struct {
    char pad0[6];
    unsigned char first;
    unsigned char second;
    char pad8[0xA2 - 8];
    unsigned char seen;
} EndakoFlags;

typedef struct {
    char pad0[0x30];
    char position[0x10];
    char pad40[0x30];
    char rotation[0x10];
} EndakoPlacement;

extern EndakoFlags g_game_flag_table;
extern char g_moby_group_flags[];
extern u8 g_item_owned_flags[] MACRO_ADDR;
extern int g_current_map_index, g_hero_l03_mode;
extern char *g_moby_record_base;
extern EndakoPlacement *g_linked_effect_records;
extern char g_str_clank_scene_key[];
extern char g_clank_scene_spawn_position[] SDATA(D_L03_001B0650);
extern float g_clank_scene_spawn_value_x, g_clank_scene_spawn_value_y;
extern void game_set_stored_value_pair();
extern void clank_scene_finish(), console_remote_view_cleanup(), object_restore_linked_after_scene();


/* Per-frame update of moby class 2568: a switch that plays a Clank scene, spawns Clank and tracks which scene stage the hero has seen. */
void clank_scene_switch_update(Moby *moby)
{
    ClankSceneVars *vars = moby->pvars;
    int state = moby->state;

    switch (state) {
    case 0: {
        Moby *spawned;

        moby->update_dist = 255;
        if (!(*(unsigned char *)(g_moby_group_flags + (moby->mission + (g_current_map_index << 4))) & 128)) {
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                moby_set_state(moby, 2, -1);
                script_queue_keyed_request(vars->request_key_20, -1);
            } else {
                moby_set_state(moby, 1, -1);
                {
                    char *existing = g_moby_record_base + (vars->linked_moby << 8);
                    *(int *)(existing + 0x98) = 0;
                    *(unsigned short *)(existing + 0x34) = (*(unsigned short *)(existing + 0x34) | 0x41) & ~0x1000;
                }
                spawned = CreateMoby(MOBY_CLASS_CLANK);
                moby_init_child_from_parent(spawned, moby);
                qcopy_nc(spawned->position, g_linked_effect_records[vars->cuboid_index].position);
                qcopy_nc(spawned->rot, g_linked_effect_records[vars->cuboid_index].rotation);
                spawned->draw_dist = 0x30;
                spawned->flags |= MOBY_NO_UPDATE;
                anim_start_immediate(spawned, 0x13, 0);
                spawned->collision = 0;
                qcopy_nc(spawned->position, g_clank_scene_spawn_position);
                *(float *)((u8 *)spawned + 0xF4) = g_clank_scene_spawn_value_x;
                spawned->rot[2] = g_clank_scene_spawn_value_y;
                refresh_moby_spatial_bounds(spawned);
                vars->spawned = spawned;
                if (g_game_flag_table.first) {
                    state_set_flag_one();
                    part_start_record_effect_by_index(vars->first_target, vars->second_target);
                }
            }
            moby_set_group_enabled(vars->group_id_0C, 1);
            g_hero.pack_disabled = 1;
        } else {
            if (!g_game_flag_table.seen) {
                state_set_flag_one();
                hero_reset_position_and_direction(moby->position, moby->rot, 0, 1);
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                script_queue_keyed_request(vars->request_key_24, -1);
                hero_reset_carried_objects(0);
                DeleteMoby(g_moby_record_base + (vars->linked_moby << 8));
                moby_mark_table_entry_flagged(moby->mission);
                hero_reset_position_and_direction(moby->position, moby->rot, 0, 1);
            }
            /* Resident flag bytes, 8 bytes further on in USA v2.00. A symbol-plus-offset
               .sdata address is neither split nor a one-insn operand, so each store stays
               retail's lui $at/sb macro (see hero_choose_jump_or_roll_move.c). */
            g_item_owned_flags[ITEM_HELI_PACK] = 1;
            g_item_owned_flags[0x3A] = 1;
            g_item_owned_flags[ITEM_THRUSTER_PACK] = 1;
            g_item_owned_flags[0x3B] = 1;
            g_item_owned_flags[ITEM_HYDRO_PACK] = 1;
            g_item_owned_flags[0x3C] = 1;
            g_hero.pack_disabled = 0;
            moby_set_group_enabled(vars->group_id_08, 1);
            moby_set_group_enabled(vars->group_id_0C, 0);
            DeleteMoby(moby);
        }
        return;
    }
    case 1:
        if (!g_game_flag_table.first
            && IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)
            && req_push_queue(g_str_clank_scene_key, 0x31)) {
            req_launch_queued(g_str_clank_scene_key);
            game_set_stored_value_pair(object_restore_linked_after_scene, moby);
            g_game_flag_table.first = state;
        }
        if (g_hero_l03_mode != 2) {
            {
                u32 timer = *(unsigned short *)(((char *)vars->spawned) + 0x96);
                u32 old = timer++;
                *(unsigned short *)(((char *)vars->spawned) + 0x96) = timer;
                if (old >= 4) {
                    *(unsigned short *)(((char *)vars->spawned) + 0x34) &= ~0x41;
                    *(unsigned short *)(((char *)vars->spawned) + 0x34) |= 0x1000;
                    *(int *)(((char *)vars->spawned) + 0x98) = *(int *)(*(char **)(((char *)vars->spawned) + 0x24) + 0x10);
                }
            }
        } else {
            *(unsigned short *)(((char *)vars->spawned) + 0x34) |= 0x41;
            *(unsigned short *)(((char *)vars->spawned) + 0x34) &= ~0x1000;
            *(int *)(((char *)vars->spawned) + 0x98) = 0;
        }
        if (flag_is_third_pending_set(moby)) {
            *(unsigned short *)(((char *)vars->spawned) + 0x34) |= 0x41;
            *(unsigned short *)(((char *)vars->spawned) + 0x34) &= ~0x1000;
            *(int *)(((char *)vars->spawned) + 0x98) = 0;
            if (g_game_flag_table.second)
                clank_scene_finish(moby);
            else if (req_push_queue(g_str_clank_scene_key, 0x32)) {
                req_launch_queued(g_str_clank_scene_key);
                game_set_stored_value_pair(clank_scene_finish, moby);
            }
            game_set_slowdown_factor();
            moby_set_state(moby, 2, -1);
            return;
        } else if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            Moby *spawned;

            script_queue_keyed_request(vars->request_key_20, -1);
            spawned = g_moby_record_base + (vars->linked_moby << 8);
            spawned->flags = (spawned->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            spawned->collision = spawned->pclass->collision;
            *(unsigned short *)(((char *)vars->spawned) + 0x34) |= 0x41;
            *(unsigned short *)(((char *)vars->spawned) + 0x34) &= ~0x1000;
            *(int *)(((char *)vars->spawned) + 0x98) = 0;
            moby_set_state(moby, 2, -1);
            return;
        }
        return;
    case 2:
        if (g_hero.ground_moby == moby && g_hero.grounded_frames) {
            moby_set_group_enabled(vars->group_id_08, 1);
            moby_set_group_enabled(vars->group_id_0C, 0);
            if (req_push_queue(g_str_clank_scene_key, 0x33)) {
                req_launch_queued(g_str_clank_scene_key);
                game_set_stored_value_pair(console_remote_view_cleanup, moby);
                moby_set_state(moby, 3, -1);
            }
            return;
        }
        break;
    default:
        return;
    }
    {
        vars->phase = FastAddRotations(vars->phase, 0.10762865096330643f);
        state = FastTweenColor(0x808C8C8C, 0x80282828,
            FastSin(vars->phase) * 0.5f + 0.5f);
        moby->glow_color = FastTweenColor(moby->glow_color, state, 0.15f);
    }
}
