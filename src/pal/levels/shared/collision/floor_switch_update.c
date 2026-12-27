#include "common.h"
#include "pal_units.h"
#include "structs/checkpoint.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/audio.h"

extern CheckpointState g_level_checkpoint_l09;

/* floor_switch_update_l09_pal, the PAL copy of floor_switch_update_l09: the same C, where 0.10472f becomes 0.12566373f. */

extern int g_current_map_index __attribute__((sda));
/* Flag bytes indexed by level * 16 + owner; 3-bit counters indexed by level * 1024, two per byte. */
extern u8 g_moby_group_flags[];
extern u8 g_moby_nibble_table[];
extern char *g_hud_timer_a_state_l09;
extern char *g_floor_switch_player_2_l09;

typedef struct TriggerState { float angle; int enabled; } TriggerState;

/* Updates a floor switch: pulses its colour, then lights up and counts a press when the player steps on it or an ally gets close (PAL: 6 degree pulse step). */
void floor_switch_update_l09_pal(Moby *obj)
{
    TriggerState *s = obj->pvars;
    int shade, level;
    int green, red;
    char *player;
    float pos[4] __attribute__((aligned(16)));

    switch (obj->state) {
    case 0:
        s->angle = math_random_angle();
        obj->state = 1;
        obj->position[2] -= 0.35f;
        break;
    case 1:
        /* Pulse the colour: the angle advances 6 degrees per update. */
        s->angle = FastAddRotations(s->angle, PAL_SPEED(PER_SEC(DEG(360))));
        shade = FloatToInt((FastSin(s->angle) * 4.0f - 3.0f) * 128.0f);
        if (shade > 128) shade = 128;
        else if (shade < 32) shade = 32;
        green = (shade << 8) | (int)0x80000000;
        red = shade << 16;
        obj->glow_color = (red | green) | shade;
        if (g_hero.ground_moby != (char *)obj || g_hero.air_frames) {
            /* Loaded only on this path: reorg moves it into the bne delay slot. */
            level = g_current_map_index;
            if (!(g_moby_group_flags[obj->mission + level * 16] & 0x80) || s->enabled) {
                int id;
                if (!s->enabled) return;
                id = (u16)obj->uid;
                if (!g_level_checkpoint_l09.mobys.gone[(short)id]) {
                    int count = g_moby_nibble_table[((short)id >> 1) + (level << 10)];
                    if (id & 1) {
                        if (((count >> 4) & 7) != 0) goto activate;
                        goto proximity;
                    } else if (!(count & 7)) goto proximity;
                }
            }
        }
activate:
        {
            int id;
            obj->state = 2;
            obj->command = 1;
            obj->glow_color = 0x80208020;
            PlayMobySound(0, 0, obj);
            id = (u16)obj->uid;
            if (id & 1) {
                u8 *counts = &g_moby_nibble_table[((short)id >> 1) + (g_current_map_index << 10)];
                if (((*counts >> 4) & 7) != 7) *counts += 16;
            } else {
                u8 *counts = &g_moby_nibble_table[((short)id >> 1) + (g_current_map_index << 10)];
                if ((*counts & 7) != 7) ++*counts;
            }
        }
proximity:
        if (s->enabled) {
            player = g_hud_timer_a_state_l09;
            if (!player) {
                player = g_floor_switch_player_2_l09;
                if (!player) return;
            }
            /* Retail fills this raised copy but measures from the position itself. */
            qcopy(pos, obj->position);
            pos[2] += 0.35f;
            if (vec_distance_xy(obj->position, player + 0x10) < 0.5f) {
                int id = (u16)obj->uid;
                if (id & 1) {
                    u8 *counts = &g_moby_nibble_table[((short)id >> 1) + (g_current_map_index << 10)];
                    if (((*counts >> 4) & 7) != 7) *counts += 16;
                } else {
                    u8 *counts = &g_moby_nibble_table[((short)id >> 1) + (g_current_map_index << 10)];
                    if ((*counts & 7) != 7) ++*counts;
                }
                obj->state = 2;
                obj->command = 1;
                obj->glow_color = 0x80208020;
                PlayMobySound(0, 0, obj);
            }
        }
        break;
    }
}
