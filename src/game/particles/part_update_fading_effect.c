/* A particle with three phases, one step of a talk with a moby, and the reading of a controller. */
/* KEPT: built with -G8, so that the game time and the idle flag are reached with one lui/lw or lui/sw macro. */
#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"

/* ---- Particle ---- */

/* The type's own data, at Particle.data. */
typedef struct {
    s32 velocity_start; /* packed in bytes (vec_decode_byte_color) */
    s32 velocity_end; /* of the last phase */
    s32 color_start;
    s32 color_end;
    s16 in_frames; /* length of the first phase, 0 when it is over */
    s16 mid_frames; /* the same for the second one */
    s16 out_frames;
    s16 size_start; /* in thousands */
    s16 size_end;
} ThreePhase;

extern int g_game_time;
/* EE timer 0. KEPT: an array, so that its address comes from a lui/sw pair. */
extern int g_ee_timer_registers[];

extern void vec_decode_byte_color(void *out, void *packed);
extern void lerp_vector(void *out, void *from, void *to, float amount);

/* Updates one animated effect each frame: moves it, and blends its color and size through its fade-in, hold and
   fade-out phases. */
void part_update_fading_effect(Particle *particle)
{
    ThreePhase *phases = (ThreePhase *)particle->data;
    f32 velocity[4], start_velocity[4], end_velocity[4];
    float left;

    if (g_game_time & 1) {
        particle->spin++;
    }
    if (phases->in_frames != 0) {
        g_ee_timer_registers[0] = 0;
        vec_decode_byte_color(velocity, &phases->velocity_start);
        FastVecAdd(particle->position, particle->position, velocity);
        left = IntToFloat(particle->timer) / IntToFloat(phases->in_frames);
        particle->color = FastTweenColor(phases->color_start & PARTICLE_RGB, phases->color_start, 1.0f - left);
        particle->size = (float)(phases->size_start * 1000);
        if (FastDecTimer(&particle->timer)) {
            phases->in_frames = 0;
            particle->timer = phases->mid_frames;
        }
    } else if (phases->mid_frames != 0) {
        vec_decode_byte_color(start_velocity, &phases->velocity_start);
        vec_decode_byte_color(end_velocity, &phases->velocity_end);
        left = IntToFloat(particle->timer) / IntToFloat(phases->mid_frames);
        lerp_vector(velocity, end_velocity, start_velocity, left);
        FastVecAdd(particle->position, particle->position, velocity);
        particle->size = ((float)(phases->size_start - phases->size_end) * left + (float)phases->size_end) * 1000.0f;
        particle->color = FastTweenColor(phases->color_end, phases->color_start, left);
        if (FastDecTimer(&particle->timer)) {
            phases->mid_frames = 0;
            particle->timer = phases->out_frames;
        }
    } else {
        vec_decode_byte_color(velocity, &phases->velocity_end);
        FastVecAdd(particle->position, particle->position, velocity);
        particle->color = FastTweenColor(phases->color_end & PARTICLE_RGB, phases->color_end,
                                         IntToFloat(particle->timer) / IntToFloat(phases->out_frames));
        particle->size = (float)(phases->size_end * 1000);
        if (FastDecTimer(&particle->timer)) {
            part_kill(particle);
        }
    }
}

/* ---- Talks with mobys ---- */

/* DialogStep.need: what the hero must have */
enum DialogNeed {
    DIALOG_NEEDS_NOTHING = 0,
    DIALOG_NEEDS_PRICE = 1, /* of a weapon or gadget, in bolts */
    DIALOG_NEEDS_ITEM = 2,
    DIALOG_NEEDS_ITEM_LOCKED = 3, /* has it, but its help is not unlocked */
    DIALOG_NEEDS_SAVED_ITEMS = 5, /* so many platinum bolts (assumed) */
    DIALOG_NEEDS_SECOND_PRICE = 6, /* second_price in bolts, and 4 platinum bolts (assumed) */
    DIALOG_NEEDS_ORBS = 7
};

/* DialogStep.flags */
#define DIALOG_STARTS_ITSELF 1
#define DIALOG_PLAYS_NEXT_SCENE 4 /* when this step is over, the scene of the next one starts */

/* DialogStep.scene: it is a movie */
#define DIALOG_SCENE_IS_MOVIE 0x4000

/* One step of what a moby says to the hero. */
typedef struct {
    /* 0x00 */ s32 text; /* 0: none */
    /* 0x04 */ u16 scene;
    /* 0x06 */ s16 after; /* the step after this one */
    /* 0x08 */ s16 need; /* enum DialogNeed */
    /* 0x0A */ s16 need_item; /* the item or number it is about */
    /* 0x0C */ s16 if_met; /* the step to go to when the hero has it */
    /* 0x0E */ s16 if_not;
    /* 0x10 */ u16 flags; /* DIALOG_* */
    /* 0x12 */ u8 unk_12[10];
} DialogStep;

/* How far the talk with a moby is. */
typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 last_step;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ u8 starts_itself;
    /* 0x09 */ u8 unk_09[0x2D];
    /* 0x36 */ s16 step; /* -1: nothing more to say */
    /* 0x38 */ s32 step_since; /* the frame when the step began */
    /* 0x3C */ DialogStep *steps;
} DialogState;

/* The talk that started a scene, and the text on the screen. */
typedef struct {
    s32 unk_00;
    Moby *moby;
    DialogState *dialog;
    s32 unk_0C;
    s32 text;
} DialogTalk;

typedef struct {
    char *text[6]; /* what each language puts between the thousands and the rest */
} Separators;

typedef struct {
    /* 0x00 */ u8 unk_00[0x80];
    /* 0x80 */ s32 price; /* in bolts */
    /* 0x84 */ u8 unk_84[0x10];
    /* 0x94 */ u16 second_price; /* in bolts, shown in the text of DIALOG_NEEDS_SECOND_PRICE */
    /* 0x96 */ u8 unk_96[0x4A];
} WeaponRecord;

/* The formatted text is made in the scratchpad. */
#define SCRATCHPAD_TEXT ((char *)0x70000000)

extern DialogTalk g_dialogue_talk_state MACRO_ADDR;
extern int g_dialogue_hud_key __attribute__((sda)); /* -1: no text on the screen */
extern Separators g_price_separators;
extern char g_str_price_format[];
extern char g_str_dialogue_marker[];
extern int g_player_bolts;
extern s16 g_orb_counter;
extern u8 g_language;
extern u8 g_item_slot_to_record[];
extern WeaponRecord g_weapon_table[];
extern u8 g_item_owned_flags[] MACRO_ADDR;
extern u8 g_help_unlocked_flags[] MACRO_ADDR;

extern int request_begin_slot(int index, int mode, int arg_a, int arg_b, int flag);
extern int save_count_items_above_baseline(void);
extern void hud_play_sound_effect(char *text);
extern int hud_close_element_by_key(int key);
extern char *GetLocalizedString(int text);
extern char *strcpy(char *to, const char *from);
extern char *strstr(const char *text, const char *part);
extern int sprintf(char *out, const char *format, ...);

/* Runs one step of a dialogue script: shows the current line, checks its condition and moves on to the next line.
   With `enter` it first goes to the step after the current one and starts that one's scene. */
void cutscene_run_dialogue_node(Moby *moby, DialogState *dialog, int enter)
{
    DialogStep *step = &dialog->steps[dialog->step];
    char text[256];
    Separators separators;
    char number[32];
    s16 need;
    int met;
    s16 next;

    if (dialog->steps == 0) {
        return;
    }
    if (enter) {
        dialog->last_step = dialog->step;
        dialog->step_since = g_game_time;
        if (dialog->step != step->after) {
            u16 flags = step->flags;

            dialog->step = step->after;
            step = &dialog->steps[dialog->step];
            dialog->starts_itself = step->flags & DIALOG_STARTS_ITSELF;
            if (flags & DIALOG_PLAYS_NEXT_SCENE) {
                u16 scene;

                g_dialogue_talk_state.moby = moby;
                g_dialogue_talk_state.dialog = dialog;
                scene = step->scene;
                if (scene & DIALOG_SCENE_IS_MOVIE) {
                    request_begin_slot(1, 1, 0, (s16)(scene ^ DIALOG_SCENE_IS_MOVIE), 0);
                } else {
                    request_begin_slot(2, 1, (s16)scene, 0, 0);
                }
            }
        }
    }
    if (dialog->step == -1) {
        return;
    }
    g_dialogue_talk_state.text = step->text;
    need = step->need;
    /* KEPT: index[array] for the weapon records: retail adds the index to the base in that order. */
    if (need == DIALOG_NEEDS_SECOND_PRICE) {
        /* The text has a place for the price: it is made a "%s" for the number with its separator. */
        separators = g_price_separators;
        strcpy(SCRATCHPAD_TEXT, GetLocalizedString(step->text));
        {
            char *marker = strstr(SCRATCHPAD_TEXT, g_str_dialogue_marker);

            if (marker != 0) {
                marker[1] = 's';
            }
        }
        {
            int price = (step->need_item[g_item_slot_to_record])[g_weapon_table].second_price;

            sprintf(number, g_str_price_format, price / 1000, separators.text[g_language % 6], price % 1000);
        }
        sprintf(text, SCRATCHPAD_TEXT, number);
    } else {
        sprintf(text, GetLocalizedString(step->text));
    }
    if (g_dialogue_talk_state.text != 0) {
        hud_play_sound_effect(text);
    } else if (g_dialogue_hud_key != -1) {
        hud_close_element_by_key(g_dialogue_hud_key);
        g_dialogue_hud_key = -1;
    }
    if (step->need == DIALOG_NEEDS_NOTHING) {
        return;
    }
    switch (step->need) {
    case DIALOG_NEEDS_PRICE:
        met = g_player_bolts >= (step->need_item[g_item_slot_to_record])[g_weapon_table].price;
        break;
    case DIALOG_NEEDS_ITEM:
        met = g_item_owned_flags[step->need_item] != 0;
        break;
    case DIALOG_NEEDS_ITEM_LOCKED:
        met = (g_item_owned_flags[step->need_item] != 0) && (g_help_unlocked_flags[step->need_item] == 0);
        break;
    case DIALOG_NEEDS_SAVED_ITEMS:
        met = save_count_items_above_baseline() >= step->need_item;
        break;
    case DIALOG_NEEDS_SECOND_PRICE:
        met = (g_player_bolts >= (step->need_item[g_item_slot_to_record])[g_weapon_table].second_price) &&
              (save_count_items_above_baseline() >= 4);
        break;
    case DIALOG_NEEDS_ORBS:
        met = g_orb_counter >= step->need_item;
        break;
    default:
        met = 0;
        break;
    }
    if (met) {
        next = step->if_met;
    } else {
        next = step->if_not;
    }
    if (next != dialog->step) {
        dialog->step = next;
        dialog->step_since = g_game_time;
        step = &dialog->steps[next];
        dialog->starts_itself = step->flags & DIALOG_STARTS_ITSELF;
        cutscene_run_dialogue_node(moby, dialog, 0);
    }
}

/* ---- Controller ---- */

typedef struct {
    /* 0x000 */ u8 unk_000[0x180];
    /* 0x180 */ u8 profile[4]; /* which buttons it has */
    /* 0x184 */ u8 act[4]; /* which motors it has */
    /* 0x188 */ u8 small_motor; /* on or off; 0 again after each poll */
    /* 0x189 */ u8 large_motor; /* 0 to 255 */
    /* 0x18A */ u8 unk_18A[10];
    /* 0x194 */ s32 socket;
    /* 0x198 */ s32 profile_state; /* enum PadProfileState */
    /* 0x19C */ s32 device_state;
    /* 0x1A0 */ s32 held;
    /* 0x1A4 */ s32 pressed;
    /* 0x1A8 */ s32 released;
    /* 0x1AC */ s32 prev_held;
    /* 0x1B0 */ s32 raw_held; /* the buttons alone, no stick directions */
    /* 0x1B4 */ s32 raw_pressed;
    /* 0x1B8 */ s32 raw_released;
    /* 0x1BC */ s32 prev_raw_held;
    /* 0x1C0 */ u8 unk_1C0[0x1C];
    /* 0x1DC */ s32 model; /* PAD_DUALSHOCK2 or 0 */
    /* 0x1E0 */ u8 unk_1E0[0x168];
    /* 0x348 */ s32 last_held;
} PadState;

enum PadProfileState {
    PROFILE_ASK = 0,
    PROFILE_OK = 1,
    PROFILE_BAD = 2
};

#define PAD_STATE_STABLE 1 /* what scePad2GetState returns for a controller that is ready */
#define PAD_DUALSHOCK2 121 /* all its buttons tell how hard they are pressed */
#define PROFILE_ALL_BUTTONS 0xFFFFFFFF

extern int scePad2GetState(int socket);
extern int pad_read_button_mask(int socket, void *profile);
extern int func_00128F50(int socket, void *profile); /* gets the profile of the motors */
extern int func_00128A50(int socket, void *data); /* reads the controller */
extern int sceVibSetActParam(int socket, int profile_size, void *profile, int data_size, void *data);
extern void ClearPadInput(void *pad);
extern void pad_decode_reading(void *pad, void *data, int size);
extern int g_pad_device_idle_flag; /* 1: there is no controller */
extern PadState g_pad_state;

/* Reads the state of one controller each frame, fetching its button and vibration profile when it connects, and sends
   the vibration levels. */
void poll_pad_device_state(void *controller)
{
    PadState *pad = controller;
    u8 data[64];
    s16 motors;
    int status, size, i;

    pad->held = 0;
    pad->prev_held = pad->last_held;
    pad->prev_raw_held = pad->raw_held;
    pad->raw_held = 0;
    status = scePad2GetState(pad->socket);
    pad->device_state = status;
    if (status == PAD_STATE_STABLE) {
        switch (pad->profile_state) {
        case PROFILE_ASK: {
            int size;

            size = pad_read_button_mask(pad->socket, data);
            if (*(u32 *)data == PROFILE_ALL_BUTTONS) {
                pad->model = PAD_DUALSHOCK2;
            } else {
                pad->model = 0;
            }
            if (size < 5) {
                for (i = 0; i < size; i++) {
                    pad->profile[i] = data[i];
                }
                pad->profile_state = PROFILE_OK;
            } else {
                pad->profile_state = PROFILE_BAD;
                size = 0;
            }
            for (i = size; i < 4; i++) {
                pad->profile[i] = data[i];
            }
            size = func_00128F50(pad->socket, data);
            if (size < 5) {
                for (i = 0; i < size; i++) {
                    pad->act[i] = data[i];
                }
            } else {
                size = 0;
            }
            for (i = size; i < 4; i++) {
                pad->act[i] = data[i];
            }
            ClearPadInput(pad);
            break;
        }
        case PROFILE_OK:
            size = func_00128A50(pad->socket, data);
            motors = 0;
            if (pad->act[0] & 2) {
                motors = pad->large_motor;
            }
            if (pad->act[0] & 1) {
                s16 shifted = motors << 1;

                motors = shifted | (pad->small_motor & 1);
            }
            sceVibSetActParam(pad->socket, 1, pad->act, 2, &motors);
            pad_decode_reading(pad, data, size);
            break;
        case PROFILE_BAD:
            ClearPadInput(pad);
            break;
        }
    } else {
        ClearPadInput(pad);
        pad->profile_state = PROFILE_ASK;
    }
    pad->small_motor = 0;
    pad->large_motor = 0;
    g_pad_device_idle_flag = g_pad_state.device_state == 0;
}
