#include "common.h"
#include "structs/moby.h"
#include "structs/hit_info.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyExplodeVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 unk_20;
} MobyExplodeVars;

typedef struct {
    float direction[4];
    void *attacker;
    int flags;
    u8 kind, mode;
    u16 object_class;
    float damage;
    int enabled;
    /* func_002A8E20 reads this word; this retail caller does not initialize it. */
    float field24;
} Impact;
typedef char ImpactExtentCheck[sizeof(Impact) == 0x28 ? 1 : -1];
extern unsigned char *g_target_l05_list[];
extern float g_moby_explode_damage_radius SDATA(D_L05_001B1578);
extern void vec_scale_to_length(void *, void *, float);
extern void QueueMobyImpact(void *, Impact *);
extern void *part_spawn_limited_blast(void *, void *, int, int, int, int, int, int,
                            int, int, int, int, int, float);
extern int coll_process_hit(void *, int, int, void *, float);

/* Makes an explosion: hurts every living object in the level except a few excluded ones, then plays the blast effect. */
void moby_explode_damage_nearby(Moby *object)
{
    MobyExplodeVars *state = object->pvars;
    int i;
    Moby *target;
    Impact impact;
    impact.flags = 0x810000;
    impact.enabled = 1;
    impact.damage = 100.0f;
    impact.attacker = object;
    qcopy(impact.direction, state);
    vec_scale_to_length(impact.direction, impact.direction, 1.0f);
    impact.direction[3] = HIT_PUSH_MARK;
    impact.kind = 3;
    impact.mode = 2;
    impact.object_class = (u16)object->oclass;
    for (i = 0; (target = g_target_l05_list[i]) != 0; i++) {
        if (target->in_view != 0 && target != 0 && target->state != MOBY_FREE &&
            target->state != MOBY_DELETED && target->oclass != 0xCBE &&
            target->oclass != 0x110A)
            QueueMobyImpact(target, &impact);
    }
    part_spawn_limited_blast(object->position, object, 0, 50, 30, 30, 30, 40,
                      1, 1, 1, 1, 67, 4.0f);
    coll_process_hit(object->position, 1, state->unk_20, &impact, g_moby_explode_damage_radius);
}
