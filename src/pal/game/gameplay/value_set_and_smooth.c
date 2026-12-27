#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/ui.h"
#include "game/text.h"

extern u8 g_cheat_big_head_enemies __attribute__((sda));

/* Stores the value (or 1.0f) in the object's float at 0x70, and, when the fifth argument
   is set and that float differs from the one at 0x20, calls joint_turn_update with the object's two
   first arguments, the fourth argument and the pair 0.03f, 0.3f. */
void value_set_and_smooth_pal(void *moby, float *vars, float value, int target, int update_flag)
{
    if (g_cheat_big_head_enemies != 0) {
        vars[28] = value;
    } else {
        vars[28] = 1.0f;
    }
    if (update_flag != 0) {
        if (vars[28] != vars[8]) {
            joint_turn_update(moby, vars, target, 0.0432f, 0.43200004f);
        }
    }
}

/* Looks up a text string by number and passes it with a second value to the first menu panel (PAL). */
void msg_box_show_short_text_id_pal(int first, int second)
{
    resident_msg_box_init_short_alt(GetLocalizedString(first), second);
}

/* Passes three values on to the first menu panel (PAL). */
void value_forward_three_args_pal(int first, int second, int third) {
    msg_box_show_text_id(first, second, third);
}

extern int g_spherical_world_l00 __attribute__((sda));
extern Moby *cam_moby_create_pal(char *self, int a1, int a2, int a3, char *p4, char *p5,
                    float *buf, int b3, float fa, float fb);

/* Walks selected mask bits, evaluates three stored curve components, optionally transforms the vector, and dispatches one object operation per selected bit. */
void part_spawn_masked_debris_pal(Moby *moby, int partMask, float *baseVelocity,
                                        unsigned char flags,
                                        float speed_min, float speed_max, float lift_min, float lift_max)
{
    /* Vector primitives read/write all 16 bytes; retail initializes only xyz. */
    float velocity[4] __attribute__((aligned(16)));
    float angle;
    float speed;
    float randomA;
    float randomB;
    int i;

    for (i = 0; i < 15; i++) {
        if (((partMask >> i) ^ 1) & 1)
            continue;
        angle = math_random_angle();
        speed = math_random_float_range(speed_min, speed_max) * (0.020000001f);
        velocity[0] = FastCos(angle) * speed;
        velocity[1] = FastSin(angle) * speed;
        velocity[2] = 0.0f;
        velocity[2] = math_random_float_range(lift_min, lift_max) * (0.020000001f);
        if (g_spherical_world_l00 != 0)
            matrix_mul_vec3(velocity, velocity, moby->rot_rows);
        FastVecAdd(velocity, velocity, baseVelocity);
        randomA = math_random_float_range(90.0f, 270.0f);
        randomB = math_random_float_range(10.0f, 20.0f);
        cam_moby_create_pal(moby, 2, moby->oclass, i, moby->position, moby->rot,
                velocity, flags, randomA, randomB);
    }
}
