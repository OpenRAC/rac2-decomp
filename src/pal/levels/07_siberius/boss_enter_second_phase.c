#include "common.h"
#include "game/hero.h"
#include "game/render.h"

#include "pvars/siberius_ship.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern f32 g_bomb_scale __attribute__((sda));

/* Advances the object's own state: three step kinds by the 0x20 flag, then the shared
   spin and the two sampled vectors. */
/* The object up to its flag word, its state pointer and its counter. */

/* The state record up to its two group words. */

extern f32 g_hero_reset_offset_z;

extern u8 g_hero_reset_position_l07 __attribute__((sda));

extern u16 **g_instance_groups_l07;

extern u8 *g_tie_table_l07;

extern u8 *g_tie_matrix_table_l07;

extern s32 g_occlusion_mode_l07;

/* Switches the object to its second phase. */
void boss_enter_second_phase_pal(Moby *moby)
{
    f32 offset_copy[4];
    f32 offset[4];
    SiberiusShipVars *state;
    u16 *id_list;
    u16 *id_list_b;
    u8 *entry;

    *(VecQuad *)offset = 0;
    offset[2] = g_hero_reset_offset_z;
    vec_copy(offset_copy, offset);
    state = moby->pvars;
    hero_reset_position_and_direction(&g_hero_reset_position_l07, offset_copy, 0, 1);
    moby->flags |= MOBY_NO_UPDATE;
    moby->collision = 0;
    for (id_list = g_instance_groups_l07[state->mode];
         id_list != 0 && ((s16)id_list[-1] >= 0 || id_list == g_instance_groups_l07[state->mode]) &&
         (entry = g_tie_table_l07 + ((*id_list & 0x7FFF) << 5)) != 0;
         id_list++) {
        entry[0x1E] &= 0xFB;
    }
    for (id_list = g_instance_groups_l07[state->tie_group];
         id_list != 0 && ((s16)id_list[-1] >= 0 || id_list == g_instance_groups_l07[state->tie_group]) &&
         (entry = g_tie_table_l07 + ((*id_list & 0x7FFF) << 5)) != 0;
         id_list++) {
        entry[0x1E] |= 4;
    }
    for (id_list_b = g_instance_groups_l07[state->tie_group];
         id_list_b != 0 && ((s16)id_list_b[-1] >= 0 || id_list_b == g_instance_groups_l07[state->tie_group]) &&
         (entry = g_tie_matrix_table_l07 + ((*id_list_b & 0x7FFF) << 6)) != 0;
         id_list_b++) {
        *(f32 *)(entry + 0x38) -= 100.0f;
        gfx_setup_scale_record(*id_list_b & 0x7FFF, 1);
    }
    g_occlusion_mode_l07 = 2;
}

/* Arms the spinner on the first pass, otherwise steers its 0x20 angle down. */
/* Steers the 0x54 yaw toward the argument and refreshes the two 0xF8 angles. */

/* Feeds the four 0xA8 ids to the shared geometry pass. */

extern f32 g_bomb_scale __attribute__((sda));
