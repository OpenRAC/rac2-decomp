#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "game/audio.h"
#include "vector_math.h"
#include "structs/checkpoint.h"

#include "structs/hero.h"
#include "structs/moby.h"
typedef struct {
    int path;                    
    float tag;                   
    int byMission;               
    float phase;                 
} ButtonVars;
typedef union {
    int count;
    struct {
        float position[3];
        float tag;               
    } point;
} PathSlot;
extern u8 g_moby_nibble_table[];
extern u8 g_moby_group_flags[][16];
extern CheckpointState g_level_l00_checkpoint;
extern int g_current_map_index __attribute__((sda));
extern LevelPath *g_paths_l00[];
/* Clears the tag of each point of the button's path that carries the button's tag. */
static __inline__ void ClearPathTags(ButtonVars *vars)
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
void FloorButtonUpdate_pal(Moby *moby)
{
    ButtonVars *vars = moby->pvars;
    u8 *counter;
    int count;
    int intensity;
    u32 grey;
    u32 alpha_green;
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
        if (!g_level_l00_checkpoint.mobys.gone[id]) {
            count = g_moby_nibble_table[(id >> 1) + g_current_map_index * 0x400];
            if ((u16)moby->uid & 1)
                count = (count >> 4) & 7;
            else
                count &= 7;
            if (!count && !(vars->byMission && (g_moby_group_flags[g_current_map_index][moby->mission] & 0x80)))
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
        vars->phase = FastAddRotations(vars->phase, PAL_SPEED(PER_SEC(DEG(360))));    /* 6 degrees a frame */
        intensity = FloatToInt((FastSin(vars->phase) * 4.0f - 3.0f) * 128.0f);
        if (intensity > 128)
            intensity = 128;
        else if (intensity < 32)
            intensity = 32;
        grey = (u32)intensity;
        alpha_green = 0x80000000 | (grey << 8);
        blue = grey << 16;
        moby->glow_color = blue | alpha_green | grey;

        /* Wait for the hero to stand on the button, or for its mission. */
        if (g_hero.ground_moby != moby || g_hero.air_frames) {
            if (!vars->byMission)
                return;
            if (!(g_moby_group_flags[g_current_map_index][moby->mission] & 0x80))
                return;
        }

        /* Count the press (up to 7), then unblock the path. */
        uid = (u16)moby->uid;
        if (uid & 1) {
            counter = &g_moby_nibble_table[((short)uid >> 1) + g_current_map_index * 0x400];
            value = *counter;
            if (((value >> 4) & 7) != 7)
                *counter = value + 0x10;
        } else {
            counter = &g_moby_nibble_table[((short)uid >> 1) + g_current_map_index * 0x400];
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
