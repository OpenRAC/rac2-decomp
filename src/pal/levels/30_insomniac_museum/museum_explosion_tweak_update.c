#include "common.h"
#include "moby_classes.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/collision.h"

extern char *museum_tweak_menu_spawn(void *);
extern void MuseumTweakMenuAddItem(void *, void *, void *, int, int, int);
extern char g_str_tweak_scale[];
extern char g_str_tweak_moon_rocks[];
extern char g_str_tweak_silvers[];
extern char g_str_tweak_molten_rocks[];
extern char g_str_tweak_clouds[];
extern char g_str_tweak_lines[];
extern char g_str_tweak_red[];
extern char g_str_tweak_green[];
extern char g_str_tweak_blue[];
extern char g_str_tweak_distortion[];
extern char g_str_tweak_shell[];
extern char g_str_tweak_shake_camera[];
/* Spawns an explosion object at a position, aims it at the player, shakes the screen if close, then starts the particle burst (PAL version). */
char *museum_explosion_spawn_pal(void *, float, int, int, int, int, int, int, int, int, int, int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ void *menu;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 cuboid;
} MuseumExplosionTweakVars;

/* Updates a museum explosion test spot: with both buttons pressed in its zone it opens a tweak menu, and every 45 frames it spawns an explosion with the tweaked values (PAL version). */
void museum_explosion_tweak_update_pal(Moby *moby) {
    MuseumExplosionTweakVars *state = moby->pvars;
    Moby *menu;
    long buttons;
    switch (moby->state) {
    case 0:
        *(int *)&moby->position[3] = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (state->cuboid != -1 && IsPointInCuboid((char *)g_hero.motion.pos, state->cuboid)) {
            ForceClaimNotice(1, 0x1338, 1);
            buttons = ((PadDwords *)&g_pad_state)->held_pressed.l;
            buttons &= 3;
            if (buttons == 3) moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_enters_state(moby)) {
            state->menu = museum_tweak_menu_spawn(moby);
            MuseumTweakMenuAddItem(state->menu, &state->unk_04, g_str_tweak_scale, 1, 0, 1);
            MuseumTweakMenuAddItem(state->menu, &state->unk_0C, g_str_tweak_moon_rocks, 0, 0, 50);
            MuseumTweakMenuAddItem(state->menu, &state->unk_10, g_str_tweak_silvers, 0, 0, 50);
            MuseumTweakMenuAddItem(state->menu, &state->unk_14, g_str_tweak_molten_rocks, 0, 0, 50);
            MuseumTweakMenuAddItem(state->menu, &state->unk_18, g_str_tweak_clouds, 0, 0, 50);
            MuseumTweakMenuAddItem(state->menu, &state->unk_1C, g_str_tweak_lines, 0, 0, 50);
            MuseumTweakMenuAddItem(state->menu, &state->unk_20, g_str_tweak_red, 0, 0, 255);
            MuseumTweakMenuAddItem(state->menu, &state->unk_24, g_str_tweak_green, 0, 0, 255);
            MuseumTweakMenuAddItem(state->menu, &state->unk_28, g_str_tweak_blue, 0, 0, 255);
            MuseumTweakMenuAddItem(state->menu, &state->unk_30, g_str_tweak_distortion, 0, 0, 1);
            MuseumTweakMenuAddItem(state->menu, &state->unk_34, g_str_tweak_shell, 0, 0, 1);
            MuseumTweakMenuAddItem(state->menu, &state->unk_08, g_str_tweak_shake_camera, 0, 0, 1);

        }
        ForceClaimNotice(1, 0, 1);
        menu = state->menu;
        if (!menu || menu->oclass != MOBY_CLASS_MUSEUM_TWEAK_MENU || menu->state == MOBY_FREE || menu->state == MOBY_DELETED) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    if (moby->position[3] >= 45.0f) {
        int color;
        *(int *)&moby->position[3] = 0;
        color = (state->unk_28 << 16) | (state->unk_24 << 8) | state->unk_20;
        *(char **)state = museum_explosion_spawn_pal(moby->position, state->unk_04, state->unk_08, state->unk_0C, state->unk_10, state->unk_14, state->unk_18, state->unk_1C, state->unk_30, state->unk_34, state->unk_38, color);
    }
    moby->position[3] += 1.0f;
}

#include "structs/moby.h"
#include "structs/explosion.h"
extern void EmitMuseumExplosionParticles_pal(void *, void *);
extern struct Player153 {
    char pad[0x140];
    float position[4];
    char pad2[0x10];
    float shake_strength;
    int pad3;
    int shake_duration, shake_timer;
    char pad4[0x200];
    float forward[4];
} D_L30_001B9C80;

char *museum_explosion_spawn_pal(void *pos, float scale, int shake_camera, int moon_rocks, int silvers, int molten_rocks, int clouds, int lines, int has_distortion, int has_shell, int flash, int color) {
    float direction[4] __attribute__((aligned(16)));
    float normal[4] __attribute__((aligned(16)));
    float sphere[4] __attribute__((aligned(16)));
    float towardPlayer[4] __attribute__((aligned(16)));
    Moby *moby = CreateMoby(0x11E5 /* moby class 4581 */);
    ExplosionVars *state;
    if (moby) {
        state = moby->pvars;
        moby->update_dist = 255;
        moby->draw_dist = 255;
        moby->state = 0;
        qcopy(moby->position, pos);
        moby->position[3] = 1.0f;
        FastVecSub(direction, g_camera_l30.position, moby->position);
        vec_scale_to_length(direction, direction, 1.0f);
        gravity_get_up_direction(moby->position, normal, 1);
        qcopy(moby->rot_rows, direction);
        FastVecCross(moby->rot_rows[1], moby->rot_rows, normal);
        vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], 1.0f);
        FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows);
        moby->rot_rows[0][3] = moby->rot_rows[1][3] = moby->rot_rows[2][3] = 0.0f;
        state->timer = state->life = 50;
        state->double_scale = scale + scale;
        state->quadruple_scale = scale * 4.0f;
        state->moon_rocks = moon_rocks;
        state->silvers = silvers;
        state->molten_rocks = molten_rocks;
        state->clouds = clouds;
        state->lines = lines;
        state->has_shell = has_shell;
        state->has_flash = flash;
        state->has_distortion = has_distortion;
        state->extra = color;
        state->scale = scale;
        qcopy(sphere, moby->position);
        sphere[3] = scale * 3.0f;
        if (fast_bsphere_check(sphere, 128.0f) == 1) {
            state->flash_frames = 8;
            state->flash_step = 0.125f;
            if (fast_vec_dist(pos, g_camera_l30.position) < 48.0f && shake_camera) {
                g_camera_l30.shake_timer = 0;
                g_camera_l30.shake_duration = 33;
                g_camera_l30.shake_strength = 0.075f;
            }
            if (state->has_distortion) {
                FastVecSub(towardPlayer, moby->position, g_camera_l30.position);
                vec_scale_to_length(towardPlayer, towardPlayer, 1.0f);
                if ((PI / 2) - FastArcSin(FastVecDot(towardPlayer, g_camera_l30.forward)) < DEG(26))
                    state->has_distortion = 1;
                else
                    state->has_distortion = 0;
            }
        } else {
            state->flash_frames = 0;
            state->has_distortion = 0;
        }
        EmitMuseumExplosionParticles_pal(moby, normal);
    }
    return moby;
}
