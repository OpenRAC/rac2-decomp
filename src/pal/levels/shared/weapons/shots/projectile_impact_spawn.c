#include "common.h"
#include "enums/text_id.h"
#include "structs/camera.h"
#include "structs/collision.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/moby.h"

#include "pvars/expanding_effect.h"
#include "pvars/projectile4482.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "game/text.h"
#include "structs/explosion.h"

#define BLAST_LIMIT 5
extern float g_impact_spark_scale_b __attribute__((sda));
extern float g_impact_spark_scale_a __attribute__((sda));
extern float g_projectile_hit_radius_alt __attribute__((sda));
extern float g_projectile_hit_radius_normal __attribute__((sda));
extern CollisionHit g_collision_hit_l05 __attribute__((nosda));
extern int coll_process_hit(void *, float, int, char *, void *);
extern char *part_spawn_spinning_spark_pal(void *, float, float, float, float, int, void *, u32, int);

/* Queues an impact request (coll_process_hit) from the object at pos, then, when the
   object in g_hit_result_l05 has class 0x956, spawns twenty spark particles there. */
void projectile_impact_spawn_l05_pal(Moby *object, Projectile4482Vars *state, float *pos)
{
    HitInfo params;
    Vec4 origin, direction;
    int i;
    int spin;
    float angle_a, angle_b;
    float count, speed, spread;
    char *data;
    Particle *particle;

    params.flags = 0x810000;
    params.source = object;
    if (state->is_large)
        params.damage = g_impact_spark_scale_b;
    else
        params.damage = g_impact_spark_scale_a;
    params.has_push = 1;
    qcopy(&params.push, state);
    vec_scale_to_length(&params, &params, 1.0f);
    params.push.f[3] = HIT_PUSH_MARK;
    params.kind = 3;
    params.strength = 2;
    params.source_class = (u16)object->oclass;
    coll_process_hit(pos, state->is_large ? g_projectile_hit_radius_alt : g_projectile_hit_radius_normal,
                  1, (char *)state->target, &params);
    if ((char *)g_collision_hit_l05.moby && g_collision_hit_l05.moby->oclass == MOBY_CLASS_SPACE_DEBRIS_PIECE_3) {
        count = 20.0f;
        speed = 3.0f;
        spread = 2.0f;
        qcopy(&origin, object->position);
        for (i = 0; (float)i < count; i++) {
            pos[0] = origin.f[0] + math_random_signed_float_range(0.0f, spread);
            pos[1] = origin.f[1] + math_random_signed_float_range(0.0f, spread);
            pos[2] = origin.f[2] + math_random_signed_float_range(0.0f, spread);
            angle_a = math_random_angle();
            angle_b = math_random_angle();
            vec_build_spherical_offset(&direction, 0.060000002f, angle_a, angle_b);
            spin = math_random_int_range(-3, 3);
            particle = part_spawn_spinning_spark_pal(pos, 0.0f, 1.0f, 1.0f, speed * 210000.0f, spin,
                                     &direction, 0x7fffffff, 0);
            if (particle) {
                particle->timer = 100;
                data = particle->data;
                particle->spin = math_random_int_below(255);
                particle->blend = 0x44;
                *(int *)(data + 4) = 2;
                data[0xA] = 127;
                data[0xB] = *(unsigned char *)((char *)particle + 0xA);
            }
        }
    }
}

extern float g_limited_blast_count __attribute__((sda));
extern s32 g_blast_slot_used[BLAST_LIMIT] MACRO_ADDR;
extern CameraSystem g_camera_l05;
extern void part_spawn_blue_explosion_pal(void *);

/* spawns object 0x1193 at pos with parent's orientation, when one of the five slots is free:
   fills its vars from the arguments and, if it is in view, grades it against the reference
   point at g_camera_l05 + 0x140 */
Moby *part_spawn_limited_blast_pal(float *position, Moby *parent, s32 shake_camera, float scale, s32 puff_count,
                               s32 puff_count_2, s32 puff_count_3, s32 glow_count, s32 trail_count, s32 has_flash,
                               s32 has_shockwave, s32 unk_1C, s32 unk_38, s32 texture)
{
    VecQuad sphere;
    VecQuad direction;
    s32 i;
    Moby *moby;
    ExplosionVars *vars;
    float angle;

    if (g_limited_blast_count == -1.0f) {
        for (i = 0; i < BLAST_LIMIT; i++) {
            g_blast_slot_used[i] = 0;
        }
        g_limited_blast_count = 0.0f;
    }
    if (g_limited_blast_count >= 5.0f) {
        return 0;
    }
    for (i = 0; i < BLAST_LIMIT; i++) {
        if (g_blast_slot_used[i] == 0) {
            break;
        }
    }
    /* BUG: the slot stays in use when CreateMoby fails. */
    g_limited_blast_count += 1.0f;
    g_blast_slot_used[i] = 1;
    moby = CreateMoby(MOBY_CLASS_EXPANDING_EFFECT);
    if (moby != 0) {
        vars = moby->pvars;
        moby->update_dist = 255;
        moby->draw_dist = 255;
        moby->state = 0;
        vars->unk_3C = i;
        qcopy(moby->position, position);
        moby->position[3] = 1.0f;
        qcopy(moby->rot_rows[0], parent->rot_rows[0]);
        qcopy(moby->rot_rows[1], parent->rot_rows[1]);
        qcopy(moby->rot_rows[2], parent->rot_rows[2]);
        moby->rot_rows[0][3] = moby->rot_rows[1][3] = moby->rot_rows[2][3] = 0.0f;
        vars->puff_count = puff_count;
        vars->puff_count_2 = puff_count_2;
        vars->puff_count_3 = puff_count_3;
        vars->glow_count = glow_count;
        vars->scale = scale;
        vars->trail_count = trail_count;
        vars->has_shockwave = has_shockwave;
        vars->texture = texture;
        vars->life = 0x32;
        vars->timer = 0x32;
        vars->double_scale = scale + scale;
        vars->quadruple_scale = scale * 4.0f;
        vars->unk_1C = unk_1C;
        vars->unk_38 = unk_38;
        vars->has_flash = has_flash;
        vars->unk_44 = math_random_signed_float_range(65.0f, 80.0f);
        qcopy(&sphere, moby->position);
        ((float *)&sphere)[3] = scale * 3.0f;
        if (fast_bsphere_check(&sphere, 128.0f) == 1) {
            vars->flash_frames = 0x15;
            vars->flash_step = 0.04761905f;
            if ((fast_vec_dist(position, g_camera_l05.pos) < 48.0f)
                && (shake_camera != 0)) {
                CameraSystem *camera = &g_camera_l05;

                camera->shake[0].frames_max = 0;
                camera->shake[0].frames = 0x21;
                camera->shake[0].amplitude = 0.075f;
            }
            if (vars->has_flash != 0) {
                /* Only within 26 degrees of where the camera looks. */
                FastVecSub(&direction, moby->position, g_camera_l05.pos);
                vec_scale_to_length(&direction, &direction, 1.0f);
                angle = FastArcSin(FastVecDot(&direction, g_camera_l05.matrix[0]));
                if ((PI / 2) - angle < DEG(26)) {
                    vars->has_flash = 1;
                } else {
                    vars->has_flash = 0;
                }
            }
        } else {
            vars->flash_frames = 0;
            vars->has_flash = 0;
        }
        part_spawn_blue_explosion_pal(moby);
    }
    return moby;
}

extern Moby *g_glow_ring_draw_target_moby __attribute__((sda));
extern int g_current_map_index;
extern void resident_msg_box_init_localized_pal(int, int, int);
extern void glow_ring_draw_2_l05_pal(void *);

/* Turns the object towards the global target and clamps its aim cone; a target within
   half a unit takes the fast path, the rest the slow one (an angle step and an update). */
void glow_ring_update_2_l05_pal(Moby *object)
{
    char *state = object->pvars;
    float distance;

    if (g_glow_ring_draw_target_moby != 0) {
        char *pos = object->position;
        MobyClass *aim;
        float scaled;
        float capped;

        distance = fast_vec_dist(g_glow_ring_draw_target_moby->position, pos);
        if (g_current_map_index == LEVEL_YEEDIL) {
            vec_spring_to_target(pos, g_glow_ring_draw_target_moby->position, state + 0x40,
                          0.012800001f, 0.0048f, 1.2800001f);
        } else {
            if (distance < 60.0f) {
                aim = object->pclass;
                scaled = aim->scale * 0.022222222f * distance;
                object->scale = scaled;
                capped = aim->scale * 0.3f;
                if (capped > scaled)
                    object->scale = capped;
                vec_spring_to_target(pos, g_glow_ring_draw_target_moby->position, state + 0x40,
                              0.008f, 0.0024f, 0.6f);
            }
        }
        if (distance < 0.5f) {
            ship_item_add_ammo(4, 1);
            resident_msg_box_init_localized_pal(TEXT_GOT_NUKE_AMMO, 1, -1);
            snd_play_from_class_bank(0xC, 0, object, 0xFBF);
            DeleteMoby(object);
            return;
        }
    }
    object->rot[2] = FastAddRotations(object->rot[2], 0.04f);
    glow_ring_draw_2_l05_pal(object);
}
