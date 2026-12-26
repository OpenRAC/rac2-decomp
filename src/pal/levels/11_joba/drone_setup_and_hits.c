#include "names.h"
/* func_PAL_L11_0043F9A8, the PAL copy of func_L11_0043A3F8: the same C, where the value at 0xAC and
   the four func_002B60B0 arguments take their 50 Hz values. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaDroneSetupVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x19];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x35];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ u8 pad_94[0x18];
    /* 0xAC */ f32 unk_AC;
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ f32 unk_B4;
    /* 0xB8 */ u8 pad_B8[0xC8];
    /* 0x180 */ u8 unk_180;
    /* 0x181 */ u8 pad_181[0x1F];
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ s32 unk_1A4;
    /* 0x1A8 */ u8 pad_1A8[0x4];
    /* 0x1AC */ f32 unk_1AC;
    /* 0x1B0 */ u8 pad_1B0[0x8];
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ u8 pad_1BC[0x65];
    /* 0x221 */ u8 unk_221;
    /* 0x222 */ u8 pad_222[0x3F];
    /* 0x261 */ u8 unk_261;
    /* 0x262 */ u8 pad_262[0x76];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ u8 pad_2DC[0xC];
    /* 0x2E8 */ s32 unk_2E8;
} JobaDroneSetupVars;

extern int FloatToInt(float);
extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern void anim_start_blended_pal(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern void drone_kill_with_effects_pal(char *);
extern int moby_apply_damage_to_object_pal(char *, char *, int);
extern int weapon_select_aim_target(char *, int, int, int, float, float);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(char *);
extern char g_camera_l11_position[];

/* Sets up the flying drone on its first frame, then each frame handles hits and checks whether the
   hero is very close (PAL: 50 Hz values). */
void drone_setup_and_hits_pal(Moby *object) {
    JobaDroneSetupVars *state = object->pvars;

    if (object->state == 0) {
        state->unk_48 = FloatToInt(15.0f);
        state->unk_4A = FloatToInt(12.0f);
        state->unk_1A0 = 1.0f;
        state->unk_180 = 6;
        state->unk_1B8 = 2;
        state->unk_1AC = 0.15f;
        state->unk_80 = 1.0f;
        state->unk_84 = 0.4f;
        state->unk_88 = 0.3f;
        state->unk_8C = 0.3f;
        state->unk_90 = 1.5707965f;
        state->unk_B0 = 0.52359885f;
        state->unk_B4 = 2.0f;
        state->unk_AC = 0.004f;
        state->unk_1A4 = 0;
        moby_set_controller_speed_limits(object, 0.4f, 0.40000004f,
                      0.0025132746f, 0.062831864f);
        if (state->unk_24 == 0) {
            state->unk_24 = 10;
            state->unk_20 = 10;
        }
        if (object->next_seq != 1)
            anim_start_blended_pal(object, 1, 0, 0);
        moby_set_state(object, 1, -1);
        drone_kill_with_effects_pal(object);
    }
    if (object->state >= 4)
        moby_apply_damage_to_object_pal(object, (char *)state + 0x170, 0);
    if (object->state >= 3 &&
        state->unk_2E == 2)
        drone_kill_with_effects_pal(object);
    state->unk_2D8 = weapon_select_aim_target(object, state->unk_2E8,
                                         0, 0, 255.0f, 255.0f);
    if (object->in_view != 0) {
        if (fast_vec_dist(object->position, g_camera_l11_position) < 48.0f) {
            moby_update_ground_check(object);
            object->shadow_range = 45;
        }
    }
}

