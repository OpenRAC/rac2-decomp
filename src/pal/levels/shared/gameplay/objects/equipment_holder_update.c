#include "common.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
/* equipment_holder_update_pal, the PAL copy of equipment_holder_update: the same C. */
#include "structs/hero.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/particles.h"
#include "game/ui.h"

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

extern unsigned int g_equipment_bits MACRO_ADDR;
/* A pointer table whose slot 0 holds the active object (update_hover_vehicle_moby.c also reads it as an array). */
extern char g_light_spot_sum[] MACRO_ADDR;
extern char g_light_spot_position[] MACRO_ADDR;
extern float g_light_spot_count;
/* Model ids per equipment selector, one 4-entry table per g_equipment_bits bit field. */
extern short g_robot_part_ids_a_l05[] MACRO_ADDR;
extern short g_robot_part_ids_b_l05[] MACRO_ADDR;
extern short g_robot_part_ids_c_l05[] MACRO_ADDR;
extern short g_robot_part_ids_d_l05[] MACRO_ADDR;
extern short g_robot_part_ids_e_l05[] MACRO_ADDR;
extern short g_robot_part_ids_f_l05[] MACRO_ADDR;
extern short g_robot_part_ids_g_l05[] MACRO_ADDR;
extern char *equipment_spawn_part_moby(void *, float, int, int);

typedef struct {
    int unk_0;
    int unk_4;
    short unk_8;
    short unk_A;
    char padC[0x8];
    int unk_14;
    int unk_18;
    int unk_1C;
    char pad20[0x10];
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3C;
    char * unk_40;
    char * unk_44;
    char * unk_48;
    char * unk_4C;
    char * unk_50;
    int unk_54;
    int unk_58;
    int unk_5C;
    char pad60[0x40];
    int unk_A0;
    char padA4[0x8];
    char * unk_AC;
    char padB0[0x140];
    char * unk_1F0;
    char * unk_1F4;
    char * unk_1F8;
    char * unk_1FC;
    char * unk_200;
    char * unk_204;
    char * unk_208;
    int unk_20C;
    int unk_210;
    char pad214[0x4C];
    int unk_260;
    int unk_264;
    int unk_268;
    int unk_26C;
    int unk_270;
    char * unk_274;
    char * unk_278;
    int unk_27C;
} State_L05_00417D48;

/* State 0 spawns the equipment parts chosen by the g_equipment_bits selector bits; state 1 updates timers and the
 * position copy. */
void equipment_holder_update_pal(Moby *object)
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
        vars->f264 = 0x2ee0;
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
        object->flags |= 0x100;
        moby_start_forward_light(object);
        vec_clear_128(g_light_spot_sum);
        g_hero.ship_moby = object;
        selector = g_equipment_bits & 3;
        g_light_spot_count = 0;
        object->flags |= 0x41;
        vars->f40 = equipment_spawn_part_moby(object, 0.05f, 0, g_robot_part_ids_a_l05[selector]);
        if (vars->f40) *(int *)(vars->f40 + 0x98) = 0;
        selector = (g_equipment_bits >> 2) & 3;
        part_class = g_robot_part_ids_b_l05[selector];
        vars->f44 = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
        vars->f48 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
        if (vars->f44) *(int *)(vars->f44 + 0x98) = 0;
        if (vars->f48) *(int *)(vars->f48 + 0x98) = 0;
        selector = (g_equipment_bits >> 4) & 3;
        vars->f4C = equipment_spawn_part_moby(object, 0.05f, 0, g_robot_part_ids_c_l05[selector]);
        if (vars->f4C) *(int *)(vars->f4C + 0x98) = 0;
        vars->f50 = CreateTransformClone(object, 0.05f);
        selector = (g_equipment_bits >> 6) & 1;
        part_class = g_robot_part_ids_d_l05[selector];
        vars->fAC = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
        vars->f1F0 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
        if (vars->fAC) *(int *)(vars->fAC + 0x98) = 0;
        if (vars->f1F0) *(int *)(vars->f1F0 + 0x98) = 0;
        selector = (g_equipment_bits >> 9) & 1;
        part_class = g_robot_part_ids_f_l05[selector];
        vars->f1F4 = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
        vars->f1F8 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
        if (vars->f1F4) *(int *)(vars->f1F4 + 0x98) = 0;
        if (vars->f1F8) *(int *)(vars->f1F8 + 0x98) = 0;
        if (ship_item_get_owned_level(3)) {
            selector = (g_equipment_bits >> 7) & 3;
            part_class = g_robot_part_ids_e_l05[selector];
            if (part_class) {
                vars->f1FC = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
                vars->f200 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
                if (vars->f1FC) *(int *)(vars->f1FC + 0x98) = 0;
                if (vars->f200) *(int *)(vars->f200 + 0x98) = 0;
            }
        }
        selector = (g_equipment_bits >> 10) & 3;
        part_class = g_robot_part_ids_g_l05[selector];
        vars->f204 = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
        vars->f208 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
        if (vars->f204) *(int *)(vars->f204 + 0x98) = 0;
        if (vars->f208) *(int *)(vars->f208 + 0x98) = 0;
        if (ship_item_get_owned_level(4) != -1) {
            vars->f274 = equipment_spawn_part_moby(object, 0.05f, 0, 0x10E2 /* moby class 4322 */);
            if (vars->f274) *(int *)(vars->f274 + 0x98) = 0;
        }
        if (ship_item_get_owned_level(5) != -1) {
            vars->f278 = equipment_spawn_part_moby(object, 0.05f, 0, 0x10E4 /* moby class 4324 */);
            if (vars->f278) *(int *)(vars->f278 + 0x98) = 0;
        }
        vars->f58 = 70;
        vars->f54 = 60;
        vars->f5C = 0;
        vars->fA0 = 0;
        break;
    case 1:
        if (hero_get_shield_value() < hero_get_shield_limit()) vars->f260 = phase;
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
