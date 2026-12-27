#include "common.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/point_light.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/collision.h"
#include "structs/vector.h"
/* blast_update: a blast object with its own unit for -G8 (the $gp store to g_blast_state_flag) and for its
 * jump table. Mode 2 grows the radius and scatters debris, then hits every object in range once.
 *
 * Three shapes are measured against loop.c. `hit` is reached through a pointer set before the loop,
 * so the mask hoists after it. The count-up index reads the list, so the giv's initial value comes
 * before the reversed counter's. The entry test shares the loop's `i < count`, so cse folds the
 * test jump.c copied. Together they give 60 and 54 insns at the two loop passes, the sizes at which
 * the hoisted constants are the mask, 1.0f, 3303, 3000 and 1 but not 5627.925f, 5 or 3.
 * `phase` is a variable of its own so that it, and the 1.0f, are allocated within their block.
 */
#include "structs/moby.h"
#include "structs/hero.h"


typedef struct {
    int done;
    int timer;
    struct Moby *first;
    struct Moby *second;
    int light_index;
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
extern int coll_process_hit(void *, float, int, void *, int);
extern void part_claim_lightning_bolt(void *,void *,int), part_claim_debris_piece(void *), math_init_random_direction_table(void *);
extern void part_init_trail_sparkle_pairs(void *);
extern void part_update_debris_pieces(void *), part_update_trail_nodes(void *);
extern void part_update_lightning_bolts(void *), gfx_update_screen_fade(void);

/* Updates the big blast: grows a ring of debris, hurts everything in range once, then fades out and removes itself. */
void blast_update(Blast *blast)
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
    BlastState *pvars = blast->state;
    PointLight *light;
    int count;
    int i;
    int *list;
    void *hit_info;
    float pulse, ratio, phase;

    /* The blast stays centered on the hero. */
    qcopy(&blast->pos, g_hero.moby->position);
    switch (blast->mode) {
    case 0:
        blast->mode = 1;
        pvars->timer = 60;
        pvars->radius = 0;
        for (i = 0; i < 137; i++) {
            g_blast_uv_angles[i].u = math_random_angle();
            g_blast_uv_angles[i].v = math_random_angle();
        }
    case 1:
        blast->mode = 2;
    case 2:
        ratio = IntToFloat(pvars->timer);
        ratio /= IntToFloat(60);
        pvars->radius = math_square(1.0f - ratio) * 15.0f;
        if (pvars->timer % 3 == 0) {
            float yaw = math_random_angle();
            float pitch = math_random_angle();
            vec_build_spherical_offset(scratch, pvars->radius, yaw, pitch);
            FastVecAdd(scratch, scratch, g_hero.motion.body_center);
            if (CollLine(g_hero.motion.body_center, scratch, 0, g_hero.moby, 0))
                qcopy(scratch, g_collision_hit.point.i);
            part_claim_lightning_bolt(blast, scratch, 10);
        }
        if (pvars->timer < 10 && !(pvars->timer & 7))
            part_claim_debris_piece(blast);
        if (fast_dec_word_timer(&pvars->timer)) {
            pvars->timer = 120;
            blast->mode = 3;
            count = coll_process_hit(g_hero.motion.body_center, 15.0f, 0, blast, 0);
            i = 0;
            if (i < count) {
                list = g_nearby_mobys;
                hit_info = &hit;
                for (; i < count; i++) {
                    if ((*(unsigned long long *)((char *)list[i] + 0x30) & 0x500000000000ULL) &&
                        (char *)list[i] != g_hero.moby &&
                        *(short *)((char *)list[i] + 0xAA) != 3303 /* moby class 3303 */ && *(short *)((char *)list[i] + 0xAA) != MOBY_CLASS_SPACE_TOURIST) {
                        FastVecSub(scratch, (char *)list[i] + 0x10, g_hero.motion.body_center);
                        vec_scale_to_length(scratch, scratch, 1.0f);
                        vec_scale_to_length(hit_info, hit_info, 1.0f);
                        make_hit_descriptor(hit_info, blast, 0x830000, scratch, 30.0f);
                        vec_copy(hit.direction, scratch);
                        hit.enabled = 1;
                        hit.direction[3] = 5627.925f;
                        hit.kind = 5;
                        hit.mode = 3;
                        hit.classid = *(short *)((char *)list[i] + 0xAA);
                        QueueMobyImpact(list[i], hit_info);
                    }
                }
            }
            math_init_random_direction_table(blast);
        }
        break;
    case 3:
        if (!(pvars->timer & 7))
            part_claim_debris_piece(blast);
        fast_dec_word_timer(&pvars->timer);
        part_init_trail_sparkle_pairs(blast);
        if (pvars->timer == 40)
            blast->mode = 4;
        break;
    case 4:
        if (fast_dec_word_timer(&pvars->timer) && !pvars->done) {
            if (pvars->first)
                DeleteMoby(pvars->first);
            if (pvars->second)
                DeleteMoby(pvars->second);
            if (pvars->light_index != -1)
                gfx_free_point_light(pvars->light_index);
            g_blast_state_flag = 0;
            DeleteMoby(blast);
            return;
        }
        break;
    }
    phase = IntToFloat(pvars->timer);
    phase /= IntToFloat(120);
    phase = 1.0f - phase;
    phase *= 2 * PI;
    pulse = (FastCos(phase - PI) + 1.0f) * 0.5f;
    if (pvars->first) {
        i = FloatToInt(pulse * 32.0f);
        *((int **)pvars->first->pvars) = i;
        pvars->first->rot[2] = FastAddRotations(pvars->first->rot[2], 0.052359886f);
        euler_rotation_basis(pvars->first->rot_rows, pvars->first->rot);
        pvars->first->rot_rows[0][0] *= 0.5f;
        pvars->first->rot_rows[1][1] *= 0.5f;
        pvars->first->rot_rows[2][2] = pulse * 1.5f;
        qcopy(pvars->first->position, g_hero.moby->position);
    }
    if (pvars->second) {
        i = FloatToInt(pulse * 32.0f);
        *((int **)pvars->second->pvars) = i;
        pvars->second->rot[2] = fast_subtract_rotations(pvars->second->rot[2], 0.052359886f);
        euler_rotation_basis(pvars->second->rot_rows, pvars->second->rot);
        pvars->second->rot_rows[2][2] = pulse;
        qcopy(pvars->second->position, g_hero.moby->position);
    }
    if (pvars->light_index != -1) {
        light = &g_point_lights[pvars->light_index];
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
    gfx_register_overlay_draw_callback(gfx_update_screen_fade, blast);
}
