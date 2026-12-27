#include "common.h"
#include "moby_classes.h"
#include "pal_units.h"
#include "game/moby.h"

#include "structs/moby.h"
#include "structs/impact.h"
extern float g_trooper_speed_scale __attribute__((sda));
extern float g_trooper_turn_limit __attribute__((sda));
extern float g_trooper_turn_accel __attribute__((sda));
extern float g_trooper_spin_speed __attribute__((sda));
extern void moby_change_class_from_tables(void *, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern int weapon_select_aim_target(void *, int, int, int, float, float);
typedef struct {
    char pad0[0x10];
    unsigned char b10, b11, b12;
    char pad13[3];
    unsigned char b16;
    char pad17[5];
    float f1C, f20, f24, f28, f2C, f30, f34, f38, f3C;
    char pad40[8];
    int i48;
    char pad4C[0x20];
    unsigned char b6C, b6D, b6E, b6F;
    char pad70[2];
    unsigned char b72, b73;
    char pad74[2];
    unsigned char b76;
} Damage;
typedef struct {
    char pad0[0x20];
    float f20;
    short s24;
    char pad26[0x8];
    unsigned char b2E;
    char pad2F[0x21];
    float f50, f54, f58, f5C, f60;
    char pad64[0x1C];
    float f80, f84;
    char pad88[0xB8];
    Damage damage;
    char pad1B8[0x38];
    float f1F0[4];
    void *p200;
    char pad204[0x2C];
    int i230;
    char pad234[0x20];
    void *p254;
    void *children[2];
    char pad260[0x20];
    unsigned char *p280;
} TrooperSetupStatsState;

/* Sets up the trooper stats and hit settings on its first frame, then handles damage and picks where to aim. */
void trooper_setup_stats_target_pal(Moby *object) {
    TrooperSetupStatsState *st = object->pvars;
    Impact *event;
    unsigned char *target;
    void **child;
    int count;

    if (object->state == 0) {
        st->damage.b10 = 5;
        st->damage.b11 = 18;
        st->damage.b12 = 17;
        st->damage.b16 = 20;
        st->damage.b6C = 5;
        st->damage.b6D = 9;
        st->damage.b6E = 4;
        st->damage.b6F = 7;
        st->damage.b72 = 10;
        st->damage.b73 = 17;
        st->damage.b76 = 0;
        st->damage.f30 = 0.5f;
        st->damage.f28 = 0.012f;
        st->f58 = 0.4f;
        st->damage.i48 = 1;
        st->damage.f34 = 0.5f;
        st->damage.f3C = 0.15f;
        st->damage.f1C = PAL_SPEED(PER_SEC(20));
        st->damage.f20 = PAL_SPEED(PER_SEC(7));
        st->damage.f24 = 0.006f;
        st->damage.f2C = 0.012f;
        st->f54 = 0.2f;
        st->f50 = 0.825f;
        st->f5C = 0.4f;
        st->f60 = DEG(90);
        st->f80 = DEG(30);
        st->f84 = 0.1f;
        object->parts_left = 15;
        moby_set_controller_speed_limits(object, g_trooper_turn_limit * PAL_ACCEL(PER_SEC_SQ(1)),
                     g_trooper_speed_scale * PAL_SPEED(PER_SEC(1)),
                     g_trooper_spin_speed * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                     g_trooper_turn_accel * PAL_SPEED(DEG_PER_SEC(1)));
        if (st->s24 == 0) {
            st->s24 = 10;
            st->f20 = 10.0f;
        }
        moby_change_class_from_tables(object, 0xD0F);
        moby_set_state(object, 6, 2);
        if (object->next_seq) anim_start_blended_pal(object, 0, 0, 0);
        object->flags = (object->flags | 0x4000) & 0xFFFB;
    }
    event = moby_get_hit(object, 0x10000, 0);
    if (event && *(unsigned char **)(&event->source) && ((Moby *)(*(unsigned char **)(&event->source)))->oclass == MOBY_CLASS_MEGACORP_TROOPER_LEGS)
        object->hit_slot = 255;
    moby_apply_damage_to_object_pal(object, &st->damage, 0);
    if (st->b2E == 2) {
        moby_set_state(object, 6, 2);
        object->collision = 0;
        object->flags = (object->flags | 0x41) & 0xEFFF;
        child = st->children;
        for (count = 0; count < 2; count++) {
            if (*child) {
                DeleteMoby(*child);
                *child = 0;
            }
            ++child;
        }
        if (st->p254) DeleteMoby(st->p254);
        st->p254 = 0;
    }
    st->b2E = 1;
    target = st->p280;
    if (target) {
        st->p200 = target;
        qcopy(&st->f1F0, target + 0x10);
        st->f1F0[2] += 0.5f;
    } else {
        weapon_select_aim_target(object, st->i230, 0, 0, 128.0f, 0.0f);
    }
}
