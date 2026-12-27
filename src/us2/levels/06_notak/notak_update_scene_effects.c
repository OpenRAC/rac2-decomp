/*
 * notak_update_scene_effects_us2, the USA v2.00 copy of UpdateNotakSceneEffects: the same C, where the
 * 0xFA0 arm also tests g_current_map_index != 0x33. Indexing from the base, not through the member,
 * keeps the offset out of a hoisted add, so loop.c still moves 0xFA0 in its first pass.
 */
#include "common.h"
#include "units.h"
#include "enums/level.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
typedef float Vector[4] __attribute__((aligned(16)));


typedef struct {
    unsigned char pad00[4];
    int mode;
    unsigned char pad08[2];
    unsigned char tint;
    unsigned char frame;
} ParticleTail;

typedef struct {
    unsigned char before_active[0x30]; int active;
    unsigned char before_count[0x10]; short count;
    unsigned char before_objects[0x146];
    Moby *objects[0];
} ScenePrefix;

extern ScenePrefix g_scene_playback_state_l06;
extern int g_current_map_index MACRO_ADDR;
extern Particle *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, int, int);

/* Update special scene objects, then emit the ship's paired exhaust particles. */
void notak_update_scene_effects_us2(void)
{
    Vector left, right, velocity, position, shift;
    Moby *ship;
    Particle *first;
    Particle *second, *spark;
    int i, rotation;

    anim_start_startup_animations();

    for (i = 0; i < g_scene_playback_state_l06.count; i++) {
        Moby *obj = ((ScenePrefix *)((int *)&g_scene_playback_state_l06 + i))->objects[0];

        if (obj && obj->oclass == 0xE29)
            obj->flags |= 0x800;
        if (obj->oclass == 0xD54)
            UpdateEquipmentPieces(obj);
        if (obj && obj->oclass == MOBY_CLASS_TV_SCREENS && g_current_map_index != 0x33) {
            char *state = obj->pvars;

            if (state)
                math_store_angle_update_result(obj, state + 0xC, 0x80AAAAD2, 0x80396464, PER_SEC(DEG(210)));
        }
    }

    if (g_current_map_index != LEVEL_NOTAK || g_scene_playback_state_l06.active)
        return;

    ship = g_scene_playback_state_l06.objects[2];
    if (ship->oclass != 0xE29)
        return;

    moby_transform_joint_to_world(ship, 0, left);
    moby_transform_joint_to_world(ship, 1, right);
    rotation = math_random_int_below(16);
    vec_scale_to_length(velocity, ship->rot_rows[0], PER_SEC(44));
    if (math_random_int_below(2))
        rotation = -rotation;
    qcopy(position, left);

    first = SpawnSpinningSparkParticle(position, 0.1f, 1.0f, 0.9f, rotation, velocity, 315000.0f, 0xDF204080, 0);
    if (first) {
        ParticleTail *tail = &first->data;
        first->timer = 7;
        first->draw_range = FloatToInt(4.0f) + 0x70;
        tail->mode = 2;
        tail->tint = 0xDF;
        tail->frame = (*(unsigned char *)(&first->timer));
    }

    second = SpawnSpinningSparkParticle(position, 0.1f, 1.0f, 0.9f, rotation, velocity, 315000.0f, 0xDF204080, 0);
    if (second) {
        ParticleTail *tail = &second->data;
        first->timer = 7;
        first->draw_range = FloatToInt(4.0f) + 0x70;
        tail->mode = 2;
        tail->tint = 0xDF;
        tail->frame = (*(unsigned char *)(&first->timer));
    }

    spark = SpawnSpinningSparkParticle(position, 0.05f, 1.0f, 0.97f, 16, velocity, 210000.0f, 0xDFFFFFFF, 0);
    if (spark) {
        ParticleTail *tail = &spark->data;
        spark->draw_range = FloatToInt(4.0f) + 0x70;
        spark->timer = 7;
        spark->spin = math_random_int_below(255);
        tail->mode = 2;
        tail->tint = 0xDF;
        tail->frame = (*(unsigned char *)(&first->timer));
    }

    vec_copy(shift, ship->rot_rows[1]);
    vec_scale_to_length(shift, shift, 0.3f);
    FastVecAdd(position, position, shift);

    first = SpawnSpinningSparkParticle(position, 0.1f, 1.0f, 0.9f, 16, velocity, 315000.0f, 0xDF204080, 0);
    if (first) {
        ParticleTail *tail = &first->data;
        first->timer = 7;
        first->draw_range = FloatToInt(4.0f) + 0x70;
        tail->mode = 2;
        tail->tint = 0xDF;
        tail->frame = (*(unsigned char *)(&first->timer));
    }

    second = SpawnSpinningSparkParticle(position, 0.1f, 1.0f, 0.9f, 16, velocity, 315000.0f, 0xDF204080, 0);
    if (second) {
        ParticleTail *tail = &second->data;
        first->timer = 7;
        first->draw_range = FloatToInt(4.0f) + 0x70;
        tail->mode = 2;
        tail->tint = 0xDF;
        tail->frame = (*(unsigned char *)(&first->timer));
    }

    spark = SpawnSpinningSparkParticle(position, 0.05f, 1.0f, 0.97f, 16, velocity, 210000.0f, 0xDFFFFFFF, 0);
    if (spark) {
        ParticleTail *tail = &spark->data;
        spark->draw_range = FloatToInt(4.0f) + 0x70;
        spark->timer = 7;
        spark->spin = math_random_int_below(255);
        tail->mode = 2;
        tail->tint = 0xDF;
        tail->frame = (*(unsigned char *)(&first->timer));
    }
}
