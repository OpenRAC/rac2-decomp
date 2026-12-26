#include "common.h"
#include "structs/moby.h"
#include "pvars/yeedil_boss.h"
#include "vector_math.h"

extern int g_yeedil_forced_attack __attribute__((sda));
/* The five-entry state table is reached through $gp. */
extern int g_yeedil_attack_delay_table[5] __attribute__((sda));

/* Picks which attack the enemy does next. It avoids repeating the same attack until all of them have been used. */
void yeedil_boss_choose_attack(Moby *moby) {
    YeedilBossVars *vars = moby->pvars;
    int mask, i, start_index, forced_choice;

    forced_choice = g_yeedil_forced_attack;
    vars->attack_angle = 50.0f;
    if (forced_choice) {
        vars->next_state = g_yeedil_attack_delay_table[forced_choice - 1];
        if (vars->next_state == 10)
            vars->attack_angle = 30.0f;
    } else if (vars->target_class == 0x12D3) {
        vars->next_state = 11;
    } else {
        mask = 0;
        switch (vars->stage) {
        case 0:
            mask = 1;
            break;
        case 1:
            mask = 6;
            break;
        case 2:
            mask = 15;
            break;
        }
        if (vars->attack_mask & mask)
            mask = vars->attack_mask & mask;
        start_index = math_random_int_below(4);
        for (i = 0; i < 4; i++) {
            int bit = 1 << ((start_index + i) % 4);

            if (bit & mask) {
                vars->attack_mask &= ~bit;
                switch (bit) {
                case 1:
                    vars->next_state = 7;
                    break;
                case 2:
                    vars->next_state = 10;
                    break;
                case 4:
                    vars->next_state = 9;
                    break;
                case 8:
                    vars->next_state = 8;
                    break;
                }
                break;
            }
        }
    }
}
