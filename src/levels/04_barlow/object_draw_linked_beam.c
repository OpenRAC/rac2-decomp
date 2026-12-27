#include "common.h"
#include "structs/cuboid.h"
#include "pvars/barlow_creature.h"
#include "pvars/proximity_loop.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/moby.h"

extern char g_water_grid_data_l04[];

extern void gfx_draw_tether_beam_red(void *, void *);
extern void gfx_draw_tether_beam_white(void *, void *);

typedef struct ObjectLinkedBeamBuffer {
    float f[6];
    int z;
} ObjectLinkedBeamBuffer;

typedef struct {
    char pad[0x280];
    VecQuad position;
    char pad290[0x60];
    int slots[4];
    char pad300[6];
    unsigned char current;
} Private2338;
typedef struct {
    char pad[0x30];
    VecQuad position;
    char pad40[0x40];
} RandomOtherLiveRecord;
extern Cuboid *g_cuboids_l04 __attribute__((sda));

/* Draws the beam effect from the linked object's attachment point. */
void object_draw_linked_beam(char *mobyArg)
{
    Moby *moby = mobyArg;
    BarlowCreatureVars *vars = moby->pvars;
    Moby *linked = vars->target_moby;
    ObjectLinkedBeamBuffer start;

    if (linked != 0) {
        char *linkedVars = linked->pvars;

        moby_transform_joint_to_world(*(char **)(linkedVars + 0x288), 0, &start);
        start.f[4] = FastCos(moby->rot[2]) * 0.1f;
        start.f[5] = FastSin(moby->rot[2]) * 0.1f;
        start.z = 0;
        FastVecAdd(&start, &start, start.f + 4);
        start.f[2] = start.f[2] - 0.05f;
        gfx_draw_tether_beam_red(moby, &start);
        gfx_draw_tether_beam_white(moby, &start);
    }
}

/* Does the per-frame upkeep of the object and counts up its age, stopping at the maximum. */
void barlow_creature_tick_timers(Moby *moby)
{
    BarlowCreatureVars *vars = moby->pvars;
    u16 age;

    gfx_update_color_fade(moby, &vars->fade);
    FastDecTimer(&vars->attack_delay);
    FastDecTimer(&vars->timer_2A2);
    age = moby->state_time;
    if (age <= 0xFFFE) {
        moby->state_time = age + 1;
    }
}

/* Releases the linked object and clears the link to it. */
void barlow_creature_release_target(Moby *moby)
{
    BarlowCreatureVars *vars = moby->pvars;

    if (vars->target_moby != 0) {
        anim_start_blended(vars->target_moby, 9, 0, 3);
        *(int *)(vars->target_moby->pvars + 0x27C) = 0;
        vars->target_moby = 0;
    }
}

/* Runs the shared level routine on the standard list with a count of 10. */
void group_run_shared_routine(void)
{
    render_water_grids(g_water_grid_data_l04, 10);
}


/* Keeps a sound playing for the object while the player is close, and stops it when the player moves away or the object ends. */
void proximity_loop_sound_update(Moby *moby)
{
    ProximityLoopVars *vars = moby->pvars;

    if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid) != 0) {
        VoicePoolRow *sound = VOICE_ROW(vars->sound_id);
        if ((u8 *)sound->voice.moby != moby || sound->voice.state == VOICE_FREE) {
            vars->sound_id = snd_start_in_slot(0x17, 4, moby);
        }
    }
    if (moby_count_group_not_in_state(vars->sound, -1) < 7) {
        s32 soundId = vars->sound_id;
        if (soundId != -1) {
            VoicePoolRow *sound = VOICE_ROW(soundId);
            if ((u8 *)sound->voice.moby == moby && sound->voice.state != VOICE_FREE)
                snd_stop_voice(soundId);
        }
        vars->sound_id = -1;
        DeleteMoby(moby);
    } else {
        VoicePoolRow *sound = VOICE_ROW(vars->sound_id);
        if ((u8 *)sound->voice.moby == moby && sound->voice.state != VOICE_FREE) {
            if (vec_distance_xy(moby->position, g_hero.motion.pos) > 50.0f) {
                s32 soundId = vars->sound_id;
                if (soundId != -1) {
                    VoicePoolRow *sound = VOICE_ROW(soundId);
                    if ((u8 *)sound->voice.moby == moby && sound->voice.state != VOICE_FREE)
                        snd_stop_voice(soundId);
                }
                vars->sound_id = -1;
            }
        }
    }
}

/* Switches the object, and its linked object if it has one, to new states. */
void barlow_creature_start_paired_anims(Moby *moby, int stateA, int stateB, int arg3, int arg4)
{
    BarlowCreatureVars *vars = moby->pvars;

    if (vars->target_moby != 0) {
        anim_start_blended(moby, stateA, arg3, arg4);
        anim_start_blended(vars->target_moby, stateB, arg3, arg4);
    } else if (moby->next_seq != stateA) {
        anim_start_blended(moby, stateA, arg3, arg4);
    }
}

/* Picks a random other slot that is in use and moves the object to that slot's position. */
void SelectRandomOtherLiveSlot(Moby *moby)
{
    Private2338 *vars = moby->pvars;
    int values[3];
    int slotIndex;
    int count = 0;
    int *slotPtr = vars->slots;

    memset(values, 0, 12);
    slotIndex = 0;
    for (;;) {
        if (slotIndex != vars->current) {
            if (slotPtr[0] != -1) {
                count++;
                if (count < 4)
                    values[count - 1] = slotIndex;
                else
                    raise_kernel_trap();
            }
        }
        slotIndex++;
        if (slotIndex >= 4)
            break;
        slotPtr++;
    }
    if (count != 0) {
        int pick = math_random_int_range(0, count - 1);
        vars->current = (unsigned char)values[pick];
        vars->position = ((RandomOtherLiveRecord *)g_cuboids_l04)[vars->slots[vars->current]].position;
    }
}
