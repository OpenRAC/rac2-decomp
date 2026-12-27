#include "common.h"
#include "structs/camera.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/render.h"
/* UpdateFeltzinProjectile_pal, the PAL copy of UpdateFeltzinProjectile: the same C, where rename stub_l05_empty becomes stub_l05_empty_pal; rename part_spawn_sprite_pair_burst becomes part_spawn_sprite_pair_burst_pal. */
#include "moby_classes.h"
#include "pvars/feltzin_projectile.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"

/* Same shape as space_pickup_home_and_reward_a, on its own data slot and with its own tail. */
/* Turns the object towards the global target and clamps its aim cone; a target within
   half a unit takes the fast path, the rest the slow one (an angle step and an update). */
extern void stub_l05_empty_pal(void *);
extern void part_spawn_sprite_pair_burst_pal(void *, int, u32, void *);
extern int coll_process_hit(void *, int, void *, void *, float);
extern void light_spot_add_nearby_object(void *);
extern void gfx_draw_energy_blast(void *);
extern CollisionHit g_collision_hit_l05;
extern CameraSystem g_camera_l05;
extern u8 *g_nearby_mobys_l05[];
extern float g_equipment_trigger_radius __attribute__((sda));

/* Updates the shot: moves it, removes it when it leaves the world or expires, tests for hits on the hero and other objects, and queues its draw callback. */
void UpdateFeltzinProjectile_pal(Moby *actor)
{
    Vec4 previous;
    HitInfo impact __attribute__((aligned(16)));
    Vec4 point, delta, closest;
    FeltzinProjectileVars *state = actor->pvars;
    int count, i;

    qcopy(&previous, actor->position);
    stub_l05_empty_pal(actor);
    FastVecAdd(actor->position, actor->position, state->velocity);
    if (fast_dec_word_timer(state) != 0) {
        DeleteMoby(actor);
        return;
    }
    if (actor->position[0] < 2.0f || actor->position[0] > 1021.0f ||
        actor->position[1] < 2.0f || actor->position[1] > 1021.0f ||
        actor->position[2] < 2.0f || actor->position[2] > 1021.0f) {
        if (state->owner_kind == 0) {
            DeleteMoby(actor);
            return;
        }
    }
    if (state->owner_kind != 0) {
        if (vec_distance_xy(actor->position, g_camera_l05.pos) < 2.0f) {
            DeleteMoby(actor);
            return;
        }
    }
    if (state->owner_kind != 0)
        goto finish;
    impact.source = actor;
    impact.flags = 0x110000;
    if (state->kind != 0)
        impact.damage = 3.0f;
    else
        impact.damage = 1.0f;
    impact.has_push = 1;
    qcopy(impact.push.f, state->velocity);
    vec_scale_to_length(impact.push.f, impact.push.f, 1.0f);
    impact.kind = 1;
    impact.strength = 1;
    impact.push.f[3] = HIT_PUSH_MARK;
    impact.source_class = (u16)actor->oclass;
    /* The last Impact word is read by the receiver but not initialized by retail. */
    state->speed += state->acceleration;
    if (CollLine(&previous, actor->position, 0, state->owner, &impact) != 0 &&
        GetCollHitMaterial() != 6) {
        snd_play_from_class_bank(7, 0, actor, 0xFBF);
        part_spawn_sprite_pair_burst_pal((char *)g_collision_hit_l05.point.i, 20, state->color_24, actor);
        DeleteMoby(actor);
        return;
    }
    if (state->owner->oclass != MOBY_CLASS_EQUIPMENT_HOLDER) {
        coll_project_point_on_segment(&point, &previous, actor->position, g_camera_l05.pos);
        if (fast_vec_dist(&point, g_camera_l05.pos) < g_equipment_trigger_radius) {
            snd_play_from_class_bank(7, 0, actor, 0xFBF);
            {
                CameraSystem *camera = &g_camera_l05;
                camera->shake[0].frames_max = 0;
                camera->shake[0].frames = 25;
                camera->shake[0].amplitude = 0.05f;
            }
            part_spawn_sprite_pair_burst_pal(&point, 20, state->color_24, actor);
            DeleteMoby(actor);
            return;
        }
        goto finish;
        DeleteMoby(actor);
        return;
    }
    lerp_vector(&point, &previous, actor->position, 0.5f);
    FastVecSub(&delta, actor->position, &previous);
    count = coll_process_hit(&point, 1, state->owner, 0, FastVecLength(&delta));
    if (count != 0) {
        for (i = 0; i < count; i++) {
            coll_project_point_on_segment(&closest, &previous, actor->position, g_nearby_mobys_l05[i] + 0x10);
            FastVecSub(&delta, g_nearby_mobys_l05[i] + 0x10, &closest);
            if (FastVecLength(&delta) < state->speed) {
                snd_play_from_class_bank(7, 0, actor, 0xFBF);
                part_spawn_sprite_pair_burst_pal(&closest, 20, state->color_24, actor);
                QueueMobyImpact(g_nearby_mobys_l05[i], &impact);
                DeleteMoby(actor);
                return;
            }
        }
    }
finish:
    light_spot_add_nearby_object(actor);
    gfx_add_draw_callback_third(gfx_draw_energy_blast, actor);
}

/* End of a shot's flight: the optional burst, then the object is removed. */

/* Per-frame update of a shot: moves it, removes it when it leaves the 2..1021 world box or expires
 * (with a last collision test), and otherwise tests for a hit and leaves a three-step trail.
 * The end-of-flight code is expanded once per exit and jump2 cross-jumps the copies. The two
 * collision.point loads merge through their shared REG_EQUIV constant, which leaves a dead lui
 * before the impact code, so one shared label does not reproduce it.
 */
