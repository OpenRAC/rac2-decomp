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

typedef struct {
    int f0;
    int f4;
    short f8;
    short fA;
    char padC[0x8];
    int f14;
    int f18;
    int f1C;
    char pad20[0x10];
    int f30;
    int f34;
    int f38;
    int f3C;
    char * f40;
    char * f44;
    char * f48;
    char * f4C;
    char * f50;
    int f54;
    int f58;
    int f5C;
    char pad60[0x40];
    int fA0;
    char padA4[0x8];
    char * fAC;
    char padB0[0x140];
    char * f1F0;
    char * f1F4;
    char * f1F8;
    char * f1FC;
    char * f200;
    char * f204;
    char * f208;
    int f20C;
    int f210;
    char pad214[0x4C];
    int f260;
    int f264;
    int f268;
    int f26C;
    int f270;
    char * f274;
    char * f278;
    int f27C;
} EquipmentHolderVars;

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
        vars->f30 = -1;
        vars->f270 = -1;
        vars->f260 = 1;
        vars->f264 = 0x3840;
        vars->f0 = 0;
        vars->f4 = 0;
        vars->f8 = 0;
        vars->fA = 0;
        vars->f20C = 0;
        vars->f210 = 0;
        vars->f14 = 0;
        vars->f18 = 0;
        vars->f1C = 0;
        vars->f34 = 0;
        vars->f38 = 0;
        vars->f3C = 0;
        vars->f268 = 0;
        vars->f26C = 0;
        vars->f27C = 0;
        object->state = 1;
        object->flags |= MOBY_OWN_MATRIX;
        moby_start_forward_light(object);
        vec_clear_128(g_light_spot_sum);
        g_hero.ship_moby = object;
        selector = g_ship_parts_shown & 3;
        g_light_spot_count = 0;
        object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        vars->f40 = equipment_spawn_part_moby(object, 0.05f, 0, g_robot_part_ids_a_l05[selector]);
        if (vars->f40) ((Moby *)vars->f40)->collision = 0;
        selector = (g_ship_parts_shown >> 2) & 3;
        part_class = g_robot_part_ids_b_l05[selector];
        vars->f44 = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
        vars->f48 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
        if (vars->f44) ((Moby *)vars->f44)->collision = 0;
        if (vars->f48) ((Moby *)vars->f48)->collision = 0;
        selector = (g_ship_parts_shown >> 4) & 3;
        vars->f4C = equipment_spawn_part_moby(object, 0.05f, 0, g_robot_part_ids_c_l05[selector]);
        if (vars->f4C) ((Moby *)vars->f4C)->collision = 0;
        vars->f50 = CreateTransformClone(object, 0.05f);
        selector = (g_ship_parts_shown >> 6) & 1;
        part_class = g_robot_part_ids_d_l05[selector];
        vars->fAC = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
        vars->f1F0 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
        if (vars->fAC) ((Moby *)vars->fAC)->collision = 0;
        if (vars->f1F0) ((Moby *)vars->f1F0)->collision = 0;
        selector = (g_ship_parts_shown >> 9) & 1;
        part_class = g_robot_part_ids_f_l05[selector];
        vars->f1F4 = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
        vars->f1F8 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
        if (vars->f1F4) ((Moby *)vars->f1F4)->collision = 0;
        if (vars->f1F8) ((Moby *)vars->f1F8)->collision = 0;
        if (ship_item_get_owned_level(3)) {
            selector = (g_ship_parts_shown >> 7) & 3;
            part_class = g_robot_part_ids_e_l05[selector];
            if (part_class) {
                vars->f1FC = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
                vars->f200 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
                if (vars->f1FC) ((Moby *)vars->f1FC)->collision = 0;
                if (vars->f200) ((Moby *)vars->f200)->collision = 0;
            }
        }
        selector = (g_ship_parts_shown >> 10) & 3;
        part_class = g_robot_part_ids_g_l05[selector];
        vars->f204 = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
        vars->f208 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
        if (vars->f204) ((Moby *)vars->f204)->collision = 0;
        if (vars->f208) ((Moby *)vars->f208)->collision = 0;
        if (ship_item_get_owned_level(4) != -1) {
            vars->f274 = equipment_spawn_part_moby(object, 0.05f, 0, 0x10E2 /* moby class 4322 */);
            if (vars->f274) ((Moby *)vars->f274)->collision = 0;
        }
        if (ship_item_get_owned_level(5) != -1) {
            vars->f278 = equipment_spawn_part_moby(object, 0.05f, 0, 0x10E4 /* moby class 4324 */);
            if (vars->f278) ((Moby *)vars->f278)->collision = 0;
        }
        vars->f58 = 70;
        vars->f54 = 60;
        vars->f5C = 0;
        vars->fA0 = 0;
        break;
    case 1:
        if (hero_get_shield_charge() < hero_get_shield_limit()) vars->f260 = phase;
        if (vars->f260) {
            if (fast_dec_word_timer((char *)&vars->f264)) vars->f268 = phase;
        }
        if (!snd_is_voice_playing_for_owner(object, vars->f30)) vars->f30 = PlayMobySound(0, 4, object);
        wobbling_light_update(object);
        qcopy(g_light_spot_position, (object->position));
        load_forward_resident_address(object);
        break;
    }
}
