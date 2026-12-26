#include "include_asm.h"

#include "common.h"
#include "pvars/homing_bomb.h"
#include "pvars/siberius_beam.h"
#include "pvars/siberius_ship.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"


extern f32 g_bomb_scale __attribute__((sda));


/* Advances the object's own state: three step kinds by the 0x20 flag, then the shared
   spin and the two sampled vectors. */
/* The object up to its flag word, its state pointer and its counter. */

/* The state record up to its two group words. */
typedef struct {
    u8 pad00[0xCC];
    s32 groupCC;
    s32 groupD0;
} SibGroups;

extern f32 g_hero_reset_offset_z;

extern u8 g_hero_l07_reset_position __attribute__((sda));

extern u16 **g_group_l07_id_lists;

extern u8 *g_joint_record_table;

extern u8 *g_matrix_l07_record_table;

extern s32 g_ship_phase_state;

extern void hero_reset_position_and_direction(void *obj, void *pos, s32 a2, s32 a3);

extern void gfx_setup_scale_record(s32 id, s32 a1);

/* Switches the object to its second phase. */
void boss_enter_second_phase_pal(Moby *moby)
{
    f32 offset_copy[4];
    f32 offset[4];
    SibGroups *state;
    u16 *id_list;
    u16 *id_list_b;
    u8 *entry;

    *(VecQuad *)offset = 0;
    offset[2] = g_hero_reset_offset_z;
    *(VecQuad *)offset_copy = *(VecQuad *)offset;
    state = (SibGroups *)moby->pvars;
    hero_reset_position_and_direction(&g_hero_l07_reset_position, offset_copy, 0, 1);
    moby->flags |= 2;
    moby->collision = 0;
    for (id_list = g_group_l07_id_lists[state->groupD0];
         id_list != 0 && ((s16)id_list[-1] >= 0 || id_list == g_group_l07_id_lists[state->groupD0]) &&
         (entry = g_joint_record_table + ((*id_list & 0x7FFF) << 5)) != 0;
         id_list++) {
        entry[0x1E] &= 0xFB;
    }
    for (id_list = g_group_l07_id_lists[state->groupCC];
         id_list != 0 && ((s16)id_list[-1] >= 0 || id_list == g_group_l07_id_lists[state->groupCC]) &&
         (entry = g_joint_record_table + ((*id_list & 0x7FFF) << 5)) != 0;
         id_list++) {
        entry[0x1E] |= 4;
    }
    for (id_list_b = g_group_l07_id_lists[state->groupCC];
         id_list_b != 0 && ((s16)id_list_b[-1] >= 0 || id_list_b == g_group_l07_id_lists[state->groupCC]) &&
         (entry = g_matrix_l07_record_table + ((*id_list_b & 0x7FFF) << 6)) != 0;
         id_list_b++) {
        *(f32 *)(entry + 0x38) -= 100.0f;
        gfx_setup_scale_record(*id_list_b & 0x7FFF, 1);
    }
    g_ship_phase_state = 2;
}


/* Arms the spinner on the first pass, otherwise steers its 0x20 angle down. */
/* func_L07_003F6CF0 is defined in L07_003F4578-spin-g8.c. */

/* Steers the 0x54 yaw toward the argument and refreshes the two 0xF8 angles. */

/* Feeds the four 0xA8 ids to the shared geometry pass. */
/* func_L07_0040F6B8 is defined in L07_003F4578-geometry-g8.c. */


extern f32 g_bomb_scale __attribute__((sda));

