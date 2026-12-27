#include "common.h"
#include "structs/vector.h"
#include "globals/scene_playback_state.h"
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

extern CheckpointState g_level_checkpoint_l00;
extern unsigned char g_moby_nibble_table[];
extern int g_current_map_index __attribute__((sda));
extern int g_current_game_mode_l00 __attribute__((sda));
extern Moby *g_moby_pool_start_l00 __attribute__((sda));
extern Vec4 g_zero_vector_l00 __attribute__((sda));
extern char g_str_aranos_debug_message[];
extern ScenePlaybackState g_scene_playback_state_l00;
extern void enemy_attach_turn_child_parts_pal(int, float, void *, int, void *);
extern void STUB_printf(void *);

/* Updates the Aranos controller object, which runs the two scripted camera and object sequences (PAL: 50 Hz timings). */
void aranos_controller_update_pal(Moby *object)
{
    AranosVars *vars = object->pvars;
    unsigned char *counter;

    switch (object->state) {
    case 0:
        vars->first_part = 0;
        vars->first_part_2 = 0;
        vars->second_part = 0;
        vars->second_part_2 = 0;
        object->update_dist = 255;
        object->state = 1;
        if (!g_level_checkpoint_l00.mobys.gone[(short)(u16)object->uid]) {
            int count_byte = g_moby_nibble_table[((short)(u16)object->uid >> 1) + (g_current_map_index << 10)];
            /* One 3-bit count per nibble; the low bit of the number picks the nibble. */
            if (!(((u16)object->uid & 1) ? (count_byte >> 4) & 7 : count_byte & 7)) {
                return;
            }
        }
        if (vars->extra_moby_2 != -1) {
            DeleteMoby(&g_moby_pool_start_l00[vars->extra_moby_2]);
        }
        if (vars->extra_moby != -1) {
            DeleteMoby(&g_moby_pool_start_l00[vars->extra_moby]);
        }
        break;
    case 1:
        if (g_current_game_mode_l00 != GAME_MODE_CUTSCENE && vars->second_moby != -1) {
            Moby *other = &g_moby_pool_start_l00[vars->second_moby];
            other->flags = (other->flags & 0xffbe) | 0x1000;
            other->collision = other->pclass->collision;
        }
        if (g_scene_playback_state_l00.selected == 1 && g_current_game_mode_l00 == GAME_MODE_CUTSCENE) {
            if (g_scene_playback_state_l00.frame == 0) {
                Moby *other = &g_moby_pool_start_l00[vars->second_moby];
                other->collision = 0;
                other->flags = (other->flags | 0x41) & 0xefff;
                if (vars->extra_moby_2 != -1) {
                    DeleteMoby(&g_moby_pool_start_l00[vars->extra_moby_2]);
                }
                if (vars->extra_moby != -1) {
                    DeleteMoby(&g_moby_pool_start_l00[vars->extra_moby]);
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
                enemy_spawn_child_parts((s32)g_scene_playback_state_l00.objects[2], &vars->first_part, 0, 2);
            } else {
                int first = g_scene_playback_state_l00.objects[2];
                if (g_scene_playback_state_l00.frame >= 1976) {
                    vars->first_angle = FastAddRotations(vars->first_angle, DEG(25));
                    enemy_attach_turn_child_parts_pal(first, vars->first_angle, (int *)&vars->first_part, 1, &g_zero_vector_l00);
                } else {
                    enemy_attach_turn_child_parts_pal(first, vars->first_angle, (int *)&vars->first_part, 0, &g_zero_vector_l00);
                }
            }
            if (g_scene_playback_state_l00.frame == 223) {
                int i;
                for (i = 0; i < 2; i++) {
                    Moby *other = &g_moby_pool_start_l00[((int *)vars)[i]];
                    if (other && other->state != MOBY_FREE && other->state != MOBY_DELETED) {
                        PlayMobySound(0, 0, other);
                        other->state = 1;
                    }
                }
            }
            if (g_scene_playback_state_l00.frame == 226) {
                STUB_printf(g_str_aranos_debug_message);
            }
        }
        if (g_current_game_mode_l00 != GAME_MODE_CUTSCENE) {
            if (vars->first_part) {
                DeleteMoby((void *)vars->first_part);
                DeleteMoby((void *)vars->first_part_2);
                vars->first_part = 0;
                vars->first_part_2 = 0;
            }
            if (vars->second_part) {
                DeleteMoby((void *)vars->second_part);
                DeleteMoby((void *)vars->second_part_2);
                vars->second_part = 0;
                vars->second_part_2 = 0;
            }
        }
        if (g_scene_playback_state_l00.selected == 2 && g_current_game_mode_l00 == GAME_MODE_CUTSCENE) {
            if (g_scene_playback_state_l00.frame == 0) {
                Moby *other = &g_moby_pool_start_l00[vars->first_moby];
                other->collision = 0;
                other->flags = (other->flags | 0x41) & 0xefff;
                {
                    int i;
                    for (i = 0; i < 3; i++) {
                        Moby *other = &g_moby_pool_start_l00[((int *)vars)[5 + i]];
                        other->collision = 0;
                        other->flags = (other->flags | 0x41) & 0xefff;
                    }
                }
                enemy_spawn_child_parts((s32)g_scene_playback_state_l00.objects[2], &vars->first_part, 0, 2);
                enemy_spawn_child_parts((s32)g_scene_playback_state_l00.objects[3], &vars->second_part, 0, 2);
            } else {
                int first = (s32)g_scene_playback_state_l00.objects[2], second = g_scene_playback_state_l00.objects[3];
                if (g_scene_playback_state_l00.frame < 780) {
                    vars->first_angle = FastAddRotations(vars->first_angle, DEG_PER_SEC(900));
                    vars->second_angle = FastAddRotations(vars->second_angle, DEG_PER_SEC(900));
                    enemy_attach_turn_child_parts_pal(first, vars->first_angle, (int *)&vars->first_part, 1, &g_zero_vector_l00);
                    enemy_attach_turn_child_parts_pal(second, vars->second_angle, (int *)&vars->second_part, 1, &g_zero_vector_l00);
                } else {
                    vars->first_angle = FastAddRotations(vars->first_angle, DEG(5));
                    vars->second_angle = FastAddRotations(vars->second_angle, DEG(5));
                    enemy_attach_turn_child_parts_pal(first, vars->first_angle, (int *)&vars->first_part, 0, &g_zero_vector_l00);
                    enemy_attach_turn_child_parts_pal(second, vars->second_angle, (int *)&vars->second_part, 0, &g_zero_vector_l00);
                }
            }
        }
        break;
    }
}
