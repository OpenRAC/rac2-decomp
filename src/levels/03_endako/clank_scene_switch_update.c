#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/clank_scene.h"
#include "enums/item_id.h"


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
extern void func_31B920(), func_32F140(), func_32AA20(), func_31B568();
extern void func_313E40(), func_368958(), func_324168(), func_31C988();
extern void func_2BEE78(), func_2B8510(), func_311758(), func_313378();
extern void func_2F5158(), func_371D60(), func_371D70();
extern void clank_scene_finish(), console_remote_view_cleanup(), object_restore_linked_after_scene();
extern char *func_3113F0();
extern int func_321988(), func_2F5010(), func_32AB10();
extern float func_2F0000(float, float), func_2EF5C0(float);
extern int func_2F01A0(int, int, float);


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
                func_31B920(moby, 2, -1);
                func_32F140(vars->request_key_20, -1);
            } else {
                func_31B920(moby, 1, -1);
                {
                    char *existing = g_moby_record_base + (vars->linked_moby << 8);
                    *(int *)(existing + 0x98) = 0;
                    *(unsigned short *)(existing + 0x34) = (*(unsigned short *)(existing + 0x34) | 0x41) & ~0x1000;
                }
                spawned = func_3113F0(MOBY_CLASS_CLANK);
                func_32AA20(spawned, moby);
                qcopy_nc(spawned->position, g_linked_effect_records[vars->cuboid_index].position);
                qcopy_nc(spawned->rot, g_linked_effect_records[vars->cuboid_index].rotation);
                spawned->draw_dist = 0x30;
                spawned->flags |= MOBY_NO_UPDATE;
                func_31B568(spawned, 0x13, 0);
                spawned->collision = 0;
                qcopy_nc(spawned->position, g_clank_scene_spawn_position);
                *(float *)((u8 *)spawned + 0xF4) = g_clank_scene_spawn_value_x;
                spawned->rot[2] = g_clank_scene_spawn_value_y;
                func_313E40(spawned);
                vars->spawned = spawned;
                if (g_game_flag_table.first) {
                    func_368958();
                    func_324168(vars->first_target, vars->second_target);
                }
            }
            func_31C988(vars->group_id_0C, 1);
            g_hero.pack_disabled = 1;
        } else {
            if (!g_game_flag_table.seen) {
                func_368958();
                func_2BEE78(moby->position, moby->rot, 0, 1);
            }
            if (g_hero.vehicle_mode == HERO_AS_CLANK) {
                func_32F140(vars->request_key_24, -1);
                func_2B8510(0);
                func_311758(g_moby_record_base + (vars->linked_moby << 8));
                func_313378(moby->mission);
                func_2BEE78(moby->position, moby->rot, 0, 1);
            }
            /* Resident flag bytes, 8 bytes further on in USA v2.00. A symbol-plus-offset
               .sdata address is neither split nor a one-insn operand, so each store stays
               retail's lui $at/sb macro (see L00_002CAB08.c). */
            g_item_owned_flags[ITEM_HELI_PACK] = 1;
            g_item_owned_flags[0x3A] = 1;
            g_item_owned_flags[ITEM_THRUSTER_PACK] = 1;
            g_item_owned_flags[0x3B] = 1;
            g_item_owned_flags[ITEM_HYDRO_PACK] = 1;
            g_item_owned_flags[0x3C] = 1;
            g_hero.pack_disabled = 0;
            func_31C988(vars->group_id_08, 1);
            func_31C988(vars->group_id_0C, 0);
            func_311758(moby);
        }
        return;
    }
    case 1:
        if (!g_game_flag_table.first
            && func_321988(g_hero.motion.pos, vars->cuboid_index)
            && func_2F5010(g_str_clank_scene_key, 0x31)) {
            func_2F5158(g_str_clank_scene_key);
            func_371D60(object_restore_linked_after_scene, moby);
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
        if (func_32AB10(moby)) {
            *(unsigned short *)(((char *)vars->spawned) + 0x34) |= 0x41;
            *(unsigned short *)(((char *)vars->spawned) + 0x34) &= ~0x1000;
            *(int *)(((char *)vars->spawned) + 0x98) = 0;
            if (g_game_flag_table.second)
                clank_scene_finish(moby);
            else if (func_2F5010(g_str_clank_scene_key, 0x32)) {
                func_2F5158(g_str_clank_scene_key);
                func_371D60(clank_scene_finish, moby);
            }
            func_371D70();
            func_31B920(moby, 2, -1);
            return;
        } else if (g_hero.vehicle_mode == HERO_AS_CLANK) {
            Moby *spawned;

            func_32F140(vars->request_key_20, -1);
            spawned = g_moby_record_base + (vars->linked_moby << 8);
            spawned->flags = (spawned->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            spawned->collision = spawned->pclass->collision;
            *(unsigned short *)(((char *)vars->spawned) + 0x34) |= 0x41;
            *(unsigned short *)(((char *)vars->spawned) + 0x34) &= ~0x1000;
            *(int *)(((char *)vars->spawned) + 0x98) = 0;
            func_31B920(moby, 2, -1);
            return;
        }
        return;
    case 2:
        if (g_hero.ground_moby == moby && g_hero.grounded_frames) {
            func_31C988(vars->group_id_08, 1);
            func_31C988(vars->group_id_0C, 0);
            if (func_2F5010(g_str_clank_scene_key, 0x33)) {
                func_2F5158(g_str_clank_scene_key);
                func_371D60(console_remote_view_cleanup, moby);
                func_31B920(moby, 3, -1);
            }
            return;
        }
        break;
    default:
        return;
    }
    {
        vars->phase = func_2F0000(vars->phase, 0.10762865096330643f);
        state = func_2F01A0(0x808C8C8C, 0x80282828,
            func_2EF5C0(vars->phase) * 0.5f + 0.5f);
        moby->glow_color = func_2F01A0(moby->glow_color, state, 0.15f);
    }
}
