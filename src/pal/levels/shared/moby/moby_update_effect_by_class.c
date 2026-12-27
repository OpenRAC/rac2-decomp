#include "common.h"

#include "moby_classes.h"
#include "pvars/projectile3.h"
#include "structs/moby.h"

extern char ref_L02_004012A0_00[] __attribute__((nosda));
extern void ref_L02_004012A0_01(void *, int, int, int, int, int, int, int, int, int, int,
                                int, float, float);
extern void ref_L02_004012A0_02(float *, const float *, const float *);
extern void ref_L02_004012A0_03(void *, void *, float);
extern void ref_L02_004012A0_04(void *, void *, int, int, int, int, float, float, float);
extern void ref_L02_004012A0_05(void *, void *, void *, float);

/* The kind at +0xAA decides the work: the second kind reports itself and leaves, every
   other kind turns the object's own basis, scales it and hands it on. */
void moby_update_effect_by_class_pal(Moby *moby) {
    Moby *moby_ref = moby;
    Projectile3Vars *vars = moby->pvars;
    float scaled_vec[4];
    short kind = moby->oclass;

    switch (kind) {
    case MOBY_CLASS_PROJECTILE:
        break;
    case MOBY_CLASS_PROJECTILE_2:
        ref_L02_004012A0_01(moby->position, 0, 0, 0, 0, 20, 45, 1, 1, 0, 0, 0, 0.3f, 20.0f);
        return;
    }
    ref_L02_004012A0_02(scaled_vec, (const float *)ref_L02_004012A0_00, moby->position);
    ref_L02_004012A0_03(scaled_vec, scaled_vec, 1.0f);
    ref_L02_004012A0_04(moby, moby->position, 0x10001, 0, 1, 0, 0.25f, vars->damage, 1.0f);
    ref_L02_004012A0_05(moby, moby->position, scaled_vec, 0.0f);
}
