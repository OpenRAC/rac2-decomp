#include "common.h"

extern void moby_start_forward_light(void *);
extern void vec_clear_128(char *);
extern unsigned int g_equipment_bits MACRO_ADDR;
/* A pointer table whose slot 0 holds the active object (L30_003B3F70-g8.c also reads it as an array). */
extern void *g_held_object_ptr[] __attribute__((nosda));
extern char g_light_spot_sum[] MACRO_ADDR;
extern char g_light_spot_position[] MACRO_ADDR;
extern float g_light_spot_count;
/* Model ids per equipment selector, one 4-entry table per D_001A7AF0 bit field. */
extern short g_equipment_part_class_a[] MACRO_ADDR;
extern short g_equipment_part_class_b[] MACRO_ADDR;
extern short g_equipment_part_class_c[] MACRO_ADDR;
extern short g_equipment_part_class_d[] MACRO_ADDR;
extern short g_equipment_part_class_e[] MACRO_ADDR;
extern short g_equipment_part_class_f[] MACRO_ADDR;
extern short g_equipment_part_class_g[] MACRO_ADDR;
extern char *equipment_spawn_part_moby(void *, float, int, int);
extern char *CreateTransformClone(void *, float);
extern int table_find_last_used_entry(int);
extern int hero_get_shield_value(void);
extern int hero_get_shield_limit(void);
extern int fast_dec_word_timer(char *);
extern int snd_is_voice_playing_for_owner(void *, int);
extern int PlayMobySound(int, int, void *);
extern void wobbling_light_update(void *);
extern void load_forward_resident_address(void *);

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

typedef struct {
    char pad0[0x10];
    char pos[0x10];
    unsigned char state;
    char pad21[0x13];
    unsigned short modeBits;
    char pad36[0x32];
    EquipmentHolderVars *pVar;
} ObjectView;

/* State 0 spawns the equipment parts chosen by the D_001A7AF0 selector bits; state 1 updates timers and the
 * position copy. */
/* Updates the equipment holder object (moby class 4031). On its first frame it creates the player's equipment parts; after that it keeps its sound, timers and light going. */
void equipment_holder_update(ObjectView *object)
{
    EquipmentHolderVars *vars = object->pVar;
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
        object->modeBits |= 0x100;
        moby_start_forward_light(object);
        vec_clear_128(g_light_spot_sum);
        g_held_object_ptr[0] = object;
        selector = g_equipment_bits & 3;
        g_light_spot_count = 0;
        object->modeBits |= 0x41;
        vars->f40 = equipment_spawn_part_moby(object, 0.05f, 0, g_equipment_part_class_a[selector]);
        if (vars->f40) *(int *)(vars->f40 + 0x98) = 0;
        selector = (g_equipment_bits >> 2) & 3;
        part_class = g_equipment_part_class_b[selector];
        vars->f44 = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
        vars->f48 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
        if (vars->f44) *(int *)(vars->f44 + 0x98) = 0;
        if (vars->f48) *(int *)(vars->f48 + 0x98) = 0;
        selector = (g_equipment_bits >> 4) & 3;
        vars->f4C = equipment_spawn_part_moby(object, 0.05f, 0, g_equipment_part_class_c[selector]);
        if (vars->f4C) *(int *)(vars->f4C + 0x98) = 0;
        vars->f50 = CreateTransformClone(object, 0.05f);
        selector = (g_equipment_bits >> 6) & 1;
        part_class = g_equipment_part_class_d[selector];
        vars->fAC = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
        vars->f1F0 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
        if (vars->fAC) *(int *)(vars->fAC + 0x98) = 0;
        if (vars->f1F0) *(int *)(vars->f1F0 + 0x98) = 0;
        selector = (g_equipment_bits >> 9) & 1;
        part_class = g_equipment_part_class_f[selector];
        vars->f1F4 = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
        vars->f1F8 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
        if (vars->f1F4) *(int *)(vars->f1F4 + 0x98) = 0;
        if (vars->f1F8) *(int *)(vars->f1F8 + 0x98) = 0;
        if (table_find_last_used_entry(3)) {
            selector = (g_equipment_bits >> 7) & 3;
            part_class = g_equipment_part_class_e[selector];
            if (part_class) {
                vars->f1FC = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
                vars->f200 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
                if (vars->f1FC) *(int *)(vars->f1FC + 0x98) = 0;
                if (vars->f200) *(int *)(vars->f200 + 0x98) = 0;
            }
        }
        selector = (g_equipment_bits >> 10) & 3;
        part_class = g_equipment_part_class_g[selector];
        vars->f204 = equipment_spawn_part_moby(object, 0.05f, 0, part_class);
        vars->f208 = equipment_spawn_part_moby(object, 0.05f, 1, part_class);
        if (vars->f204) *(int *)(vars->f204 + 0x98) = 0;
        if (vars->f208) *(int *)(vars->f208 + 0x98) = 0;
        if (table_find_last_used_entry(4) != -1) {
            vars->f274 = equipment_spawn_part_moby(object, 0.05f, 0, 0x10E2 /* moby class 4322 */);
            if (vars->f274) *(int *)(vars->f274 + 0x98) = 0;
        }
        if (table_find_last_used_entry(5) != -1) {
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
        qcopy(g_light_spot_position, object->pos);
        load_forward_resident_address(object);
        break;
    }
}
