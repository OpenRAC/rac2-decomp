#include "common.h"
#include "kill_counts.h"
#include "missions.h"
#include "structs/path.h"
#include "units.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "structs/checkpoint.h"
#include "pvars/floor_button.h"
#include "structs/collision/floor_button_update.h"

/* The moby fields this unit reads. */

/* The button's instance data. */


/* 0x400 bytes per level: three-bit press counts, two to a byte (low bits for an even uid),
   at uid / 2. Indexed by hand: a [][0x400] view adds the two offsets in the other order. */
extern u8 g_moby_kill_counts[];
/* 16 missions per level: bit 0x80 is set once the mission is complete. */
extern u8 g_saved_mission_flags[];
extern CheckpointState g_level_checkpoint_l00;
extern int g_current_map_index __attribute__((sda));       /* the current level */
extern LevelPath *g_paths_l00[];                /* the level's paths */

/* Clears the tag of each point of the button's path that carries the button's tag. */
static __inline__ void ClearPathTags(FloorButtonVars *vars)
{
    PathSlot *slot;
    int list;
    int i;

    list = vars->path;
    if (list != -1) {
        i = 0;
        if (g_paths_l00[list]->count > 0) {
            do {
                slot = (PathSlot *)((u8 *)g_paths_l00[list] + (i) * 16);
                if (slot[1].point.tag == vars->tag)
                    slot[1].point.tag = 0.0f;
                list = vars->path;
                ++i;
            } while (i < g_paths_l00[list]->count);
        }
    }
}

/* A floor button: sinks into place, then glows until the hero stands on it (or its mission
   is complete), then counts the press in the level's progress and unblocks its path. */
void FloorButtonUpdate(Moby *moby)
{
    FloorButtonVars *vars = moby->pvars;
    u8 *counter;
    int count;
    int intensity;
    u32 grey;
    u32 alphaGreen;
    u32 blue;
    short id;
    u16 uid;
    u8 value;

    switch (moby->state) {
    case 0:
        /* Settle into the floor; start pressed if it was pressed before or its mission is done. */
        vars->phase = math_random_angle();
        id = (u16)moby->uid;
        moby->position[2] -= 0.35f;
        if (!g_level_checkpoint_l00.mobys.gone[id]) {
            count = KILL_COUNT_BYTE(id);
            if ((u16)moby->uid & 1)
                count = (count >> 4) & 7;
            else
                count &= 7;
            if (!count && !(vars->by_mission && MISSION_IS_DONE(moby->mission)))
                goto waiting;
        }
        moby->command = 2;
        moby->glow_color = 0x80208020;
        moby->state = 2;
        ClearPathTags(vars);
        return;
waiting:
        moby->state = 1;
        return;

    case 1:
        /* Pulse the glow between 32 and 128. */
        vars->phase = FastAddRotations(vars->phase, PER_SEC(DEG(360)));    /* 6 degrees a frame */
        intensity = FloatToInt((FastSin(vars->phase) * 4.0f - 3.0f) * 128.0f);
        if (intensity > 128)
            intensity = 128;
        else if (intensity < 32)
            intensity = 32;
        grey = (u32)intensity;
        alphaGreen = 0x80000000 | (grey << 8);
        blue = grey << 16;
        moby->glow_color = blue | alphaGreen | grey;

        /* Wait for the hero to stand on the button, or for its mission. */
        if (g_hero.ground_moby != moby || g_hero.air_frames) {
            if (!vars->by_mission)
                return;
            if (!MISSION_IS_DONE(moby->mission))
                return;
        }

        /* Count the press (up to 7), then unblock the path. */
        uid = (u16)moby->uid;
        if (uid & 1) {
            counter = &KILL_COUNT_BYTE(uid);
            value = *counter;
            if (((value >> 4) & 7) != 7)
                *counter = value + 0x10;
        } else {
            counter = &KILL_COUNT_BYTE(uid);
            value = *counter;
            if ((value & 7) != 7)
                *counter = value + 1;
        }
        moby->state = 2;
        moby->command = 1;
        moby->glow_color = 0x80208020;
        PlayMobySound(0, 0, moby);
        ClearPathTags(vars);
    }
}
