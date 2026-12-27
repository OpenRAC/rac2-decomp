#include "common.h"
#include "units.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/math.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/sliding_gate.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern void enemy_init_state_pal(u8 *a0, s32 a1, s32 a2);
extern void security_robot_init_pal(u8 *a0, s32 a1, s32 a2);
extern void smasher_robot_init_pal(u8 *a0, s32 a1, s32 a2);
extern void flamethrower_robot_init_pal(u8 *a0, s32 a1, s32 a2);
extern void drone_init_state_pal(u8 *a0, s32 a1, s32 a2);
extern void path_mover_reset_pal(u8 *a0, s32 a1);
extern u32 g_joba_child_offset_step __attribute__((sda));

/* Places the measured point on the state's three vertices, then walks them: each one gets
   its angle to the shared origin and the class call its identifier names. */
void joba_place_child_mobys_pal(u8 *moby) {
    Moby *parent = moby;
    SlidingGateVars *vars = parent->pvars;
    Moby *child;
    f32 spawn_point[4];
    s32 delay;
    s32 i;

    spawn_point[0] = 0.0f;
    spawn_point[1] = -9.0f;
    spawn_point[2] = -3.0f;
    spawn_point[3] = 0.0f;
    matrix_mul_vec3(spawn_point, spawn_point, parent->rot_rows);
    FastVecAdd(spawn_point, spawn_point, parent->position);

    if ((u8 *)vars->child_10 != 0) {
        vars->child_10->position[0] = spawn_point[0] - 2.0f;
        vars->child_10->position[1] = spawn_point[1];
        vars->child_10->position[2] = spawn_point[2];
        vars->child_10->position[3] = spawn_point[3];
    }
    if ((u8 *)vars->child_14 != 0) {
        vars->child_14->position[0] = spawn_point[0];
        vars->child_14->position[1] = spawn_point[1] + 1.0f;
        vars->child_14->position[2] = spawn_point[2];
        vars->child_14->position[3] = spawn_point[3];
    }
    if ((u8 *)vars->child_18 != 0) {
        vars->child_18->position[0] = spawn_point[0];
        vars->child_18->position[1] = spawn_point[1] - 1.0f;
        vars->child_18->position[2] = spawn_point[2];
        vars->child_18->position[3] = spawn_point[3];
    }

    child = (u8 *)vars->child_10;
    delay = 0;
    for (i = 0; i < 3; i++) {
        if (i == 1) {
            child = (u8 *)vars->child_14;
        }
        if (i == 2) {
            child = (u8 *)vars->child_18;
        }
        if (child == 0) {
            continue;
        }
        *(s32 *)child->rot = 0;
        child->rot[1] = 0.0f;
        child->rot[2] = fast_arc_tan(g_hero.motion.pos[0] - child->position[0],
                                          g_hero.motion.pos[1] - child->position[1]);
        child->rot[3] = 0;
        euler_rotation_basis(child->rot_rows, child->rot);
        switch (child->oclass) {
        case MOBY_CLASS_SECURITY_ROBOT:
            security_robot_init_pal(child, delay, 0);
            break;
        case MOBY_CLASS_SMASHER_ROBOT:
            smasher_robot_init_pal(child, delay, 0);
            break;
        case MOBY_CLASS_FLAMETHROWER_ROBOT:
            flamethrower_robot_init_pal(child, delay, 0);
            break;
        case MOBY_CLASS_DRONE:
            child->position[2] += 0.5f;
            drone_init_state_pal(child, FloatToInt((f32)delay * PER_SEC(10)), 0);
            break;
        case MOBY_CLASS_JOBA_COMBAT_ACTOR:
            path_mover_reset_pal(child, delay);
            break;
        case MOBY_CLASS_FLYING_ENEMY_2:
            enemy_init_state_pal(child, delay, 0);
            break;
        }
        delay += PAL_FRAMES(g_joba_child_offset_step);
    }

    vars->child_10 = 0;
    vars->child_14 = 0;
    vars->child_18 = 0;
}
