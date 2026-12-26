#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ScrollingStreamVars {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ f32 span;
} ScrollingStreamVars;

typedef union { int q __attribute__((mode(TI))); float f[4]; } Vector;
extern int g_stream_scroll_flags[];
extern int g_current_map_index MACRO_ADDR;
extern u8 g_moby_group_flags[];
extern char *g_feltzin_target_mobys;
extern float g_stream_ring_radius_a __attribute__((sda));
extern float g_stream_speed_scale __attribute__((sda));
extern float g_stream_speed_current __attribute__((sda));
extern float g_stream_speed_velocity __attribute__((sda));
extern float g_stream_speed_target_a __attribute__((sda));
extern float g_stream_speed_target_b __attribute__((sda));
extern float g_stream_span_a __attribute__((sda));
extern float g_stream_scroll_u_a __attribute__((sda));
extern float g_stream_scroll_u_speed __attribute__((sda));
extern float g_stream_scroll_u_target_a __attribute__((sda));
extern float g_stream_scroll_u_target_b __attribute__((sda));
extern float g_stream_scroll_u_velocity __attribute__((sda));
extern float g_stream_scroll_v_a __attribute__((sda));
extern float g_stream_scroll_v_speed __attribute__((sda));
extern float g_stream_scroll_v_target_a __attribute__((sda));
extern float g_stream_scroll_v_target_b __attribute__((sda));
extern float g_stream_scroll_v_velocity __attribute__((sda));
extern float g_stream_scroll_w_a __attribute__((sda));
extern float g_stream_scroll_x_a __attribute__((sda));
extern float g_stream_scroll_y_a __attribute__((sda));
extern void *g_scrolling_stream_actor __attribute__((sda));
extern void DeleteMoby(void *);
extern void euler_rotation_basis(void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void mat_transform_via_copy(void *, void *);
extern char *stream_spawn_piece(void *, void *, float, float);
extern float math_step_spring_damper_clamped(float *, float, float, float, float, float);
extern void gfx_add_draw_callback_first(void (*)(void *), void *);
/* The registered entry includes its measured pre-prologue F1 load. */
extern void gfx_draw_scrolling_stream_layers(void *);

typedef union { float f[0x40]; int i[0x40]; u16 uh[0x80]; } Fields;

/* Updates a stream of seven moving pieces that slide along a line and wrap around to the start, and draws them (PAL: 50 Hz). */
void scrolling_stream_update_pal(Moby *actor)
{
    Vector position, step, rotation;
    ScrollingStreamVars *state = actor->pvars;
    if (g_stream_scroll_flags[0] != 0 || (g_moby_group_flags[actor->mission + (g_current_map_index << 4)] & 0x80)) {
        DeleteMoby(actor);
        return;
    }
    if (actor->state == 0) {
        float span;
        float phase = 0.0f;
        ((Fields *)actor)->uh[0x34 / 2] |= 0x41;
        euler_rotation_basis(actor->rot_rows, actor->rot);
        actor->update_dist = 0xFF;
        actor->state = 1;
        ((Fields *)actor)->f[0x2C / 4] = actor->pclass->scale * (g_stream_ring_radius_a * g_stream_speed_scale);
        span = g_stream_span_a;
        span *= 6.0f;
        g_stream_scroll_w_a = g_stream_scroll_v_velocity = g_stream_scroll_u_velocity = g_stream_speed_velocity = 0.0f;
        g_stream_scroll_v_a = g_stream_scroll_u_a = g_stream_scroll_y_a = g_stream_scroll_x_a = 0.0f;
        state->span = span;
        FastVecScale(&position, actor->rot_rows, span);
        FastVecAdd(&position, &position, actor->position);
        {
            float *head = (float *)((u8 *)state + 0x24);
            head[0] = position.f[0];
            head[1] = position.f[1];
            head[2] = position.f[2];
        }
        span *= 0.14285715f;
        FastVecScale(&step, actor->rot_rows, -span);
        mat_transform_via_copy(&rotation, actor->rot_rows);
        {
        char **child = (char **)state;
        int i;
        for (i = 6; i >= 0; i--, child++) {
            *child = stream_spawn_piece(&position, &rotation, g_stream_ring_radius_a, phase);
            phase += span;
            FastVecAdd(&position, &position, &step);
        }
        }
        g_scrolling_stream_actor = actor;
    }
    {
    int j;
    for (j = 0; j < 7; j++) {
        Moby *object = ((u8 **)state)[j];
        if (object != 0) {
            float amount = g_stream_speed_current * 0.020000001f;
            float *pos = object->position;
            u8 *objectState;
            amount += amount;
            FastVecScale(&position, actor->rot_rows, -amount);
            FastVecAdd(pos, pos, &position);
            objectState = object->pvars;
            *(float *)(objectState + 0x10) += amount;
            if (state->span <= *(float *)(objectState + 0x10)) {
                float *base = (float *)((u8 *)state + 0x24);
                pos[0] = base[0];
                pos[1] = base[1];
                pos[2] = base[2];
                pos[3] = 0;
                *(int *)(objectState + 0x10) = 0;
            }
        }
    }
    }
    if (*(int *)(*(char **)(g_feltzin_target_mobys + (state->unk_1C << 8) + 0x68) + 0x34) != 0) {
        g_stream_speed_current = math_step_spring_damper_clamped(&g_stream_speed_velocity, g_stream_speed_current, g_stream_speed_target_b, 0.02f, 0.2f, 0.0f);
        g_stream_scroll_u_speed = math_step_spring_damper_clamped(&g_stream_scroll_u_velocity, g_stream_scroll_u_speed, g_stream_scroll_u_target_b, 0.02f, 0.2f, 0.0f);
        g_stream_scroll_v_speed = math_step_spring_damper_clamped(&g_stream_scroll_v_velocity, g_stream_scroll_v_speed, g_stream_scroll_v_target_b, 0.02f, 0.2f, 0.0f);
    } else {
        g_stream_speed_current = math_step_spring_damper_clamped(&g_stream_speed_velocity, g_stream_speed_current, g_stream_speed_target_a, 0.02f, 0.2f, 0.0f);
        g_stream_scroll_u_speed = math_step_spring_damper_clamped(&g_stream_scroll_u_velocity, g_stream_scroll_u_speed, g_stream_scroll_u_target_a, 0.02f, 0.2f, 0.0f);
        g_stream_scroll_v_speed = math_step_spring_damper_clamped(&g_stream_scroll_v_velocity, g_stream_scroll_v_speed, g_stream_scroll_v_target_a, 0.02f, 0.2f, 0.0f);
    }
    gfx_add_draw_callback_first(gfx_draw_scrolling_stream_layers, actor);
}
