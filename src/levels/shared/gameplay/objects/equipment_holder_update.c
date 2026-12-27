#include "common.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/ui.h"
#include "pvars/equipment_holder.h"

extern unsigned int g_ship_parts_shown MACRO_ADDR;
/* A pointer table whose slot 0 holds the active object (update_hover_vehicle_moby.c also reads it as an array). */
extern char g_light_spot_sum[] MACRO_ADDR;
extern char g_light_spot_position[] MACRO_ADDR;
extern float g_light_spot_count;
/* Model ids per equipment selector, one 4-entry table per g_ship_parts_shown bit field. */
extern short g_robot_part_ids_a_l05[] MACRO_ADDR;
extern short g_robot_part_ids_b_l05[] MACRO_ADDR;
extern short g_robot_part_ids_c_l05[] MACRO_ADDR;
extern short g_robot_part_ids_d_l05[] MACRO_ADDR;
extern short g_robot_part_ids_e_l05[] MACRO_ADDR;
extern short g_robot_part_ids_f_l05[] MACRO_ADDR;
extern short g_robot_part_ids_g_l05[] MACRO_ADDR;
extern char *equipment_spawn_part_moby(void *, float, int, int);


/* State 0 spawns the equipment parts chosen by the g_ship_parts_shown selector bits; state 1 updates timers and the
 * position copy. */
/* Updates the equipment holder object (moby class 4031). On its first frame it creates the player's equipment parts; after that it keeps its sound, timers and light going. */
void equipment_holder_update(Moby *object)
{
    EquipmentHolderVars *vars = object->pvars;
    int phase = object->state;
    int part_class;
    unsigned int selector;

    switch (phase) {
    case 0:
        vars->unk_030 = -1;
        vars->unk_270 = -1;
        vars->unk_260 = 1;
        vars->unk_264 = 0x3840;
        vars->unk_000 = 0;
        vars->unk_004 = 0;
        vars->unk_008 = 0;
        vars->unk_00A = 0;
        vars->f20_c = 0;
        vars->unk_210 = 0;
        vars->unk_014 = 0;
        vars->unk_018 = 0;
        vars->f1_c = 0;
        vars->unk_034 = 0;
        vars->unk_038 = 0;
        vars->f3_c = 0;
        vars->unk_268 = 0;
        vars->f26_c = 0;
        vars->f27_c = 0;
        object->state = 1;
        object->flags |= MOBY_OWN_MATRIX;
        moby_start_forward_light(object);
        vec_clear_128(g_light_spot_sum);
        g_hero.ship_moby = object;
        selector = g_ship_parts_shown & 3;
        g_light_spot_count = 0;
        object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        vars->unk_040 = equipment_spawn_part_moby(object, 0.05f, 0, g_robot_part_ids_a_l05[selector]);
        if (vars->unk_040) ((Moby *)vars->unk_040)->collision = 0;
        selector = (g_ship_parts_shown >> 2) & 3;
        part_class = g_robot_part_ids_b_l05[selector];
        vars->unk_044 = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
        vars->unk_048 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
        if (vars->unk_044) ((Moby *)vars->unk_044)->collision = 0;
        if (vars->unk_048) ((Moby *)vars->unk_048)->collision = 0;
        selector = (g_ship_parts_shown >> 4) & 3;
        vars->f4_c = equipment_spawn_part_moby(object, 0.05f, 0, g_robot_part_ids_c_l05[selector]);
        if (vars->f4_c) ((Moby *)vars->f4_c)->collision = 0;
        vars->unk_050 = CreateTransformClone(object, 0.05f);
        selector = (g_ship_parts_shown >> 6) & 1;
        part_class = g_robot_part_ids_d_l05[selector];
        vars->unk_0AC = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
        vars->f1_f0 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
        if (vars->unk_0AC) ((Moby *)vars->unk_0AC)->collision = 0;
        if (vars->f1_f0) ((Moby *)vars->f1_f0)->collision = 0;
        selector = (g_ship_parts_shown >> 9) & 1;
        part_class = g_robot_part_ids_f_l05[selector];
        vars->f1_f4 = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
        vars->f1_f8 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
        if (vars->f1_f4) ((Moby *)vars->f1_f4)->collision = 0;
        if (vars->f1_f8) ((Moby *)vars->f1_f8)->collision = 0;
        if (ship_item_get_owned_level(3)) {
            selector = (g_ship_parts_shown >> 7) & 3;
            part_class = g_robot_part_ids_e_l05[selector];
            if (part_class) {
                vars->f1_fc = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
                vars->unk_200 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
                if (vars->f1_fc) ((Moby *)vars->f1_fc)->collision = 0;
                if (vars->unk_200) ((Moby *)vars->unk_200)->collision = 0;
            }
        }
        selector = (g_ship_parts_shown >> 10) & 3;
        part_class = g_robot_part_ids_g_l05[selector];
        vars->unk_204 = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
        vars->unk_208 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
        if (vars->unk_204) ((Moby *)vars->unk_204)->collision = 0;
        if (vars->unk_208) ((Moby *)vars->unk_208)->collision = 0;
        if (ship_item_get_owned_level(4) != -1) {
            vars->unk_274 = equipment_spawn_part_moby(object, 0.05f, 0, 0x10E2 /* moby class 4322 */);
            if (vars->unk_274) ((Moby *)vars->unk_274)->collision = 0;
        }
        if (ship_item_get_owned_level(5) != -1) {
            vars->unk_278 = equipment_spawn_part_moby(object, 0.05f, 0, 0x10E4 /* moby class 4324 */);
            if (vars->unk_278) ((Moby *)vars->unk_278)->collision = 0;
        }
        vars->unk_058 = 70;
        vars->unk_054 = 60;
        vars->f5_c = 0;
        vars->unk_0A0 = 0;
        break;
    case 1:
        if (hero_get_shield_charge() < hero_get_shield_limit()) vars->unk_260 = phase;
        if (vars->unk_260) {
            if (fast_dec_word_timer((char *)&vars->unk_264)) vars->unk_268 = phase;
        }
        if (!snd_is_voice_playing_for_owner(object, vars->unk_030)) vars->unk_030 = PlayMobySound(0, 4, object);
        wobbling_light_update(object);
        qcopy(g_light_spot_position, (object->position));
        load_forward_resident_address(object);
        break;
    }
}
