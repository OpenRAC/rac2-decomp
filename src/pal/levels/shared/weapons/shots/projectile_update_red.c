#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ProjectileL05UpdateRedVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ void *unk_20;
} ProjectileL05UpdateRedVars;

typedef int Quad __attribute__((mode(TI)));
extern Quad g_projectile_pos_scratch;
extern unsigned char g_part_tex_l05_by_type[];
extern void FastVecAdd(char *, char *, char *);
extern int fast_dec_word_timer(int *);
extern int GetCollHitMaterial(void);
extern int coll_test_point(char *, int, float, char *);
extern int CollLine(void *, void *, int, void *, void *);
extern void moby_explode_damage_nearby_pal(char *);
extern void DeleteMoby(void *);
extern void FastVecSub(char *, char *, char *);
extern void FastVecScale(char *, char *, float);
extern float math_random_angle(void);
extern void vec_build_spherical_offset(float *, float, float, float);
extern char *part_spawn_trailing_spark(char *, char *, unsigned int, unsigned int, int, int, float);

/* Move a directed effect, resolve contact and leave paired trail particles. */
void projectile_l05_update_red_pal(Moby *object) {
    struct { Quad previous, point, step, velocity; } local;
    ProjectileL05UpdateRedVars *state = object->pvars;
    char *particle;
    unsigned char *textures;
    float size, limit, first, second;
    int i, contact;
    local.previous = *(Quad *)object->position;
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
                *(Quad *)object->position = g_projectile_pos_scratch;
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
    textures = g_part_tex_l05_by_type;
    i = 3;
    do {
        FastVecAdd((char *)&local.point, (char *)&local.point, (char *)&local.step);
        first = math_random_angle();
        second = math_random_angle();
        vec_build_spherical_offset((float *)&local.velocity, 0.015000001f, first, second);
        particle = part_spawn_trailing_spark((char *)&local.point, (char *)&local.velocity, 0x4FFF0000, 0x1FFF0000, 8, 1, 80000.0f);
        if (particle) particle[2] = (*(unsigned char **)(textures + 0x184))[7];
        particle = part_spawn_trailing_spark((char *)&local.point, (char *)&local.velocity, 0x4FFF1010, 0x1FFF1010, 8, 1, 60000.0f);
        if (particle) particle[2] = (*(unsigned char **)(textures + 0x184))[7];
        i--;
    } while (i >= 0);
}
