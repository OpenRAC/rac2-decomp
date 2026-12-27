#include "common.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/particles.h"
#include "game/render.h"

extern void DeleteMoby(void *object);
extern void moby_set_state(struct Moby *moby, int new_state, int sub_state);

#include "pvars/shot.h"
#include "structs/moby.h"
#include "structs/vector.h"

typedef struct { int a, b, c, d; } __attribute__((aligned(16))) Quad16;
typedef struct CollisionFilter { Quad16 direction; int owner, mode; u16 unknown18, objectType; float radius; int active; } CollisionFilter;
extern CollisionHit g_collision_hit_l11 NOT_SDA;
extern int g_glow_flare_disabled __attribute__((sda));
extern u32 g_shot_light_sprite __attribute__((sda));
extern int coll_sweep_from_object(void *, float, float *, int, float, float, int, int, int);
extern void make_hit_descriptor(char *, int, int, float, Quad16 *);
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, int, int, int, void *, float, float);
extern void part_draw_shot_glow_sprites(u8 *);

/* Per-frame update of a moving shot (moby class 3545): flies it forward, explodes it on a hit or after
   240 frames, adds glow effects, and draws it (PAL: 50 Hz timings). */
void shot_update_l11_pal(Moby *object) {
    Vec4 destination;
    CollisionFilter filter;
    Vec4 backward, light;
    ShotVars *vars = object->pvars;
    float size, growth, size2, growth2;
    vars->frames += 1;
    if (vars->frames > 240) {
        coll_sweep_from_object(object, 0.6f, object->position, 0x10001, vars->life_scale, 0.0f, 0, 1, 0);
        moby_set_state(object, 1, -1);
    }
    switch (object->state) {
    case 0:
        FastVecAdd(&destination, object->position, vars);
        make_hit_descriptor((char *)&filter, (int)object, 1, vars->life_scale, (Quad16 *)vars);
        filter.objectType = (u16)object->oclass;
        if (CollLine(object->position, &destination, 0, object, &filter) || coll_test_point(object->position, 0, object, 0.3f)) {
            if (!(char *)g_collision_hit_l11.moby || (char *)g_collision_hit_l11.moby != (void *)vars->owner) {
                coll_sweep_from_object(object, 0.6f, object->position, 0x10001, vars->life_scale, 0.0f, 0, 1, 0);
                moby_set_state(object, 1, -1);
                return;
            }
        }
        qcopy(object->position, &destination);
        FastVecScale(&backward, vars, -0.5f);
        if (g_glow_flare_disabled) {
            vec_scale_to_length(&light, vars, 0.5f);
            FastVecAdd(&light, object->position, &light);
            size = math_random_float_range(1.2f, 1.45f) * 210000.0f;
            growth = math_random_float_range(0.1f, 0.2f);
            part_spawn_gravity_fade(&light, &backward, 2, g_shot_light_sprite, 3, 127, 47, size, growth * 210000.0f, 0.0f, 0);
            vec_scale_to_length(&light, vars, -0.03f);
            FastVecAdd(&light, object->position, &light);
            size2 = math_random_float_range(0.7f, 0.9f) * 210000.0f;
            growth2 = math_random_float_range(0.1f, 0.3f);
            part_spawn_gravity_fade(&light, &backward, 2, g_shot_light_sprite, 7, 127, 47, size2, growth2 * 210000.0f, 0.0f, 0);
        }
        break;
    case 1:
        SpawnExplosion_pal(object->position, 0, 1, 1, 1, 1, 1, 0, 1, 0, 0, 0, 0.25f, 20.0f);
        DeleteMoby(object);
        return;
    }
    gfx_add_draw_callback_third((void (*)(void *))part_draw_shot_glow_sprites, object);
}
