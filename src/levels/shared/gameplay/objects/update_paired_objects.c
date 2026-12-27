#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "structs/pad.h"
#include "structs/vector.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

/* The moby fields SelectCurrentOrPreferredTarget reads. */

/* The instance data of a class 0xEE1 moby, as far as SelectCurrentOrPreferredTarget reads it. */
typedef struct {
    u8 pad000[0x20];
    float f20;                  /* 0x20: positive for a target */
    u8 pad024[0x3B1 - 0x24];
    u8 flags3B1;                /* 0x3B1: bit 0x80 for a target */
    u8 pad3B2[0x3E4 - 0x3B2];
    float maxDistance;          /* 0x3E4: 0 for no limit */
} TargetVars;

/* The hero fields SelectCurrentOrPreferredTarget reads. */

extern Moby *SelectBestTargetInCone(void *origin, void *direction, float angle0, float angle1, int *count, Moby **candidates, int capacity, int, float range, float angle2, float angle3, int, void *config);

extern Moby *D_L06_001B2820_1 __attribute__((sda));

extern Moby *D_L06_001B2824_1 __attribute__((sda));

extern Moby *g_scene_switch_moby_l06 __attribute__((sda));

typedef struct NODE {
    char pad0[0x8];
    int f08;
    int f0C;
    char pad1[0x24 - 0x10];
    int f24;
    int f28;
    int f2C;
    unsigned char f30;
    char pad2[0x40 - 0x31];
    int f40;
    char pad3[0x68 - 0x44];
    void *f68;
    char pad4[0xB8 - 0x6C];
    int fB8;
    unsigned char fBC;
} NODE;

extern Vec2f g_helper_hit_position;

extern void part_draw_spinning_billboard_pair(float, void *, void *, void *);

extern float g_pair_game_wrap_half_width __attribute__((sda));

extern float g_pair_game_wrap_half_height __attribute__((sda));

extern void UpdatePairedActorMovement();
extern void pair_game_resolve_collisions();
extern CameraSystem g_camera_l00;

/* Updates the minigame's two ships: advances their movement and collisions, places each at its
   offset from the follow camera and rebuilds its rotation matrix. */
void UpdatePairedObjects(NODE *object)
{
    void **pvars;
    void **ship_ref;
    char *offset;
    char *scratch;
    int i;

    pvars = object->f68;
    UpdatePairedActorMovement();
    scratch = (char *)pvars;
    pair_game_resolve_collisions(object);
    offset = scratch + 0x10;
    ship_ref = pvars;
    for (i = 1; i >= 0; i--) {
        matrix_mul_vec3((char *)*ship_ref + 0x10, offset, g_camera_l00.matrix[0]);
        offset += 0x10;
        FastVecAdd((char *)*ship_ref + 0x10, (char *)*ship_ref + 0x10, g_camera_l00.pos);
        scratch = (char *)*ship_ref + 0xF0;
        euler_rotation_basis((char *)*ship_ref + 0xC0, scratch);
        refresh_moby_spatial_bounds(*ship_ref);
        ship_ref++;
    }
}

/* Removes the two ships and every other object of the same kind when the minigame ends. */
void pair_game_destroy_objects(NODE *object)
{
    void **b = object->f68;
    Moby *p;
    short key;

    if (b[0] != 0)
        DeleteMoby(b[0]);
    if (b[1] != 0)
        DeleteMoby(b[1]);

    key = g_scene_switch_moby_l06->oclass;
    for (p = D_L06_001B2820_1; p < D_L06_001B2824_1; p = (Moby *)((char *)p + 0x100)) {
        if (p == 0)
            continue;
        if (p->oclass != key)
            continue;
        if (p->state == MOBY_FREE)
            continue;
        if (p->state == MOBY_DELETED)
            continue;
        if (p == g_scene_switch_moby_l06)
            continue;
        DeleteMoby(p);
    }
}

/* Wraps two coordinates around to the opposite side when they go past the edge of the play area. */
void pair_game_wrap_coordinates(float *value_a, float *value_b)
{
    if (math_fabs(*value_a) > g_pair_game_wrap_half_width) {
        if (*value_a < -g_pair_game_wrap_half_width)
            *value_a = g_pair_game_wrap_half_width;
        else if (*value_a > g_pair_game_wrap_half_width)
            *value_a = -g_pair_game_wrap_half_width;
    }

    if (math_fabs(*value_b) > g_pair_game_wrap_half_height) {
        if (*value_b < -g_pair_game_wrap_half_height)
            *value_b = g_pair_game_wrap_half_height;
        else if (*value_b > g_pair_game_wrap_half_height)
            *value_b = -g_pair_game_wrap_half_height;
    }
}

/* shared native body of family 32969de2c02196ef */
/* Calls the update function of every other live object of the same kind as the main object. */
void moby_update_same_class(void *object)
{
    Moby *p;
    short key = g_scene_switch_moby_l06->oclass;

    for (p = D_L06_001B2820_1; p < D_L06_001B2824_1; p = (Moby *)((char *)p + 0x100)) {
        if (p == 0)
            continue;
        if (p->oclass != key)
            continue;
        if (p->state == MOBY_FREE)
            continue;
        if (p->state == MOBY_DELETED)
            continue;
        if (p == g_scene_switch_moby_l06)
            continue;
        p->update(p);
    }
}

/* Updates the helper object by testing its position, with an extra offset when one is set. */
void helper_update_hit_test(NODE *object)
{
    NODE *vars = object->f68;

    if (vars->f24 == 0)
        return;
    if (vars->f2C == 0) {
        part_draw_spinning_billboard_pair(1.0f, vars, (char *)vars + 0x10, 0);
    } else {
        Vec2f v = g_helper_hit_position;

        part_draw_spinning_billboard_pair(1.0f, vars, (char *)vars + 0x10, &v);
    }
}

/* Picks a target: the hero's current one while it is live; else, of the class 0xEE1 mobies
   SelectBestTargetInCone finds, the preferred one (while controller 1 holds a button of the hero's
   buttonMask) or the first one in range. */
Moby *SelectCurrentOrPreferredTarget(void *origin, void *direction, Moby *preferred,
                        float angle0, float angle1, float range, float angle2, float angle3)
{
    Moby *candidates[20];
    int count;
    Moby *current;
    TargetInfo *info;
    Moby *candidate;
    TargetVars *vars;
    int i;
    Moby *fallback;
    TargetVars *fallbackVars;
    int j;

    current = g_hero.lock_target;
    if (current && current->state != MOBY_FREE && current->state != MOBY_DELETED) {
        info = moby_get_target_info(current);
        if (info && info->health > 0.0f)
            return g_hero.lock_target;
    }

    SelectBestTargetInCone(origin, direction, angle0, angle1, &count, candidates, 20, 0, range, angle2, angle3, 0, 0);

    /* The preferred moby first. */
    if (g_hero.grounded_frames && !g_hero.air_frames && (g_pad_state.held &g_hero.items[0].button_mask)
        && preferred && preferred->state != MOBY_FREE && preferred->state != MOBY_DELETED) {
        for (i = 0; i < count; ++i) {
            candidate = candidates[i];
            if (candidate && candidate->state != MOBY_FREE && candidate->state != MOBY_DELETED
                && candidate == preferred && candidate->oclass == MOBY_CLASS_RECEIVER_BOT) {
                vars = candidate->pvars;
                if ((vars->flags3B1 & 0x80) && vars->f20 > 0.0f) {
                    if (vars->maxDistance == 0.0f
                        || vec_distance_xy(origin, candidate->position) < vars->maxDistance)
                        return candidate;
                }
            }
        }
    }

    /* Then the first target in range. */
    for (j = 0; j < count; ++j) {
        fallback = candidates[j];
        if (fallback && fallback->state != MOBY_FREE && fallback->state != MOBY_DELETED
            && fallback->oclass == MOBY_CLASS_RECEIVER_BOT) {
            fallbackVars = fallback->pvars;
            if ((fallbackVars->flags3B1 & 0x80) && fallbackVars->f20 > 0.0f) {
                if (fallbackVars->maxDistance == 0.0f
                    || vec_distance_xy(origin, fallback->position) < fallbackVars->maxDistance)
                    return fallback;
            }
        }
    }
    return 0;
}
