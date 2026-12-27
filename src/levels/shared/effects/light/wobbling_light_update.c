#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "structs/point_light.h"

/* g_wobbling_light_rotation is read both ways: its first float through $gp (the _gp view, also the address passed to
   euler_rotation_basis), the other fields absolutely. */
typedef struct { float x, y, z; int flags; } Rotation;
typedef struct { Vec4f rows[3]; } Matrix;
extern int g_wobbling_light_slot __attribute__((sda));
extern PointLight g_point_lights_l05[];
extern Rotation g_wobbling_light_rotation;
extern Rotation g_wobbling_light_rotation_gp SDATA(D_L05_001B34E0);
extern Vec4f g_light_spot_sum;
extern float g_light_spot_count;

/* Moves a small light next to the object with a wobble. When other objects have added to the shared light spot it also places a brighter, larger light there. */
void wobbling_light_update(Moby *object)
{
    Vec4f value;
    Matrix rotation;
    PointLight *entry = (char *)&g_point_lights_l05[g_wobbling_light_slot];
    char *position = object->position;
    char *output = entry->position;
    g_wobbling_light_rotation.flags = 0;
    g_wobbling_light_rotation_gp.x = FastAddRotations(g_wobbling_light_rotation_gp.x, 0.1f);
    g_wobbling_light_rotation.y = FastAddRotations(g_wobbling_light_rotation.y, 0.09f);
    g_wobbling_light_rotation.z = FastAddRotations(g_wobbling_light_rotation.z, 0.11f);
    vec_clear_128(&value);
    value.x = 0.4f;
    euler_rotation_basis(&rotation, &g_wobbling_light_rotation_gp);
    matrix_mul_vec3(&value, &value, &rotation);
    FastVecAdd(&value, &value, position);
    qcopy(output, &value);
    entry->radius = 3.0f;
    if (g_light_spot_count > 0.0f) {
        divide_vector_xyz(&g_light_spot_sum, &g_light_spot_sum, g_light_spot_count);
        FastVecSub(&g_light_spot_sum, &g_light_spot_sum, position);
        vec_scale_to_length(&g_light_spot_sum, &g_light_spot_sum, 5.0f);
        FastVecAdd(&g_light_spot_sum, &g_light_spot_sum, position);
        qcopy(output, &g_light_spot_sum);
        entry->radius = 10.0f;
    } else {
        entry->radius = 0.0f;
    }
    vec_clear_128(&g_light_spot_sum);
    g_light_spot_count = 0.0f;
}
