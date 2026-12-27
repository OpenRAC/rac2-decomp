#include "common.h"
#include "structs/camera.h"
#include "pvars/muckdweller.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"

extern CameraSystem g_camera_l01;
extern int g_level_frame_count_l01 __attribute__((sda));
extern Moby *g_moby_pool_start_l01 __attribute__((sda));
extern float level_get_water_height(void);
extern void muckdweller_alert_group(Moby *), part_spawn_moving_bubbles(void *);
extern int weapon_select_aim_target(void *, int, float, float, void *, int);

/* Refresh linked targets and choose the nearest live member of the object's group. */
void muckdweller_update_targeting(Moby *object)
{
    MuckdwellerVars *state = object->pvars;
    Moby *linked;
    Moby *cursor;
    float nearest, distance, floor;
    object->scale = object->pclass->scale * 1.5f;
    if (object->in_view && fast_vec_dist(object->position, g_camera_l01.pos) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 0x16;
    }
    if (moby_apply_damage_to_object(object, &state->reaction.fade.timer, 0)) {
        state->reaction.area_path = state->info.health <= 0 ? -1 : state->move.area_path;
        muckdweller_alert_group(object);
    }
    weapon_select_aim_target(object, state->aim_target, 0, 0, 0, 0);
    if (state->linked_moby != -1) {
        linked = &g_moby_pool_start_l01[state->linked_moby];
        if (linked && linked->state != 0xfe && linked->state != 0xfd)
            state->aim.moby = linked;
    }
    if (object->behavior >= MUCKDWELLER_IS_ON_LAND && (state->aim.found == 1 || state->linked_moby != -1) && state->move.area_path != -1) {
        if (state->path_c != -1) state->aim_target = state->path_c;
        if (state->chase_path != -1) state->move.area_path = state->chase_path;
        *(VecQuad *)state->target_390 = ((Vec4 *)(state->aim.moby->position))->q;
    }
    if (object->group != MOBY_NO_GROUP && *((int *)state->group_stage) != g_level_frame_count_l01) {
        if (*((int *)state->target_uid) == -1 || g_level_frame_count_l01 - 10 > *((int *)state->group_stage)) {
            *(s32 *)state->target_uid = -1;
            nearest = 100000.0f;
            GetFirstMobyInGroup(&cursor, object->group, 0, 0);
            while (cursor) {
                if (cursor->oclass == object->oclass) {
                    distance = vec_distance_xy(cursor->position, g_hero.motion.pos);
                    if (distance < nearest && cursor->behavior == 3 && cursor->state != 4) {
                        *(s32 *)state->target_uid = cursor->uid;
                        nearest = distance;
                    }
                }
                GetNextMobyInGroup(&cursor, cursor, 0, 0);
            }
            *(s32 *)state->group_stage = g_level_frame_count_l01;
        }
    }
    if (object->in_view) {
        floor = level_get_water_height();
        if (object->position[2] <= floor - 0.3f && (object->behavior > MUCKDWELLER_WAITS || math_random_int_below(9) == 0))
            part_spawn_moving_bubbles(object);
    }
}
