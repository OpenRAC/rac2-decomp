#include "common.h"
#include "pvars/joba_tribesman.h"
#include "pvars/tribe_fighter.h"
#include "structs/moby.h"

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
    JobaTribesmanVars *vars = object->pvars;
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
        ComputeRegionRouteHeading(object->position, (int)point, &targetAngle, vars->route_nodes, nodeIndex, &vars->route_node,
                          &vars->route_next, extra, 0.4f);
        math_approach_target_with_direction_mode(&object->rot[2], targetAngle, 0.006981317885220051f,
                      0.0034906589426100254f, 0.20943954586982727f, &vars->brake, 0);
        if (FastDiffRots(object->rot[2], targetAngle) < 0.52359885f) {
            math_step_value_toward_target(&speedOut, &vars->walk_speed, distance, stepRate, stepRate, rate * 0.01666666753590107f);
        } else {
            vars->walk_speed = 0.0f;
        }
    } else {
        math_approach_target_with_direction_mode(&object->rot[2], value, 0.006981317885220051f, 0.2f,
                      0.20943954586982727f, &vars->brake, 0);
        ApproachValue(&vars->walk_speed, 0.0f, stepRate);
        if (vars->walk_speed == 0.0f) {
            if (FastDiffRots(object->rot[2], value) < 0.0872664749622345f) {
                vars->brake = 0.0f;
                result = 1;
            }
        }
    }
    vec_scale_to_length(scaled, object->rot_rows, vars->walk_speed);
    FastVecAdd(nextPos, scaled, object->position);
    if (moby_move_over_ground(object, object->position, (char *)nextPos, 0.75f, 0.75f, 0.4f,
                     0.52359885f, 0) == 0) {
        vars->stuck_frames = vars->stuck_frames + 1;
    }
    /* The counter at +0x53C wraps at 0x1E, and the object then reports the change. */
    if (vars->stuck_frames >= 0x1E) {
        vars->stuck_frames = 0;
        result = 1;
    }
    return result;
}

extern void func_003315A0(char *object, char *p);
extern void func_00300180(char *p);
extern void func_003357E0(char *object, char *p, int kind, float f12, float f13);
extern void func_00338398(char *object, char *p, int kind, int a3, float f12);

/* re-arms the object's two guard nodes and restarts its measurement window */
void tribesman_rearm_guard_nodes(Moby *object)
{
    JobaTribesmanVars *vars = object->pvars;

    func_003315A0(object, (char *)vars + 0x50);
    func_00300180(&vars->attack_delay);
    func_00300180(&vars->info.hit_timer);
    if (object->state_time <= 0xFFFE)
        object->state_time = object->state_time + 1;
    func_003357E0(object, &vars->joint4_turn, 4, 0.03f, 0.3f);
    func_00338398(object, &vars->joint4_turn, 4, 1, 3.5f);
}

extern s16 *g_group_id_lists[];
extern int g_moby_l11_table __attribute__((sda));

/* Walks the object's group list and, for every live member of class 0xCF5 (Joba Tribesman) or 0xCF6,
   marks it (0x266 = 1) and counts the visit at 0x560; class 0xCF5 members also count
   at 0x584 while the object's own state value at +0x20 is at most zero. */
void tribesman_alert_group(Moby *object)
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
    object = object->pvars;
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
            if (*(f32 *)((char *)object + 0x20) <= 0.0f) {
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
    TribeFighterVars *vars = object->pvars;
    char *node = func_0032F000((void *)vars->child_280, 0x10000, 0);

    if (node != 0) {
        vars->info.health = vars->info.health - *(float *)(node + 0x2C);
        return 1;
    }
    return 0;
}
