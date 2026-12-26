#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateCuboidTriggeredMobyVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ f32 unk_70[4];
    /* 0x80 */ f32 unk_80[4];
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ u8 pad_9C[0x4];
    /* 0xA0 */ s32 cuboid_index;
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ f32 unk_AC;
    /* 0xB0 */ s32 unk_B0;
    /* 0xB4 */ u8 pad_B4[0x4];
    /* 0xB8 */ s32 unk_B8;
} UpdateCuboidTriggeredMobyVars;

extern void moby_set_state(char *, int, int);
extern void matrix_mul_vec3(void *, void *, void *);
extern char *g_moby_pool_base_copy __attribute__((sda));
extern int IsPointInCuboid(void *, int);
extern int PlayMobySound(int, int, void *);
extern float FastCos(float);
extern float math_move_angle_toward_target(float, float, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void euler_rotation_basis(void *, void *);
extern float FastAddRotations(float, float);
extern void mat_combine_and_store(void *, void *, void *, void *);


/* Moves and rotates a moby between two poses while a cuboid trigger is occupied. */
void UpdateCuboidTriggeredMoby(Moby *moby)
{
    float oldPosition[4], oldRotation[4], offset[4], rotationMatrix[12];
    UpdateCuboidTriggeredMobyVars *vars = moby->pvars;

    qcopy_nc(oldPosition, moby->position);
    qcopy_nc(oldRotation, moby->rot);
    ++moby->state_time;
    switch (moby->state) {
    case 0:
        if ((unsigned short)((unsigned short)moby->oclass - 0xA6A) < 2 ||
            moby->oclass == 0xAA0 /* moby class 2720 */ || moby->oclass == 0xAA1 /* moby class 2721 */)
            moby->flags |= 0x800;
        qcopy_nc(vars->unk_60, moby->position);
        qcopy_nc(vars->unk_70, moby->rot);
        vars->unk_AC = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (IsPointInCuboid(&g_hero.motion, vars->cuboid_index)) {
            if (!vars->unk_B8) PlayMobySound(0, 0, moby);
            moby_set_state(moby, 2, -1);
        }
        if (vars->unk_B0 != -1) {
            char *other = g_moby_pool_base_copy + (vars->unk_B0 << 8);
            if (other && *(unsigned char *)(other + 0x20) != 254 && *(unsigned char *)(other + 0x20) != 253 &&
                IsPointInCuboid(other + 0x10, vars->cuboid_index)) {
                if (!vars->unk_B8) PlayMobySound(0, 0, moby);
                moby_set_state(moby, 2, -1);
            }
        }

        break;
    case 2: {
        float t;

        vars->unk_AC += 1.0f / vars->unk_A4;
        if (vars->unk_AC > 1.0f) vars->unk_AC = 1.0f;
        else if (vars->unk_AC < 0.0f) vars->unk_AC = 0.0f;
        t = 1.0f - FastCos(vars->unk_AC * 3.1415927410125732f);
        t *= 0.5f;
        FastVecScale(offset, vars->unk_80, t);
        euler_rotation_basis(rotationMatrix, vars->unk_70);
        matrix_mul_vec3(offset, offset, rotationMatrix);
        FastVecAdd(moby->position, vars->unk_60, offset);
        moby->rot[2] = math_move_angle_toward_target(vars->unk_70[2], FastAddRotations(vars->unk_70[2], vars->unk_98), t);
        moby->rot[1] = math_move_angle_toward_target(vars->unk_70[1], FastAddRotations(vars->unk_70[1], vars->unk_94), t);
        moby->rot[0] = math_move_angle_toward_target(vars->unk_70[0], FastAddRotations(vars->unk_70[0], vars->unk_90), t);
        if (vars->unk_AC >= 1.0f) moby_set_state(moby, 3, -1);

        break;
    }
    case 3:
        if (!vars->unk_A8 && !IsPointInCuboid(&g_hero.motion, vars->cuboid_index)) {
            if (vars->unk_B0 != -1) {
                char *other = g_moby_pool_base_copy + (vars->unk_B0 << 8);
                if (!other || *(unsigned char *)(other + 0x20) == 254 || *(unsigned char *)(other + 0x20) == 253 ||
                    IsPointInCuboid(other + 0x10, vars->cuboid_index))
                    goto clear;
            }
            if (!vars->unk_B8) PlayMobySound(0, 0, moby);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4: {
        float t;

        vars->unk_AC -= 1.0f / vars->unk_A4;
        if (vars->unk_AC > 1.0f) vars->unk_AC = 1.0f;
        else if (vars->unk_AC < 0.0f) vars->unk_AC = 0.0f;
        t = 1.0f - FastCos(vars->unk_AC * 3.1415927410125732f);
        t *= 0.5f;
        FastVecScale(offset, vars->unk_80, t);
        euler_rotation_basis(rotationMatrix, vars->unk_70);
        matrix_mul_vec3(offset, offset, rotationMatrix);
        FastVecAdd(moby->position, vars->unk_60, offset);
        moby->rot[2] = math_move_angle_toward_target(vars->unk_70[2], FastAddRotations(vars->unk_70[2], vars->unk_98), t);
        moby->rot[1] = math_move_angle_toward_target(vars->unk_70[1], FastAddRotations(vars->unk_70[1], vars->unk_94), t);
        moby->rot[0] = math_move_angle_toward_target(vars->unk_70[0], FastAddRotations(vars->unk_70[0], vars->unk_90), t);
        if (vars->unk_AC >= 1.0f) moby_set_state(moby, 1, -1);

        if (IsPointInCuboid(&g_hero.motion, vars->cuboid_index)) {
            if (!vars->unk_B8) PlayMobySound(0, 0, moby);
            moby_set_state(moby, 2, -1);
        }
        if (vars->unk_B0 != -1) {
            char *other = g_moby_pool_base_copy + (vars->unk_B0 << 8);
            if (other && *(unsigned char *)(other + 0x20) != 254 && *(unsigned char *)(other + 0x20) != 253 &&
                IsPointInCuboid(other + 0x10, vars->cuboid_index)) {
                if (!vars->unk_B8) PlayMobySound(0, 0, moby);
                moby_set_state(moby, 2, -1);
            }
        }

        break;
    }
    default:
        break;
    }
clear:
    moby->unk_BC = 0;
    if (vars->unk_B0 != -1) {
        char *other = g_moby_pool_base_copy + (vars->unk_B0 << 8);
        if (!other || *(unsigned char *)(other + 0x20) == 254 || *(unsigned char *)(other + 0x20) == 253) vars->unk_B0 = -1;
    }
    if (moby->state < 5) {
        FastVecSub(offset, moby->position, oldPosition);
        mat_combine_and_store((char *)vars + 0x20, offset, oldRotation, moby->rot);
    }
}
