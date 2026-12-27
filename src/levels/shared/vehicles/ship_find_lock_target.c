#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/collision.h"

extern void gfx_convert_float_pair_bias_coords(void *, int *, int *, int);
extern Moby *g_target_list_l05[];
typedef struct { int object_class, screen_range; float world_range; } TargetRule;
extern TargetRule g_lock_target_rules[];
extern float g_ship_reticle_size_scale_gp SDATA(D_L05_001B1B1C);
extern float g_ship_sdata_float_param_gp SDATA(D_L05_001B1B18);
extern int g_current_map_index[] __attribute__((sda));
extern CameraSystem g_camera_l05;
extern int g_level_frame_count_l05[] __attribute__((sda));

/* Returns the halfword at +0x46 of the object's class data (+0x24), or 0 when the object or the
   data is missing. */
static __inline__ int target_class(Moby *object)
{
    if (object && object->pclass)
        return object->pclass->type;
    return 0;
}

/* Grid outputs are four separate 32-bit words. The rule table has real 12-byte
 * rows terminated by class -1; neither rule nor object-list extent is invented.
 * The parameter accessor returns a 32-bit target address, matching its C def. */
/* Finds the next enemy the ship can lock onto, one close enough and in clear view. Returns it, or zero if there is none. */
u8 *ship_find_lock_target(void *position, u8 **excluded, u8 *current)
{
    int source_x, source_y, target_x, target_y;
    int i, kind, range;
    float dx, dy, distance;
    u8 **cursor;
    Moby *object;
    TargetInfo *parameters;
    int level_id;
    int n, j;

    gfx_convert_float_pair_bias_coords(position, &source_x, &source_y, 0);
    cursor = g_target_list_l05;
    for (; (object = *cursor) != 0; cursor++) {
        if (!object->in_view)
            continue;
        parameters = (u8 *)moby_get_target_info(object);
        if (!parameters || parameters->health <= 0.0f)
            continue;
        kind = target_class(object);
        if (kind != 5 && kind != 15)
            continue;
        if (excluded) {
            for (n = 0; excluded[n] && object != excluded[n]; n++) {}
            if (excluded[n])
                continue;
        }
        gfx_convert_float_pair_bias_coords(object->position, &target_x, &target_y, 0);
        dx = IntToFloat(subtract_integer_with_clamp(target_x - source_x));
        dy = IntToFloat(subtract_integer_with_clamp(target_y - source_y));
        do {
            range = 40;
            i = 0;
scan1:
            if (g_lock_target_rules[i].object_class == -1)
                break;
            if (object->oclass == g_lock_target_rules[i].object_class) {
                range = g_lock_target_rules[i].screen_range;
                break;
            }
            i++;
            goto scan1;
        } while (0);
        if (!(dx < g_ship_reticle_size_scale_gp + (float)range) || !(dy < g_ship_reticle_size_scale_gp + (float)range))
            continue;
        distance = g_ship_sdata_float_param_gp;
        do {
            j = 0;
            level_id = g_current_map_index[0];
scan2:
            if (g_lock_target_rules[j].object_class == -1)
                goto scan2_done;
            if (g_lock_target_rules[j].object_class == object->oclass) {
                distance = g_lock_target_rules[j].world_range;
                break;
            }
            j++;
            goto scan2;
        } while (0);
scan2_done:
        if (level_id != LEVEL_YEEDIL && distance < fast_vec_dist(g_camera_l05.pos, object->position))
            continue;
        if (current && current == object && g_level_frame_count_l05[0] % 3 != 0)
            return object;
        if (!CollLine(g_camera_l05.pos, object->position, 16, object, 0))
            return object;
    }
    return 0;
}
