#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "structs/vector.h"
#include "structs/camera.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaGfxDraw5Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ f32 unk_18;
} JobaGfxDraw5Vars;


/* Emits two coloured passes over each 16-byte entry. */
void gfx_draw_orbiting_sparks(Moby *moby) {
    JobaGfxDraw5Vars *vars = moby->pvars;
    float baseSize = 0.2f;
    float scaledSize;
    unsigned int colorA, colorB;
    int i;
    float randomAngle;

    colorA = 0x106060;
    colorB = 0x808080;
    colorA |= FloatToInt(vars->unk_18 * 63.0f) << 24;
    colorB |= FloatToInt(vars->unk_18 * 128.0f) << 24;
    for (i = 0; i < vars->unk_10; i++) {
        randomAngle = math_random_angle();
        gfx_draw_billboard_quad((char *)vars + 0x20 + i * 0x10, 0x31, colorA, 1, 0.2f, 0.08f, randomAngle);
        scaledSize = baseSize * 0.4f;
        randomAngle = math_random_angle();
        gfx_draw_billboard_quad((char *)vars + 0x20 + i * 0x10, 0x31, colorB, 1, scaledSize, 0.08f, randomAngle);
    }
}

/* Wakes a moby from its first state and makes it visible and active. */
void moby_wake_from_idle(Moby *moby) {
    unsigned short flags;

    if (moby->state != 0)
        return;
    flags = moby->flags;
    moby->state = 1;
    moby->flags = flags | 0x41;
}

extern char *r1_D_L08_00167680;

/* rac1-decomp src/overlays/shared/vendor_002D3DF8.c: func_L08_00315068 */
/* Sets a flag byte in a shared table used by the overlay code. */
void overlay_set_shared_flag(void) {
    r1_D_L08_00167680[0x88] = 1;
}


/* Three floats with 4-byte alignment. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} CameraVec3;

/* Fills a moby's effect data blocks with default values and resets it. */
/* rac1-decomp src/overlays/shared/camera_modes_and_scripts.c: initialize_camera_pose_springs() */
void moby_init_effect_blocks(Camera *camera) {
    float rows[16];
    PoseCameraTurn *turn;
    PoseCameraState *state;
    ((PoseCameraState *)camera->state_buf)->unk_C0 = 4;
    turn = &((PoseCameraState *)camera->state_buf)->turn;
    turn->stiffness = 0.05f;
    turn->damping = 0.3f;
    turn->max_speed = 1.0f;
    turn->enabled = 1;
    vec_clear_128(turn->vel);
    state = (PoseCameraState *)camera->state_buf;
    state->pos_stiffness = 0.3f;
    state->pos_damping = 0.3f;
    state->pos_max_speed = 1.0f;
    state->pos_enabled = 1;
    vec_clear_128(state->pos_vel);
    euler_to_matrix(rows, camera->type_data);
    copy_matrix3x4(camera, rows);
    camera->transition_state = CAMERA_TRANSITION_NONE;
}
