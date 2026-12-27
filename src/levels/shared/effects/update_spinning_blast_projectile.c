#include "common.h"
#include "structs/collision.h"
#include "units.h"
#include "pvars/spinning_blast_projectile.h"
#include "structs/moby.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/render.h"

extern void DeleteMoby(void *object);
extern void moby_set_state(struct Moby *moby, int new_state, int sub_state);

/* UpdateSpinningBlastProjectile is a unit of its own: -G8 reads the turn rate through $gp, and
   part_spawn_two_flare_effects moby_init_state_byte.c is only referenced here. */

typedef struct { int a, b, c, d; } __attribute__((aligned(16))) Quad16;
typedef struct { Quad16 next; HitInfo move; Quad16 direction; HitInfo area; } ProjectileWorkspace;
extern int coll_sweep_from_object(void *, float *, float, int, float, float, int, int, int);
extern void make_hit_descriptor(char *, int, int, Quad16 *, float);
extern int coll_process_hit(void *, float, int, void *, void *);
extern char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);
extern void part_spawn_two_flare_effects(void *);
extern CollisionHit g_collision_hit_l12;
extern float g_spin_rotation_degrees __attribute__((sda));

/* Updates a spinning blast projectile: it flies, checks for hits, damages what it touches and blows up after 240 frames or on impact. */
void UpdateSpinningBlastProjectile(Moby *object)
{
    ProjectileWorkspace local;
    SpinningBlastProjectileVars *state = object->pvars;
    if (!object->command) {
        state->frames++;
        if (state->frames > 240 && !object->command) {
            coll_sweep_from_object(object, object->position, 0.6f, 0x10003, state->damage, 0.0f, 0, 1, 0);
            moby_set_state(object, 1, -1);
        }
        switch (object->state) {
        case 0:
            FastVecAdd(&local.next, object->position, state);
            make_hit_descriptor((char *)&local.move, (int)object, 3, (Quad16 *)state, state->damage);
            local.move.source_class = (u16)object->oclass;
            if (CollLine(object->position, &local.next, 0, object, &local.move) != 0 || coll_test_point(object->position, 0, object, 0.3f) != 0) {
                if ((char *)g_collision_hit_l12.moby != 0) {
                    if ((char *)g_collision_hit_l12.moby != state->owner) {
                        qcopy(&local.direction, state);
                        FastVecScale(&local.direction, &local.direction, 1.5f);
                        ((float *)&local.direction)[2] = 1.0f;
                        ((float *)&local.direction)[3] = HIT_PUSH_MARK;
                        make_hit_descriptor((char *)&local.area, (int)object, 0x10003, &local.direction, state->damage);
                        local.area.strength = 1;
                        local.area.source_class = (u16)object->oclass;
                        local.area.kind = 0;
                        coll_process_hit(object->position, 0.6f, 0, object, &local.area);
                        if (!object->command)
                            moby_set_state(object, 1, -1);
                        return;
                    }
                } else {
                    qcopy(&local.direction, state);
                    FastVecScale(&local.direction, &local.direction, 3.0f);
                    ((float *)&local.direction)[2] = 1.0f;
                    ((float *)&local.direction)[3] = HIT_PUSH_MARK;
                    make_hit_descriptor((char *)&local.area, (int)object, 0x10003, &local.direction, state->damage);
                    local.area.strength = 1;
                    local.area.source_class = (u16)object->oclass;
                    local.area.kind = 0;
                    coll_process_hit(object->position, 0.6f, 0, object, &local.area);
                    if (!object->command)
                        moby_set_state(object, 1, -1);
                    return;
                }
            }
            if (!object->command)
                qcopy(object->position, &local.next);
            FastVecScale(&local.direction, state, -0.5f);
            vec_clear_128(&local.area);
            break;
        case 1:
            SpawnExplosion(object->position, 0.25f, 0, 25, 20, 20, 20, 0, 0, 1, 0, 0, 0, 20.0f);
            DeleteMoby(object);
            return;
        }
    }
    math_apply_axis_rotation_to_quat(object->rot_rows[2], object->rot_rows[2], object->rot_rows[1], g_spin_rotation_degrees * DEG(1));
    math_apply_axis_rotation_to_quat(object->rot_rows, object->rot_rows, object->rot_rows[1], g_spin_rotation_degrees * DEG(1));
    gfx_add_draw_callback_third(part_spawn_two_flare_effects, object);
}
