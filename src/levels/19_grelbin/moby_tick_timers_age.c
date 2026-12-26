#include "include_asm.h"
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawGrelbinBeamEffectVars {
    /* 0x00 */ u8 pad_00[0x228];
    /* 0x228 */ f32 unk_228;
    /* 0x22C */ u8 pad_22C[0x8];
    /* 0x234 */ f32 unk_234;
    /* 0x238 */ f32 unk_238;
    /* 0x23C */ u8 pad_23C[0x84];
    /* 0x2C0 */ f32 unk_2C0[4];
    /* 0x2D0 */ u8 pad_2D0[0x10];
    /* 0x2E0 */ f32 unk_2E0[4];
} DrawGrelbinBeamEffectVars;

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateGrelbinTriggeredShuttleVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad_10[0xC];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ f32 target_20[4];
    /* 0x30 */ f32 target_30[4];
    /* 0x40 */ s32 sound;
} UpdateGrelbinTriggeredShuttleVars;

/* The private data of the object, as far as this file uses it. */
typedef struct RotatedRigVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 moby_group;
    /* 0x08 */ s32 shrub_group;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 pad_28[0x52];
    /* 0x7A */ u8 unk_7A;
    /* 0x7B */ u8 pad_7B[0x2];
    /* 0x7D */ u8 unk_7D;
} RotatedRigVars;

/* The private data of the object, as far as this file uses it. */
typedef struct SinkingPlatformVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ u8 pad_78[0x4];
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 unk_80;
} SinkingPlatformVars;

/* func_L19_003E9400 is defined in L19_003E9400-controller.c. */

/* func_L19_00411890 is defined in L19_00411890-g8.c. */

/* func_L19_00411EF0 is defined in L19_00411EF0-g8.c. */

/* func_L19_00412140 is defined in L19_00412140-g8.c. */

/* func_L19_004160A0 is defined in L19_004160A0-g8.c. */

/* func_L19_004170D8 is defined in L19_004170D8-g8.c. */

extern void func_2EB590();

extern float func_2EB5C0();

extern float func_3183D8(float, float);

extern float func_2EBF18(float);

extern float func_2EBF30(float);

/* Ticks two timers in the object's data and counts up its age, stopping at the maximum. */
void moby_tick_timers_age(Moby *moby)
{
    int vars_addr = (int)moby->pvars;

    func_2EB590(vars_addr + 0x218);
    func_2EB5C0(vars_addr + 0x21C);
    if (moby->state_time < 0xFFFF) {
        moby->state_time += 1;
    }
}

/* func_L19_00417A58 is defined in L19_00417A58.c. */


/* func_L19_00417CA0 is defined in L19_003E9400-effects-g8.c. */

typedef float V[4] __attribute__((aligned(16)));
typedef struct {
    float u, v;
} UV;
typedef struct {
    V p[4];
    int color[4];
    UV uv[4];
    long zero, texture, state, flags;
} Quad;

extern char g_hit_position_vec[], g_hero_origin_vec[];
extern UV g_beam_l19_quad_uvs[] MACRO_ADDR;
extern void moby_transform_joint_point(void *, int, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void part_spawn_random_direction_effect(void *, float, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern void draw_world_quad(void *, int, int);
extern float math_random_angle(void);
extern void gfx_draw_billboard_quad(void *, int, int, int, float, float, float);
extern int CollLine(void *, void *, int, void *, void *);
extern long GetEffectTextureDescriptor(int);

/* Draws the glowing beam: glow sprites at the start, a line check to find where it ends, and two bright strips from the start to the end point. */
void DrawGrelbinBeamEffect(Moby *moby)
{
    V matrix[4], origin, tmp, jitter, end;
    Quad quad;
    V other, factor, impact, ray, corner;
    /* The named constants below are real arguments (each is what retail passes), but they also steer:
     * declared before d, they bring d to a later pseudo, so the gcse bucket of d + 0x2c0 follows &origin's
     * and settles a 173/173 global-alloc tie between $s6 and $s7. Written as literals, the function is one
     * register swap short (the same lever as 0030A348-tether-g8.c and 0032EB28-probe-g8.c). */
    int i, hit, texture, tag, mode;
    int joint_index = 0, sprite = 0x31, layer = 1, mask = 2, flags = 0;
    float inner, outer;
    DrawGrelbinBeamEffectVars *pvars = moby->pvars;

    moby_transform_joint_point(moby, joint_index, matrix);
    qcopy(origin, matrix[3]);
    inner = 0.25f;
    outer = 0.45f;
    vec_scale_to_length(tmp, matrix, inner);
    FastVecAdd(origin, origin, tmp);
    origin[2] += 1;

    part_spawn_random_direction_effect(jitter, inner, outer);
    FastVecAdd(end, jitter, origin);
    gfx_draw_billboard_quad(origin, sprite, 0x60804020, layer, pvars->unk_228 * 2, 0.08f, math_random_angle());
    gfx_draw_billboard_quad(origin, sprite, 0x80808080, layer, pvars->unk_228 * 1.5f, 0.08f, math_random_angle());
    part_spawn_random_direction_effect(jitter, inner, outer);
    FastVecAdd(end, jitter, origin);
    gfx_draw_billboard_quad(end, sprite, 0x60804020, layer, pvars->unk_228 * 2, 0.08f, math_random_angle());
    gfx_draw_billboard_quad(end, sprite, 0x80808080, layer, pvars->unk_228 * 1.5f, 0.08f, math_random_angle());
    part_spawn_random_direction_effect(jitter, inner, outer);
    FastVecAdd(end, jitter, origin);
    gfx_draw_billboard_quad(end, sprite, 0x60804020, layer, pvars->unk_228 * 2, 0.08f, math_random_angle());
    gfx_draw_billboard_quad(end, sprite, 0x80808080, layer, pvars->unk_228 * 1.5f, 0.08f, math_random_angle());

    FastVecSub(ray, pvars->unk_2E0, origin);
    vec_scale_to_length(ray, ray, pvars->unk_238 * 60);
    FastVecAdd(ray, ray, origin);
    hit = CollLine(origin, ray, mask, moby, flags);
    if (hit) {
        qcopy_nc(impact, g_hit_position_vec);
    } else {
        qcopy_nc(impact, ray);
    }

    factor[0] = 0;
    factor[1] = 0;
    factor[2] = 1;
    factor[3] = 1;
    FastVecSub(jitter, origin, g_hero_origin_vec);
    FastVecSub(other, impact, g_hero_origin_vec);
    vec_scale_to_length(jitter, jitter, 1);
    vec_scale_to_length(other, other, 1);
    FastVecCross(jitter, jitter, factor);
    vec_scale_to_length(jitter, jitter, pvars->unk_234 * 2);
    FastVecCross(other, other, factor);
    vec_scale_to_length(other, other, pvars->unk_234 * 2);

    texture = 14;
    quad.texture = GetEffectTextureDescriptor(texture);
    quad.state = 0xff9000000260L;
    quad.flags = 0x8000000048L;
    quad.zero = 0;
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = 0x80804020;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u = g_beam_l19_quad_uvs[i].u;
        quad.uv[i].v = g_beam_l19_quad_uvs[i].v;
    }

    FastVecSub(corner, origin, jitter);
    *(VecQuad *)quad.p[0] = *(VecQuad *)corner;
    FastVecAdd(corner, origin, jitter);
    *(VecQuad *)quad.p[1] = *(VecQuad *)corner;
    FastVecSub(corner, impact, other);
    *(VecQuad *)quad.p[2] = *(VecQuad *)corner;
    tag = 0;
    mode = 0;
    FastVecAdd(corner, impact, other);
    *(VecQuad *)quad.p[3] = *(VecQuad *)corner;
    draw_world_quad(&quad, tag, mode);

    vec_scale_to_length(jitter, jitter, pvars->unk_234 * 1.5f);
    vec_scale_to_length(other, other, pvars->unk_234 * 1.5f);
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = 0x80806060;
    draw_world_quad(&quad, tag, mode);
    qcopy(pvars->unk_2C0, impact);
}

/* func_L19_0041B078 is defined in L19_0041B078-g8.c. */

/* func_L19_0041BFD0 is defined in L19_0041BFD0-g8.c. */

extern u16 *g_group_ptr_table[];
extern u8 *g_moby_l19_array[] __attribute__((sda));
extern s32 g_max_l19_group_index[] __attribute__((sda));

/* Mark every entity in this object's group state. */
void group_mark_entities(Moby *object)
{
    u16 *group_ptr;
    Moby *entity;

    if (object->group == 0xFF)
        return;
    group_ptr = g_group_ptr_table[object->group];
    while (object->group != 0xFF && object->group <= g_max_l19_group_index[0] && group_ptr != 0 &&
           ((group_ptr != 0 && (s16)group_ptr[-1] >= 0) || group_ptr == g_group_ptr_table[object->group])) {
        entity = g_moby_l19_array[0] + ((*group_ptr & 0x7FFF) << 8);
        if (entity == 0)
            break;
        *(s32 *)(entity->pvars + 0x240) = 1;
        group_ptr++;
    }
}

/* A separate no-op moby handler, entered by fifteen class records. */
void spaceship_attachment_update(void *object)
{
}


/* func_L19_0041E5B0 is defined in L19_003E9400-lift-g8.c. */

/* func_L19_0041EE60 is defined in L19_0041EE60.c. */

/* func_L19_004203F0 is defined in L19_004203F0-g8.c. */

extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void moby_set_state(void *, int, int);
extern s32 g_current_map_index __attribute__((sda));
extern u8 g_moby_group_flags[];
extern u8 *g_moby_l19_array[] __attribute__((sda));
extern SoundVoices g_sound_state;
extern float g_particle_effect_template[] MACRO_ADDR;
extern float vec_spring_to_target(void *, void *, void *, float, float, float);
extern int PlayMobySound(int, int, void *);
extern float fast_vec_dist(void *, void *);
extern void gfx_add_draw_callback_first(void (*)(void *), void *);
extern void gfx_draw_beam_along_heading(void *);
extern void make_hit_descriptor(float, void *, void *, int, void *);
extern int CollLine(void *, void *, int, void *, void *);

/* Moves the object between two points. State 0 records its home position and builds the far
   point (along the axis at 0xC0, raised by the first state word); state 1 waits for its trigger
   flag or for its linked entity to leave state 0; states 2 and 3 move it out and back, keeping
   its looping sound alive, and then cast a collision line along the axis at 0xE0. */
void UpdateGrelbinTriggeredShuttle(Moby *moby)
{
    UpdateGrelbinTriggeredShuttleVars *vars = moby->pvars;
    float offset[4] __attribute__((aligned(16)));
    char query[0x30] __attribute__((aligned(16)));
    VoicePoolRow *sound_slot;

    switch (moby->state) {
    case 0:
        vec_scale_to_length(offset, moby->rot_rows, vars->unk_04);
        FastVecAdd(vars->target_30, offset, moby->position);
        vars->target_30[2] += *(float *)vars;
        qcopy(vars->target_20, moby->position);
        vars->sound = -1;
    case 1:
        if ((moby->mission != MISSION_NONE && (g_moby_group_flags[moby->mission + (g_current_map_index << 4)] & 0x80)) ||
            (vars->unk_1C != -1 &&
             *(u8 *)((char *)((vars->unk_1C << 8) + (int)g_moby_l19_array[0]) + 0x20) != 0))
            moby_set_state(moby, 2, -1);
        break;
    case 2:
        vec_spring_to_target(moby->position, vars->target_30, (char *)vars + 0x14, vars->unk_08 * 0.00027777778f,
                      vars->unk_08 * 0.00027777778f, vars->unk_08 * 0.016666668f);
        sound_slot = VOICE_ROW(vars->sound);
        if ((char *)sound_slot->voice.moby != moby || !sound_slot->voice.state)
            vars->sound = PlayMobySound(0, 4, moby);
        if (fast_vec_dist(moby->position, vars->target_30) < vars->unk_08 * 0.016666668f)
            moby_set_state(moby, 3, -1);
        break;
    case 3:
        sound_slot = VOICE_ROW(vars->sound);
        if ((char *)sound_slot->voice.moby != moby || !sound_slot->voice.state)
            vars->sound = PlayMobySound(0, 4, moby);
        vec_spring_to_target(moby->position, vars->target_20, (char *)vars + 0x14, vars->unk_08 * 0.00027777778f,
                      vars->unk_08 * 0.00027777778f, vars->unk_08 * 0.016666668f);
        if (fast_vec_dist(moby->position, vars->target_20) < vars->unk_08 * 0.016666668f)
            moby_set_state(moby, 2, -1);
        break;
    }
    if (moby->state >= 2) {
        gfx_add_draw_callback_first(gfx_draw_beam_along_heading, moby);
        make_hit_descriptor(4.0f, query, moby, 1, g_particle_effect_template);
        *(u16 *)(query + 0x1A) = (u16)moby->oclass;
        vec_scale_to_length(offset, moby->rot_rows[2], vars->unk_0C);
        FastVecAdd(offset, moby->position, offset);
        CollLine(moby->position, offset, 0, moby, query);
    }
}


extern int g_mover_var_index[];
extern void BuildObjectAttachmentTransforms(char *, char *, int, int, int, int, int, int);
extern void moby_update_attached_transforms(char *, char *);
extern void euler_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);

/* Arms the rig object once its data arrives, then, when the level word matches the rig's tag, applies the stored rotations to the object and to every joint record. */
void rotated_rig_update(Moby *moby)
{
    RotatedRigVars *rig = moby->pvars;
    float turn[4] __attribute__((aligned(16)));
    char mat[0x30] __attribute__((aligned(16)));
    char *joint;
    int tag;

    switch (moby->state) {
    case 0:
        if (*(long *)rig != -1) {
            { u8 a = 0xFF; moby->update_dist = a; }
            BuildObjectAttachmentTransforms(moby, (char *)rig + 0x30, 0x32, rig->moby_group, *(s32 *)rig, rig->shrub_group, 7, 0);
            if (rig->unk_7A == 0) {
                DeleteMoby((u8 *)moby);
            } else {
                rig->unk_7D = 1;
                moby->flags |= MOBY_NO_BOUNDS | MOBY_OWN_MATRIX;
                euler_rotation_basis(moby->rot_rows, moby->rot);
                moby->state = 1;
            }
        }
        return;
    case 1:
        if (g_mover_var_index[0] == rig->unk_0C) {
            turn[0] = rig->unk_10 * 0.00029088825f;
            turn[1] = rig->unk_14 * 0.00029088825f;
            turn[2] = rig->unk_18 * 0.00029088825f;
            euler_rotation_basis(mat, turn);
            multiply_matrix3x3(moby->rot_rows, moby->rot_rows, mat);
            joint = (char *)rig + 0x30;
            do {
                turn[0] = rig->unk_1C * 0.00029088825f;
                turn[1] = rig->unk_20 * 0.00029088825f;
                turn[2] = rig->unk_24 * 0.00029088825f;
                euler_rotation_basis(mat, turn);
                multiply_matrix3x3(joint, joint, mat);
                tag = *(u8 *)(joint + 0x4A);
                joint += 0x50;
            } while (tag != 1);
            moby_update_attached_transforms(moby, (char *)rig + 0x30);
        }
        break;
    }
}

/* func_L19_00421E80 is defined in L19_00421E80-g8.c. */

/* func_L19_00422238 is defined in L19_00422238.c. */

extern u16 *g_group_ptr_table[];
extern u8 *g_moby_l19_array[] __attribute__((sda));
extern s32 g_max_l19_group_index[] __attribute__((sda));
extern s32 g_current_map_index __attribute__((sda));
extern u8 g_moby_group_flags[];
extern char g_moby_nibble_table[];

extern s32 flag_is_third_pending_set(u8 *);
extern void DeleteMoby(u8 *);
extern void moby_set_group_enabled(s32, s32);

/* The part of the object's state this function reads: the id of its first entity, three group
   words, four mark words (-1 means none). */
typedef struct {
    s32 first;
    s32 groups[3];
    u8 pad[0x10];
    s32 marks[4];
} GrelbinState;

/* Leaves at once when byte 0xBC is clear, func_002B38B8 returns zero, the entity of state word 0
   is in neither state 0xFE nor 0xFD and the table byte of the object lacks bit 7; otherwise hands
   every entity of the three groups to func_0029F338, releases the four marks, counts one nibble of
   the table byte at 0xB2 up (saturating at 7) and releases the object. */
void group_release_linked_when_triggered(Moby *moby)
{
    GrelbinState *state = moby->pvars;
    u16 *group_ptr;
    u8 *entity;
    u8 *first;
    s32 i;
    s32 k;
    u16 flag_word;

    if (moby->unk_BC == 0) {
        if (flag_is_third_pending_set(moby) == 0) {
            if (state->first != -1) {
                first = (u8 *)((state->first << 8) + (int)g_moby_l19_array[0]);
                if (first[0x20] != 0xFE) {
                    if (first[0x20] != 0xFD) {
                        if ((g_moby_group_flags[moby->mission + g_current_map_index * 16] & 0x80) == 0)
                            return;
                    }
                }
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (state->groups[i] == -1)
            continue;
        for (group_ptr = g_group_ptr_table[state->groups[i]];
             (state->groups[i] & 0xFF) != 0xFF && state->groups[i] <= g_max_l19_group_index[0] &&
             group_ptr != 0 && ((s16)group_ptr[-1] >= 0 || group_ptr == g_group_ptr_table[state->groups[i]]);
             group_ptr++) {
            entity = g_moby_l19_array[0] + ((*group_ptr & 0x7FFF) << 8);
            if (entity == 0)
                break;
            DeleteMoby(entity);
        }
    }
    for (k = 0; k < 4; k++) {
        if (state->marks[k] != -1)
            moby_set_group_enabled(state->marks[k], 1);
    }
    flag_word = (u16)moby->uid;
    if (flag_word & 1) {
        u8 *q = (u8 *)(((s16)flag_word >> 1) + (g_current_map_index << 10)) + (int)g_moby_nibble_table;
        u8 c = *q;

        if (((c >> 4) & 7) != 7)
            *q = c + 0x10;
    } else {
        u8 *q = (u8 *)(((s16)flag_word >> 1) + (g_current_map_index << 10)) + (int)g_moby_nibble_table;
        u8 c = *q;

        if ((c & 7) != 7)
            *q = c + 1;
    }
    DeleteMoby(moby);
}

/* func_L19_00422A98 is defined in L19_00422A98-g8.c. */

extern char g_hero_origin_vec[];
extern float g_group_release_speed_min_a[] SDATA(D_L19_001B1ECC);
extern float g_group_release_speed_max_a[] SDATA(D_L19_001B1ED0);
extern float g_group_release_speed_min_b[] SDATA(D_L19_001B1ED4);
extern float g_group_release_speed_max_b[] SDATA(D_L19_001B1ED8);
extern u8 g_group_release_glow_alpha[] SDATA(D_L19_001B1EDC);
extern int g_group_release_particle_type_a[] SDATA(D_L19_001B1EE0);
extern int g_group_release_particle_type_b[] SDATA(D_L19_001B1EE4);
extern float g_group_release_particle_scale_a[] SDATA(D_L19_001B1EE8);
extern float g_group_release_particle_scale_b[] SDATA(D_L19_001B1EEC);
extern u32 g_group_release_color_start[] SDATA(D_L19_001B1EF0);
extern u32 g_group_release_color_end[] SDATA(D_L19_001B1EF4);
extern int g_group_release_fade_param_a[] SDATA(D_L19_001B1EFC);
extern int g_group_release_fade_param_b[] SDATA(D_L19_001B1F00);
extern int g_frame_l19_counter[] __attribute__((sda));
extern int math_random_int_below(int);
extern void vec_random_direction(float *, float, float);
extern void *part_spawn_hero_relative(void *, void *, int, unsigned char, unsigned char, int, float);
extern void FastVecSub(void *, void *, void *);
extern float IntToFloat(int);
extern float math_fabs(float);
extern int FastTweenColor(unsigned int, unsigned int, float);
extern unsigned char *part_spawn_fading(void *, int, unsigned char, int, int, int, int, float);

/* Emits the glow of this object. Its origin is 1.5 units along the axis at 0xE0 for class
   0x11C7 and joint 0 otherwise. On one call in four it bursts four anchored particles whose
   velocities drift by random steps; every call it spawns four sprites in a line leading from
   the origin away from the point D_L19_001B9A40, coloured and faded by the counter at
   D_L19_001B2508 and scaled by the object's size. */
void EmitGrelbinGlowSprites(Moby *moby)
{
    float origin[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float jitter[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    int i, color, alpha, spriteAlpha;
    float inv255, half, three;

    if (moby->oclass == 0x11C7 /* moby class 4551 */) {
        vec_scale_to_length(point, moby->rot_rows[2], 1.5f);
        FastVecAdd(origin, moby->position, point);
    } else {
        moby_transform_joint_to_world(moby, 0, origin);
    }
    if (!math_random_int_below(4)) {
        vec_random_direction(velocity, g_group_release_speed_min_a[0] * 0.016666668f, g_group_release_speed_max_a[0] * 0.016666668f);
        {
            int glowAlpha = g_group_release_glow_alpha[0];
            part_spawn_hero_relative(origin, velocity, g_group_release_particle_type_a[0], glowAlpha, math_random_int_below(255), 0,
                          g_group_release_particle_scale_a[0]);
        }
        for (i = 2; i >= 0; i--) {
            vec_random_direction(jitter, g_group_release_speed_min_b[0] * 0.016666668f, g_group_release_speed_max_b[0] * 0.016666668f);
            FastVecAdd(velocity, velocity, jitter);
            {
                int glowAlpha = g_group_release_glow_alpha[0];
                part_spawn_hero_relative(origin, velocity, g_group_release_particle_type_b[0], glowAlpha, math_random_int_below(255), 0,
                              g_group_release_particle_scale_b[0]);
            }
        }
    }
    inv255 = 1.0f / 255.0f;
    half = 0.5f;
    three = 3.0f;
    FastVecSub(point, g_hero_origin_vec, origin);
    vec_scale_to_length(point, point, -0.3f);
    vec_scale_to_length(step, point, 0.1f);
    FastVecAdd(point, point, origin);
    for (i = 0; i < 4; i++) {
        color = FastTweenColor(g_group_release_color_start[0], g_group_release_color_end[0],
                              math_fabs(half - IntToFloat(255 - ((g_frame_l19_counter[0] + i * 20) & 255)) * inv255));
        alpha = *(u8 *)g_frame_l19_counter;
        if (i & 2)
            alpha *= 2;
        if (i & 1)
            alpha = 255 - alpha;
        spriteAlpha = (u8)alpha;
        part_spawn_fading(point, color, spriteAlpha, g_group_release_fade_param_b[0], g_group_release_fade_param_a[0], 2, 0,
                      (IntToFloat(i) + three) * (moby->scale / *(float *)(((u8 *)moby->pclass) + 0x24)));
        FastVecAdd(point, point, step);
    }
}

/* func_L19_00423548 is in L19_003E9400-g8.c. */

/* func_L19_00423A98 is in L19_003E9400-g8.c. */

/* func_L19_00423CC0 is defined in L19_00423CC0.c. */

extern struct { u8 pad[0x464]; u8 flags[1]; } g_trigger_active_table;
extern int fast_dec_word_timer(void *);
extern float FastCos(float);
extern void FastVecScale(void *, void *, float);
extern void mat_combine_and_store(void *, void *, void *, void *);

/* Moves the object down 6 units along a smooth curve once a linked object is done, and signals another object first. */
void sinking_l19_platform_update(Moby *moby)
{
    SinkingPlatformVars *vars = moby->pvars;
    float oldPos[4] __attribute__((aligned(16)));
    float oldRot[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    int bits;
    float ease;
    qcopy(oldPos, moby->position);
    qcopy(oldRot, moby->rot);
    switch (moby->state) {
    case 0: {
        Moby *other;
        u16 id;
        vars->unk_5C |= 1;
        vars->unk_74 = 0;
        qcopy(vars->unk_60, moby->position);
        if (vars->unk_7C == -1) goto alreadyActive;
        other = (u8 *)((vars->unk_7C << 8) + (int)g_moby_l19_array[0]);
        if (other->state == MOBY_FREE) goto alreadyActive;
        if (other->state == MOBY_DELETED) goto alreadyActive;
        id = (u16)other->uid;
        if (g_trigger_active_table.flags[(s16)id]) goto alreadyActive;
        bits = *((u8 *)(((s16)id >> 1) + (g_current_map_index << 10)) + (int)g_moby_nibble_table);
        if (id & 1) {
            if ((bits >> 4) & 7) goto alreadyActive;
        } else if (bits & 7) goto alreadyActive;
        goto initialize;
    alreadyActive:
        moby->flags |= MOBY_NO_UPDATE;
        moby_set_state(moby, 4, -1);
        break;
    initialize:
        moby->update_dist = 0xFF;
        moby->position[2] -= 6.0f;
        moby_set_state(moby, 1, -1);
        break;
    }
    case 1: {
        Moby *other;
        u16 id;
        other = (u8 *)((vars->unk_7C << 8) + (int)g_moby_l19_array[0]);
        id = (u16)other->uid;
        if (g_trigger_active_table.flags[(s16)id]) goto activate;
        bits = *((u8 *)(((s16)id >> 1) + (g_current_map_index << 10)) + (int)g_moby_nibble_table);
        if (id & 1) {
            if ((bits >> 4) & 7) goto activate;
        } else if (bits & 7) goto activate;
        break;
    activate:
        if (vars->unk_80 != -1)
            ((u8 *)((vars->unk_80 << 8) + (int)g_moby_l19_array[0]))[0xBC] = 1;
        moby_set_state(moby, 2, -1);
        break;
    }
    case 2:
        if (fast_dec_word_timer((u8 *)vars + 0x78)) moby_set_state(moby, 3, -1);
        break;
    case 3:
        vars->unk_74 += 1.0f / vars->unk_70;
        if (vars->unk_74 > 1.0f) vars->unk_74 = 1.0f;
        ease = (FastCos(vars->unk_74 * 3.1415927f) + 1.0f) * 0.5f;
        qzero_nc(delta);
        delta[2] = -6.0f;
        FastVecScale(delta, delta, ease);
        FastVecAdd(moby->position, vars->unk_60, delta);
        if (vars->unk_74 >= 1.0f) moby_set_state(moby, 4, -1);
        break;
    case 4:
        if (vars->unk_80 == -1 || ((u8 *)((vars->unk_80 << 8) + (int)g_moby_l19_array[0]))[0xBC] == 0)
            moby->flags |= MOBY_NO_UPDATE;
        break;
    }
    if (moby->state < 4) {
        FastVecSub(delta, moby->position, oldPos);
        mat_combine_and_store((u8 *)vars + 0x20, delta, oldRot, moby->rot);
    }
}
