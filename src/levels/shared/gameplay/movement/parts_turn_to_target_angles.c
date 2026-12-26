#include "common.h"
#include "units.h"
#include "structs/checkpoint.h"
#include "pvars/returning_waypoint_mover.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"

extern CheckpointState g_level_l09_checkpoint;

/* Dobbo data reached through $gp in ordinary flow: this unit is assembled with -G8. */
extern f32 g_part_pitch_speed __attribute__((sda));
extern f32 g_part_pitch_limit __attribute__((sda));
extern f32 g_part_yaw_speed __attribute__((sda));
extern f32 g_part_yaw_limit_min __attribute__((sda));
extern f32 g_part_yaw_limit_max __attribute__((sda));

/* Drives the two angle pairs of the state, in degrees converted to radians. */
/* Turns the object's parts to follow their target angles. */
void parts_turn_to_target_angles(Moby *moby)
{
    ReturningWaypointMoverVars *vars = moby->pvars;

    moby_bob(moby, (f32 *)(&vars->wobble_phase), (f32 *)(&vars->wobble_turn), g_part_pitch_speed,
                g_part_pitch_limit * DEG_PER_SEC(1), -1.0f);
    moby_wobble(moby, (f32 *)(&vars->bob_phase), (f32 *)(&vars->bob_offset), g_part_yaw_speed,
                g_part_yaw_limit_min * DEG_PER_SEC(1), g_part_yaw_limit_max * DEG_PER_SEC(1));
}

extern int g_current_map_index __attribute__((sda));
/* Flag bytes indexed by level * 16 + owner; 3-bit counters indexed by level * 1024, two per byte. */
extern u8 g_moby_group_flags[];
extern u8 g_moby_nibble_table[];
extern char *g_floor_l09_switch_player;
extern char *g_floor_l09_switch_player_2;

typedef struct TriggerState { float angle; int enabled; } TriggerState;

/* Update for moby class 3836, a glowing floor switch. It pulses in colour and turns off once the hero steps on it. */
void floor_l09_switch_update(Moby *obj)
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
        s->angle = FastAddRotations(s->angle, PER_SEC(DEG(360)));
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
                if (!g_level_l09_checkpoint.mobys.gone[(short)id]) {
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
            player = g_floor_l09_switch_player;
            if (!player) {
                player = g_floor_l09_switch_player_2;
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
