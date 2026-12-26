#include "common.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"

extern int g_moby_destroy_flag __attribute__((sda));


/* Run the shared per-object pass once a level latch is set. */
/* Per-frame update for moby class 3361: removes the object once the level flag is set. */
void moby_destroy_when_level_flag(int moby)
{
    if (g_moby_destroy_flag != 0)
        DeleteMoby(moby);
}

extern float g_spin_x_rate __attribute__((sda));
extern float g_spin_y_rate __attribute__((sda));
extern float g_bob_l07_amplitude __attribute__((sda));
extern float g_rotation_base_step __attribute__((sda));
extern float g_rotation_step_a __attribute__((sda));
extern float g_rotation_step_b __attribute__((sda));
extern float g_motion_rate __attribute__((sda));
extern float g_motion_maximum __attribute__((sda));
extern float g_motion_scale __attribute__((sda));
extern float g_turn_l07_limit __attribute__((sda));
extern float g_turn_accel_limit __attribute__((sda));

/* Steer the object's anchor toward its target (relative to the attached object when there is
   one) with a speed-limited, frame-scaled step, update the angular state, and return the
   remaining distance to the target (the caller compares it with 3.0). */
extern float weapon_compute_shot_launch_speed(float *a, float *b, float *out, float d, float e);
extern float g_debris_l07_gravity __attribute__((sda));
extern float g_debris_speed __attribute__((sda));
extern float g_debris_l07_scale_factor __attribute__((sda));

/* The spawned object and its state block, as far as func_L07_003F43E0 uses them. */
typedef struct {
    char pad00[0x10];
    float pos[4];          /* 0x10 */
    char pad20[0x04];
    char *pClass;          /* 0x24: class data; +0x24 is its base scale */
    char pad28[0x04];
    float scale;           /* 0x2C */
    char pad30[0x04];
    unsigned short flags;  /* 0x34 */
    char pad36[0x32];
    char *pVars;           /* 0x68 */
    char pad6C[0x54];
    float mtx[12];         /* 0xC0 */
    float rot[4];          /* 0xF0 */
} F43E0Moby;

typedef struct {
    float offset[4];       /* 0x00 */
    float vel[4];          /* 0x10 */
    char *owner;           /* 0x20 */
    char pad24[0x10];
    float x34;             /* 0x34 */
} F43E0Vars;

/* Spawn an object of class 0xE1D at POS with a random rotation and the class scale, then aim it
   at TARGET: velocity toward the target at the configured speed, with the vertical component of
   a ballistic arc under the configured gravity (both per 60 Hz frame). With an owner, the
   velocity and the offset from the owner are kept in the owner's frame. Returns the object. */
char *SpawnBallisticMoby(char *parent, char *owner, char *spawn_pos, char *target_pos, float extra_value)
{
    F43E0Moby *obj = (F43E0Moby *)CreateMoby(0xE1D /* moby class 3613 */);

    if (obj != 0) {
        F43E0Vars *vars;
        float speed, gravity;
        float buf[16];

        moby_init_child_from_parent(obj, parent);
        qcopy(obj->pos, spawn_pos);
        obj->rot[2] = math_random_angle();
        obj->rot[0] = math_random_angle();
        euler_rotation_basis(obj->mtx, obj->rot);
        obj->flags |= 0x100;
        vars = (F43E0Vars *)obj->pVars;
        obj->scale = *(float *)(obj->pClass + 0x24) * g_debris_l07_scale_factor;
        speed = g_debris_speed * (1.0f / 60.0f);
        gravity = g_debris_l07_gravity * (1.0f / 3600.0f);
        vars->owner = owner;
        FastVecSub(vars->vel, target_pos, obj->pos);
        vec_set_length_xy(vars->vel, vars->vel, speed);
        vars->vel[2] = weapon_compute_shot_launch_speed(obj->pos, (float *)target_pos, 0, speed, -gravity);
        vars->vel[3] = gravity;
        vars->x34 = extra_value;
        if (owner != 0) {
            matrix_from_basis_rows(buf, owner + 0xC0);
            matrix_mul_vec3(vars->vel, vars->vel, buf);
            FastVecSub(vars->offset, obj->pos, owner + 0x10);
            matrix_mul_vec3(vars->offset, vars->offset, buf);
        }
    }
    return (char *)obj;
}
