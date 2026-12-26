#include "common.h"
#include "structs/moby.h"

typedef unsigned int Quadword __attribute__((mode(TI)));
typedef union { Quadword whole; float f[4]; } Vector;
extern Vector g_camera_l01_position;
extern struct { unsigned char prefix[0x80]; Vector position; } g_hero_state;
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
    char *state = object->pvars;
    char *linked;
    Moby *cursor;
    float nearest, distance, floor;
    object->scale = *(float *)(object->pclass + 0x24) * 1.5f;
    if (object->in_view && fast_vec_dist(object->position, &g_camera_l01_position) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 0x16;
    }
    if (moby_apply_damage_to_object(object, state + 0x110, 0)) {
        *(int *)(state + 0x18c) = *(float *)(state + 0x20) <= 0 ? -1 : *(int *)(state + 0x1fc);
        muckdweller_alert_group((int)object);
    }
    weapon_select_aim_target(object, *(int *)(state + 0x3f8), 0, 0, 0, 0);
    if (*(int *)(state + 0x408) != -1) {
        linked = g_moby_l01_table + (*(int *)(state + 0x408) << 8);
        if (linked && *(unsigned char *)(linked + 0x20) != 0xfe && *(unsigned char *)(linked + 0x20) != 0xfd)
            *(char **)(state + 0x2f0) = linked;
    }
    if (object->behavior >= 3 && (*(int *)(state + 0x2f4) == 1 || *(int *)(state + 0x408) != -1) && *(int *)(state + 0x1fc) != -1) {
        if (*(int *)(state + 0x41c) != -1) *(int *)(state + 0x3f8) = *(int *)(state + 0x41c);
        if (*(int *)(state + 0x3c0) != -1) *(int *)(state + 0x1fc) = *(int *)(state + 0x3c0);
        ((Vector *)(state + 0x390))->whole = ((Vector *)(*(char **)(state + 0x2f0) + 0x10))->whole;
    }
    if (object->group != 0xff && **(int **)(state + 0x3fc) != g_oozla_intro_stage) {
        if (**(int **)(state + 0x400) != -1 && g_oozla_intro_stage - 10 <= **(int **)(state + 0x3fc)) goto ground;
        **(int **)(state + 0x400) = -1;
        nearest = 100000.0f;
        GetFirstMobyInGroup(&cursor, object->group, 0, 0);
        while (cursor) {
            if (cursor->oclass == object->oclass) {
                distance = vec_distance_xy(cursor->position, &g_hero_state.position);
                if (distance < nearest && cursor->behavior == 3 && cursor->state != 4) {
                    **(int **)(state + 0x400) = cursor->uid;
                    nearest = distance;
                }
            }
            GetNextMobyInGroup(&cursor, cursor, 0, 0);
        }
        **(int **)(state + 0x3fc) = g_oozla_intro_stage;
    }
ground:
    if (object->in_view) {
        floor = level_get_water_height();
        if (object->position[2] <= floor - 0.3f && (object->behavior > 1 || math_random_int_below(9) == 0))
            part_spawn_moving_bubbles(object);
    }
}
