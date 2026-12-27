#include "common.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/point_light.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/render.h"

extern void DeleteMoby(void *object);
extern void QueueMobyImpact(struct Moby *moby, struct HitInfo *request);
/* hero_lightning_burst_update_pal, the PAL copy of hero_lightning_burst_update: the same C, where rename part_claim_lightning_bolt becomes part_claim_lightning_bolt_pal; rename part_claim_debris_piece becomes part_claim_debris_piece_pal; rename part_init_trail_sparkle_pairs becomes part_init_trail_sparkle_pairs_pal. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"

/* A body whose retail bytes address its global through $gp in ordinary flow: the assembler
   only selects that form when the back end emits the .extern size directive, which the
   pinned profile does at -G8 (see docs/build/compiler-notes.md). */
/* Per-frame update of the player's gadget table: it walks the records of one table
   entry, scales each record's pair of floats and asks the slot manager to refresh
   them, then folds the two level globals into the table's offset. */

/* gfx_draw_quad_sphere_large and gfx_draw_quad_sphere_small: two 64-face quad renderers. Each builds a textured
   packet from the level's $gp tuning words, scales a diagonal matrix by the object's size, and
   per face takes four corners and UVs from the face table, transforms them through the matrix,
   the object's basis (0xC0) and position (0x10) plus an offset, and draws the quad. */

/* One 0x30-byte joint of the chain vaporizer_set_chain_joint_offset lays out. */
/* Places one joint of a table entry's chain at `position`: its angle, length and two
   rates come from level tuning values, then vaporizer_set_chain_joint_offset lays out its offset and
   the entry's joint count advances. The record offset is computed once and added to the
   reloaded chain pointer at every store, as retail's addu order shows. */
/* BEGIN v2340 hero_lightning_burst_update_pal */

typedef struct { int a, b, c, d; } __attribute__((aligned(16))) Quad16;

typedef struct {
    int pending, timer;
    char *first, *second;
    int light;
    float radius;
} EffectState;
extern CameraSystem g_camera_l00;
extern CollisionHit g_collision_hit_l00;
extern float g_blast_uv_angles_l00[137][2];
extern Moby *g_nearby_mobys_l00[];
extern PointLight g_point_lights_l00[];
extern int g_lightning_burst_object __attribute__((sda));
extern void part_claim_lightning_bolt_pal(char *, Vec4 *, int);
extern void part_claim_debris_piece_pal(char *);
extern int coll_process_hit(Vec4 *, int, char *, HitInfo *, float);
extern void make_hit_descriptor(char *, Moby *, int, float, Quad16 *);
/* Retail passes the object in $a0 although the matched definition in src/game/hero/hero_check_hit_by_object.c
   takes no parameters, so this caller declares it without a prototype. */
extern void math_init_random_direction_table();
extern void part_init_trail_sparkle_pairs_pal(void *);
extern void part_update_debris_pieces(Moby *);
extern void part_update_trail_nodes(s8 *);
extern void part_update_lightning_bolts(char *);
/* The binder: gfx_add_draw_callback_third in most programs, a per-level variant in levels 08, 09, 19 and 30. */
extern void gfx_update_screen_fade(void *);

/* Updates the hero lightning burst: sparks and rings grow around the hero, then everything nearby takes damage, and the effect fades out (PAL: 50 Hz). */
void hero_lightning_burst_update_pal(Moby *object)
{
    Vec4 point;
    HitInfo request;
    HitInfo *req;
    EffectState *state = object->pvars;
    char **hit;
    char *satellite;
    PointLight *light;
    int count, remaining, i;
    float progress, first_angle, second_angle;

    qcopy(object->position, g_hero.moby->position);
    switch (object->state) {
    case 0:
        object->state = 1;
        state->timer = 50;
        state->radius = 0.0f;
        for (i = 0; i < 137; i++) {
            g_blast_uv_angles_l00[i][0] = math_random_angle();
            g_blast_uv_angles_l00[i][1] = math_random_angle();
        }
    case 1:
        object->state = 2;
    case 2:
        progress = IntToFloat(state->timer);
        progress /= IntToFloat(50);
        state->radius = math_square(1.0f - progress) * 15.0f;
        if (state->timer % 3 == 0) {
            first_angle = math_random_angle();
            second_angle = math_random_angle();
            vec_build_spherical_offset(point.f, state->radius, first_angle, second_angle);
            FastVecAdd(&point, &point, g_hero.motion.body_center);
            if (CollLine(g_hero.motion.body_center, &point, 0, g_hero.moby, 0) != 0)
                qcopy(&point, g_collision_hit_l00.point.i);
            part_claim_lightning_bolt_pal(object, &point, 8);
        }
        if (state->timer < 8 && (state->timer & 7) == 0)
            part_claim_debris_piece_pal(object);
        if (fast_dec_word_timer(&state->timer) != 0) {
            state->timer = 100;
            object->state = 3;
            count = coll_process_hit(g_hero.motion.body_center, 0, object, 0, 15.0f);
            if (count > 0) {
                hit = g_nearby_mobys_l00;
                remaining = count;
                do {
                    req = &request;
                    if ((*(unsigned long long *)(*hit + 0x30) & 0x500000000000ULL) != 0 &&
                        *hit != g_hero.moby && *(short *)(*hit + 0xaa) != MOBY_CLASS_HERO_LIGHTNING_BURST &&
                        *(short *)(*hit + 0xaa) != MOBY_CLASS_SPACE_TOURIST) {
                        FastVecSub(&point, (Vec4 *)(*hit + 0x10), g_hero.motion.body_center);
                        vec_scale_to_length(&point, &point, 1.0f);
                        /* The incoming request impulse is not initialized in retail. */
                        vec_scale_to_length(&req->push, &req->push, 1.0f);
                        make_hit_descriptor((char *)req, object, 0x830000, 30.0f, (Quad16 *)&point);
                        request.push.q = point.q;
                        request.has_push = 1;
                        request.push.f[3] = HIT_PUSH_MARK;
                        request.kind = 5;
                        request.strength = 3;
                        request.source_class = *(unsigned short *)(*hit + 0xaa);
                        QueueMobyImpact(*hit, req);
                    }
                    ++hit;
                } while (--remaining != 0);
            }
            math_init_random_direction_table(object);
        }
        break;
    case 3:
        if ((state->timer & 7) == 0) part_claim_debris_piece_pal(object);
        fast_dec_word_timer(&state->timer);
        part_init_trail_sparkle_pairs_pal(object);
        if (state->timer == 33) object->state = 4;
        break;
    case 4:
        if (fast_dec_word_timer(&state->timer) != 0 && state->pending == 0) {
            if (state->first != 0) DeleteMoby(state->first);
            if (state->second != 0) DeleteMoby(state->second);
            if (state->light != -1) gfx_free_point_light(state->light);
            g_lightning_burst_object = 0;
            DeleteMoby(object);
            return;
        }
        break;
    }
    progress = IntToFloat(state->timer) / IntToFloat(100);
    progress = 1.0f - progress;
    progress *= (2 * PI);
    progress -= PI;
    progress = FastCos(progress);
    progress = (progress + 1.0f) * 0.5f;
    if (state->first != 0) {
        *((int *)((Moby *)state->first)->pvars) = FloatToInt(progress * 32.0f);
        ((Moby *)state->first)->rot[2] = FastAddRotations(((Moby *)state->first)->rot[2], 0.062831864f);
        satellite = state->first;
        euler_rotation_basis((Vec4 *)(satellite + 0xc0), (Vec4 *)(satellite + 0xf0));
        ((Moby *)state->first)->rot_rows[0][0] *= 0.5f;
        ((Moby *)state->first)->rot_rows[1][1] *= 0.5f;
        ((Moby *)state->first)->rot_rows[2][2] = progress * 1.5f;
        qcopy(state->first + 0x10, g_hero.moby->position);
    }
    if (state->second != 0) {
        *((int *)((Moby *)state->second)->pvars) = FloatToInt(progress * 32.0f);
        ((Moby *)state->second)->rot[2] = fast_subtract_rotations(((Moby *)state->second)->rot[2], 0.062831864f);
        satellite = state->second;
        euler_rotation_basis((Vec4 *)(satellite + 0xc0), (Vec4 *)(satellite + 0xf0));
        ((Moby *)state->second)->rot_rows[2][2] = progress;
        qcopy(state->second + 0x10, g_hero.moby->position);
    }
    if (state->light != -1) {
        light = &g_point_lights_l00[state->light];
        vec_scale_to_length(&point, g_hero.ground_normal, 0.5f);
        FastVecAdd(&light->position, (Vec4 *)g_hero.moby->position, &point);
        FastVecSub(&point, g_camera_l00.pos, &light->position);
        vec_scale_to_length(&point, &point, 0.15f);
        FastVecAdd(&light->position, &light->position, &point);
        light->blue = progress;
        light->radius = 5.0f;
        light->pad_0C = 0;
    }
    part_update_debris_pieces(object);
    part_update_trail_nodes((s8 *)object);
    part_update_lightning_bolts(object);
    gfx_register_overlay_draw_callback(gfx_update_screen_fade, object);
}
