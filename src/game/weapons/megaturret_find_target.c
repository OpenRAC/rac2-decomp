#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "pvars/megaturret.h"
typedef struct __attribute__((packed, aligned(4))) { u64 a; u32 b; } SpawnParams;
typedef struct { char pad[0x10]; Vec4 previous, velocity, direction; char pad40[0xC]; short trigger; char pad4e[6]; int state; char pad58[4]; float timer; char pad60[0x4]; int target; } SpawnRecord;
extern float g_megaturret_target_range __attribute__((sda));
extern SpawnParams g_megaturret_spawn_params;
extern char *SelectBestTargetInCone(void *, void *, float, float, void *, int, int, int, float, float, float, int, void *);
/* Looks for a target for the Megaturret. When it finds one it starts shooting, otherwise it picks a random aim direction. */
void megaturret_find_target(Moby *obj)
{
    Vec4 origin, muzzle_pos;
    SpawnParams params;
    Vec4 angles;
    Vec4 aim_basis[4];
    Vec4 up;
    int target_info;
    MegaturretVars *vars = obj->pvars;
    moby_get_facing_direction(obj->position, &origin);
    moby_transform_joint_to_world(obj, 0, &muzzle_pos);
    if (vars->target == 0) {
        params = g_megaturret_spawn_params;
        vars->target = SelectBestTargetInCone(&muzzle_pos, obj->rot_rows, 2 * PI, 2 * PI, &target_info, 0, 0, 0, g_megaturret_target_range, 0.0f, 0.0f, 0, &params);
        if (vars->target) {
            obj->state = 4;
            vars->recoil = 0.0f;
        }
    }
    if (vars->trigger == 0 && vars->target == 0)
        return;
    {
        Vec4 *direction = &vars->next;
        if (vars->target == 0) {
            up.q = 0;
            up.f[2] = 1.0f;
            qcopy(aim_basis, direction);
            FastVecCross(&aim_basis[1], aim_basis, &up);
            vec_scale_to_length(&aim_basis[1], &aim_basis[1], 1.0f);
            FastVecCross(&aim_basis[2], &aim_basis[1], aim_basis);
            aim_basis[3].f[0] = 0;
            aim_basis[3].f[1] = 0;
            aim_basis[3].f[2] = 0;
            aim_basis[3].f[3] = 1;
            mat_get_euler_angles(&aim_basis, &angles);
            {
                float angle = FastAddRotations(angles.f[2], math_random_signed_float_range(DEG(45), DEG(90)));
                float elevation = math_random_float_range(-0.1f, 0.45f);
                vec_build_spherical_offset(&vars->barrel_offset, 1.0f, angle, elevation);
            }
        }
        qcopy(&vars->initial, direction);
        vars->unk_54 = 0;
        vars->trigger = 0;
    }
}
