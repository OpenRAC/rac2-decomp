#include "common.h"
#include "pvars/muckdweller.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern Vec4 g_camera_l01_position;
extern int g_oozla_intro_stage __attribute__((sda));
extern char *g_moby_l01_table __attribute__((sda));
extern float fast_vec_dist(void *, void *), vec_distance_xy(void *, void *), level_get_water_height(void);
extern void moby_update_ground_check(void *), muckdweller_alert_group(int), part_spawn_moving_bubbles(void *);
extern int moby_apply_damage_to_object(void *, void *, int), math_random_int_below(int);
extern int weapon_select_aim_target(void *, int, void *, int, float, float);
extern int GetFirstMobyInGroup(char **, int, int, int), GetNextMobyInGroup(char **, char *, int, int);

/* Refresh linked targets and choose the nearest live member of the object's group. */
void muckdweller_update_targeting(Moby *object)
{
    MuckdwellerVars *state = object->pvars;
    char *linked;
    Moby *cursor;
    float nearest, distance, floor;
    object->scale = object->pclass->scale * 1.5f;
    if (object->in_view && fast_vec_dist(object->position, &g_camera_l01_position) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 0x16;
    }
    if (moby_apply_damage_to_object(object, &state->reaction.fade.timer, 0)) {
        state->reaction.area_path = state->info.health <= 0 ? -1 : state->move.area_path;
        muckdweller_alert_group((int)object);
    }
    weapon_select_aim_target(object, state->aim_target, 0, 0, 0, 0);
    if (state->linked_moby != -1) {
        linked = g_moby_l01_table + (state->linked_moby << 8);
        if (linked && *(unsigned char *)(linked + 0x20) != 0xfe && *(unsigned char *)(linked + 0x20) != 0xfd)
            state->aim.moby = linked;
    }
    if (object->behavior >= 3 && (state->aim.found == 1 || state->linked_moby != -1) && state->move.area_path != -1) {
        if (state->path_c != -1) state->aim_target = state->path_c;
        if (state->chase_path != -1) state->move.area_path = state->chase_path;
        *(VecQuad *)state->target_390 = ((Vec4 *)(state->aim.moby->position))->q;
    }
    if (object->group != MOBY_NO_GROUP && *((int *)state->group_stage) != g_oozla_intro_stage) {
        if (*((int *)state->target_uid) == -1 || g_oozla_intro_stage - 10 > *((int *)state->group_stage)) {
            *(s32 *)state->target_uid = -1;
            nearest = 100000.0f;
            GetFirstMobyInGroup(&cursor, object->group, 0, 0);
            while (cursor) {
                if (cursor->oclass == object->oclass) {
                    distance = vec_distance_xy(cursor->position, (Vec4 *)g_hero.motion.pos);
                    if (distance < nearest && cursor->behavior == 3 && cursor->state != 4) {
                        *(s32 *)state->target_uid = cursor->uid;
                        nearest = distance;
                    }
                }
                GetNextMobyInGroup(&cursor, cursor, 0, 0);
            }
            *(s32 *)state->group_stage = g_oozla_intro_stage;
        }
    }
    if (object->in_view) {
        floor = level_get_water_height();
        if (object->position[2] <= floor - 0.3f && (object->behavior > 1 || math_random_int_below(9) == 0))
            part_spawn_moving_bubbles(object);
    }
}
