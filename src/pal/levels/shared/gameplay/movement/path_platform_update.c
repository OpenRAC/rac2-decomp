#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PathPlatformVars {
    /* 0x00 */ u8 pad_00[0x88];
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ u8 pad_8C[0x50];
    /* 0xDC */ s32 unk_DC;
    /* 0xE0 */ s32 path;
    /* 0xE4 */ f32 unk_E4;
    /* 0xE8 */ f32 unk_E8;
    /* 0xEC */ f32 unk_EC;
} PathPlatformVars;

extern void pushable_moby_update_pal(void *, void *, int, float, float, float);
extern float IntToFloat(int);
extern int PulseColor(int, int, float);
extern void FastVecSub(void *, void *, void *);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern int g_current_map_index;
extern unsigned short g_path_platform_id NOT_SDA;
extern int g_oozla_intro_stage __attribute__((sda));
extern int g_platform_pulse_color_a __attribute__((sda));
extern int g_platform_pulse_color_b;

/* Moves a path-following moby along its route and carries anything riding on it (PAL: 50 Hz pulse). */
void path_platform_update_pal(Moby *moby) {
    float pos[4], rot[4], delta[4];
    PathPlatformVars *vars = moby->pvars;
    qcopy_nc(pos, moby->position);
    qcopy_nc(rot, moby->rot);
    switch ((unsigned char)moby->state) {
    case 0:
    moby->flags |= MOBY_IS_TARGET;
    vars->unk_DC |= 1;
    moby->state = 1;
    if (moby->oclass == 0xE2A /* moby class 3626 */) vars->unk_88 = 12.0f;
    break;
    case 1: {
    float scale = moby->scale/ moby->pclass->scale;
    pushable_moby_update_pal(moby, (char *)vars + 0x50, vars->path, vars->unk_EC*scale, vars->unk_E4*scale, vars->unk_E8*scale);
    if (g_hero.lock_moby == moby && g_current_map_index == 2) g_path_platform_id = 0xFFFF;
    break;
    }
    }
    if ((unsigned char)moby->in_view) {
    float angle = IntToFloat(g_oozla_intro_stage%50);
    angle = angle*6.2831854820251465f/IntToFloat(50)-3.1415927410125732f;
    moby->glow_color = PulseColor(g_platform_pulse_color_a, g_platform_pulse_color_b, angle);
    }
    FastVecSub(delta, moby->position, pos);
    mat_combine_and_store((char *)vars + 0xA0, delta, rot, moby->rot);
}
