/* blast_update_pal, the PAL copy of blast_update: the same C, where the 60, 120, 10 and 40 frame
 * counts become 50, 100, 8 and 33 and the 0.0523599 spin step becomes 0.0628319 (x6/5). */
#include "common.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/point_light.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/collision.h"
#include "structs/vector.h"


typedef struct {
    int done;
    int timer;
    struct Moby *first;
    struct Moby *second;
    int light;
    float radius;
} BlastState;

typedef struct {
    char pad[0x10];
    Vec4 pos;
    unsigned char mode;
    char pad21[0x47];
    BlastState *state;
} Blast;

extern TexCoord g_blast_uv_angles[];
extern CollisionHit g_collision_hit;
extern CameraSystem g_camera;
extern PointLight g_point_lights[];
extern int g_nearby_mobys[];
extern int g_blast_state_flag __attribute__((sda));
extern int coll_process_hit(void *,int,void *,int,float);
extern void part_claim_lightning_bolt_pal(void *,void *,int), part_claim_debris_piece_pal(void *), math_init_random_direction_table(void *);
extern void part_init_trail_sparkle_pairs_pal(void *);
extern void part_update_debris_pieces(void *), part_update_trail_nodes(void *);
extern void part_update_lightning_bolts(void *), gfx_update_screen_fade_pal(void);

/* Per-frame update of the hero blast effect: grows a ring of pieces, damages nearby mobys when
   it bursts, then fades the screen and frees itself (PAL: 50 Hz timings). */
void blast_update_pal(Blast *blast)
{
    float scratch[4] __attribute__((aligned(16)));
    struct {
        float direction[4];
        char pad10[8];
        unsigned char kind, mode;
        short classid;
        int pad1C;
        int enabled;
        char tail[12];
    } hit;
    BlastState *state = blast->state;
    PointLight *light;
    int count;
    int i;
    int *list;
    void *hit_info;
    float pulse, ratio, phase;

    qcopy(&blast->pos, g_hero.moby->position);
    switch (blast->mode) {
    case 0:
        blast->mode = 1;
        state->timer = 50;
        state->radius = 0;
        for (i = 0; i < 137; i++) {
            g_blast_uv_angles[i].u = math_random_angle();
            g_blast_uv_angles[i].v = math_random_angle();
        }
    case 1:
        blast->mode = 2;
    case 2:
        ratio = IntToFloat(state->timer);
        ratio /= IntToFloat(50);
        state->radius = math_square(1.0f - ratio) * 15.0f;
        if (state->timer % 3 == 0) {
            float yaw = math_random_angle();
            float pitch = math_random_angle();
            vec_build_spherical_offset(scratch, state->radius, yaw, pitch);
            FastVecAdd(scratch, scratch, g_hero.motion.body_center);
            if (CollLine(g_hero.motion.body_center, scratch, 0, g_hero.moby, 0))
                qcopy(scratch, g_collision_hit.point.i);
            part_claim_lightning_bolt_pal(blast, scratch, 8);
        }
        if (state->timer < 8 && !(state->timer & 7))
            part_claim_debris_piece_pal(blast);
        if (fast_dec_word_timer(&state->timer)) {
            state->timer = 100;
            blast->mode = 3;
            count = coll_process_hit(g_hero.motion.body_center, 0, blast, 0, 15.0f);
            i = 0;
            if (i < count) {
                list = g_nearby_mobys;
                hit_info = &hit;
                for (; i < count; i++) {
                    if ((*(unsigned long long *)((char *)list[i] + 0x30) & 0x500000000000ULL) &&
                        (char *)list[i] != g_hero.moby &&
                        ((Moby *)list[i])->oclass != MOBY_CLASS_HERO_LIGHTNING_BURST && ((Moby *)list[i])->oclass != MOBY_CLASS_SPACE_TOURIST) {
                        FastVecSub(scratch, (char *)list[i] + 0x10, g_hero.motion.body_center);
                        vec_scale_to_length(scratch, scratch, 1.0f);
                        vec_scale_to_length(hit_info, hit_info, 1.0f);
                        make_hit_descriptor(hit_info, blast, 0x830000, scratch, 30.0f);
                        vec_copy(hit.direction, scratch);
                        hit.enabled = 1;
                        hit.direction[3] = 5627.925f;
                        hit.kind = 5;
                        hit.mode = 3;
                        hit.classid = ((Moby *)list[i])->oclass;
                        QueueMobyImpact(list[i], hit_info);
                    }
                }
            }
            math_init_random_direction_table(blast);
        }
        break;
    case 3:
        if (!(state->timer & 7))
            part_claim_debris_piece_pal(blast);
        fast_dec_word_timer(&state->timer);
        part_init_trail_sparkle_pairs_pal(blast);
        if (state->timer == 33)
            blast->mode = 4;
        break;
    case 4:
        if (fast_dec_word_timer(&state->timer) && !state->done) {
            if (state->first)
                DeleteMoby(state->first);
            if (state->second)
                DeleteMoby(state->second);
            if (state->light != -1)
                gfx_free_point_light(state->light);
            g_blast_state_flag = 0;
            DeleteMoby(blast);
            return;
        }
        break;
    }
    phase = IntToFloat(state->timer);
    phase /= IntToFloat(100);
    phase = 1.0f - phase;
    phase *= (2 * PI);
    pulse = (FastCos(phase - PI) + 1.0f) * 0.5f;
    if (state->first) {
        i = FloatToInt(pulse * 32.0f);
        *((int **)state->first->pvars) = i;
        state->first->rot[2] = FastAddRotations(state->first->rot[2], 0.062831864f);
        euler_rotation_basis(state->first->rot_rows, state->first->rot);
        state->first->rot_rows[0][0] *= 0.5f;
        state->first->rot_rows[1][1] *= 0.5f;
        state->first->rot_rows[2][2] = pulse * 1.5f;
        qcopy(state->first->position, g_hero.moby->position);
    }
    if (state->second) {
        i = FloatToInt(pulse * 32.0f);
        *((int **)state->second->pvars) = i;
        state->second->rot[2] = fast_subtract_rotations(state->second->rot[2], 0.062831864f);
        euler_rotation_basis(state->second->rot_rows, state->second->rot);
        state->second->rot_rows[2][2] = pulse;
        qcopy(state->second->position, g_hero.moby->position);
    }
    if (state->light != -1) {
        light = &g_point_lights[state->light];
        vec_scale_to_length(scratch, g_hero.ground_normal, 0.5f);
        FastVecAdd(&light->position, g_hero.moby->position, scratch);
        FastVecSub(scratch, g_camera.pos, &light->position);
        vec_scale_to_length(scratch, scratch, 0.15f);
        FastVecAdd(&light->position, &light->position, scratch);
        light->blue = pulse;
        light->radius = 5.0f;
        light->pad_0C = 0;
    }
    part_update_debris_pieces(blast);
    part_update_trail_nodes(blast);
    part_update_lightning_bolts(blast);
    gfx_register_overlay_draw_callback(gfx_update_screen_fade_pal, blast);
}
