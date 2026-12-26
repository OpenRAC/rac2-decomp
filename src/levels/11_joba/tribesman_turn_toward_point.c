#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TribesmanVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x258];
    /* 0x27C */ f32 brake;
    /* 0x280 */ void *unk_280;
    /* 0x284 */ u8 pad_284[0x29C];
    /* 0x520 */ s32 node_index;
    /* 0x524 */ u8 pad_524[0x14];
    /* 0x538 */ f32 unk_538;
    /* 0x53C */ s32 unk_53C;
} TribesmanVars;

extern void FastVecSub(f32 *, f32 *, f32 *);
extern f32 FastVecLength(f32 *);
extern void vec_scale_to_length(f32 *, f32 *, f32);
extern void FastVecAdd(f32 *, f32 *, f32 *);
extern f32 FastDiffRots(f32, f32);
extern int moby_move_over_ground(char *, char *, char *, f32, f32, f32, f32, int);
extern f32 ApproachValue(f32 *, f32, f32);
extern float math_step_value_toward_target(f32 *, char *, f32, f32, f32, f32);
extern f32 math_approach_target_with_direction_mode(char *, f32, f32, f32, f32, char *, int);
extern int ComputeRegionRouteHeading(char *, int, f32 *, char *, int, char *, char *, f32, f32);

/* Turns the object toward the point the caller names: it measures the angle between the
   object's own direction and that point, keeps the two angles it stores in its state, and
   reports whether the state changed. */
int tribesman_turn_toward_point(Moby *object, char *point, f32 value, f32 rate, f32 limit, f32 extra)
{
    TribesmanVars *vars = object->pvars;
    f32 toTarget[4];
    f32 scaled[4];
    f32 nextPos[4];
    f32 speedOut = 0.0f;
    f32 targetAngle;
    f32 distance;
    f32 stepRate;
    int result = 0;

    FastVecSub(toTarget, (f32 *)point, object->position);
    toTarget[2] = 0.0f;
    distance = FastVecLength(toTarget);
    stepRate = rate * 0.0008333333535119891f;
    if (limit < distance) {
        int nodeIndex = vars->node_index;

        targetAngle = 0.0f;
        ComputeRegionRouteHeading(object->position, (int)point, &targetAngle, (char *)vars + 0x320, nodeIndex, (char *)vars + 0x530,
                          (char *)vars + 0x534, extra, 0.4f);
        math_approach_target_with_direction_mode(&object->rot[2], targetAngle, 0.006981317885220051f,
                      0.0034906589426100254f, 0.20943954586982727f, &vars->brake, 0);
        if (FastDiffRots(object->rot[2], targetAngle) < 0.52359885f) {
            math_step_value_toward_target(&speedOut, &vars->unk_538, distance, stepRate, stepRate, rate * 0.01666666753590107f);
        } else {
            vars->unk_538 = 0.0f;
        }
    } else {
        math_approach_target_with_direction_mode(&object->rot[2], value, 0.006981317885220051f, 0.2f,
                      0.20943954586982727f, &vars->brake, 0);
        ApproachValue(&vars->unk_538, 0.0f, stepRate);
        if (vars->unk_538 == 0.0f) {
            if (FastDiffRots(object->rot[2], value) < 0.0872664749622345f) {
                vars->brake = 0.0f;
                result = 1;
            }
        }
    }
    vec_scale_to_length(scaled, object->rot_rows, vars->unk_538);
    FastVecAdd(nextPos, scaled, object->position);
    if (moby_move_over_ground(object, object->position, (char *)nextPos, 0.75f, 0.75f, 0.4f,
                     0.52359885f, 0) == 0) {
        vars->unk_53C = vars->unk_53C + 1;
    }
    /* The counter at +0x53C wraps at 0x1E, and the object then reports the change. */
    if (vars->unk_53C < 0x1E) {
        goto done;
    }
    vars->unk_53C = 0;
    result = 1;
done:
    return result;
}

extern void func_003315A0(char *object, char *p);
extern void func_00300180(char *p);
extern void func_003357E0(char *object, char *p, int kind, float f12, float f13);
extern void func_00338398(char *object, char *p, int kind, int a3, float f12);

/* re-arms the object's two guard nodes and restarts its measurement window */
void tribesman_rearm_guard_nodes(Moby *object)
{
    char *vars = object->pvars;

    func_003315A0(object, vars + 0x50);
    func_00300180(vars + 0x260);
    func_00300180(vars + 0x26);
    if (object->state_time <= 0xFFFE)
        object->state_time = object->state_time + 1;
    func_003357E0(object, vars + 0x2A0, 4, 0.03f, 0.3f);
    func_00338398(object, vars + 0x2A0, 4, 1, 3.5f);
}

extern s16 *g_group_id_lists[];
extern int g_moby_l11_table __attribute__((sda));

/* Walks the object's group list and, for every live member of class 0xCF5 (Joba Tribesman) or 0xCF6,
   marks it (0x266 = 1) and counts the visit at 0x560; class 0xCF5 members also count
   at 0x584 while the object's own state value at +0x20 is at most zero. */
void tribesman_alert_group(char *object)
{
    s16 *list;
    s16 *cursor;
    char *mobyTable;
    Moby *member;
    char *vars;

    if (((u8 *)object)[0x21] == 0xFF) {
        return;
    }
    list = g_group_id_lists[((u8 *)object)[0x21]];
    object = *(char **)(object + 0x68);
    if (list == 0) {
        return;
    }
    mobyTable = (char *)g_moby_l11_table;
    cursor = list;
    do {
        member = mobyTable + ((*(u16 *)cursor & 0x7FFF) << 8);
        if (((s8 *)member)[0x20] >= 0 && member->oclass == MOBY_CLASS_JOBA_TRIBESMAN) {
            vars = member->pvars;
            *(u16 *)(vars + 0x266) = 1;
            *(int *)(vars + 0x560) += 1;
            if (*(f32 *)(object + 0x20) <= 0.0f) {
                *(int *)(vars + 0x584) += 1;
            }
        }
        if (((s8 *)member)[0x20] >= 0 && member->oclass == 0xCF6 /* moby class 3318 */) {
            vars = member->pvars;
            *(u16 *)(vars + 0x266) = 1;
            *(int *)(vars + 0x560) += 1;
        }
    } while (*cursor++ >= 0);
}

extern char *func_0032F000(char *cursor, int a1, int a2);

/* ticks the object's clock down by the rate the linked node states */
int tribesman_tick_linked_clock(Moby *object)
{
    TribesmanVars *vars = object->pvars;
    char *node = func_0032F000(vars->unk_280, 0x10000, 0);

    if (node != 0) {
        vars->unk_20 = vars->unk_20 - *(float *)(node + 0x2C);
        return 1;
    }
    return 0;
}
