#include "common.h"
#include "moby_classes.h"
#include "pvars/joba_arena.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"

extern float g_boss_action_hero_threshold __attribute__((sda));
extern int arena_queue_voice_line(char *, int);

/* Selects an available action from the class-specific counter table, then dispatches it. */
void joba_boss_pick_action_by_target(Moby *moby) {
    int action;
    JobaArenaVars *state = moby->pvars;
    Moby *target = (void *)state->boss;

    if (target != 0) {
        action = -1;
        if (target->oclass != MOBY_CLASS_ARACHNOID) {
            if (target->oclass == MOBY_CLASS_ROTOR_GROUP_STATE) {
                JobaArenaVars *targetState = target->pvars;
                if ((float)g_hero.health.hp <= 0.0f) {
                    action = math_random_int_below(3) + 0xC;
                    if (state->said_lines[action] != 0) {
                        action = -1;
                    }
                }
                if (state->said_lines[15] == 0) {
                    if ((float)g_hero.health.hp < g_boss_action_hero_threshold) {
                        action = 0xF;
                    }
                }
                if (state->said_lines[16] == 0) {
                    if (targetState->info.health <= 0.0f) {
                        if (state->enemies_left == 0) {
                            action = 0x10;
                        }
                    }
                }
            }
        } else {
            JobaArenaVars *targetState = target->pvars;
            if ((float)g_hero.health.hp <= 0.0f) {
                action = math_random_int_below(2) + 6;
                if (state->said_lines[action] != 0) {
                    action = -1;
                }
            }
            if (state->said_lines[8] == 0) {
                if ((float)g_hero.health.hp < g_boss_action_hero_threshold) {
                    action = 8;
                }
            }
            if (state->said_lines[9] == 0) {
                if (targetState->info.health <= 0.0f) {
                    action = 9;
                }
            }
        }
        if (action > 0) {
            arena_queue_voice_line(moby, action);
        }
    }
}
