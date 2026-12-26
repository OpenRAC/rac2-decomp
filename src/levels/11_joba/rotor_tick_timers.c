#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RotorReaimVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x15B];
    /* 0x18A */ u8 unk_18A;
    /* 0x18B */ u8 pad_18B[0x1D];
    /* 0x1A8 */ s16 unk_1A8;
    /* 0x1AA */ u8 pad_1AA[0x12A];
    /* 0x2D4 */ f32 spin_angle;
    /* 0x2D8 */ u8 pad_2D8[0x4];
    /* 0x2DC */ f32 spin_rate;
    /* 0x2E0 */ u8 pad_2E0[0xE];
    /* 0x2EE */ s16 unk_2EE;
} RotorReaimVars;

/* The private data of the object, as far as this file uses it. */
typedef struct RotorVars {
    /* 0x00 */ u8 pad_00[0x364];
    /* 0x364 */ s32 unk_364;
    /* 0x368 */ u8 pad_368[0x10];
    /* 0x378 */ s16 unk_378;
} RotorVars;

/* Small-data unit: the bodies whose state lives at $gp-relative offsets. */

extern float g_rotor_timer_step __attribute__((sda));

/* Bleeds the ten rotation timers the level keeps beside its state: each armed
   entry loses a sixtieth of the shared rate and clamps at zero, disarming. */
void rotor_tick_timers(Moby *obj)
{
    char *state = obj->pvars;
    int i;

    for (i = 0; i < 10; i++) {
        u8 *armed = (u8 *)(state + 0x380 + i);
        f32 *timer = (f32 *)(state + 0x2F0 + 4 * i);
        if (*armed == 1) {
            f32 left = *timer - g_rotor_timer_step * 0.016666667f;
            *timer = left;
            if (left < 0.0f) {
                *timer = 0.0f;
                *armed = 2;
            }
        }
    }
}

extern float g_rotor_random_spin_rate __attribute__((sda));

extern void anim_start_blended(void *, int, int, int);
extern float math_random_float_range(float, float);
extern int math_random_int_below(int);
extern void FastMemSet(unsigned int *, unsigned int, int);
extern void AttachManipulator(unsigned char *, unsigned int, unsigned char *);

/* Re-aims the object: resets the measured state, draws a random angle and
   clears the two rotation slots of the state. */
void rotor_reaim_random_spin(Moby *obj)
{
    RotorReaimVars *state = obj->pvars;
    float spin_angle;
    float spin_rate;

    state->unk_2E = 3;
    state->unk_20 = (float)state->unk_24;
    state->unk_1A8 = 0;
    state->unk_18A = 0;
    obj->in_view = 1;
    obj->flags &= ~MOBY_HIDDEN;
    obj->collision = *(int *)((int)((u8 *)obj->pclass) + 0x10);
    obj->flags = (obj->flags | MOBY_IS_TARGET) & ~(MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM);
    obj->unk_7F = 0;
    if (obj->next_seq != 1)
        anim_start_blended(obj, 1, 0, 0);
    spin_angle = math_random_float_range(10.0f, 30.0f) * 0.017453294f;
    if (math_random_int_below(2) != 0)
        spin_angle = -spin_angle;
    state->spin_angle = spin_angle;
    if (math_random_int_below(2) != 0)
        spin_rate = -g_rotor_random_spin_rate;
    else
        spin_rate = g_rotor_random_spin_rate;
    state->unk_2EE = 0;
    state->spin_rate = spin_rate;
    FastMemSet((unsigned int *)((char *)state + 0x220), 0, 0x40);
    AttachManipulator((unsigned char *)obj, 2, (unsigned char *)((char *)state + 0x220));
    FastMemSet((unsigned int *)((char *)state + 0x260), 0, 0x40);
    AttachManipulator((unsigned char *)obj, 3, (unsigned char *)((char *)state + 0x260));
}

extern float g_rotor_aim_motion_speed __attribute__((sda));

extern int g_moby_l11_table;

extern void FastVecSub(void *dst, void *a, void *b);

extern void vec_scale_to_length(void *dst, void *src, float scale);

extern void vec_add_random_offset(float *p, float f);

extern int math_random_int_below(int n);

extern char *arena_get_center_point(char *object);

extern void arena_set_boss_owner(char *object, int value);

extern void InitializeRandomizedObjectMotion(void *a0, void *a1, float f0, float f1);


/* Aims the object at the entry its state names: crosses the entry with the record,
   jitters the result by a random sixtieth and hands it to the level's own helper.
   The table base is read afresh for each of the three groups, which is how retail
   keeps it in the caller-saved registers. */
void rotor_aim_at_entry(Moby *obj, int index, int flag)
{
    RotorVars *state = obj->pvars;
    char *base1;
    char *base2;
    char *base3;
    int offset = index * 4;
    char *entry;
    float aim_vec[3];
    float falloff;
    int random_value;
    int record;

    entry = arena_get_center_point(obj->parent);

    base1 = g_moby_l11_table;
    FastVecSub(aim_vec, entry, ((char *)(base1 + (*(int *)(obj->pvars + offset + 0x330) << 8))) + 0x10);
    random_value = math_random_int_below(10) + 15;
    vec_scale_to_length(aim_vec, aim_vec, (float)random_value * (1.0f / 60.0f));
    vec_add_random_offset(aim_vec, 1.0f / 60.0f);
    random_value = math_random_int_below(5) + 5;
    aim_vec[2] = (float)random_value * (1.0f / 60.0f);

    falloff = 1.0f - ((float)state->unk_378 - 4.0f) * (1.0f / 6.0f);
    if (falloff > 1.0f)
        falloff = 1.0f;
    if (falloff < 0.0f)
        falloff = 0.0f;

    base2 = g_moby_l11_table;
    InitializeRandomizedObjectMotion(((char *)(base2 + (*(int *)(obj->pvars + offset + 0x330) << 8))), aim_vec, g_rotor_aim_motion_speed * (1.0f / 3600.0f), falloff);

    base3 = g_moby_l11_table;
    /* The record's field at 0xB8 takes the object's own handle. */
    *(int *)((char *)((*(int *)(obj->pvars + offset + 0x330) << 8) + (int)base3)
            + 0xB8) = (int)obj->parent;
    record = (int)((char *)(base3 + (*(int *)(obj->pvars + offset + 0x330) << 8)));
    state->unk_364 = record;
    if (flag != 0)
        arena_set_boss_owner(obj->parent, record);
    else
        arena_set_boss_owner(obj->parent, 0);

    *(unsigned char *)((char *)state + index + 0x380) = 1;
}

typedef int TI128 __attribute__((mode(TI)));

/* The flat quad the effect submits: four positions, four colours, four uv
   pairs and the four GS words (primitive, texture, mode, registers). */
typedef struct {
    TI128 position[4];
    u32 color[4];
    float uv[4][2];
    unsigned long primitive, texture, mode, registers;
} EffectQuad;

typedef struct {
    TI128 saved;
    EffectQuad quad;
    float a[4];
    float b[4];
    float c[4];
    TI128 corner;
} EffectQuadFrame;

extern void FastVecAdd(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern unsigned long GetEffectTextureDescriptor(int);
extern void draw_world_quad(void *, void *, int);
extern char g_camera_l11_position[];
extern int g_joba_beam_first_stage_registers __attribute__((sda));
extern int g_joba_beam_first_stage_color __attribute__((sda));
/* The two uv columns: macro-addressed tables, so each base is one la. */
extern float g_joba_beam_stage_uv_u[] __attribute__((sda));
extern float g_joba_beam_stage_uv_v[] __attribute__((sda));

/* Draws the first stage of the beam between the state's two end points: each
   side is pulled a tenth of the way toward the level's anchor, then the four
   corners are crossed out from the span and submitted as one textured quad. */
void joba_draw_beam_first_stage(Moby *obj, void *q)
{
    EffectQuadFrame quad_frame;
    char *vars;
    int i;

    quad_frame.saved = *(TI128 *)q;
    vars = obj->pvars;
    FastVecSub(quad_frame.c, vars, vars + 0x10);
    FastVecSub(quad_frame.a, vars, g_camera_l11_position);
    FastVecSub(quad_frame.b, vars + 0x10, g_camera_l11_position);
    FastVecCross(quad_frame.a, quad_frame.a, quad_frame.c);
    vec_scale_to_length(quad_frame.a, quad_frame.a, 0.1f);
    FastVecCross(quad_frame.b, quad_frame.b, quad_frame.c);
    vec_scale_to_length(quad_frame.b, quad_frame.b, 0.1f);
    quad_frame.quad.texture = GetEffectTextureDescriptor(7);
    quad_frame.quad.mode = 0x0000ff9000000260UL;
    quad_frame.quad.registers = ((unsigned long)g_joba_beam_first_stage_registers << 32) | 0x48;
    quad_frame.quad.primitive = 0;
    quad_frame.quad.color[0] = quad_frame.quad.color[1] = quad_frame.quad.color[2] = quad_frame.quad.color[3] = g_joba_beam_first_stage_color;
    for (i = 0; i < 4; i++) {
        quad_frame.quad.uv[i][0] = g_joba_beam_stage_uv_u[i * 2];
        quad_frame.quad.uv[i][1] = g_joba_beam_stage_uv_v[i * 2];
    }
    FastVecSub(&quad_frame.corner, vars, quad_frame.a);
    quad_frame.quad.position[0] = quad_frame.corner;
    FastVecAdd(&quad_frame.corner, vars, quad_frame.a);
    quad_frame.quad.position[1] = quad_frame.corner;
    FastVecSub(&quad_frame.corner, vars + 0x10, quad_frame.b);
    quad_frame.quad.position[2] = quad_frame.corner;
    FastVecAdd(&quad_frame.corner, vars + 0x10, quad_frame.b);
    quad_frame.quad.position[3] = quad_frame.corner;
    draw_world_quad(&quad_frame.quad, 0, 0);
}

extern int g_joba_beam_second_stage_registers __attribute__((sda));
extern int g_joba_beam_second_stage_color __attribute__((sda));

/* The second stage: the same quad pulled a twentieth of the way in, drawn
   once with its own texture and then again with the additive overlay. */
void joba_draw_beam_second_stage(Moby *obj, void *q)
{
    EffectQuadFrame quad_frame;
    char *vars;
    int i;

    quad_frame.saved = *(TI128 *)q;
    vars = obj->pvars;
    FastVecSub(quad_frame.c, vars, vars + 0x10);
    FastVecSub(quad_frame.a, vars, g_camera_l11_position);
    FastVecSub(quad_frame.b, vars + 0x10, g_camera_l11_position);
    FastVecCross(quad_frame.a, quad_frame.a, quad_frame.c);
    vec_scale_to_length(quad_frame.a, quad_frame.a, 0.05f);
    FastVecCross(quad_frame.b, quad_frame.b, quad_frame.c);
    vec_scale_to_length(quad_frame.b, quad_frame.b, 0.05f);
    quad_frame.quad.texture = GetEffectTextureDescriptor(0x13);
    quad_frame.quad.mode = 0x0000ff9000000260UL;
    quad_frame.quad.registers = ((unsigned long)g_joba_beam_second_stage_registers << 32) | 0x48;
    quad_frame.quad.primitive = 0;
    quad_frame.quad.color[0] = quad_frame.quad.color[1] = quad_frame.quad.color[2] = quad_frame.quad.color[3] = g_joba_beam_second_stage_color;
    for (i = 0; i < 4; i++) {
        quad_frame.quad.uv[i][0] = g_joba_beam_stage_uv_u[i * 2];
        quad_frame.quad.uv[i][1] = g_joba_beam_stage_uv_v[i * 2];
    }
    FastVecSub(&quad_frame.corner, vars, quad_frame.a);
    quad_frame.quad.position[0] = quad_frame.corner;
    FastVecAdd(&quad_frame.corner, vars, quad_frame.a);
    quad_frame.quad.position[1] = quad_frame.corner;
    FastVecSub(&quad_frame.corner, vars + 0x10, quad_frame.b);
    quad_frame.quad.position[2] = quad_frame.corner;
    FastVecAdd(&quad_frame.corner, vars + 0x10, quad_frame.b);
    quad_frame.quad.position[3] = quad_frame.corner;
    draw_world_quad(&quad_frame.quad, 0, 0);
    quad_frame.quad.texture = GetEffectTextureDescriptor(0x10);
    quad_frame.quad.mode = 0x0000ff9000000260UL;
    quad_frame.quad.registers = 0x8000000048UL;
    quad_frame.quad.primitive = 0;
    draw_world_quad(&quad_frame.quad, 0, 0);
}
