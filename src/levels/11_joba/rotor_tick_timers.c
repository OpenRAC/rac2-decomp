#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "game/render.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"
#include "structs/world_quad.h"

#include "pvars/chain_creature.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/moby_blocks.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RotorReaimVars {
    /* 0x000 */ u8 pad_000[0x20];
    /* 0x20 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x13A];
    /* 0x18A */ u8 unk_18A;
    /* 0x18B */ u8 pad_18B[0x1D];
    /* 0x1A8 */ s16 unk_1A8;
    /* 0x1AA */ u8 pad_1AA[0x76];
    /* 0x220 */ Manipulator joint_a;
    /* 0x260 */ Manipulator joint_b;
    /* 0x2A0 */ u8 pad_2A0[0x34];
    /* 0x2D4 */ f32 spin_angle;
    /* 0x2D8 */ u8 pad_2D8[0x4];
    /* 0x2DC */ f32 spin_rate;
    /* 0x2E0 */ u8 pad_2E0[0xE];
    /* 0x2EE */ s16 unk_2EE;
} RotorReaimVars;

/* Small-data unit: the bodies whose state lives at $gp-relative offsets. */

extern float g_rotor_timer_step __attribute__((sda));

/* Bleeds the ten rotation timers the level keeps beside its state: each armed
   entry loses a sixtieth of the shared rate and clamps at zero, disarming. */
void rotor_tick_timers(Moby *obj)
{
    ChainCreatureVars *state = obj->pvars;
    int i;

    for (i = 0; i < 10; i++) {
        u8 *armed = (u8 *)(state->joints_on + i);
        f32 *timer = (f32 *)((char *)state + 0x2F0 + 4 * i);
        if (*armed == 1) {
            f32 left = *timer - g_rotor_timer_step * PER_SEC(1);
            *timer = left;
            if (left < 0.0f) {
                *timer = 0.0f;
                *armed = 2;
            }
        }
    }
}

extern float g_rotor_random_spin_rate __attribute__((sda));

/* Re-aims the object: resets the measured state, draws a random angle and
   clears the two rotation slots of the state. */
void rotor_reaim_random_spin(Moby *obj)
{
    RotorReaimVars *state = obj->pvars;
    float spin_angle;
    float spin_rate;

    state->info.morph = 3;
    state->info.health = (float)state->info.max_health;
    state->unk_1A8 = 0;
    state->unk_18A = 0;
    obj->in_view = 1;
    obj->flags &= ~MOBY_HIDDEN;
    obj->collision = obj->pclass->collision;
    obj->flags = (obj->flags | MOBY_IS_TARGET) & ~(MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM);
    obj->death_count = 0;
    if (obj->next_seq != 1)
        anim_start_blended(obj, 1, 0, 0);
    spin_angle = math_random_float_range(10.0f, 30.0f) * DEG(1);
    if (math_random_int_below(2) != 0)
        spin_angle = -spin_angle;
    state->spin_angle = spin_angle;
    if (math_random_int_below(2) != 0)
        spin_rate = -g_rotor_random_spin_rate;
    else
        spin_rate = g_rotor_random_spin_rate;
    state->unk_2EE = 0;
    state->spin_rate = spin_rate;
    FastMemSet((unsigned int *)(&state->joint_a), 0, 0x40);
    AttachManipulator((unsigned char *)obj, 2, (unsigned char *)(&state->joint_a));
    FastMemSet((unsigned int *)(&state->joint_b), 0, 0x40);
    AttachManipulator((unsigned char *)obj, 3, (unsigned char *)(&state->joint_b));
}

extern float g_rotor_aim_motion_speed __attribute__((sda));

extern Moby *g_moby_pool_start_l11;

extern char *arena_get_center_point(char *object);

extern void arena_set_boss_owner(char *object, int value);

extern void InitializeRandomizedObjectMotion(void *a0, void *a1, float f0, float f1);

/* Aims the object at the entry its state names: crosses the entry with the record,
   jitters the result by a random sixtieth and hands it to the level's own helper.
   The table base is read afresh for each of the three groups, which is how retail
   keeps it in the caller-saved registers. */
void rotor_aim_at_entry(Moby *obj, int index, int flag)
{
    ChainCreatureVars *state = obj->pvars;
    char *base1;
    Moby *base2;
    Moby *base3;
    int offset = index * 4;
    char *entry;
    float aim_vec[3];
    float falloff;
    int random_value;
    int record;

    entry = arena_get_center_point(obj->parent);

    base1 = g_moby_pool_start_l11;
    FastVecSub(aim_vec, entry, ((char *)(base1 + (*(int *)(obj->pvars + offset + 0x330) << 8))) + 0x10);
    random_value = math_random_int_below(10) + 15;
    vec_scale_to_length(aim_vec, aim_vec, (float)random_value * (1.0f / 60.0f));
    vec_add_random_offset(aim_vec, 1.0f / 60.0f);
    random_value = math_random_int_below(5) + 5;
    aim_vec[2] = (float)random_value * (1.0f / 60.0f);

    falloff = 1.0f - ((float)state->links_hit - 4.0f) * (1.0f / 6.0f);
    if (falloff > 1.0f)
        falloff = 1.0f;
    if (falloff < 0.0f)
        falloff = 0.0f;

    base2 = g_moby_pool_start_l11;
    InitializeRandomizedObjectMotion(((char *)&base2->bsphere[(*(int *)(obj->pvars + offset + 0x330)) * 64]), aim_vec, g_rotor_aim_motion_speed * (1.0f / 3600.0f), falloff);

    base3 = g_moby_pool_start_l11;
    /* The record's field at 0xB8 takes the object's own handle. */
    *(int *)((u8 *)base3 + 0xB8 + (*(int *)(obj->pvars + offset + 0x330)) * 256) = (int)obj->parent;
    record = (int)&base3->bsphere[(*(int *)(obj->pvars + offset + 0x330)) * 64];
    state->attacker = record;
    if (flag != 0)
        arena_set_boss_owner(obj->parent, record);
    else
        arena_set_boss_owner(obj->parent, 0);

    *(unsigned char *)((char *)state + index + 0x380) = 1;
}

/* The flat quad the effect submits: four positions, four colours, four uv
   pairs and the four GS words (primitive, texture, mode, registers). */
typedef struct {
    VecQuad saved;
    WorldQuad quad;
    float a[4];
    float b[4];
    float c[4];
    VecQuad corner;
} EffectQuadFrame;

extern CameraSystem g_camera_l11;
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
    ChainCreatureVars *vars;
    int i;

    quad_frame.saved = *(VecQuad *)q;
    vars = obj->pvars;
    FastVecSub(quad_frame.c, vars, &vars->blocks.reaction);
    FastVecSub(quad_frame.a, vars, g_camera_l11.pos);
    FastVecSub(quad_frame.b, &vars->blocks.reaction, g_camera_l11.pos);
    FastVecCross(quad_frame.a, quad_frame.a, quad_frame.c);
    vec_scale_to_length(quad_frame.a, quad_frame.a, 0.1f);
    FastVecCross(quad_frame.b, quad_frame.b, quad_frame.c);
    vec_scale_to_length(quad_frame.b, quad_frame.b, 0.1f);
    quad_frame.quad.tex0 = GetEffectTextureDescriptor(7);
    quad_frame.quad.tex1 = GS_TEX1_SMOOTH;
    quad_frame.quad.alpha = ((unsigned long)g_joba_beam_first_stage_registers << 32) | 0x48;
    quad_frame.quad.clamp = GS_CLAMP_REPEAT;
    quad_frame.quad.colors[0] = quad_frame.quad.colors[1] = quad_frame.quad.colors[2] = quad_frame.quad.colors[3] = g_joba_beam_first_stage_color;
    for (i = 0; i < 4; i++) {
        quad_frame.quad.uv[i][0] = g_joba_beam_stage_uv_u[i * 2];
        quad_frame.quad.uv[i][1] = g_joba_beam_stage_uv_v[i * 2];
    }
    FastVecSub(&quad_frame.corner, vars, quad_frame.a);
    *(VecQuad *)quad_frame.quad.corners[0] = quad_frame.corner;
    FastVecAdd(&quad_frame.corner, vars, quad_frame.a);
    *(VecQuad *)quad_frame.quad.corners[1] = quad_frame.corner;
    FastVecSub(&quad_frame.corner, &vars->blocks.reaction, quad_frame.b);
    *(VecQuad *)quad_frame.quad.corners[2] = quad_frame.corner;
    FastVecAdd(&quad_frame.corner, &vars->blocks.reaction, quad_frame.b);
    *(VecQuad *)quad_frame.quad.corners[3] = quad_frame.corner;
    draw_world_quad(&quad_frame.quad, 0, 0);
}

extern int g_joba_beam_second_stage_registers __attribute__((sda));
extern int g_joba_beam_second_stage_color __attribute__((sda));

/* The second stage: the same quad pulled a twentieth of the way in, drawn
   once with its own texture and then again with the additive overlay. */
void joba_draw_beam_second_stage(Moby *obj, void *q)
{
    EffectQuadFrame quad_frame;
    ChainCreatureVars *vars;
    int i;

    quad_frame.saved = *(VecQuad *)q;
    vars = obj->pvars;
    FastVecSub(quad_frame.c, vars, &vars->blocks.reaction);
    FastVecSub(quad_frame.a, vars, g_camera_l11.pos);
    FastVecSub(quad_frame.b, &vars->blocks.reaction, g_camera_l11.pos);
    FastVecCross(quad_frame.a, quad_frame.a, quad_frame.c);
    vec_scale_to_length(quad_frame.a, quad_frame.a, 0.05f);
    FastVecCross(quad_frame.b, quad_frame.b, quad_frame.c);
    vec_scale_to_length(quad_frame.b, quad_frame.b, 0.05f);
    quad_frame.quad.tex0 = GetEffectTextureDescriptor(0x13);
    quad_frame.quad.tex1 = GS_TEX1_SMOOTH;
    quad_frame.quad.alpha = ((unsigned long)g_joba_beam_second_stage_registers << 32) | 0x48;
    quad_frame.quad.clamp = GS_CLAMP_REPEAT;
    quad_frame.quad.colors[0] = quad_frame.quad.colors[1] = quad_frame.quad.colors[2] = quad_frame.quad.colors[3] = g_joba_beam_second_stage_color;
    for (i = 0; i < 4; i++) {
        quad_frame.quad.uv[i][0] = g_joba_beam_stage_uv_u[i * 2];
        quad_frame.quad.uv[i][1] = g_joba_beam_stage_uv_v[i * 2];
    }
    FastVecSub(&quad_frame.corner, vars, quad_frame.a);
    *(VecQuad *)quad_frame.quad.corners[0] = quad_frame.corner;
    FastVecAdd(&quad_frame.corner, vars, quad_frame.a);
    *(VecQuad *)quad_frame.quad.corners[1] = quad_frame.corner;
    FastVecSub(&quad_frame.corner, &vars->blocks.reaction, quad_frame.b);
    *(VecQuad *)quad_frame.quad.corners[2] = quad_frame.corner;
    FastVecAdd(&quad_frame.corner, &vars->blocks.reaction, quad_frame.b);
    *(VecQuad *)quad_frame.quad.corners[3] = quad_frame.corner;
    draw_world_quad(&quad_frame.quad, 0, 0);
    quad_frame.quad.tex0 = GetEffectTextureDescriptor(0x10);
    quad_frame.quad.tex1 = GS_TEX1_SMOOTH;
    quad_frame.quad.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    quad_frame.quad.clamp = GS_CLAMP_REPEAT;
    draw_world_quad(&quad_frame.quad, 0, 0);
}
