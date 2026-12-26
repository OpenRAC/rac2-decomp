#include "common.h"
#include "units.h"
#include "enums/game_mode.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/audio.h"
#include "globals/tutorial_probe_context.h"
#include "structs/checkpoint.h"

#include "pvars/aranos.h"
#include "structs/moby.h"
extern CheckpointState g_level_l00_checkpoint;
extern unsigned char g_moby_nibble_table[];
extern int g_current_map_index __attribute__((sda));
extern int g_game_l00_mode __attribute__((sda));
extern unsigned char *g_moby_array_base __attribute__((sda));
extern char g_default_vector[] __attribute__((sda));
extern char g_str_aranos_debug_message[];
extern TutorialProbeContext g_tutorial_probe_context;
extern void enemy_attach_turn_child_parts_pal(int, float, void *, int, void *);
extern void STUB_printf(void *);

/* Updates the Aranos controller object, which runs the two scripted camera and object sequences (PAL: 50 Hz timings). */
void aranos_controller_update_pal(Moby *object)
{
    AranosVars *state = object->pvars;
    unsigned char *counter;

    switch (object->state) {
    case 0:
        state->first_part = 0;
        state->first_part_2 = 0;
        state->second_part = 0;
        state->second_part_2 = 0;
        object->update_dist = 255;
        object->state = 1;
        if (!g_level_l00_checkpoint.mobys.gone[(short)(u16)object->uid]) {
            int n = g_moby_nibble_table[((short)(u16)object->uid >> 1) + (g_current_map_index << 10)];
            /* One 3-bit count per nibble; the low bit of the number picks the nibble. */
            if (!(((u16)object->uid & 1) ? (n >> 4) & 7 : n & 7)) {
                return;
            }
        }
        if (state->extra_moby_2 != -1) {
            DeleteMoby(g_moby_array_base + (state->extra_moby_2 << 8));
        }
        if (state->extra_moby != -1) {
            DeleteMoby(g_moby_array_base + (state->extra_moby << 8));
        }
        break;
    case 1:
        if (g_game_l00_mode != GAME_MODE_CUTSCENE && state->second_moby != -1) {
            Moby *other = (Moby *)(g_moby_array_base + (state->second_moby << 8));
            other->flags = (other->flags & 0xffbe) | 0x1000;
            other->collision = other->pclass->collision;
        }
        if (g_tutorial_probe_context.state == 1 && g_game_l00_mode == GAME_MODE_CUTSCENE) {
            if (g_tutorial_probe_context.timer == 0) {
                Moby *other = (Moby *)(g_moby_array_base + (state->second_moby << 8));
                other->collision = 0;
                other->flags = (other->flags | 0x41) & 0xefff;
                if (state->extra_moby_2 != -1) {
                    DeleteMoby(g_moby_array_base + (state->extra_moby_2 << 8));
                }
                if (state->extra_moby != -1) {
                    DeleteMoby(g_moby_array_base + (state->extra_moby << 8));
                }
                if ((u16)object->uid & 1) {
                    counter = g_moby_nibble_table + (((short)(u16)object->uid >> 1) + (g_current_map_index << 10));
                    if (((*counter >> 4) & 7) != 7) {
                        *counter += 16;
                    }
                } else {
                    counter = g_moby_nibble_table + (((short)(u16)object->uid >> 1) + (g_current_map_index << 10));
                    if ((*counter & 7) != 7) {
                        ++*counter;
                    }
                }
                enemy_spawn_child_parts(g_tutorial_probe_context.first, (int *)&state->first_part, 0, 2);
            } else {
                int first = g_tutorial_probe_context.first;
                if (g_tutorial_probe_context.timer >= 1976) {
                    state->first_angle = FastAddRotations(state->first_angle, DEG(25));
                    enemy_attach_turn_child_parts_pal(first, state->first_angle, (int *)&state->first_part, 1, g_default_vector);
                } else {
                    enemy_attach_turn_child_parts_pal(first, state->first_angle, (int *)&state->first_part, 0, g_default_vector);
                }
            }
            if (g_tutorial_probe_context.timer == 223) {
                int i;
                for (i = 0; i < 2; i++) {
                    Moby *other = (Moby *)(g_moby_array_base + (((int *)state)[i] << 8));
                    if (other && other->state != MOBY_FREE && other->state != MOBY_DELETED) {
                        PlayMobySound(0, 0, other);
                        other->state = 1;
                    }
                }
            }
            if (g_tutorial_probe_context.timer == 226) {
                STUB_printf(g_str_aranos_debug_message);
            }
        }
        if (g_game_l00_mode != GAME_MODE_CUTSCENE) {
            if (state->first_part) {
                DeleteMoby((void *)state->first_part);
                DeleteMoby((void *)state->first_part_2);
                state->first_part = 0;
                state->first_part_2 = 0;
            }
            if (state->second_part) {
                DeleteMoby((void *)state->second_part);
                DeleteMoby((void *)state->second_part_2);
                state->second_part = 0;
                state->second_part_2 = 0;
            }
        }
        if (g_tutorial_probe_context.state == 2 && g_game_l00_mode == GAME_MODE_CUTSCENE) {
            if (g_tutorial_probe_context.timer == 0) {
                Moby *other = (Moby *)(g_moby_array_base + (state->first_moby << 8));
                other->collision = 0;
                other->flags = (other->flags | 0x41) & 0xefff;
                {
                    int i;
                    for (i = 0; i < 3; i++) {
                        Moby *other = (Moby *)(g_moby_array_base + (((int *)state)[5 + i] << 8));
                        other->collision = 0;
                        other->flags = (other->flags | 0x41) & 0xefff;
                    }
                }
                enemy_spawn_child_parts(g_tutorial_probe_context.first, (int *)&state->first_part, 0, 2);
                enemy_spawn_child_parts(g_tutorial_probe_context.second, (int *)&state->second_part, 0, 2);
            } else {
                int first = g_tutorial_probe_context.first, second = g_tutorial_probe_context.second;
                if (g_tutorial_probe_context.timer < 780) {
                    state->first_angle = FastAddRotations(state->first_angle, DEG_PER_SEC(900));
                    state->second_angle = FastAddRotations(state->second_angle, DEG_PER_SEC(900));
                    enemy_attach_turn_child_parts_pal(first, state->first_angle, (int *)&state->first_part, 1, g_default_vector);
                    enemy_attach_turn_child_parts_pal(second, state->second_angle, (int *)&state->second_part, 1, g_default_vector);
                } else {
                    state->first_angle = FastAddRotations(state->first_angle, DEG(5));
                    state->second_angle = FastAddRotations(state->second_angle, DEG(5));
                    enemy_attach_turn_child_parts_pal(first, state->first_angle, (int *)&state->first_part, 0, g_default_vector);
                    enemy_attach_turn_child_parts_pal(second, state->second_angle, (int *)&state->second_part, 0, g_default_vector);
                }
            }
        }
        break;
    }
}
