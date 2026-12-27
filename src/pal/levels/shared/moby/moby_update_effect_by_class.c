#include "common.h"

#include "moby_classes.h"
#include "pvars/projectile3.h"
#include "structs/moby.h"
#include "vector_math.h"

extern char g_camera_eye[] __attribute__((nosda));
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, int, int, int,
                                int, float, float);
extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);
extern void *part_spawn_blast_effect_moby_pal(void *, void *, void *, float);

/* The kind at +0xAA decides the work: the second kind reports itself and leaves, every
   other kind turns the object's own basis, scales it and hands it on. */
void moby_update_effect_by_class_pal(Moby *moby) {
    Moby *moby_ref = moby;
    Projectile3Vars *vars = moby->pvars;
    float v[4];
    short kind = moby->oclass;

    switch (kind) {
    case MOBY_CLASS_PROJECTILE:
        break;
    case MOBY_CLASS_PROJECTILE_2:
        SpawnExplosion_pal(moby->position, 0, 0, 0, 0, 20, 45, 1, 1, 0, 0, 0, 0.3f, 20.0f);
        return;
    }
    FastVecSub(v, (const float *)g_camera_eye, moby->position);
    vec_scale_to_length(v, v, 1.0f);
    coll_sweep_from_object(moby, moby->position, 0x10001, 0, 1, 0, 0.25f, vars->damage, 1.0f);
    part_spawn_blast_effect_moby_pal(moby, moby->position, v, 0.0f);
}
