#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/math.h"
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

extern ScenePrefix g_scene_object_list;
extern int g_current_map_index MACRO_ADDR;
extern void moby_transform_joint_to_world(void *, int, void *);
extern Particle *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, int, int);

/* func_PAL_L06_0033D990, the PAL copy of func_L06_0033BDC0: the same C, where the rates scale by 6/5,
   the particle timer 7 becomes 6 at 50 Hz, and state 0x33 skips the 0xFA0 objects. */
/* Update special scene objects, then emit the ship's paired exhaust particles. */
void notak_scene_effects_update_pal(void)
{
    Vector left, right, velocity, position, shift;
    Moby *ship;
    Particle *first, *second, *spark;
    int i, rotation;

    anim_start_startup_animations();

    for (i = 0; i < g_scene_object_list.count; i++) {
        Moby *obj = g_scene_object_list.objects[i];

        if (obj && obj->oclass == 0xE29)
            obj->flags |= 0x800;
        if (obj->oclass == 0xD54)
            UpdateEquipmentPieces(obj);
        if (obj && obj->oclass == MOBY_CLASS_TV_SCREENS && g_current_map_index != 0x33) {
            char *state = obj->pvars;

            if (state)
                math_store_angle_update_result(obj, state + 0xC, 0x80AAAAD2, 0x80396464, 0.07330384f);
        }
    }

    if (g_current_map_index != 6 || g_scene_object_list.active)
        return;

    ship = g_scene_object_list.objects[2];
    if (ship->oclass != 0xE29)
        return;

    moby_transform_joint_to_world(ship, 0, left);
    moby_transform_joint_to_world(ship, 1, right);
    rotation = math_random_int_below(16);
    vec_scale_to_length(velocity, ship->rot_rows[0], 0.88000005f);
    if (math_random_int_below(2))
        rotation = -rotation;
    qcopy(position, left);

    first = SpawnSpinningSparkParticle(position, 0.1f, 1.0f, 0.9f, rotation, velocity, 315000.0f, 0xDF204080, 0);
    if (first) {
        ParticleTail *tail = &first->data;
        first->timer = 6;
        first->draw_range = FloatToInt(4.0f) + 0x70;
        tail->mode = 2;
        tail->tint = 0xDF;
        tail->frame = (*(unsigned char *)((char *)first + 0xA));
    }

    second = SpawnSpinningSparkParticle(position, 0.1f, 1.0f, 0.9f, rotation, velocity, 315000.0f, 0xDF204080, 0);
    if (second) {
        ParticleTail *tail = &second->data;
        first->timer = 6;
        first->draw_range = FloatToInt(4.0f) + 0x70;
        tail->mode = 2;
        tail->tint = 0xDF;
        tail->frame = (*(unsigned char *)((char *)first + 0xA));
    }

    spark = SpawnSpinningSparkParticle(position, 0.05f, 1.0f, 0.97f, 16, velocity, 210000.0f, 0xDFFFFFFF, 0);
    if (spark) {
        ParticleTail *tail = &spark->data;
        spark->draw_range = FloatToInt(4.0f) + 0x70;
        spark->timer = 6;
        spark->spin = math_random_int_below(255);
        tail->mode = 2;
        tail->tint = 0xDF;
        tail->frame = (*(unsigned char *)((char *)first + 0xA));
    }

    *(VecQuad *)shift = *(VecQuad *)ship->rot_rows[1];
    vec_scale_to_length(shift, shift, 0.3f);
    FastVecAdd(position, position, shift);

    first = SpawnSpinningSparkParticle(position, 0.1f, 1.0f, 0.9f, 16, velocity, 315000.0f, 0xDF204080, 0);
    if (first) {
        ParticleTail *tail = &first->data;
        first->timer = 6;
        first->draw_range = FloatToInt(4.0f) + 0x70;
        tail->mode = 2;
        tail->tint = 0xDF;
        tail->frame = (*(unsigned char *)((char *)first + 0xA));
    }

    second = SpawnSpinningSparkParticle(position, 0.1f, 1.0f, 0.9f, 16, velocity, 315000.0f, 0xDF204080, 0);
    if (second) {
        ParticleTail *tail = &second->data;
        first->timer = 6;
        first->draw_range = FloatToInt(4.0f) + 0x70;
        tail->mode = 2;
        tail->tint = 0xDF;
        tail->frame = (*(unsigned char *)((char *)first + 0xA));
    }

    spark = SpawnSpinningSparkParticle(position, 0.05f, 1.0f, 0.97f, 16, velocity, 210000.0f, 0xDFFFFFFF, 0);
    if (spark) {
        ParticleTail *tail = &spark->data;
        spark->draw_range = FloatToInt(4.0f) + 0x70;
        spark->timer = 6;
        spark->spin = math_random_int_below(255);
        tail->mode = 2;
        tail->tint = 0xDF;
        tail->frame = (*(unsigned char *)((char *)first + 0xA));
    }
}
