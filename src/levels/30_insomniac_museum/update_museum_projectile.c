#include "common.h"
#include "structs/collision.h"
#include "units.h"
#include "pvars/museum_projectile4586.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/render.h"

extern void DeleteMoby(void *object);
extern void moby_set_state(struct Moby *moby, int new_state, int sub_state);

extern float g_beam_l30_spin_degrees __attribute__((sda));
extern CollisionHit g_collision_hit_l30 NOT_SDA;
extern int coll_sweep_from_object(void *, void *, float, int, float, float, int, int, int);
extern void make_hit_descriptor(void *, void *, int, void *, float);
extern int coll_process_hit(void *, float, int, void *, void *);
extern char *part_create_flash(float, void *, int, int, int, int, int, int, int, int, int);
extern void part_draw_sign_band_sparkles(void);
/* Moves the museum projectile each frame, explodes it on a hit or after 4 seconds, and spins its model. */
void UpdateMuseumProjectile(Moby *moby) {
    float pos[4];
    struct Packet { Vec4 v; void *owner; int mode; unsigned char kind, active; unsigned short id; float distance; int enabled; } packet;
    Vec4 velocity;
    struct Packet query;
    MuseumProjectile4586Vars *vars = moby->pvars;
    if (!moby->command) {
        if (++vars->frames > 240) {
            if (!moby->command) {
                coll_sweep_from_object(moby, moby->position, 0.6f, 0x10003, vars->damage, 0.0f, 0, 1, 0);
                moby_set_state(moby, 1, -1);
            }
        }
        switch (moby->state) {
        case 0: {
            FastVecAdd(pos, moby->position, vars);
            make_hit_descriptor(&packet, moby, 3, vars, vars->damage);
            packet.id = (u16)moby->oclass;
            if (CollLine(moby->position, pos, 0, moby, &packet) || coll_test_point(moby->position, 0, moby, 0.3f)) {
                /* Two full copies of the response: cross-jumping merges their tails after reload,
                   and each copy's velocity pointer stays local to its block, in $s0. */
                if ((char *)g_collision_hit_l30.moby) {
                    if ((char *)g_collision_hit_l30.moby == (void *)vars->owner) goto move; /* An owner hit continues normal movement. */
                    qcopy(&velocity, vars);
                    FastVecScale(&velocity, &velocity, 1.5f);
                    velocity.f[2] = 1.0f;
                    velocity.f[3] = HIT_PUSH_MARK;
                    make_hit_descriptor(&query, moby, 0x10003, &velocity, vars->damage);
                    query.active = 1;
                    query.id = (u16)moby->oclass;
                    query.kind = 0;
                    coll_process_hit(moby->position, 0.6f, 0, moby, &query);
                    if (!moby->command) moby_set_state(moby, 1, -1);
                    return;
                }
                qcopy(&velocity, vars);
                FastVecScale(&velocity, &velocity, 3.0f);
                velocity.f[2] = 1.0f;
                velocity.f[3] = HIT_PUSH_MARK;
                make_hit_descriptor(&query, moby, 0x10003, &velocity, vars->damage);
                query.active = 1;
                query.id = (u16)moby->oclass;
                query.kind = 0;
                coll_process_hit(moby->position, 0.6f, 0, moby, &query);
                if (!moby->command) moby_set_state(moby, 1, -1);
                return;
            }
move:
            if (!moby->command) qcopy(moby->position, pos);
            FastVecScale(&velocity, vars, -0.5f);
            vec_clear_128(&query);
            break;
        }
        case 1:
            part_create_flash(0.25f, moby->position, 0, 25, 20, 20, 20, 0, 0, 1, 0);
            DeleteMoby(moby);
            return;
        }
    }
    math_apply_axis_rotation_to_quat(moby->rot_rows[2], moby->rot_rows[2], moby->rot_rows[1], g_beam_l30_spin_degrees * DEG(1));
    math_apply_axis_rotation_to_quat(moby->rot_rows, moby->rot_rows, moby->rot_rows[1], g_beam_l30_spin_degrees * DEG(1));
    gfx_queue_draw_callback(part_draw_sign_band_sparkles, moby);
}
