#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowObjectReleaseVars {
    /* 0x00 */ u8 pad_00[0x2AC];
    /* 0x2AC */ void *unk_2AC;
} BarlowObjectReleaseVars;

/* The private data of the object, as far as this file uses it. */
typedef struct ProximityLoopVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 sound_id;
} ProximityLoopVars;

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowObjectSetVars {
    /* 0x00 */ u8 pad_00[0x2AC];
    /* 0x2AC */ void *unk_2AC;
} BarlowObjectSetVars;

extern int FastDecTimer(void *);
extern void set_moby_color(void *, int, int, int);
extern void anim_start_blended(void *, int, int, int);
extern void gfx_update_color_fade(void *, void *);
extern void gfx_add_draw_callback_first(void *);
extern void render_water_grids(void *, int);
extern char g_water_l04_grid_data[];

extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *, void *, void *);
extern void gfx_draw_tether_beam_red(void *, void *);
extern void gfx_draw_tether_beam_white(void *, void *);

typedef struct Buffer {
    float f[6];
    int z;
} Buffer;

/* func_L04_003E5298 is defined in L02_003CE9A8-g8.c. */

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
} Record2338;
extern void *memset(void *, int, int);
extern void raise_kernel_trap(void);
extern int math_random_int_range(int, int);
extern char *g_linked_record_table __attribute__((sda));

/* Draws the beam effect from the linked object's attachment point. */
void object_draw_linked_beam(char *mobyArg)
{
    Moby *moby = mobyArg;
    char *vars = moby->pvars;
    char *linked = *(char **)(vars + 0x2AC);
    Buffer start;

    if (linked != 0) {
        char *linkedVars = *(char **)(linked + 0x68);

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
void object_update_age_timer(Moby *moby)
{
    char *vars = moby->pvars;
    u16 age;

    gfx_update_color_fade(moby, vars + 0x50);
    FastDecTimer(vars + 0x2A0);
    FastDecTimer(vars + 0x2A2);
    age = moby->state_time;
    if (age <= 0xFFFE) {
        moby->state_time = age + 1;
    }
}

/* Releases the linked object and clears the link to it. */
void object_release_linked(Moby *moby)
{
    BarlowObjectReleaseVars *vars = moby->pvars;

    if (vars->unk_2AC != 0) {
        anim_start_blended(vars->unk_2AC, 9, 0, 3);
        *(int *)(*(char **)(((char *)vars->unk_2AC) + 0x68) + 0x27C) = 0;
        vars->unk_2AC = 0;
    }
}

/* Runs the shared level routine on the standard list with a count of 10. */
void group_run_shared_routine(void)
{
    render_water_grids(g_water_l04_grid_data, 10);
}

extern SoundVoices g_sound_state;
extern s32 func_00342228(void *, s32);
extern s32 func_00382FF0(s32, s32, void *);
extern s32 func_0033D168(s32, s32);
extern void func_00382AF8(s32);
extern void func_003317E8(void *);
extern f32 func_0030EFA8(void *, void *);

/* Keeps a sound playing for the object while the player is close, and stops it when the player moves away or the object ends. */
void proximity_loop_sound_update(Moby *moby)
{
    ProximityLoopVars *vars = moby->pvars;

    if (func_00342228(&g_hero.motion, *(s32 *)vars) != 0) {
        VoicePoolRow *sound = VOICE_ROW(vars->sound_id);
        if ((u8 *)sound->voice.moby != moby || sound->voice.state == VOICE_FREE) {
            vars->sound_id = func_00382FF0(0x17, 4, moby);
        }
    }
    if (func_0033D168(vars->unk_04, -1) < 7) {
        s32 soundId = vars->sound_id;
        if (soundId != -1) {
            VoicePoolRow *sound = VOICE_ROW(soundId);
            if ((u8 *)sound->voice.moby == moby && sound->voice.state != VOICE_FREE)
                func_00382AF8(soundId);
        }
        vars->sound_id = -1;
        func_003317E8(moby);
    } else {
        VoicePoolRow *sound = VOICE_ROW(vars->sound_id);
        if ((u8 *)sound->voice.moby == moby && sound->voice.state != VOICE_FREE) {
            if (func_0030EFA8(moby->position, &g_hero.motion) > 50.0f) {
                s32 soundId = vars->sound_id;
                if (soundId != -1) {
                    VoicePoolRow *sound = VOICE_ROW(soundId);
                    if ((u8 *)sound->voice.moby == moby && sound->voice.state != VOICE_FREE)
                        func_00382AF8(soundId);
                }
                vars->sound_id = -1;
            }
        }
    }
}



/* Switches the object, and its linked object if it has one, to new states. */
void object_set_linked_states(Moby *moby, int stateA, int stateB, int arg3, int arg4)
{
    BarlowObjectSetVars *vars = moby->pvars;

    if (vars->unk_2AC != 0) {
        anim_start_blended(moby, stateA, arg3, arg4);
        anim_start_blended(vars->unk_2AC, stateB, arg3, arg4);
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
    int none = -1;

    memset(values, 0, 12);
    slotIndex = 0;
    for (;;) {
        if (slotIndex != vars->current) {
            if (*(int *)slotPtr != none) {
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
        vars->position = ((Record2338 *)g_linked_record_table)[vars->slots[vars->current]].position;
    }
}

/* func_L04_003E4C00 is defined in L04_003E4C00.c. */

/* func_L04_003E5B10 is defined in L04_003E5B10.c. */

/* func_L04_003E7E68 is defined in L04_003E7E68-g32.c. */

/* func_L04_003E8010 is defined in L04_003E8010.c. */

/* func_L04_003EB8D8 is defined in L04_003EB8D8.c. */

/* func_L04_003EC140 is defined in L04_003EC140-g8.c. */

/* func_L04_003ED3D8 is defined in L04_003ED3D8.c. */

/* func_L04_003ED740 is defined in L04_003ED740.c. */





/* Defined in L04_00412AF8.c. */

/* func_L04_00422318 is defined in L04_00422318-g8.c. */
