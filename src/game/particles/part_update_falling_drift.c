/* Two particles, and parts of the pause menu: its actions, the input of its pages and its closing. */
#include "structs/particle.h"
#include "vector_math.h"

/* ---- Particles ---- */

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[4];
    f32 floor_z; /* it is gone below this */
    u8 spin_speed;
    u8 unk_15[3];
    f32 gravity; /* works from the end of the timer on */
    f32 *carry_velocity; /* added to its own */
} FallingDrift;

extern u8 *g_part_tex_falling_drift_table[];
extern float g_falling_spin_param __attribute__((sda));

/* Updates a drifting particle that falls once its timer runs out, and removes it when it sinks too low. */
void part_update_falling_drift(Particle *particle)
{
    FallingDrift *drift = (FallingDrift *)particle->data;

    if (FastDecTimer(&particle->timer)) {
        drift->velocity[2] -= drift->gravity;
    }
    FastVecAdd(particle->position, particle->position, drift->velocity);
    FastVecAdd(particle->position, particle->position, drift->carry_velocity);
    particle->spin += drift->spin_speed;
    if (particle->texture == g_part_tex_falling_drift_table[0][0]) {
        particle->size += g_falling_spin_param * 3500.0002f;
    }
    if (particle->position[2] < drift->floor_z) {
        part_kill(particle);
    }
}

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[4];
    s32 fade_frames; /* it fades out in the last ones of its life */
    u8 spin_speed;
    u8 unk_15[7];
    f32 gravity;
} SlowingFade;

extern float g_slow_fade_scale __attribute__((sda));

/* Updates a slowing particle that fades out and is removed when its timer ends. */
void part_update_slowing_fade_2(Particle *particle)
{
    SlowingFade *fade = (SlowingFade *)particle->data;
    float left;

    FastVecScale(fade->velocity, fade->velocity, g_slow_fade_scale);
    fade->velocity[2] -= fade->gravity;
    FastVecAdd(particle->position, particle->position, fade->velocity);
    if (particle->timer < fade->fade_frames) {
        left = IntToFloat(particle->timer);
        left /= IntToFloat(fade->fade_frames);
        particle->color = (FloatToInt(left * 64.0f) << 24) | 0x808080;
    } else {
        particle->color = 0x40808080;
    }
    particle->spin += fade->spin_speed;
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    }
}

/* ---- The pause menu ---- */

#define MENU_PANELS 14

typedef struct MenuScreen {
    /* 0x00 */ s32 (*update)(struct MenuScreen *screen);
    /* 0x04 */ s32 (*draw)(struct MenuScreen *screen);
    /* 0x08 */ void (*enter)(struct MenuScreen *screen, s32 arg);
    /* 0x0C */ void (*leave)(struct MenuScreen *screen, s32 arg);
} MenuScreen;

typedef struct {
    /* 0x00 */ u8 unk_00[0xEC];
    /* 0xEC */ MenuScreen *screens[MENU_PANELS];
} MenuPage;

typedef struct {
    /* 0x000 */ s32 state;
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ s32 opened_as; /* the mode it was opened with */
    /* 0x00C */ u8 unk_0C[8];
    /* 0x014 */ MenuPage *current;
    /* 0x018 */ MenuPage *next; /* the page asked for */
    /* 0x01C */ s32 close_request; /* not 0: the menu closes */
} PauseMenuHead;

/* The same block with all that this file reads of it. */
typedef struct {
    /* 0x000 */ PauseMenuHead head;
    /* 0x020 */ u8 unk_20[4];
    /* 0x024 */ s32 timer;
    /* 0x028 */ s32 saved_vram_base;
    /* 0x02C */ u8 unk_2C[0x14];
    /* 0x040 */ s32 equipped[4]; /* the choices made in the menu */
    /* 0x050 */ u8 unk_50[0xD0];
    /* 0x120 */ s32 update_count;
} PauseMenu;

typedef struct {
    u8 unk_00[0x1C4];
    /* 0x1C4 */ s32 pressed;
} PadState;

#define PAD_TRIANGLE 0x0010
#define PAD_SELECT 0x0100
#define PAD_START 0x0800

/* PauseMenuHead.close_request */
#define MENU_CLOSE 1
#define MENU_CLOSE_TRAVEL 2 /* to the planet that was chosen */

#define MENU_STATE_CLOSING 5

/* KEPT: only the head is declared, so its later fields need a cast; the object notes the declared size. */
extern PauseMenuHead g_pause_menu_state;
extern PadState g_pad_state;

extern void (*g_menu_action_callback_a)(int) __attribute__((sda));
extern void (*g_menu_action_callback_b)(int) __attribute__((sda));
extern void (*g_menu_action_callback_c)(int) __attribute__((sda));
extern char g_menu_request_screen_data[];
extern int menu_send_request(int request, char *screen);

/* Runs the action for a menu mode, such as calling a stored handler. Returns whether there was one. */
int menu_handle_mode_action(int mode)
{
    int result = 0;

    switch (mode) {
    case 0:
        result = 1;
        break;
    case 1:
        if (g_menu_action_callback_a) {
            g_menu_action_callback_a(0);
        }
        result = 1;
        break;
    case 2:
        if (g_menu_action_callback_b) {
            g_menu_action_callback_b(0);
        }
        result = 1;
        break;
    case 3:
        result = menu_send_request(3, g_menu_request_screen_data);
        break;
    case 4:
        if (g_menu_action_callback_c) {
            g_menu_action_callback_c(0);
        }
        result = 1;
        break;
    }
    return result;
}

extern MenuPage g_menu_page_pause[];
extern MenuPage g_pause_page_d[];
extern MenuPage g_pause_page_c[];
extern MenuPage g_pause_page_b[];
extern MenuPage g_pause_page_a[];
extern MenuPage g_menu_page_source_alt[];
extern volatile int g_pause_menu_busy_flag __attribute__((sda));
extern int (*g_menu_page_input_handlers[])(int pressed);
extern void menu_start_notice_if_unpaused(void);
extern int resident_mission_screen_place_parts(int arg);
extern int DrawMapScreen(int arg);
extern int resident_list_screen_layout(int pressed);

/* Checks the current menu page and reacts to button presses on it. */
int menu_update_page_input(void)
{
    int result = 0;

    if (g_pause_menu_state.current == g_menu_page_pause) {
        if (g_pad_state.pressed & (PAD_START | PAD_SELECT | PAD_TRIANGLE)) {
            g_pause_menu_state.close_request = (g_pause_menu_state.opened_as == 4) ? MENU_CLOSE_TRAVEL : MENU_CLOSE;
            result = 1;
        } else if (g_menu_page_input_handlers[0](g_pad_state.pressed) >= 0) {
            result = 1;
        }
    } else if (g_pause_menu_state.current == g_pause_page_d) {
        menu_start_notice_if_unpaused();
    } else if ((g_pause_menu_state.current == g_pause_page_c) && !g_pause_menu_busy_flag) {
        resident_mission_screen_place_parts(0);
    } else if ((g_pause_menu_state.current == g_pause_page_b) && !g_pause_menu_busy_flag) {
        if (DrawMapScreen(0)) {
            g_pause_menu_state.close_request = (g_pause_menu_state.opened_as == 4) ? MENU_CLOSE_TRAVEL : MENU_CLOSE;
        }
        resident_list_screen_layout(g_pad_state.pressed);
        result = g_pause_menu_state.next != g_pause_page_c;
    } else if (((g_pause_menu_state.current == g_pause_page_a) && !g_pause_menu_busy_flag) ||
               ((g_pause_menu_state.current == g_menu_page_source_alt) && !g_pause_menu_busy_flag)) {
        /* KEPT: nothing is done for these two pages, but the tests are there. */
    }
    return result;
}

typedef struct {
    u8 unk_00[0x22C8];
    /* 0x22C8 */ s32 equip_requests[1]; /* 4 of them: what the hero takes after the menu */
} HeroState;

#define EQUIP_NOTHING 0x77

typedef struct {
    u8 unk_00[0x10];
    /* 0x10 */ u32 flags;
} CollisionHit;

typedef struct {
    u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14[8];
    /* 0x34 */ s32 unk_34[16];
    /* 0x74 */ s32 bank_bases[8]; /* where each bank is, 0: not loaded */
} HudBankTable;

extern HeroState g_hero_state;
extern CollisionHit g_collision_hit[];
extern int g_menu_choice_table[] __attribute__((sda)); /* what the hero had before the menu */
extern HudBankTable *g_hud_group_size_table;
extern int g_vram_frame_base __attribute__((sda));
extern void gfx_wait_for_dma_status_bits(int bits);
extern void gfx_reset_packet_buffer(void);
extern void Hud_SendResidentBank(int bank, int base, int immediate);
extern void hud_unlink_bank_group(int bank);
extern void level_forward_value_b(int value);
extern void level_forward_value(int value);
extern void SubmitBufferedDmaChain(void);

/* Closes the menu after a short wait and saves any changed choices. */
void menu_close_and_save_choices(void)
{
    int i, j;

    if (((PauseMenu *)&g_pause_menu_state)->update_count < 10) {
        return;
    }
    gfx_wait_for_dma_status_bits(1);
    gfx_reset_packet_buffer();
    if (g_pause_menu_state.current) {
        for (i = 0; i < MENU_PANELS; i++) {
            MenuScreen *screen = g_pause_menu_state.current->screens[i];

            if (screen && screen->leave) {
                screen->leave(screen, 0);
            }
        }
        g_pause_menu_state.current = 0;
    }
    for (j = 0; j < 4; j++) {
        int before = g_menu_choice_table[j];
        int selected = ((PauseMenu *)&g_pause_menu_state)->equipped[j];

        if (before != selected) {
            g_hero_state.equip_requests[j] = selected ? selected : EQUIP_NOTHING;
        }
    }
    g_vram_frame_base = ((PauseMenu *)&g_pause_menu_state)->saved_vram_base;
    /* The menu had used the memory of the HUD's pictures (assumed). */
    Hud_SendResidentBank(0, g_hud_group_size_table->bank_bases[0], 0);
    hud_unlink_bank_group(2);
    if (g_hud_group_size_table->bank_bases[3]) {
        hud_unlink_bank_group(3);
    }
    if (g_hud_group_size_table->bank_bases[4]) {
        hud_unlink_bank_group(4);
    }
    level_forward_value_b(360);
    level_forward_value(180);
    g_pause_menu_state.state = MENU_STATE_CLOSING;
    g_pause_menu_state.unk_04 = 0;
    ((PauseMenu *)&g_pause_menu_state)->timer = 2;
    g_collision_hit->flags &= 0x7FFFFFFF;
    SubmitBufferedDmaChain();
    gfx_wait_for_dma_status_bits(1);
}
