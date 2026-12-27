#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/camera.h"
#include "vector_math.h"
#include "game/hero.h"

#include "moby_classes.h"
#include "pvars/siberius_beam.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef struct {
    float offset[4];       /* 0x00 */
    float vel[4];          /* 0x10 */
    char *owner;           /* 0x20 */
    char pad24[0x10];
    float x34;             /* 0x34 */
} F43E0Vars;

extern float g_debris_gravity_l07 __attribute__((sda));
extern float g_debris_speed __attribute__((sda));
extern float g_debris_scale_factor_l07 __attribute__((sda));

/* Spawn an object of class 0xE1D at POS with a random rotation and the class scale, then aim it
   at TARGET: velocity toward the target at the configured speed, with the vertical component of
   a ballistic arc under the configured gravity (both per 60 Hz frame). With an owner, the
   velocity and the offset from the owner are kept in the owner's frame. Returns the object. */
char *SpawnBallisticMoby_pal(char *parent, char *owner, char *spawn_pos, char *target_pos, float extra_value)
{
    Moby *obj = CreateMoby(MOBY_CLASS_SPARK_TRAIL_SHOT);

    if (obj != 0) {
        F43E0Vars *vars;
        float speed, gravity;
        float buf[16];

        moby_init_child_from_parent(obj, parent);
        qcopy(obj->position, spawn_pos);
        obj->rot[2] = math_random_angle();
        obj->rot[0] = math_random_angle();
        euler_rotation_basis(obj->rot_rows[0], obj->rot);
        obj->flags |= MOBY_OWN_MATRIX;
        vars = (F43E0Vars *)(char *)obj->pvars;
        obj->scale = obj->pclass->scale * g_debris_scale_factor_l07;
        speed = g_debris_speed * (0.020000001f);
        gravity = g_debris_gravity_l07 * (0.00040000002f);
        vars->owner = owner;
        FastVecSub(vars->vel, target_pos, obj->position);
        vec_set_length_xy(vars->vel, vars->vel, speed);
        vars->vel[2] = weapon_compute_shot_launch_speed(obj->position, target_pos, 0, speed, -gravity);
        vars->vel[3] = gravity;
        vars->x34 = extra_value;
        if (owner != 0) {
            matrix_from_basis_rows(buf, owner + 0xC0);
            matrix_mul_vec3(vars->vel, vars->vel, buf);
            FastVecSub(vars->offset, obj->position, owner + 0x10);
            matrix_mul_vec3(vars->offset, vars->offset, buf);
        }
    }
    return obj;
}

extern f32 g_bomb_scale __attribute__((sda));
extern f32 g_beam_fade_in_rate __attribute__((sda));
extern f32 g_beam_fade_out_rate __attribute__((sda));
extern f32 g_beam_spin_rate __attribute__((sda));
extern void beam_get_end_points(void *a, void *b, void *c);
extern s32 coll_cast_object_line(void *a, void *b, void *c, s32 d, f32 e, f32 f, s32 g, s32 h, s32 i);
extern char DrawSegmentedBeam[];
extern f32 g_bomb_scale __attribute__((sda));

/* Advances the object's own state: three step kinds by the 0x20 flag, then the shared
   spin and the two sampled vectors. */
void beam_update_pal(Moby *moby)
{
    Moby *beam_moby = moby;
    SiberiusBeamVars *vars = moby->pvars;
    u8 state = moby->state;
    f32 start_point[4];
    f32 end_point[4];

    switch (state) {
    case 0:
        {
            u32 frame_count = beam_moby->state_time + 1;

            beam_moby->state_time = frame_count;
            if ((u16)frame_count == 1) {
                break;
            }
            ApproachValue(&vars->strength, 1.0f, g_beam_fade_in_rate * (0.020000001f));
            if (1.0f <= vars->strength) {
                moby_set_state(beam_moby, 1, -1);
            }
        }
        break;
    case 1:
        ApproachValue(&vars->strength, 0.0f, g_beam_fade_out_rate * (0.020000001f));
        if (vars->strength <= 0.0f) {
            DeleteMoby(beam_moby);
            return;
        }
        break;
    }
    vars->angle = FastAddRotations(vars->angle, g_beam_spin_rate * PAL_SPEED(DEG_PER_SEC(1)));
    gfx_add_draw_callback_first(DrawSegmentedBeam, beam_moby);
    if (0.333f < vars->strength) {
        beam_get_end_points(beam_moby, start_point, end_point);
        coll_cast_object_line(beam_moby->parent, start_point, end_point, 1, vars->distance, 1.0f, 0, 1, 0);
    }
}
