#include "common.h"
#include "structs/collision.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"

extern struct Particle *part_spawn_trailing_spark(void *position, void *velocity, int color, int color_end, int life,
    int has_trail, float size);

/* The private data of the object, as far as this file uses it. */
typedef struct ProjectileL05UpdateRedVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ void *unk_20;
} ProjectileL05UpdateRedVars;

extern CollisionHit g_collision_hit_l05;
extern unsigned char g_particle_texture_table_l05[];
extern int coll_test_point(char *, int, float, char *);
extern int CollLine(void *, void *, int, void *, void *);
extern void moby_explode_damage_nearby_pal(char *);

/* Move a directed effect, resolve contact and leave paired trail particles. */
void projectile_l05_update_red_pal(Moby *object) {
    struct { VecQuad previous, point, step, velocity; } local;
    ProjectileL05UpdateRedVars *state = object->pvars;
    Particle *particle;
    unsigned char *textures;
    float size, limit, first, second;
    int i, contact;
    local.previous = *(VecQuad *)object->position;
    FastVecAdd(object->position, object->position, state);
    size = object->scale + 0.07f;
    object->scale = size;
    limit = object->pclass->scale;
    if (limit < size) object->scale = limit;
    if (!fast_dec_word_timer((int *)((char *)state + 0x18)) &&
        !(object->position[0] < 2.0f) && !(1021.0f < object->position[0]) &&
        !(object->position[1] < 2.0f) && !(1021.0f < object->position[1]) &&
        !(object->position[2] < 2.0f) && !(1021.0f < object->position[2])) {
        if (!fast_dec_word_timer((int *)((char *)state + 0x28))) {
            if (GetCollHitMaterial() == 6) goto trail;
            contact = 0;
            if (coll_test_point(object->position, 16, 1.0f, state->unk_20)) {
                contact = 1;
                vec_copy(object->position, ((u8 *)&g_collision_hit_l05 + 0x30));
            }
            if (!contact && !CollLine(&local.previous, object->position, 16, state->unk_20, 0)) goto trail;

        }
        moby_explode_damage_nearby_pal(object);
    }
    DeleteMoby(object);
    return;
trail:
    local.point = local.previous;
    FastVecSub((char *)&local.step, object->position, (char *)&local.previous);
    FastVecScale((char *)&local.step, (char *)&local.step, 0.333f);
    textures = g_particle_texture_table_l05;
    i = 3;
    do {
        FastVecAdd((char *)&local.point, (char *)&local.point, (char *)&local.step);
        first = math_random_angle();
        second = math_random_angle();
        vec_build_spherical_offset((float *)&local.velocity, 0.015000001f, first, second);
        particle = part_spawn_trailing_spark((char *)&local.point, (char *)&local.velocity, 0x4FFF0000, 0x1FFF0000, 8, 1, 80000.0f);
        if (particle) particle->texture = (*(unsigned char **)(textures + 0x184))[7];
        particle = part_spawn_trailing_spark((char *)&local.point, (char *)&local.velocity, 0x4FFF1010, 0x1FFF1010, 8, 1, 60000.0f);
        if (particle) particle->texture = (*(unsigned char **)(textures + 0x184))[7];
        i--;
    } while (i >= 0);
}
