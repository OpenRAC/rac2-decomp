#include "common.h"
#include "enums/text_id.h"
#include "structs/gs.h"
#include "moby_classes.h"
#include "structs/gs_packet.h"
#include "structs/particle.h"
#include "structs/explosion.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/museum.h"
#include "vector_math.h"
#include "pvars/museum_explosion_tester.h"
#include "pvars/museum_particle_tester.h"
#include "pvars/museum_tweak_menu.h"
#include "pvars/museum_effect.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/particles.h"
#include "game/system.h"
#include "game/ui.h"

extern int g_cinematic_phase_flag_l30 __attribute__((sda));
extern unsigned char g_tweak_item_types[];
extern void *g_tweak_item_ptrs[];
extern int g_tweak_item_ranges[][2];
extern void museum_tweak_menu_draw(char *);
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
char *museum_explosion_spawn(void *, float, int, int, int, int, int, int, int, int, int, int);
extern unsigned char *g_particle_texture_table_l30[];
extern char g_str_effect_velocity_x[];
extern char g_str_effect_velocity_y[];
extern char g_str_effect_velocity_z[];
extern char g_str_effect_lifespan[];
extern char g_str_effect_color_red[];
extern char g_str_effect_color_green[];
extern char g_str_effect_color_blue[];
extern char g_str_effect_rotation_speed[];
extern char g_str_effect_start_alpha[];
extern char g_str_effect_end_alpha[];
extern char g_str_effect_start_scale[];
extern char g_str_effect_end_scale[];
extern char g_str_effect_gravity[];
extern char g_str_effect_texture_1[];
extern char g_str_effect_texture_2[];
extern char g_str_effect_min_spawn_time[];
extern char g_str_effect_max_spawn_time[];
typedef struct { char pad[0x4c]; short minimum, maximum; } MuseumParticleBounds;

extern DisplayBuffers g_screen_adjust_offsets;

/* Restores a saved setting and removes the helper object this object created. */
void museum_effect_object_release(Moby *moby) {
    MuseumEffectVars *vars = moby->pvars;

    cam_set_mode_state(3);
    g_hero.pending_item[0] = vars->saved;
    DeleteMoby(vars->holder);
}

/* Updates the tuning menu: draws it, moves the cursor, and changes the chosen value with left and right. */
void museum_tweak_menu_update(Moby *moby) {
    MuseumTweakMenuVars *vars = moby->pvars;
    int step = 0;
    g_cinematic_phase_flag_l30 = 1;
    g_hero.move_lock_timer = 5;
    gfx_add_draw_callback_first(museum_tweak_menu_draw, moby);
    if (((unsigned long long)((PadDwords *)&g_pad_state)->held_pressed.l) & PAD_IN_PRESSED(PAD_TRIANGLE | PAD_SQUARE)) {
        DeleteMoby(moby);
        return;
    }
    if (g_pad_state.pressed & PAD_DOWN) {
        math_step_int_toward_target(vars, vars->row_count - 1, 1);
        if (vars->first_row < vars->selected_row - 15) vars->first_row++;
    } else if (g_pad_state.pressed & PAD_UP) {
        math_step_int_toward_target(vars, 0, 1);
        if (vars->selected_row < vars->first_row) vars->first_row--;
    } else if (g_pad_state.held & PAD_RIGHT) {
        step = (g_pad_state.held & (PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1)) ? 5 : 1;
    } else if (g_pad_state.held & PAD_LEFT) {
        step = (g_pad_state.held & (PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1)) ? -5 : -1;
    }
    if (step && moby->state_time >= 5) {
        moby->state_time = 0;
        switch (g_tweak_item_types[vars->selected_row]) {
        case 0: {
            int value = *(int *)g_tweak_item_ptrs[vars->selected_row];
            value += step;
            if (value > g_tweak_item_ranges[vars->selected_row][1]) value = g_tweak_item_ranges[vars->selected_row][1];
            else if (value < g_tweak_item_ranges[vars->selected_row][0]) value = g_tweak_item_ranges[vars->selected_row][0];
            *(int *)g_tweak_item_ptrs[vars->selected_row] = value;
            break;
        }
        case 1: {
            float value = *(float *)g_tweak_item_ptrs[vars->selected_row] + step * 0.01f;
            if (value > g_tweak_item_ranges[vars->selected_row][1]) value = g_tweak_item_ranges[vars->selected_row][1];
            else if (value < g_tweak_item_ranges[vars->selected_row][0]) value = g_tweak_item_ranges[vars->selected_row][0];
            *(float *)g_tweak_item_ptrs[vars->selected_row] = value;
            break;
        }
        case 2: {
            unsigned char value = *(unsigned char *)g_tweak_item_ptrs[vars->selected_row];
            value += step;
            if (value > g_tweak_item_ranges[vars->selected_row][1]) value = g_tweak_item_ranges[vars->selected_row][1];
            else if (value < g_tweak_item_ranges[vars->selected_row][0]) value = g_tweak_item_ranges[vars->selected_row][0];
            *(unsigned char *)g_tweak_item_ptrs[vars->selected_row] = value;
            break;
        }
        case 3: {
            short value = *(short *)g_tweak_item_ptrs[vars->selected_row];
            value += step;
            if (value > g_tweak_item_ranges[vars->selected_row][1]) value = g_tweak_item_ranges[vars->selected_row][1];
            else if (value < g_tweak_item_ranges[vars->selected_row][0]) value = g_tweak_item_ranges[vars->selected_row][0];
            *(short *)g_tweak_item_ptrs[vars->selected_row] = value;
            break;
        }
        }
    }
    moby->state_time++;
}

/* Updates the explosion tester: opens the tuning menu on a button press and spawns a test explosion every 45 frames. */
void UpdateMuseumExplosionTester(Moby *moby) {
    MuseumExplosionTesterVars *vars = moby->pvars;
    Moby *menu;
    long buttons;
    switch (moby->state) {
    case 0:
        moby->position[3] = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vars->cuboid_index != -1 && IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
            ForceClaimNotice(1, TEXT_MAKE_YOUR_OWN_EFFECT, 1);
            buttons = ((PadDwords *)&g_pad_state)->held_pressed.l;
            buttons &= 3;
            if (buttons == 3) moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_enters_state(moby)) {
            *(char **)(&vars->menu) = museum_tweak_menu_spawn(moby);
            MuseumTweakMenuAddItem(*(void **)(&vars->menu), &vars->scale, g_str_tweak_scale, 1, 0, 1);
            MuseumTweakMenuAddItem(*(void **)(&vars->menu), &vars->moon_rocks, g_str_tweak_moon_rocks, 0, 0, 50);
            MuseumTweakMenuAddItem(*(void **)(&vars->menu), &vars->silvers, g_str_tweak_silvers, 0, 0, 50);
            MuseumTweakMenuAddItem(*(void **)(&vars->menu), &vars->molten_rocks, g_str_tweak_molten_rocks, 0, 0, 50);
            MuseumTweakMenuAddItem(*(void **)(&vars->menu), &vars->clouds, g_str_tweak_clouds, 0, 0, 50);
            MuseumTweakMenuAddItem(*(void **)(&vars->menu), &vars->lines, g_str_tweak_lines, 0, 0, 50);
            MuseumTweakMenuAddItem(*(void **)(&vars->menu), &vars->red, g_str_tweak_red, 0, 0, 255);
            MuseumTweakMenuAddItem(*(void **)(&vars->menu), &vars->green, g_str_tweak_green, 0, 0, 255);
            MuseumTweakMenuAddItem(*(void **)(&vars->menu), &vars->blue, g_str_tweak_blue, 0, 0, 255);
            MuseumTweakMenuAddItem(*(void **)(&vars->menu), &vars->has_distortion, g_str_tweak_distortion, 0, 0, 1);
            MuseumTweakMenuAddItem(*(void **)(&vars->menu), &vars->has_shell, g_str_tweak_shell, 0, 0, 1);
            MuseumTweakMenuAddItem(*(void **)(&vars->menu), &vars->shake_camera, g_str_tweak_shake_camera, 0, 0, 1);

        }
        ForceClaimNotice(1, 0, 1);
        menu = *(char **)(&vars->menu);
        if (!menu || menu->oclass != MOBY_CLASS_MUSEUM_TWEAK_MENU || menu->state == MOBY_FREE || menu->state == MOBY_DELETED) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    if (moby->position[3] >= 45.0f) {
        int color;
        moby->position[3] = 0;
        color = (vars->blue << 16) | (vars->green << 8) | vars->red;
        vars->explosion = museum_explosion_spawn(moby->position, vars->scale, vars->shake_camera, vars->moon_rocks, vars->silvers, vars->molten_rocks, vars->clouds, vars->lines, vars->has_distortion, vars->has_shell, vars->unk_38, color);
    }
    moby->position[3] += 1.0f;
}

/* Creates a helper effect object linked to this one and stores it in this object's variables. */
void museum_effect_object_spawn(Moby *moby) {
    MuseumEffectVars *vars = moby->pvars;
    Moby *spawned;

    spawned = CreateMoby(MOBY_CLASS_INFILTRATOR_BALL);
    if (spawned == 0) return;
    moby_init_child_from_parent(spawned, moby);
    euler_rotation_basis(spawned->rot_rows, spawned->rot);
    spawned->flags |= MOBY_OWN_MATRIX;
    vars->holder = spawned;
}

/* Updates the particle tester: opens the tuning menu on a button press and emits a test particle at random intervals. */
void UpdateMuseumParticleTester(Moby *moby) {
    MuseumParticleTesterVars *vars = moby->pvars;
    MuseumParticleBounds *bounds = (MuseumParticleBounds *)vars;
    Particle *particle;

    switch ((unsigned char)(s8)moby->state) {
    case 0:
        if (bounds->maximum < 0) bounds->maximum = 0;
        if (bounds->minimum > bounds->maximum) bounds->minimum = bounds->maximum;
        else if (bounds->minimum < 0) bounds->minimum = 0;
        vars->spawn_timer = math_random_int_range(bounds->minimum, bounds->maximum);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vars->cuboid_index != -1 && IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
            ForceClaimNotice(1, TEXT_MAKE_YOUR_OWN_EFFECT, 1);
            if ((((PadDwords *)&g_pad_state)->held_pressed.l & (PAD_L2 | PAD_R2)) == 3) moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_enters_state(moby)) {
            vars->child = museum_tweak_menu_spawn(moby);
            MuseumTweakMenuAddItem(vars->child, &vars->velocity_x, g_str_effect_velocity_x, 1, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->velocity_y, g_str_effect_velocity_y, 1, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->velocity_z, g_str_effect_velocity_z, 1, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->lifespan, g_str_effect_lifespan, 0, 1, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->red, g_str_effect_color_red, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, &vars->green, g_str_effect_color_green, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, &vars->blue, g_str_effect_color_blue, 0, 0, 255);
            MuseumTweakMenuAddItem(vars->child, &vars->rotation_speed, g_str_effect_rotation_speed, 0, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->start_alpha, g_str_effect_start_alpha, 0, 0, 127);
            MuseumTweakMenuAddItem(vars->child, &vars->end_alpha, g_str_effect_end_alpha, 0, 0, 127);
            MuseumTweakMenuAddItem(vars->child, &vars->start_scale, g_str_effect_start_scale, 1, 0, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->end_scale, g_str_effect_end_scale, 1, 0, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->gravity, g_str_effect_gravity, 1, -1000, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->texture_set, g_str_effect_texture_1, 0, 0, 103);
            MuseumTweakMenuAddItem(vars->child, &vars->texture_index, g_str_effect_texture_2, 0, 0, 20);
            MuseumTweakMenuAddItem(vars->child, &vars->min_spawn_time, g_str_effect_min_spawn_time, 3, 0, 1000);
            MuseumTweakMenuAddItem(vars->child, &vars->max_spawn_time, g_str_effect_max_spawn_time, 3, 0, 1000);
        }
        ForceClaimNotice(1, 0, 1);
        if (vars->child == 0
            || vars->child->oclass != MOBY_CLASS_MUSEUM_TWEAK_MENU
            || (unsigned char)(((char *)vars->child))[0x20] == 0xFE
            || (unsigned char)(((char *)vars->child))[0x20] == 0xFD) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }

    if (vars->spawn_timer-- == 0.0f) {
        if (bounds->minimum > bounds->maximum) bounds->minimum = bounds->maximum;
        else if (bounds->minimum < 0) bounds->minimum = 0;
        vars->spawn_timer = math_random_int_range(bounds->minimum, bounds->maximum);
        particle = part_spawn_gravity_fade(moby->position, vars, vars->lifespan,
                                 (vars->blue << 16) | (vars->green << 8) | vars->red,
                                 vars->rotation_speed, vars->start_alpha, vars->end_alpha,
                                 vars->start_scale * 210000.0f, vars->end_scale * 210000.0f,
                                 vars->gravity, vars->position_w);
        if (particle) {
            particle->draw_range = 0xFF;
            particle->texture = g_particle_texture_table_l30[vars->texture_set][vars->texture_index];
        }
    }
}

/* Draws a screen flash and fades a light near the end of a countdown. */
void museum_draw_countdown_effect(Moby *moby) {
    MuseumVars *vars = moby->pvars;
    if (vars->fade_end - *(short *)vars < 2 && vars->is_fading) {
        if (vars->has_glow) {
            VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD);
            gfx_draw_colored_rectangle(0, g_screen_adjust_offsets.display_height, 0, g_screen_adjust_offsets.display_width, (unsigned long)(int)0x80808080);
        }
    }
    if (vars->has_light) {
        if (vars->fade_end - *(short *)vars < 10) {
            float blend = (vars->fade_end - *(short *)vars) * 0.1f;
            gfx_draw_jittered_billboard_quad_l05(moby->position, 0x3C, vars->start_size + (vars->end_size - vars->start_size) * blend, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if ((unsigned short)(*(unsigned short *)vars - 0x2E) < 4) {
            float blend = (*(short *)vars - 0x2D) * 0.1f;
            gfx_draw_jittered_billboard_quad_l05(moby->position, 0x3C, vars->start_size + (vars->end_size - vars->start_size) * blend, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
}

/* Runs the next step once the first check passes, otherwise removes this object. */
void museum_run_follow_up_step(Moby *moby) {
    ExplosionVars *vars = moby->pvars;

    if (FastDecTimer(vars) == 0) {
        FastDecTimer(&vars->flash_frames);
        gfx_queue_draw_callback(screen_flash_and_glow_draw, moby);
    } else {
        DeleteMoby(moby);
    }
}
